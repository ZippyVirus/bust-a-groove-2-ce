"""Character Pool editor check: every unlocked object can be toggled (X) and toggled back.

    python notes/gaso_port/runtime/pool_check.py [objects...]     (default: all cells)

Cold boot, Options > TWEAKS > RIVALS > CHARACTER POOL by real input. Each object is toggled
twice, so the pool ends as it started (RAM only; nothing is saved to the card).
"""
import json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from drv import *
OUT = HERE/'fixes'

targets = [int(a) for a in sys.argv[1:]] or [v for row in GRID for v in row]
boot(); options(); call('set_speed', speed=1); rivals()

pool()
out = dict(unlocked=hex(read(0x80096CCC)), selectable=hex(read(0x80096CD0)), start=hex(poolmask()), cells={})
shot('pool_start', OUT)
for obj in targets:
    if not read(0x80096CCC) >> obj & 1:
        out['cells'][obj] = 'locked'
        continue
    try:
        choose(obj)
    except RuntimeError as e:
        out['cells'][obj] = f'unreachable {e}'
        continue
    before = poolmask()
    tap('Cross', .5)
    mid = poolmask()
    if obj == 9:
        shot('pool_bio_toggled', OUT)
    tap('Cross', .5)
    after = poolmask()
    out['cells'][obj] = dict(before=hex(before), toggled=hex(mid), back=hex(after),
                             ok=(before ^ mid) == 1 << obj and after == before)
    print(obj, out['cells'][obj], flush=True)
shot('pool_end', OUT)
(OUT/'pool_check.json').write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
