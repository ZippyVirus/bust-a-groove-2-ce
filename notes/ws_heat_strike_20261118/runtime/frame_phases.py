"""When in the frame Heat's post-draw hook runs, what the clipper costs, and when the CPU part of the frame ends
(2026-11-18). Ticks = DuckStation's global tick counter / 8 (root counter 2's unit); breakpoints = accurate interpreter.

    frame_phases.py <tag> [frames=40] [gap=0.6]

Per frame: start = Game_Main's frame-start store (8001EA78), hook = CE_HeatClip_Post entry, after = its return,
cpu_end = the "CPU done" timer read (8001EB8C).
"""
import json, statistics, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 40
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 0.6
sym = {k: int(v, 16) for k, v in json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json')
                                            .read_text())['symbols'].items()}
START, CPU_END, HOOK, RET = 0x8001EA78, 0x8001EB8C, sym['CE_HeatClip_Post'], 0x801E51FC
tick = lambda: call('get_status')['global_tick_counter'] // 8


def stop(a):
    call('breakpoint', action='add', type='execute', address=hex(a))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(a))
    return tick()


start(0, ws=True)
call('set_speed', speed=1)
time.sleep(3)
rows = []
for f in range(frames):
    time.sleep(gap)
    call('pause'); wait_paused()
    t0 = stop(START)
    th = stop(HOOK)
    ta = stop(RET)
    te = stop(CPU_END)
    rows.append(dict(hook=th - t0, clip=ta - th, after=te - ta, cpu=te - t0))
    print(rows[-1], flush=True)
    call('continue')
for k in rows[0]:
    v = [r[k] for r in rows]
    print(k, 'mean', round(statistics.mean(v)), 'p95', sorted(v)[int(len(v) * .95)], 'max', max(v))
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
