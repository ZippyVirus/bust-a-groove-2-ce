"""Where Heat's clipper spends its time, per frame (2026-11-18): total, inside redraw(), inside box_quiet(), the rest.

    clip_parts.py <tag> [frames=20] [gap=0.7]

Same timing as clip_cost.py (DuckStation's global tick counter / 8, breakpoints = accurate interpreter). Each call of
redraw/box_quiet is timed from its first instruction to its return address. Also counts packets the scan rejected
cheaply is not visible here; 'rest' = total - redraw - box.
"""
import json, statistics, sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

tag = sys.argv[1]
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 20
gap = float(sys.argv[3]) if len(sys.argv) > 3 else 0.7
sym = {k: int(v, 16) for k, v in json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json')
                                            .read_text())['symbols'].items()}
tick = lambda: call('get_status')['global_tick_counter'] // 8


def stop_at(addrs):
    for a in addrs:
        call('breakpoint', action='add', type='execute', address=hex(a))
    call('continue'); wait_paused()
    pc = int(call('read_registers')['pc'], 16)
    for a in addrs:
        call('breakpoint', action='remove', type='execute', address=hex(a))
    return pc


start(0, ws=True)
call('set_speed', speed=1)
time.sleep(3)
rows = []
for f in range(frames):
    time.sleep(gap)
    call('pause'); wait_paused()
    stop_at([sym['CE_NearClip_Stage']])
    end = int(call('read_registers')['ra'], 16)
    t0 = tick()
    parts = dict(redraw=0, box_quiet=0)
    counts = dict(redraw=0, box_quiet=0)
    while True:
        pc = stop_at([sym['redraw'], sym['box_quiet'], end])
        if pc == end:
            break
        name = 'redraw' if pc == sym['redraw'] else 'box_quiet'
        ra = int(call('read_registers')['ra'], 16)
        a = tick()
        stop_at([ra])
        parts[name] += tick() - a
        counts[name] += 1
    total = tick() - t0
    rows.append(dict(total=total, **parts, rest=total - sum(parts.values()), n_redraw=counts['redraw'],
                     n_box=counts['box_quiet']))
    print(rows[-1], flush=True)
    call('continue')
print({k: round(statistics.mean(r[k] for r in rows)) for k in rows[0]})
(MY / 'shots' / f'{tag}.json').write_text(json.dumps(rows, indent=1) + '\n')
