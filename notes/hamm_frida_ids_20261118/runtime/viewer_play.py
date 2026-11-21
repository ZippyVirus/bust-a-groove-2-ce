"""(Copy of notes/ending_themes_20261106/viewer_play.py for the 2026-11-18 Frida/Hamm id check, own DuckStation 2421.) DEBUG > ENDING VIEWER, real pad input: pick obj (+R1 presses), confirm, then fast-forward and log whether the
ending timer advances; screenshots near timer 3000 and at the end. env DUCKSTATION_MCP_URL, BAG2CE_CANDIDATE.
python viewer_play.py OUTDIR obj:r1[,obj:r1...]"""
import json, sys, time
from pathlib import Path
import os
ROOT = Path(__file__).resolve().parents[3]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/hamm-frida-ids-20261118')
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *   # noqa
import drv

out = Path(sys.argv[1]).resolve(); out.mkdir(parents=True, exist_ok=True)
res = []
for obj, r1 in [tuple(int(x) for x in c.split(':')) for c in sys.argv[2].split(',')]:
    boot(speed=2); options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8); drv.options_row(1)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    choose(obj)
    for _ in range(r1):
        tap('R1', .5)
    time.sleep(.4); tap('Cross', 1.0)
    call('set_speed', fast_forward=True)
    t0 = time.time(); samples = []; shot_done = False
    while time.time() - t0 < 75:
        st = read(STATE); tm = read(0x801C9EA0, 4, signed=True)
        samples.append((round(time.time() - t0, 1), st, tm))
        if st == 27 and tm >= 3000 and not shot_done:
            call('pause'); shot(f'viewer_{obj}_{r1}_t{tm}', out); call('continue'); shot_done = True
        if st == 27 and tm > 4500:
            break
        time.sleep(1)
    call('set_speed', fast_forward=False)
    shot(f'viewer_{obj}_{r1}_end', out)
    rec = dict(obj=obj, r1=r1, p1=(read(0x8005FB90, 4, signed=True), read(0x8005FB58, 1)),
               reached_timer=max([s[2] for s in samples if s[1] == 27] or [-1]), states=sorted({s[1] for s in samples}))
    print(rec, flush=True); res.append(rec)
    (out / 'viewer_play.json').write_text(json.dumps(res, indent=1))
