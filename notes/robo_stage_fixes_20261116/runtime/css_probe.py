"""Robo-Z (1G) select nameplate probe: VS select, P1 Robo-Z (1G) (variant 03), P2 Robo-Z Gold; screenshot + raw label sheet."""
import os, sys, time, struct, json
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('FIX_MCP_URL', 'http://127.0.0.1:2412/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'base-20261116')))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *
import drv
SHOTS = HERE / 'shots'; SHOTS.mkdir(exist_ok=True)
boot(speed=2); two_player(); time.sleep(1)
choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0)
choose(11, side=1); time.sleep(1)
shot('css_robo_names', SHOTS)
lab = drv.rt(0x800A2F00 + 11 * 8, 8)
print('label', list(lab))
sheet = drv.rt(0x80096760 + lab[4] * 0x30, 0x30)
u, v = sheet[0xE], sheet[0xF]; w, h, clut, tpage = struct.unpack_from('<hhHH', sheet, 0x10)
print('sheet', u, v, w, h, hex(clut), hex(tpage))
info = dict(label=list(lab), sheet=dict(u=u, v=v, w=w, h=h, clut=clut, tpage=tpage))
(HERE / 'css_probe.json').write_text(json.dumps(info, indent=1))
