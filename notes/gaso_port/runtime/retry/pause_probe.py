"""What the song clock, flow step and FridaCamera_Update do across the pause menu and its RETRY.

    python pause_probe.py SLOT AT_CLOCK [--retry]

Debug match; once the camera's own tick count reaches AT_CLOCK (the song clock itself is unreliable
during loading), Start opens the pause menu: per-frame clock/flow/ticks for 40 frames, whether an
execute breakpoint on FridaCamera_Update fires while the menu is open, then Start or Cross (both
confirm the cursor, which opens on RETRY), and 120 more frames. Writes runs/pause_<stage>_<AT_CLOCK>[_retry].json.
"""
import json, os, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from retry_log import *          # noqa: F401,F403 (pose, STAGES, wait_paused, drv helpers)


def frames(extra, n):
    rows = []
    for _ in range(n):
        r = pose(extra); rows.append({k: r[k] for k in ('clock', 'first', 'beat', 'flow', 'ticks', 'started', 'eye')})
        call('frame_step')
    return rows


slot, at = int(sys.argv[1]), int(sys.argv[2]); retry = '--retry' in sys.argv
name, update, _state, extra = STAGES[slot]
boot(); debug_stage(slot, 21, p1_cpu=80)
call('breakpoint', action='add', type='execute', address=hex(update))
wait_paused(); call('breakpoint', action='clear')
out = dict(slot=slot, at=at, retry=retry)
seen = 0
while True:                      # wait on the camera's ticks (fly-in) or song clock (dance)
    r = pose(extra)
    if (at <= 330 and r['ticks'] >= at) or (at > 330 and r['clock'] >= at and r['started']):
        break
    if call('get_status').get('state') == 'paused':
        call('continue')
    time.sleep(.02)
call('pause')
out['before'] = frames(extra, 4)
call('press_button', button='Start', slot=0, duration_frames=3)
out['opening'] = frames(extra, 40)
call('continue'); time.sleep(1)
call('breakpoint', action='add', type='execute', address=hex(update))
out['update_runs_in_menu'] = wait_paused(3)
call('breakpoint', action='clear')
if out['update_runs_in_menu']:
    call('continue')
call('pause')
out['menu'] = frames(extra, 4)
call('press_button', button='Cross' if retry else 'Start', slot=0, duration_frames=3)
out['after'] = frames(extra, 120)
call('continue')
p = Path(__file__).resolve().parent/'runs'/f'pause_{name}_{at}{"_retry" if retry else ""}.json'
p.write_text(json.dumps(out, indent=0))
for k in ('before', 'opening', 'menu', 'after'):
    v = out[k]
    print(k, [(r['clock'], r['flow'], r['ticks'], r['started']) for r in v[:6]], '...',
          [(r['clock'], r['flow'], r['ticks'], r['started']) for r in v[-3:]])
print('update runs in menu', out['update_runs_in_menu'])
