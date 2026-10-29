"""Repeat campaign and conditional VS checks on the attack-camera candidate."""
import camera_probe as t
import time,json
from pathlib import Path
# Reuse the established loading probes, redirecting their evidence directory.
source=Path('notes/stage_scale_20261026/loading.py').read_text()
source=source[source.index('def watch'):]
s=t.s;r=t.r;HERE=t.HERE
exec(compile(source,__file__,'exec'))
