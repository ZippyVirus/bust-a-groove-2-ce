"""Primitive buffer vs the floor clipper's bounds during a match (NEW CE 2026-11-28, integration check)."""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.argv = sys.argv[:1] + ['_prim']
import floor_ab as F
drv, T = F.drv, F.T
sys.path.insert(0, str(HERE.parents[2] / 'tools'))
import relayout as R
with F.Game() as g:
    g.prepare_stage(0, 7, 17)
drv.call('set_speed', speed=1)
T.wait_dancing()
time.sleep(3)
buf = R.linked(0x80080BA8)
rows = []
for k in range(12):
    drv.call('pause')
    rows.append(dict(prim_next=hex(drv.read(0x80052E10)), parity=drv.read(0x8005E7C8), eye=drv.read(0x8005E53C, 4, True),
                     buf0=hex(buf), buf1=hex(buf + 0x4B80), end=hex(buf + 2 * 0x4B80)))
    drv.call('continue')
    time.sleep(0.4)
for r in rows: print(r)
(HERE / 'prim_check.json').write_text(json.dumps(rows, indent=1))
