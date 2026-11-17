import os, sys, struct, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'base-20261116'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *
import drv
SH = HERE / 'shots'; SH.mkdir(exist_ok=True)
def page(tag, px):
    r = drv.call('read_vram_region', x=px, y=256, width=64, height=256, format='raw')
    d = open(r['output_path'], 'rb').read(); (HERE / f'page{px//64}_{tag}.bin').write_bytes(d)
    used = [[struct.unpack_from('<H', d, (y*64+x)*2)[0] != 0 for x in range(64)] for y in range(256)]
    print(tag, px)
    for y in range(0, 256, 4):
        print('%3d ' % y + ''.join('#' if any(used[yy][x] for yy in range(y, y+4)) else '.' for x in range(64)))
mode = sys.argv[1]
boot(speed=2)
if mode == 'vs':
    two_player(); time.sleep(1)
    choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0); choose(11, side=1)
else:
    one_player(); time.sleep(1); choose(11, side=0); tap('R1', .5, 0); tap('R1', .5, 0)
time.sleep(.8)
print('state', read(STATE))
drv.shot(f'css_{mode}', SH)
page(mode, 896); page(mode, 960)
