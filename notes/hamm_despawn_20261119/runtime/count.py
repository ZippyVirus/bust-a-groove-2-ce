"""Per frame: calls of CE_HammFloorNear and of its packet emission (after the clip), at several moments."""
import sys, time
sys.path.insert(0, str(__import__('pathlib').Path(__file__).resolve().parent.parent))
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused, sync_pause
import inject, hamm_floor as HF
start(14, ws=False); call('set_speed', speed=1)
sync_pause(); inject.install(cull=False, floor=True)
sym = {k: int(v, 16) for k, v in __import__('json').loads(HF.RECEIPT.read_text())['symbols'].items()}
near = sym['CE_HammFloorNear']
for k in range(6):
    call('continue'); time.sleep(4); sync_pause()
    call('breakpoint', action='add', type='execute', address=hex(near))
    entry = sym['CE_HammFloorEntry']
    call('breakpoint', action='add', type='execute', address=hex(entry))
    call('continue'); wait_paused()                     # at the floor's start
    calls = 0
    while True:
        call('continue'); wait_paused()
        pc = int(call('read_registers')['pc'], 16)
        if pc == entry: break                          # next frame's floor
        calls += 1
    call('breakpoint', action='remove', type='execute', address=hex(entry))
    call('breakpoint', action='remove', type='execute', address=hex(near))
    print('moment', k, 'calls in one frame', calls, flush=True)
