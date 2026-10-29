"""Real P1 command/R1 and controlled CPU P2 launch, preserving native cameras."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
source=Path('notes/attack_camera_20261026/play.py').read_text()
source=source.replace('r=t.r','t.HERE=Path("notes/hybrid_camera_20261026").resolve();t.s.HERE=t.HERE;t.r.HERE=t.HERE;r=t.r')
exec(compile(source,__file__,'exec'))
