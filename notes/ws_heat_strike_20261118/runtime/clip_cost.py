"""Time spent in Heat's clipper per frame, from DuckStation's global tick counter / 8 (the unit of perf.py's root counter 2) (2026-11-18).

    clip_cost.py <tag> [frames=60] [gap=0.5] [entry=801E71DC] [exit=801E7330?]

Breakpoints at CE_HeatClip_Post's call of CE_NearClip_Stage and at its return point read the counter (0x1F801120,
16-bit, wraps; breakpoints run the debug interpreter, the accurate timing). Also counts the objects whose packets were
walked (breakpoint on `object`'s first instruction) and the redraws (breakpoint on `redraw`).
"""
import json, statistics, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 60
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 0.5
sym = {k: int(v, 16) for k, v in json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json')
                                            .read_text())['symbols'].items()}
STAGE_CALL = sym['CE_NearClip_Stage']
POST = sym['CE_HeatClip_Post']
COUNTER = 0x1F801120


def counter():
    return call('get_status')['global_tick_counter'] // 8    # system clock / 8 = root counter 2's unit


start(0, ws=True)
call('set_speed', speed=1)
time.sleep(3)
rows = []
for f in range(frames):
    time.sleep(gap)
    call('pause'); wait_paused()
    call('breakpoint', action='add', type='execute', address=hex(STAGE_CALL))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(STAGE_CALL))
    ra = int(call('read_registers')['ra'], 16)
    t0 = counter()
    objs = redraws = 0
    for a in (sym['object'], sym['redraw'], ra):
        call('breakpoint', action='add', type='execute', address=hex(a))
    while True:
        call('continue'); wait_paused()
        pc = int(call('read_registers')['pc'], 16)
        if pc == sym['object']:
            objs += 1
        elif pc == sym['redraw']:
            redraws += 1
        else:
            break
    t1 = counter()
    for a in (sym['object'], sym['redraw'], ra):
        call('breakpoint', action='remove', type='execute', address=hex(a))
    rows.append(dict(ticks=t1 - t0, objects=objs, redraws=redraws))
    print(rows[-1], flush=True)
    call('continue')
t = [r['ticks'] for r in rows]
print(dict(tag=tag, mean=round(statistics.mean(t)), p95=sorted(t)[int(len(t) * .95)], max=max(t),
           objects=round(statistics.mean(r['objects'] for r in rows), 1),
           redraws=round(statistics.mean(r['redraws'] for r in rows), 1)))
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
