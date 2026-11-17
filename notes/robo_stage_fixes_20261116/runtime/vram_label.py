import os, sys, struct
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/base-20261116')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
(HERE/'shots').mkdir(exist_ok=True)
drv.shot('css_robo_names', HERE/'shots')
# tpage 0x1e: x=14*64=896, y=0, 4bpp. label v=112, 164 px wide (41 words), 50 rows
r = drv.call('read_vram_region', x=896, y=368, width=41, height=50, format='raw')
print(r)
