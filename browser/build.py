import os, sys, subprocess
from pathlib import Path

here = Path(__file__).resolve().parent
shared = Path(os.getenv("BENUI_WEB", here.parent.parent / "home-services" / "benui"))
subprocess.run([sys.executable, shared / "media.py", here, *sys.argv[1:]], check=True)
