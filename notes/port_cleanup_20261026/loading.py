import sys
from pathlib import Path
sys.path.insert(0,'tools')
import native_client
sys.path.insert(0,str(Path('notes/stage_scale_20261026').resolve()))
source=Path('notes/stage_scale_20261026/loading.py').read_text()
source=source.replace("Path(__file__).with_name('runtime.py')", "Path('notes/stage_scale_20261026/runtime.py')")
source=source.replace('r=s.r;HERE=s.HERE',"r=s.r;HERE=Path('notes/port_cleanup_20261026').resolve();s.HERE=HERE;r.HERE=HERE")
exec(compile(source,__file__,'exec'))
