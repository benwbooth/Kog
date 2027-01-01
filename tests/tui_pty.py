"""Run with python3 tests/tui_pty.py /path/to/kog."""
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
    frame = data.split(b"\033[1;1H")[-1].decode()
    assert "\033[2J" not in frame
    parts = re.split(r"\x1b\[\d+;1H", re.sub(r"\x1b\[[\d;]+m", "", frame))
    assert len(parts) == height, parts
    for line in parts:
        cells = sum(2 if unicodedata.east_asian_width(c) in "WF" else 1
                    for c in line if not unicodedata.combining(c))
        assert cells == width, (line, cells, width)
    return parts


def check(binary, home):
    env = dict(os.environ, HOME=home, KOG_DATA_DIR=home, KOG_NO_AUDIO="1",
               DBUS_SESSION_BUS_ADDRESS="unix:path=" + home + "/bus")
    env.pop("KOG_TUI_DUMP", None)
    music = Path(home) / "Music"
    music.mkdir()
    config = Path(home) / ".config/kog"
    config.mkdir(parents=True)
    (config / "music-directory").write_text(str(music))
    items = [dict(path=f"/test/{n}.flac", title=f"Track {n:02d} 界界\x1b[2J" + "x" * 60,
                  artist="Quartet", album="Test Album") for n in range(40)]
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
        assert "Files" in rows[2] and "Artist" in rows[2] and "Album" in rows[2]
        assert "›1" in rows[3] and "界界" in rows[3] and "…" in rows[3]
        assert "Track 00" in rows[-3] and "Vol" in rows[-2] and "Quit" in rows[-1]
        for n in range(2, 22):
            os.write(fd, b"j")
            rows = read_frame(fd, f"›{n} ", 112, 24)
            assert any(f"›{n} " in r and f"Track {n-1:02d}" in r for r in rows)
        termios.tcsetwinsize(slave, (14, 44))
        rows = read_frame(fd, "›21 ", 44, 14)
        assert "Files" not in rows[2] and "Title" in rows[2]
        for key, marker in [(b"3", "Flat"), (b"p", "Chiptune"), (b"4", "Channel Inspector"),
                            (b"1", "Albums in"), (b"2", "›21 "), (b"f", "Files"),
                            (b"m", "Esc to close")]:
            os.write(fd, key)
            read_frame(fd, marker, 44, 14)
        termios.tcsetwinsize(slave, (8, 26))
        assert select.select([fd], [], [], 3)[0]
        assert b"Enlarge terminal" in os.read(fd, 4096)
        termios.tcsetwinsize(slave, (20, 80))
        read_frame(fd, "Esc to close", 80, 20)
        os.write(fd, b"q")
        assert proc.wait(timeout=5) == 0
        assert select.select([fd], [], [], 1)[0]
        assert b"\x1b[?1049l" in os.read(fd, 4096)
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
        os.close(slave)
        os.close(fd)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        check(sys.argv[1], directory)
    print("Kog PTY layout and navigation passed")
