"""Run with python3 tests/tui_pty.py /path/to/kog [--native].

--native also checks decoder progress, seek and pause with a silent WAV.
"""
import json
import os
import pty
import re
import select
import sqlite3
import subprocess
import sys
import tempfile
import termios
import time
import unicodedata
import wave
from pathlib import Path


def read_frame(fd, marker, width, height):
    data = b""
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        if not select.select([fd], [], [], 0.1)[0]:
            continue
        data += os.read(fd, 65536)
        if marker.encode() in data and data.endswith(b"\033[0m"):
            break
    assert marker.encode() in data, (marker, data[-250:])
    if b"\033[?1049h" in data:
        assert b"\033[?1006h" in data
    frame = data.split(b"\033[1;1H")[-1].decode()
    assert "\033[2J" not in frame
    parts = re.split(r"\x1b\[\d+;1H", re.sub(r"\x1b\[[\d;]+m", "", frame))
    assert len(parts) == height, parts
    for line in parts:
        cells = sum(2 if unicodedata.east_asian_width(c) in "WF" else 1
                    for c in line if not unicodedata.combining(c))
        assert cells == width, (line, cells, width)
    return parts


def check(binary, home, native=False):
    env = dict(os.environ, HOME=home, KOG_DATA_DIR=home, KOG_NO_AUDIO="1",
               DBUS_SESSION_BUS_ADDRESS="unix:path=" + home + "/bus")
    env.pop("KOG_TUI_DUMP", None)
    music = Path(home) / "Music"
    music.mkdir()
    config = Path(home) / ".config/kog"
    config.mkdir(parents=True)
    (config / "music-directory").write_text(str(music))
    (music / "Subfolder" / "Nested").mkdir(parents=True)
    (music / "Subfolder" / "Nested" / "Leaf.flac").touch()
    items = [dict(path=f"/test/{n}.flac", title=f"Track {n:02d} 界界\x1b[2J" + "x" * 60,
                  duration=120, artist="Quartet", album="Test Album") for n in range(40)]
    if native:
        env.pop("KOG_NO_AUDIO")
        path = music / "silence.wav"
        with wave.open(str(path), "wb") as wav:
            wav.setparams((2, 2, 44100, 0, "NONE", ""))
            wav.writeframes(bytes(44100 * 4 * 30))
        items = [dict(path=str(path), title="Track 00", artist="Silence",
                      album="Test", duration=30)]
    with sqlite3.connect(Path(home) / "kog.db") as db:
        db.execute("CREATE TABLE app_state(namespace TEXT, key TEXT, value TEXT,"
                   "revision INTEGER DEFAULT 1, updated_at INTEGER DEFAULT 0,"
                   "PRIMARY KEY(namespace, key))")
        db.execute("INSERT INTO app_state(namespace,key,value) VALUES ('sessions','qt:default',?)",
                   (json.dumps(dict(metadata=items), ensure_ascii=False),))
    fd, slave = pty.openpty()
    termios.tcsetwinsize(slave, (24, 112))
    proc = subprocess.Popen([binary, "--tui"], env=env, stdin=slave, stdout=slave,
                            stderr=subprocess.DEVNULL, start_new_session=True)
    try:
        rows = read_frame(fd, "Track 00", 112, 24)
        def mouse(x, y, code=0, end="M"):
            return f"\033[<{code};{x+1};{y+1}{end}".encode()

        def click(x, y, marker, width=112, height=24):
            os.write(fd, mouse(x, y) + mouse(x, y, end="m"))
            return read_frame(fd, marker, width, height)

        if native:
            os.write(fd, (mouse(45, 3) + mouse(45, 3, end="m")) * 2)
            assert "Ⅱ" in read_frame(fd, "0:01", 112, 24)[-3]
            assert "0:15" in click(41, 22, "0:15")[-2]
            assert "▶" in click(6, 21, "▶")[-3]
            assert "kog-native" in click(56, 0, "Channel Inspector")[1]
            os.write(fd, b"q")
            assert proc.wait(timeout=5) == 0
            return

        assert "Files" in rows[1] and "Search files" in rows[2] and "Artist" in rows[2] and "Album" in rows[2]
        assert "›1" in rows[3] and "界界" in rows[3] and "…" in rows[3]
        assert "Track 00" in rows[-3] and "Vol" in rows[-2] and "Quit" in rows[-1]

        # A click selects without moving the viewport. A double click starts playback.
        rows = click(44, 15, "›13 ")
        assert "Track 12" in rows[15] and "Track 00" in rows[-3]
        rows = click(44, 15, "Track 12")
        assert "Track 12" in rows[-3] and "Ⅱ" in rows[-3]
        assert "▶" in click(14, 21, "Track 12")[-3]
        assert "Track 13" in click(10, 21, "Track 13")[-3]
        assert "Track 12" in click(1, 21, "Track 12")[-3]
        click(14, 21, "Track 12")
        os.write(fd, mouse(44, 8, 65))
        rows = read_frame(fd, "Track 20", 112, 24)
        assert "Track 03" in rows[3]
        os.write(fd, mouse(44, 8, 64))
        rows = read_frame(fd, "Track 00", 112, 24)
        assert "Track 00" in rows[3]
        assert "Track 39" in click(111, 20, "Track 39")[20]
        assert "Track 00" in click(111, 3, "Track 00")[3]
        assert "Track 39" in click(45, 2, "Title ↓")[3]
        assert "Track 00" in click(45, 2, "Title ↑")[3]
        # Opening a playlist must leave the original queue available.
        assert "40 tracks" in click(6, 13, "Favorites")[1]
        assert "Favorites" in click(6, 13, "Empty playlist")[1]
        assert "Track 00" in click(32, 0, "40 tracks")[3]
        rows = click(44, 0, "Flat")
        assert "[p]" in rows[1]
        click(78, 2, "Custom")
        click(32, 0, "Track 00")
        click(98, 0, "▏")
        os.write(fd, b"39")
        rows = read_frame(fd, "1 track ", 112, 24)
        assert "Track 39" in rows[3]
        click(110, 0, "40 tracks")
        click(3, 2, "▏")
        os.write(fd, b"qq")
        read_frame(fd, "qq", 112, 24)
        click(35, 2, "Subfolder")
        assert "▾ Subfolder" in click(1, 4, "Nested")[4]
        assert "▾ Nested" in click(3, 5, "Leaf.flac")[5]
        assert "Nested" not in click(1, 4, "▸ Subfolder")[5]
        click(1, 1, "▸ Files")
        click(1, 1, "▾ Files")
        os.write(fd, mouse(37, 5) + mouse(48, 5, 32) + mouse(48, 5, end="m"))
        rows = read_frame(fd, "Subfolder", 112, 24)
        assert rows[2].index("│") == 48
        os.write(fd, mouse(48, 5) + mouse(37, 5, 32) + mouse(37, 5, end="m"))
        assert read_frame(fd, "Subfolder", 112, 24)[2].index("│") == 37
        os.write(fd, mouse(89, 22))
        read_frame(fd, "Mute", 112, 24)
        os.write(fd, mouse(106, 22, 32) + mouse(106, 22, end="m"))
        rows = read_frame(fd, "100%", 112, 24)
        assert "100%" in rows[-2]
        rows = click(41, 22, "1:00")
        assert "1:00" in rows[-2]
        click(3, 23, "Esc to close")
        click(40, 3, "Track 00")
        for n in range(2, 22):
            os.write(fd, b"j")
            rows = read_frame(fd, f"›{n} ", 112, 24)
            assert any(f"›{n} " in r and f"Track {n-1:02d}" in r for r in rows)
        termios.tcsetwinsize(slave, (14, 44))
        rows = read_frame(fd, "›21 ", 44, 14)
        assert "Files" not in rows[2] and "Title" in rows[2]
        assert "Custom" in click(18, 0, "Custom", 44, 14)[1]
        assert "›21 " in click(11, 0, "›21 ", 44, 14)[10]
        for key, marker in [(b"3", "Custom"), (b"p", "Flat"), (b"p", "Chiptune"), (b"4", "Channel Inspector"),
                            (b"1", "Albums in"), (b"2", "›21 "), (b"f", "Files"),
                            (b"m", "Esc to close")]:
            os.write(fd, key)
            read_frame(fd, marker, 44, 14)
        for width in (28, 35, 36, 58, 60, 75, 76, 85, 86, 132):
            termios.tcsetwinsize(slave, (10, width))
            read_frame(fd, "Esc to close", width, 10)
        termios.tcsetwinsize(slave, (8, 26))
        assert select.select([fd], [], [], 3)[0]
        assert b"Enlarge terminal" in os.read(fd, 4096)
        termios.tcsetwinsize(slave, (20, 80))
        read_frame(fd, "Esc to close", 80, 20)
        os.write(fd, b"q")
        assert proc.wait(timeout=5) == 0
        assert select.select([fd], [], [], 1)[0]
        cleanup = os.read(fd, 4096)
        assert b"\x1b[?1006l" in cleanup and b"\x1b[?1049l" in cleanup
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
        os.close(slave)
        os.close(fd)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        check(sys.argv[1], directory)
    if "--native" in sys.argv[2:]:
        with tempfile.TemporaryDirectory() as directory:
            check(sys.argv[1], directory, native=True)
        print("Kog native playback, seek and pause passed")
    print("Kog PTY layout, mouse and keyboard navigation passed")
