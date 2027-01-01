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
import struct
import zlib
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
    # Menus repaint a rectangle over the full-width base frame.
    read_frame.raw = data
    frame = re.split(r"\x1b\[1;1H(?=\x1b\[0;38;2;226;231;235)", data.decode())[-1]
    assert "\033[2J" not in frame
    parts = re.split(r"\x1b\[\d+;\d+H", re.sub(r"\x1b\[[\d;]+m", "", frame))[:height]
    assert len(parts) == height, parts
    for line in parts:
        cells = sum(2 if unicodedata.east_asian_width(c) in "WF" else 1
                    for c in line if not unicodedata.combining(c))
        assert cells == width, (line, cells, width)
    return parts


def check(binary, home, native=False, burst=False):
    env = dict(os.environ, BEN_NO_CRASH_UI="1", BEN_CRASH_DIR=home, HOME=home, KOG_DATA_DIR=home, KOG_NO_AUDIO="1",
               DBUS_SESSION_BUS_ADDRESS="unix:path=" + home + "/bus")
    env.pop("KOG_TUI_DUMP", None)
    env.pop("KOG_SESSION_ID", None)
    music = Path(home) / "Music"
    music.mkdir()
    config = Path(home) / ".config/kog"
    config.mkdir(parents=True)
    env["XDG_CONFIG_HOME"] = str(config.parent)
    (config / "music-directory").write_text(str(music))
    (music / "Subfolder" / "Nested").mkdir(parents=True)
    (music / "Subfolder" / "Nested" / "Leaf.flac").touch()
    items = [dict(path=f"/test/{n}.flac", title=f"Track {n:02d} 界界\x1b[2J" + "x" * 60,
                  duration=120, artist="Quartet", album="Test Album") for n in range(5000 if burst else 40)]
    if native:
        env.pop("KOG_NO_AUDIO")
        (config / "output-volume").write_text("0.32")
        def chunk(tag, data):
            return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
        (music / "cover.png").write_bytes(
            b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 16, 16, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress((b"\0" + bytes([200, 50, 100])*16)*16)) + chunk(b"IEND", b""))
        path = music / "silence.wav"
        with wave.open(str(path), "wb") as wav:
            wav.setparams((2, 2, 44100, 0, "NONE", ""))
            wav.writeframes(bytes(44100 * 4 * 30))
        items = [dict(path=str(path), title="Track 00", artist="Silence",
                      album="Test", duration=30)]
    with sqlite3.connect(Path(home) / "kog.db") as db:
        db.executescript("""
            CREATE TABLE playlists(id INTEGER PRIMARY KEY, name TEXT UNIQUE, position INTEGER);
            CREATE TABLE playlist_entries(id INTEGER PRIMARY KEY, playlist_id INTEGER,
                position INTEGER, kind TEXT, path TEXT, entry TEXT DEFAULT '', fragment TEXT);
            INSERT INTO playlists VALUES (1, 'Draft test', 0);
        """)
        for i in range(4):
            db.execute("INSERT INTO playlist_entries(playlist_id,position,kind,path) VALUES(1,?,'local',?)",
                       (i, f"/test/song{i}.flac"))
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

        def key(keys, marker):
            os.write(fd, keys)
            return read_frame(fd, marker, 112, 24)

        if burst:
            # A burst can complete earlier searches while the last is pending.
            start = time.monotonic()
            rows = key(b"FTrack 4999\r", "1 song ")
            elapsed = time.monotonic() - start
            assert "Track 4999" in rows[3], rows[3]
            print(f"Kog 5000-track search burst to final match in {elapsed:.3f}s")
            os.write(fd, b"q")
            assert proc.wait(timeout=10) == 0
            return

        if native:
            assert "32%" in rows[-4]
            os.write(fd, (mouse(45, 3) + mouse(45, 3, end="m")) * 2)
            rows = read_frame(fd, "0:01", 112, 24)
            assert "❚❚" in rows[-4]
            assert re.search(r"▶ [\u2800-\u28ff]{4}", rows[3]), rows[3]
            color = "\x1b[38;2;200;50;100;48;2;200;50;100m▀"
            assert ("\x1b[21;2H" + color).encode() in read_frame.raw, read_frame.raw[-350:]
            click(rows[2].index("Status") + 2, 3, "[1 Waveform]")
            key(b"\x1b", "Track 00")
            click(3, 22, "\x1b[3;37H" + color)
            key(b"\x1b", "\x1b[21;2H" + color)
            assert "0:15" in click(63, 21, "0:15")[-3]
            assert "▶" in click(57, 20, "▶")[-4]
            assert "kog-native" in key(b"4", "Channel Inspector")[2]
            os.write(fd, b"q")
            assert proc.wait(timeout=5) == 0
            return

        assert "Files" in rows[1] and "Search files" in rows[3] and "Artist" in rows[2] and "Album" in rows[2]
        assert "›1" in rows[3] and "界界" in rows[3] and "…" in rows[3]
        assert "Track 00" in rows[-4] and "75%" in rows[-4] and "keys" in rows[-1]

        # A click selects without moving the viewport. A double click starts playback.
        rows = click(44, 15, "›13 ")
        assert "Track 12" in rows[15] and "Track 00" in rows[-4]
        rows = click(44, 15, "Track 12")
        assert "Track 12" in rows[-4] and "❚❚" in rows[-4]
        assert "▶" in click(62, 20, "Track 12")[-4]
        assert "Track 13" in click(67, 20, "Track 13")[-4]
        assert "Track 12" in click(52, 20, "Track 12")[-4]
        click(62, 20, "Track 12")
        os.write(fd, mouse(44, 8, 65))
        rows = read_frame(fd, "Track 18", 112, 24)
        assert "Track 03" in rows[3]
        os.write(fd, mouse(44, 8, 64))
        rows = read_frame(fd, "Track 00", 112, 24)
        assert "Track 00" in rows[3]
        assert "Track 39" in click(111, 18, "Track 39")[18]
        assert "Track 00" in click(111, 3, "Track 00")[3]
        assert "Track 39" in click(55, 2, "Track 39")[3]
        assert "Track 00" in click(55, 2, "Track 00")[3]
        # Opening a playlist must leave the original queue available.
        assert "40 songs" in click(6, 17, "Favorites")[-3]
        assert "Favorites" in click(6, 17, "0 songs")[1]
        assert "Track 00" in click(51, 1, "40 songs")[3]
        rows = key(b"3", "Flat")
        assert "[p]" in rows[1]
        click(78, 2, "Custom")
        key(b"2", "Track 00")
        click(98, 0, "▏")
        os.write(fd, b"39")
        rows = read_frame(fd, "1 song ", 112, 24)
        assert "Track 39" in rows[3]
        click(104, 0, "40 songs")
        click(3, 3, "▏")
        os.write(fd, b"qq")
        read_frame(fd, "qq", 112, 24)
        click(35, 3, "Subfolder")
        assert "▾ Subfolder" in click(1, 5, "Nested")[5]
        assert "▾ Nested" in click(3, 6, "Leaf.flac")[6]
        assert "Nested" not in click(1, 5, "▸ Subfolder")[6]
        click(1, 1, "▸ Files")
        click(1, 1, "▾ Files")
        os.write(fd, mouse(37, 5) + mouse(48, 5, 32) + mouse(48, 5, end="m"))
        rows = read_frame(fd, "Subfolder", 112, 24)
        assert rows[2].index("│") == 48
        os.write(fd, mouse(48, 5) + mouse(37, 5, 32) + mouse(37, 5, end="m"))
        assert read_frame(fd, "Subfolder", 112, 24)[2].index("│") == 37
        rows = key(mouse(7, 16) + mouse(7, 9, 32) + mouse(7, 9, end="m"), "Favorites")
        assert "▾ Playlists" in rows[9] and "Draft test" in rows[12]
        assert "▸ Playlists" in click(1, 9, "▸ Playlists")[19]
        assert "▾ Playlists" in click(1, 19, "▾ Playlists")[9]
        assert "Playlists" in key(b"[", "Favorites")[10]
        rows = key(mouse(20, 10) + mouse(20, 16, 32) + mouse(20, 16, end="m"), "Favorites")
        assert "Playlists" in rows[16]
        os.write(fd, mouse(95, 20))
        read_frame(fd, " 0%", 112, 24)
        os.write(fd, mouse(106, 20, 32) + mouse(106, 20, end="m"))
        rows = read_frame(fd, "100%", 112, 24)
        assert "100%" in rows[-4]
        assert "2:00" in click(78, 21, "2:00")[-3]
        click(8, 0, "Add Files or Folder")
        shadow = b"\x1b[0;48;2;10;14;23m"
        assert shadow in read_frame.raw
        key(mouse(12, 9, 35), "Remove Selected")
        assert read_frame.raw.count(shadow) >= 20
        assert "\x1b[0;1;38;2;255;255;255;48;2;38;88;166m│ Edit".encode() in read_frame.raw
        key(b"\x1b", "About Kog")
        key(b"\x1b", "M actions")
        # The right-hand shadow overlaps a track. It must absorb clicks.
        click(8, 0, "Add Files or Folder")
        os.write(fd, mouse(49, 5, 35) + mouse(49, 5) + mouse(49, 5, end="m"))
        key(b"\x1b[B", "\x1b[0;1;38;2;255;255;255;48;2;38;88;166m│ Add URL")
        key(b"\x1b", "M actions")
        # Preview inserts a gap and leaves the drop target intact.
        key(mouse(55, 3) + mouse(55, 6, 32), "Insert here")
        rows = key(mouse(55, 6, end="m"), "Track 00")
        assert ["Track 01" in rows[3], "Track 02" in rows[4], "Track 00" in rows[5]] == [True]*3
        rows = key(b"\x1a", "Track 00")
        assert "Track 00" in rows[3]
        assert "Track 01" in key(b"\x19", "Track 01")[3]
        key(b"\x1a", "Track 00")
        key(mouse(55, 3) + mouse(55, 6, 32), "Insert here")
        assert "Track 00" in key(b"\x1b", "Track 00")[3]
        key(mouse(55, 4) + mouse(55, 7, 32), "Insert here")
        assert "Track 01" in key(mouse(3, 7, end="m"), "Track 01")[4]
        key(mouse(55, 4, 2), "Remove Selected")
        # A second right-click inside the menu must not hit the table.
        os.write(fd, mouse(56, 5, 2))
        rows = click(58, 6, "39 songs")
        assert "Track 02" in rows[4]
        key(b"\x1a", "40 songs")
        key(mouse(55, 3), "›1 ")
        key(mouse(55, 5, 16), "›3 ")
        key(mouse(55, 3) + mouse(55, 8, 32), "Insert here")
        rows = key(mouse(55, 8, end="m"), "Track 00")
        assert "Track 00" in rows[6] and "Track 02" in rows[7]
        key(b"\x1a", "40 songs")
        key(b"FTrack 1\r", "10 songs")
        key(mouse(55, 3) + mouse(55, 6, 32), "Insert here")
        rows = key(mouse(55, 6, end="m"), "Track 11")
        assert "Track 11" in rows[3] and "Track 10" in rows[5]
        click(104, 0, "40 songs")
        assert "Track 10" in key(b"\x1a", "Track 10")[13]
        # Right-click objects route to the clicked pane. Header boundaries
        # resize without sorting, a header drag changes column order.
        key(mouse(1, 5, 2), "Use as Tree Root")
        key(b"\x1b", "M actions")
        key(mouse(55, 2, 2), "Auto Fit Columns")
        key(b"\x1b", "M actions")
        key(mouse(8, 19, 2), "Open in Tab")
        key(b"\x1b", "M actions")
        rows = key(mouse(55, 2) + mouse(82, 2, 32) + mouse(82, 2, end="m"), "Album")
        assert rows[2].index("Album") < rows[2].index("Title")
        rows = key(mouse(81, 2) + mouse(55, 2, 32) + mouse(55, 2, end="m"), "Album")
        assert rows[2].index("Title") < rows[2].index("Album")
        boundary = rows[2].index("Album") - 1
        key(mouse(boundary, 2) + mouse(boundary + 3, 2, 32), "Album")
        os.write(fd, mouse(boundary + 3, 2, end="m"))
        rows = key(mouse(boundary + 3, 2) + mouse(boundary, 2, 32), "Album")
        assert rows[2].index("Album") == boundary + 1
        os.write(fd, mouse(boundary, 2, end="m"))

        def stored():
            with sqlite3.connect(Path(home) / "kog.db") as conn:
                return [row[0] for row in conn.execute(
                    "SELECT path FROM playlist_entries WHERE playlist_id=1 ORDER BY position")]

        original = stored()
        click(6, 19, "Draft test")
        rows = click(6, 19, "4 songs")
        assert "Draft test" in rows[1]
        key(mouse(55, 3) + mouse(55, 6, 32), "Insert here")
        assert stored() == original
        rows = key(mouse(55, 6, end="m"), "Unsaved changes")
        assert stored() == original and "song1" in rows[3]
        assert "40 songs" in click(51, 1, "40 songs")[-3]
        assert "song1" in click(79, 1, "Unsaved changes")[3]
        assert "song0" in key(b"\x1a", "song0")[3]
        assert "song1" in key(b"\x19", "song1")[3]
        key(b"\x13", "Saved 4 songs")
        assert stored() == [original[1], original[2], original[0], original[3]]
        key(mouse(79, 1) + mouse(51, 1, 32) + mouse(51, 1, end="m"), "Play Queue")
        rows = key(b"2", "40 songs")
        assert rows[1].index("Draft test") < rows[1].index("Play Queue")
        key(mouse(1, 5) + mouse(55, 3, 32), "Insert here")
        rows = key(mouse(55, 3, end="m"), "41 songs")
        assert "Leaf" in rows[3]
        key(b"\x1a", "40 songs")
        click(55, 4, "›2 ")
        click(55, 3, "›1 ")
        for n in range(2, 22):
            os.write(fd, b"j")
            rows = read_frame(fd, f"›{n} ", 112, 24)
            assert any(f"›{n} " in r and f"Track {n-1:02d}" in r for r in rows)
        termios.tcsetwinsize(slave, (14, 44))
        rows = read_frame(fd, "›21 ", 44, 14)
        assert "Files" not in rows[2] and "Title" in rows[2]
        assert "Albums in" in click(3, 1, "Albums in", 44, 14)[2]
        assert "›21 " in click(29, 1, "›21 ", 44, 14)[8]
        for key, marker in [(b"3", "Custom"), (b"p", "Flat"), (b"p", "Chiptune"), (b"4", "Channel Inspector"),
                            (b"1", "Albums in"), (b"2", "›21 "), (b"f", "Files"),
                            (b"m", "Esc to close")]:
            os.write(fd, key)
            read_frame(fd, marker, 44, 14)
        for width in (28, 35, 36, 58, 60, 75, 76, 85, 86, 132):
            termios.tcsetwinsize(slave, (10, width))
            read_frame(fd, "Add Files", width, 10)
        termios.tcsetwinsize(slave, (8, 26))
        assert select.select([fd], [], [], 3)[0]
        assert b"Enlarge terminal" in os.read(fd, 4096)
        termios.tcsetwinsize(slave, (20, 80))
        read_frame(fd, "Esc to close", 80, 20)
        os.write(fd, b"q")
        assert proc.wait(timeout=5) == 0
        assert select.select([fd], [], [], 1)[0]
        with sqlite3.connect(Path(home) / "kog.db") as conn:
            saved = json.loads(conn.execute(
                "SELECT value FROM app_state WHERE namespace='sessions' AND key='tui:default'").fetchone()[0])
            assert len(saved["queue"]) == 40
            assert saved["workspace"]["queue_position"] == 1
            assert saved["workspace"]["tabs"][0]["key"] == "local:1"
            assert saved["sidebar_width"] == 37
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
    with tempfile.TemporaryDirectory() as directory:
        check(sys.argv[1], directory, burst=True)
    if "--native" in sys.argv[2:]:
        with tempfile.TemporaryDirectory() as directory:
            check(sys.argv[1], directory, native=True)
        print("Kog native playback, seek and pause passed")
    print("Kog PTY layout, mouse and keyboard navigation passed")
