"""Repeat the established genuine P1/controlled CPU P2 attack probe."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
source=Path('notes/attack_camera_20261026/play.py').read_text()
source=source.replace('r=t.r','t.HERE=Path("notes/solo_camera_20261026").resolve();t.s.HERE=t.HERE;t.r.HERE=t.HERE;r=t.r')
exec(compile(source,__file__,'exec'))
import subprocess
if '--no-finish' not in sys.argv:
    subprocess.run([sys.executable,'notes/solo_camera_20261026/finish_current.py',
                    'frida' if int(sys.argv[2])==13 else 'hamm'],check=True)
