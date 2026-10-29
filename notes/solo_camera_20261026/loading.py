"""Reuse established cold-boot campaign and conditional-VS probes."""
import sys,time,json
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
import camera_probe as t
s=t.s;r=t.r;HERE=Path(__file__).resolve().parent;s.HERE=HERE;r.HERE=HERE
source=Path('notes/stage_scale_20261026/loading.py').read_text()
exec(compile(source[source.index('def watch'):],__file__,'exec'))
