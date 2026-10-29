"""Observe controlled-score match through results and automatic return."""
from pathlib import Path
source=Path('notes/solo_camera_20261026/finish_current.py').read_text()
exec(compile(source,__file__,'exec'))
