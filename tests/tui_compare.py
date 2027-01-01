"""Run with uv run --with pyte python tests/tui_compare.py RUST_BIN BEN_BIN OUTPUT.html.

Launch both builds in isolated PTYs with the same local fixture and compare
the resulting cells, including characters, bold flags and foreground/background.
"""
import codecs
import sys
import html
import itertools
import wave
import io
import fcntl
import json
import os
from pathlib import Path
import pty
import select
import sqlite3
import struct
import tempfile
import termios
import time

import pyte

def capture(binary, destination, directory, music):
    silent = io.BytesIO()
    with wave.open(silent, 'wb') as track:
        track.setparams((2, 2, 44100, 0, "NONE", ""))
        track.writeframes(bytes(44100 * 4))
    root = Path(directory)
    for name in ("config/kog", "data/kog", "cache", "runtime", "tracks"):
        (root / name).mkdir(parents=True)
    (root / "runtime").chmod(0o700)
    (root / "config/kog/output-volume").write_text("0")
    titles = ["Zulu", "Alpha", "Echo"] + [f"Song {n:02}" for n in range(3, 20)]
    database = root / "data/kog/kog.db"
    with sqlite3.connect(database) as db:
        db.executescript("""
            CREATE TABLE playlists(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL UNIQUE, position INTEGER NOT NULL);
            CREATE TABLE playlist_entries(id INTEGER PRIMARY KEY AUTOINCREMENT, playlist_id INTEGER NOT NULL REFERENCES playlists(id) ON DELETE CASCADE,
                position INTEGER NOT NULL, kind TEXT NOT NULL, path TEXT NOT NULL, entry TEXT NOT NULL DEFAULT '', fragment TEXT);
            INSERT INTO playlists(name,position) VALUES('Reference playlist',0);
        """)
        for position, title in enumerate(titles):
            path = root / "tracks" / f"track-{position:02}.wav"
            wav = bytearray(silent.getvalue())
            info = b"INFO"
            for key, value in [(b"INAM", title), (b"IART", "Demo Artist"), (b"IPRD", "Demo Album")]:
                data = value.encode() + b"\0"
                info += key + struct.pack("<I", len(data)) + data + b"\0" * (len(data) % 2)
            wav += b"LIST" + struct.pack("<I", len(info)) + info
            struct.pack_into("<I", wav, 4, len(wav) - 8)
            path.write_bytes(wav)
            db.execute("INSERT INTO playlist_entries(playlist_id,position,kind,path) VALUES(1,?,'local',?)", (position, str(path)))
    db.close()

    (root / ".config").symlink_to(root / "config")
    (root / "config/kog/music-directory").write_text(str(music))
    pid, terminal = pty.fork()
    if pid == 0:
        os.environ.update(HOME=str(root), BEN_NO_CRASH_UI="1", BEN_CRASH_DIR=str(root),
                          DBUS_SESSION_BUS_ADDRESS="unix:path=" + str(root / "bus"), XDG_CONFIG_HOME=str(root / "config"), XDG_DATA_HOME=str(root / "data"), XDG_CACHE_HOME=str(root / "cache"), XDG_RUNTIME_DIR=str(root / "runtime"), TERM="xterm-256color")
        os.environ.pop("KOG_SESSION_ID", None)
        os.environ.pop("KOG_DATA_DIR", None)
        os.execv(binary, [binary])
    screen = pyte.Screen(120, 34)
    stream = pyte.Stream(screen)
    decoder = codecs.getincrementaldecoder("utf-8")("replace")
    fcntl.ioctl(terminal, termios.TIOCSWINSZ, struct.pack("HHHH", 34, 120, 0, 0))

    def drain(seconds=0.25):
        deadline = time.monotonic() + seconds
        while time.monotonic() < deadline:
            if select.select([terminal], [], [], min(0.05, max(0, deadline - time.monotonic())))[0]:
                try:
                    stream.feed(decoder.decode(os.read(terminal, 65536)))
                except OSError as error:
                    if error.errno != 5:
                        raise
                    # EIO is the normal PTY end-of-file after Ctrl+C.
                    break

    def send(keys):
        os.write(terminal, keys)
        drain()

    def save_frame(name):
        frame = [[screen.buffer[y][x]._asdict() for x in range(screen.columns)] for y in range(screen.lines)]
        destination.mkdir(exist_ok=True)
        (destination / (name + ".json")).write_text(json.dumps(frame))

    try:
        drain(2)
        save_frame('empty')
        send(b'\x1b[Z\x1b[B')
        send(b'\x1b[B')
        send(b'\r')
        drain(.6)
        assert 'Reference playlist' in screen.display[1] and 'Zulu' in screen.display[3]
        save_frame('draft')
        send(b'm')
        save_frame('menu')
        send(b'\x1be')
        save_frame('edit')
        send(b'\x1b')
        send(b'\x1b')
        send(b'\x1b[H\x1b[1;2B')
        save_frame('selection')
        send(b'\x1b[<2;70;5M')
        save_frame('context')
        send(b'\x1b')
        send(b'd\x17')
        save_frame('unsaved')
    finally:
        os.kill(pid, 15)
        os.waitpid(pid, 0)
        os.close(terminal)


def read(path):
    return [[(cell['data'],cell['fg'],cell['bg'],cell['bold']) for cell in line] for line in json.loads(path.read_text())]

def show(rows, other):
    def style(pair):
        cell, reference = pair
        difference = 'diff' if cell[0] != reference[0] else 'style' if cell != reference else ''
        return (*cell[1:], difference)

    out = []
    for line, reference in zip(rows, other):
        for (fg, bg, bold, difference), run in itertools.groupby(zip(line, reference), key=style):
            chars = ''.join(cell[0] for cell, _ in run)
            fg = '#e2e7eb' if fg == 'default' else '#' + fg
            bg = '#191b1d' if bg == 'default' else '#' + bg
            out.append(f'<span class="{difference}" style="color:{fg};background:{bg};'
                       f'font-weight:{700 if bold else 400}">{html.escape(chars)}</span>')
        out.append('\n')
    return '<pre>' + ''.join(out) + '</pre>'


def report(a,b,dest):
    page=['''<!doctype html><meta charset="utf-8"><title>Kog terminal comparison</title>
<style>body{font:15px system-ui;background:#101214;color:#e2e7eb;margin:2vw}h1{font-size:24px;margin-bottom:6px}p{color:#a7b1b9}button{background:#24282b;color:inherit;border:1px solid #3d444a;padding:9px 14px;border-radius:6px;margin:0 6px 10px 0;cursor:pointer}button.active{background:#31546a}section{display:none}section.active{display:block}article{display:grid;grid-template-columns:1fr 1fr;gap:1vw}pre{font:1.25vw/1.23 monospace;font-size:.65vw;background:#191b1d;box-shadow:0 0 0 1px #364047;overflow:hidden}h2{font-size:15px}body.styles .style{background:#155472!important;color:white!important}body.mark .diff{background:#824230!important;color:white!important}body.stack article{grid-template-columns:1fr}body.stack pre{font-size:1.3vw}</style>
<h1>Kog terminal comparison</h1><p>120 × 34 cells · Same local playlist and music directory · Captured from running terminals</p>
<nav></nav><label><input type=checkbox onchange="document.body.classList.toggle('mark')"> Highlight different characters</label> &nbsp; <label><input type=checkbox onchange="document.body.classList.toggle('styles')"> Highlight style-only differences</label> &nbsp; <label><input type=checkbox onchange="document.body.classList.toggle('stack')"> Stack for larger text</label>''']
    for name in ['draft','empty','menu','edit','selection','context','unsaved']:
        x,y=(read(Path(folder)/(name+'.json')) for folder in (a,b))
        chars=sum(c[0]!=d[0] for r,s in zip(x,y) for c,d in zip(r,s))
        styled=sum(c!=d for r,s in zip(x,y) for c,d in zip(r,s))
        print(name,chars,styled)
        page.append(f'<section id="{name}"><p>{chars} character differences · {styled} cells differ in text or styling · {len(x)*len(x[0])} total</p><article>')
        for label,rows,other in [('Rust reference',x,y),('BenLang / BenUI',y,x)]:
            page.append('<div><h2>'+label+'</h2>'+show(rows,other)+'</div>')
        page.append('</article></section>')
    page.append('''<script>for(const s of document.querySelectorAll("section")){let b=document.createElement("button");b.textContent=s.id[0].toUpperCase()+s.id.slice(1);b.onclick=()=>{document.querySelectorAll(".active").forEach(n=>n.classList.remove("active"));s.classList.add("active");b.classList.add("active")};document.querySelector("nav").append(b)}document.querySelector("button").click()</script>''')
    Path(dest).write_text(''.join(page))

if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        music = root / "Music"
        for name in ("Jazz", "Game Audio", "Soundtracks"):
            (music / name).mkdir(parents=True)
        for i, executable in enumerate(sys.argv[1:3]):
            capture(str(Path(executable).resolve()), root / str(i), root / f"home{i}", music)
        report(root / "0", root / "1", sys.argv[3])
