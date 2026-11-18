"""Same moment with WIDESCREEN on and off (2026-11-18, read-only).

    pair.py <stage> <tag> [samples=8] [gap=6]

Debug Stage Select match on <stage>; at each sample a state is saved in Game_Main after VSync and 6 frames are drawn
twice from it: WIDESCREEN on (shots/<tag>_<k>_on.png) and off (_off.png). The 4:3 picture should equal the middle
3/4 of the wide one, squeezed; anything the wide picture lacks in its edge bands shows next to it.
"""
import sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause

stage, tag = int(sys.argv[1]), sys.argv[2]
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 8
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 6
SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)


def frames(path):
    for _ in range(6):
        call('frame_step'); wait_paused()
    call('take_screenshot', path=str(path))


start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
for k in range(samples):
    time.sleep(gap)
    sync_pause()
    call('save_state', slot=8)
    for on in (True, False):
        call('load_state', slot=8)
        set_ws(on)
        frames(SHOTS / f"{tag}_{k}_{'on' if on else 'off'}.png")
    call('load_state', slot=8)
    set_ws(True)
    print(k, read(0x8005F7C0, 2), flush=True)
    call('continue')
