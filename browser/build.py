"""Package the desktop Kog QML and shared selection policy for browsers."""
from pathlib import Path
import importlib.util
import hashlib
import tempfile
import json
import os
import re
import shutil
import sys
import subprocess
import time
import tomllib

ROOT = Path(__file__).resolve().parent.parent
BACKEND = Path(os.environ.get('BENUI_RETAINED', ROOT.parent / 'benos/benlang/browser'))
spec = importlib.util.spec_from_file_location('benui_retained_build', BACKEND / 'build.py')
backend = importlib.util.module_from_spec(spec)
spec.loader.exec_module(backend)
out = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / 'out/web'

def build_policy():
    compiler = Path(os.environ.get("BEN", os.environ.get("BEN_COMPILER", backend.BENOS / "out/ben")))
    lang = BACKEND.parent
    sources = [compiler, ROOT / "src/browser_pure.ben", ROOT / "src/selection.ben",
               lang / "src/llvm_rt.ben", lang / "tools/wasm_runtime_export.ben"]
    digest = hashlib.sha256(b"kog-selection-wasm-v1")
    for source in sources:
        digest.update(source.read_bytes())
    out.mkdir(parents=True, exist_ok=True)
    policy = out / "policy.wasm"
    stamp = out.parent / ("." + out.name + "-policy.sha256")
    if policy.exists() and stamp.exists() and stamp.read_text() == digest.hexdigest():
        return
    clang = os.environ.get("WASM_CLANG", "clang")
    linker = os.environ.get("WASM_LD") or shutil.which("wasm-ld")
    if not linker:
        raise SystemExit("Set WASM_LD to the LLVM wasm-ld executable, or run this builder inside the project LLVM shell.")
    with tempfile.TemporaryDirectory(prefix="kog-policy-") as temp:
        work = Path(temp)
        subprocess.run([compiler, "lang", "build", "tools/wasm_runtime_export.ben",
                        "-o", work / "runtime-export"], cwd=lang, check=True)
        subprocess.run([work / "runtime-export", work / "runtime.ll"], check=True)
        subprocess.run([compiler, "lang", "emit-wasm", "src/browser_pure.ben",
                        work / "selection.ll"], cwd=ROOT, check=True)
        for name in ("selection", "runtime"):
            subprocess.run([clang, "--target=wasm32-unknown-unknown", "-mtail-call",
                            "-O2", "-c", work / (name + ".ll"), "-o", work / (name + ".o")], check=True)
        subprocess.run([linker, "--no-entry", "--allow-undefined", "--export=apply_selection", "--export=mark_state",
                        "--export=__heap_base", work / "selection.o", work / "runtime.o",
                        "-o", work / "policy.wasm"], check=True)
        shutil.copyfile(work / "policy.wasm", policy)
        stamp.write_text(digest.hexdigest())


build_policy()
shutil.copyfile(ROOT / "browser/pure.mjs", out / "pure.mjs")
if "--policy-only" in sys.argv[2:]:
    sys.exit(0)
backend.application(ROOT / 'qml', out, ROOT / 'browser/native.mjs', 'Kog', properties={'visible': True})
for module in ('export.mjs', 'equalizer.mjs'):
    shutil.copyfile(ROOT / 'browser' / module, out / module)
config = json.loads((out / 'app.json').read_text())
config['version'] = tomllib.loads((ROOT / 'Build.toml').read_text())['package']['version']
config['builtAt'] = round(time.time() * 1000)
config['revision'] = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
(out / 'app.json').write_text(json.dumps(config))
bridge = (ROOT / 'src/bridge.ben').read_text()
revision = re.search(r'def ac_build_rev [^\n]+\n  ui_js.str "([^"]+)"', bridge)
if not revision:
    raise ValueError('Kog native build revision is missing')
config['buildRevision'] = revision.group(1)
(out / 'app.json').write_text(json.dumps(config))
index = out / 'index.html'
font_css = '@font-face{font-family:"Ubuntu Nerd Font Propo";src:url("./fonts/Ubuntu-Regular.ttf") format("truetype");font-weight:100 500;font-display:block}@font-face{font-family:"Ubuntu Nerd Font Propo";src:url("./fonts/Ubuntu-Bold.ttf") format("truetype");font-weight:600 900;font-display:block}'
index.write_text(index.read_text().replace('</style>', font_css + '</style>', 1))
schema = {}
for match in re.finditer(r'ui_core.register_type "(\w+)" "[^"]+" (?:true|false) \[(.*?)\n  \]', bridge, re.S):
    name, body = match.groups()
    props = {}
    types = {}
    for key, kind, constructor, value in re.findall(r'ui_core.prop "([^"]+)" "([^"]+)" \(ui_js\.(str|num|bool) ("(?:[^"\\]|\\.)*"|true|false|-?[0-9.]+)\)', body):
        props[key] = json.loads(value)
        types[key] = kind
    for key, value in re.findall(r'ui_core.prop "([^"]+)" "color" \(ui_js.color \(ui_js.parse_color ("[^"]+")\)\)', body):
        props[key] = json.loads(value)
        types[key] = 'color'
    schema[name] = {'properties': props, 'types': types}
(out / 'native-schema.json').write_text(json.dumps(schema, separators=(',', ':')))
resources = out / 'resources'
resources.mkdir(exist_ok=True)
# Qt.resolvedUrl("icons/...") and qrc:/qt/qml/Kog/... refer to the same assets.
# Keep native theme lookups and symbolic variants used by QML.
names = set(re.findall(r"[A-Za-z0-9_-]+", "\n".join(p.read_text() for p in (ROOT / "qml").rglob("*.qml"))))
icons = json.loads((out / "icons.json").read_text())
used = {key: value for key, value in icons.items() if key in names or key.removesuffix("-symbolic") in names}
files = set(used.values())
for icon in (out / "icons").glob("*.svg"):
    if icon.name not in files:
        icon.unlink()
(out / "icons.json").write_text(json.dumps(used))
for source in [ROOT / 'qml/icons', ROOT / 'qml/fonts']:
    if source.exists():
        shutil.copytree(source, out / source.name, dirs_exist_ok=True)
        shutil.copytree(source, resources / 'qt/qml/Kog/qml' / source.name, dirs_exist_ok=True)
print(f'Kog shared QML: {out}')
