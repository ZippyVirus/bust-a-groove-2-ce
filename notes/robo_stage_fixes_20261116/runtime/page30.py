import os, sys, struct
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2412/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/base-20261116')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
tag = sys.argv[1]
r = drv.call('read_vram_region', x=896, y=256, width=64, height=256, format='raw')
d = open(r['output_path'], 'rb').read(); open(f'page30_{tag}.bin', 'wb').write(d)
w = lambda x, y: struct.unpack_from('<H', d, (y*64+x)*2)[0]
used = [[w(x, y) != 0 for x in range(64)] for y in range(256)]
for y in range(0, 256, 4):
    print('%3d ' % y + ''.join('#' if any(used[yy][x] for yy in range(y, y+4)) else '.' for x in range(64)))
