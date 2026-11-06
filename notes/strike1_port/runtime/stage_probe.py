"""Strike (BAG1) stage: where the nodes end up in the running game (CE side). Debug Stage Select, cold boot.
Reads the stage object's node matrices, the stage scale vector, camera and both dancers. No RAM writes.

    python stage_probe.py NAME
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('STRIKE1_MCP_URL', 'http://127.0.0.1:2353/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/strike1'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *  # noqa
import drv
NAME = sys.argv[1]
boot(speed=2)
drv.debug_stage(5, 1)
t0 = time.monotonic()
while time.monotonic() - t0 < 40 and read(STATE) != 15:
    time.sleep(.3)
time.sleep(6)
call('pause')
stage = read(0x8008A2C8)
head = rt(stage, 0x40)
print('stage object', hex(stage), head.hex())
ptr = lambda o: struct.unpack_from('<I', head, o)[0]
nodes, mats, omats, poss, scales = ptr(0x20), ptr(0x24), ptr(0x28), ptr(0x2C), ptr(0x30)
print(hex(nodes), hex(mats), hex(omats), hex(poss), hex(scales))
out = dict(scale=struct.unpack('<3i', raw(0x8005674C, 12)), head=head.hex(), pointers=[hex(p) for p in (nodes, mats, omats, poss, scales)])
out['world_screen'] = rt(R.linked(0x800613B8) if False else R.linked(0x8005E4D0, drv.EXE), 32).hex()
out['pos'] = rt(poss, 16).hex() if poss & 0x80000000 else None
out['scales'] = rt(scales, 16).hex() if scales & 0x80000000 else None
out['mats'] = [rt(mats + 32*i, 32).hex() for i in range(44)] if mats & 0x80000000 else None
out['omats'] = [rt(omats + 32*i, 32).hex() for i in range(44)]
out['pos_all'] = rt(poss, 16*44).hex()
out['scales_all'] = rt(scales, 16*44).hex()
acts = [read(0x80060E30 + s*8) for s in (0, 1)]
out['actors'] = [dict(pos=struct.unpack('<3i', rt(a + 0x810, 12)), anchor=struct.unpack('<3i', rt(a + 0x14B8, 12)),
                      spawn=struct.unpack('<3i', rt(a + 0x1524, 12)), scale=struct.unpack('<i', rt(a + 0x1514, 4))[0]) for a in acts]
out['eye'] = struct.unpack('<6i', raw(0x8005E538, 24))
(HERE1/f'{NAME}.json').write_text(json.dumps(out, indent=1))
print(json.dumps({k: out[k] for k in ('scale', 'pos', 'scales', 'actors', 'eye')})[:900])
shot(NAME, HERE1)
call('continue')
call('pause'); time.sleep(.3)
g = call('get_gte_registers')
(HERE1/f'{NAME}_gte.json').write_text(json.dumps(g, indent=0))
cr = g['control_registers']
print({k: cr[k] for k in ('RBK','GBK','BBK','RFC','GFC','BFC','H','DQA','DQB','ZSF3','ZSF4','OFX','OFY','LR1LR2','LR3LG1','LG2LG3','LB1LB2','LB3','L11L12')})
lp = read(0x80060E30 - 0)  # placeholder overwritten below
import native_tables
stage_lp = R.linked(0x8006E2B0, drv.EXE) if False else None
print('widescreen', hex(rt(R.linked(0x8005E4D0, drv.EXE), 2)[0]), struct.unpack('<9h', rt(R.linked(0x8005E4D0, drv.EXE), 18)))
call('continue')
call('pause'); time.sleep(.2)
call('dump_vram', path=str(HERE1/f'{NAME}_vram.png'))
rec = raw(0x80055F64, 4)
recs = struct.unpack('<I', rec)[0]
print('records', hex(recs), rt(recs, 4*0x2C).hex() if recs & 0x80000000 else '')
shot(f'{NAME}_paused', HERE1)
call('continue')
