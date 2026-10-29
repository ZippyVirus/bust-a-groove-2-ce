"""Cold-boot both imported characters/stages through results and mode return."""
import camera_probe as t
import time,json
from pathlib import Path
s=t.s;r=t.r;HERE=t.HERE
source=Path('notes/stage_scale_20261026/full_matches.py').read_text()
source=source[source.index('for p1,p2,stage,name'):]
exec(compile(source,__file__,'exec'))
