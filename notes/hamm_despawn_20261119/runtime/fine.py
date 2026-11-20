"""From slot 8 (low.py), skip <skip> frames, then one shot per frame for <n> frames (eye logged)."""
import sys
from low import *
tag, skip, n = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
call('load_state', slot=8)
for _ in range(skip):
    call('frame_step'); wait_paused()
for k in range(n):
    call('frame_step'); wait_paused()
    e, f = eye()
    shot(f'{tag}_{k:02d}', MY / 'shots')
    print(k, [round(x) for x in e], [round(x, 2) for x in f], vis(), flush=True)
