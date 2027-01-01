"""uv run --with pyte python tests/tui_inspector.py /path/to/kog-tui"""
import codecs
import math
import os
import pty
import select
import sqlite3
import subprocess
import sys
import tempfile
import termios
import time
from pathlib import Path
import json
import pyte


def module():
    # Four-channel ProTracker diagnostic. One looped sine sample, muted output.
    data = bytearray(1084 + 1024 + 64)
    data[:10] = b"Meter test"
    data[20:24] = b"Sine"
    data[42:50] = bytes([0, 32, 0, 48, 0, 0, 0, 32])
    data[950] = 1
    data[1080:1084] = b"M.K."
    for row in range(0, 64, 4):
        start = 1084 + row * 16
        data[start:start+4] = bytes([1, 172, 0x1C, 48])
    data[-64:] = bytes(int(100 * math.sin(i * math.tau / 64)) & 255 for i in range(64))
    return data


def check(binary, root):
    path = root / "meter.mod"
    path.write_bytes(module())
    config = root / ".config/kog"
    config.mkdir(parents=True)
    (config / "output-volume").write_text("0")
    (config / "music-directory").write_text(str(root))
    with sqlite3.connect(root / "kog.db") as db:
        db.execute("CREATE TABLE app_state(namespace TEXT,key TEXT,value TEXT,revision INTEGER DEFAULT 1,updated_at INTEGER DEFAULT 0,PRIMARY KEY(namespace,key))")
        metadata = [dict(path=str(path),title="Meter test",artist="Test",album="Test",duration=8)]
        db.execute("INSERT INTO app_state(namespace,key,value) VALUES ('sessions','qt:default',?)",(json.dumps(dict(metadata=metadata)),))
        mixes = [dict(id="test", title="Meter mix", subtitle="From discovery", songs=metadata)]
        home = dict(sections=[dict(title="For you", mixes=mixes)])
        db.execute("INSERT INTO app_state(namespace,key,value) VALUES ('discover','home',?)",(json.dumps(home),))
    fd, slave = pty.openpty()
    termios.tcsetwinsize(slave, (32, 120))
    env = dict(os.environ, HOME=str(root), XDG_CONFIG_HOME=str(config.parent), XDG_CACHE_HOME=str(root),
               KOG_DATA_DIR=str(root), BEN_NO_CRASH_UI="1", BEN_CRASH_DIR=str(root), DBUS_SESSION_BUS_ADDRESS="unix:path="+str(root/"bus"))
    for name in ("KOG_NO_AUDIO", "KOG_SESSION_ID", "KOG_TUI_DUMP"):
        env.pop(name,None)
    proc = subprocess.Popen([binary,"--tui"],stdin=slave,stdout=slave,stderr=subprocess.DEVNULL,env=env,cwd=root)
    screen = pyte.Screen(120,32)
    stream = pyte.Stream(screen)
    decoder = codecs.getincrementaldecoder("utf8")("replace")
    def expect(keys, text):
        if keys:
            os.write(fd, keys)
        raw = b""
        deadline = time.monotonic()+4
        while time.monotonic()<deadline:
            if proc.poll() is not None:
                raise AssertionError((proc.returncode, list(root.glob("*.json"))))
            if select.select([fd],[],[],0.1)[0]:
                raw += os.read(fd,65536)
                if b"\033[?2026l" in raw and raw.endswith(b"\033[0m"):
                    stream.feed(decoder.decode(raw))
                    if text in "\n".join(screen.display):
                        return raw
                    raw=b""
        raise AssertionError((text, [s.rstrip() for s in screen.display[:8]],screen.display[-1]))
    try:
        expect(b"", "Meter test")
        # pyte renders VS16 controls narrow. Every intervening cell must be painted.
        assert screen.buffer[28][97].data == "≡", screen.display[28]
        assert all(screen.buffer[28][i].bg == "1d2022" for i in range(92, 120))
        expect(b"1", "From discovery")
        expect(b"\r", "[ Meter mix")
        assert "Meter test" in screen.display[3]
        expect(b"2", "Meter test")
        assert screen.buffer[1][50].bg == "31546a"
        expect(b"\rN", "Time / row")
        print("Combined", screen.display[0].strip(), flush=True)
        assert "[4 MML]" in screen.display[1]
        assert "libopenmpt" in screen.display[0]
        expect(b"1", "Level ")
        assert "Time / row" not in "\n".join(screen.display)
        assert any(screen.buffer[y][x].bg in {"e0e3e9", "4fc3f7"} for y in range(4, 30) for x in range(120))
        expect(b"d", "Notes:")
        expect(b"d2", "Time / row")
        assert "FX " in "\n".join(screen.display[4:-1])
        expect(b"\033[B", "Follow: off")
        expect(b"f", "Follow: on")
        expect(b"\033[<0;47;2M\033[<0;47;2m", "A roll per channel")
        expect(b"c", "All channels in one roll")
        assert "█" in "\n".join(screen.display[3:-1])
        expect(b"4", "#KOG-MML")
        expect(b"+", "bars per line (5)")
        expect(b"g", "Chapter 1 of")
        expect(b"]", "Chapter 2 of")
        expect(b"g", "G guide")
        expect(b"e", "Saved ")
        assert "#KOG-MML" in next(root.glob("*.mml")).read_text()
        assert b"\033]52;c;" in expect(b"y", "OSC 52")
        expect(b" ", "❚❚")
        expect(b"\033", "Play Queue")
        expect(b"m", "Add Files or Folder")
        expect(b"v", "Channel Keyboards")
        y = next(y for y, row in enumerate(screen.display) if "Channel Keyboards" in row)
        x = screen.display[y].index("Channel Keyboards")
        expect(f"\x1b[<0;{x+2};{y+1}M\x1b[<0;{x+2};{y+1}m".encode(), "Level ")
        assert "Channel Inspector" in screen.display[0]
        expect(b"q", "Play Queue")
        os.write(fd,b"q")
        assert proc.wait(timeout=5)==0
        print("Inspector passed")
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
        os.close(slave)
        os.close(fd)


if __name__=="__main__":
    with tempfile.TemporaryDirectory() as folder:
        check(str(Path(sys.argv[1]).resolve()), Path(folder))
