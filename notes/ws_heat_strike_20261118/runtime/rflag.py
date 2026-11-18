"""Does a stage need CE_WsCullFlag? Same moment as built vs with retail's FLAG test (2026-11-18, read-only).

    rflag.py <stage> <tag> [samples=12] [gap=4]

retail arm: 8002F314 `jal CE_WsCullFlag` -> nop, so v0 is the GTE FLAG loaded at 8002F310 and `bltz` rejects every
object with any error bit, as in the retail game. Differing pixels per band (x 0-63 / 64-447 / 448-511).
"""
import sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
from diag import bands, vis

stage, tag = int(sys.argv[1]), sys.argv[2]
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 12
gap = float(sys.argv[4]) if len(sys.argv) > 4 else 4
SHOTS = MY / 'shots'
CALLSITE = 0x8002F314


def frames(path):
    for _ in range(6):
        call('frame_step'); wait_paused()
    v = vis()
    call('take_screenshot', path=str(path))
    return v


start(stage, ws=True)
call('set_speed', speed=1)
time.sleep(3)
jal = rt(CALLSITE, 4)
print('callsite', jal.hex(), flush=True)
for k in range(samples):
    time.sleep(gap)
    sync_pause()
    call('save_state', slot=9)
    a = SHOTS / f'{tag}_{k}_built.png'; b = SHOTS / f'{tag}_{k}_retail.png'
    call('load_state', slot=9); va = frames(a)
    call('load_state', slot=9); call('write_memory', address=hex(CALLSITE), data='00000000'); vb = frames(b)
    call('write_memory', address=hex(CALLSITE), data=jal.hex())
    call('load_state', slot=9)
    print(k, read(0x8005F7C0, 2), va.count('1'), vb.count('1'), bands(a, b), flush=True)
    call('continue')
