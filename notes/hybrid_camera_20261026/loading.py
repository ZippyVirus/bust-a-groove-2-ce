"""Established campaign/conditional VS probes, evidence beside this file."""
from pathlib import Path
source=Path('notes/solo_camera_20261026/loading.py').read_text()
exec(compile(source,__file__,'exec'))
