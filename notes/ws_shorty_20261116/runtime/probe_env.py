"""Which draw env and packet buffer belong to the OT built when Shorty's post-draw hook runs (2026-11-17)."""
import sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused
start(5, ws=True); call('set_speed', speed=1); time.sleep(3)
for i in range(4):
    call('breakpoint', action='add', type='execute', address='0x801e2df4'); wait_paused()
    call('breakpoint', action='remove', type='execute', address='0x801e2df4')
    par = raw(0x8005E7C8, 4)[0]; ot = int.from_bytes(raw(0x8006EE88, 4), 'little')
    pn = int.from_bytes(raw(0x80052E10, 4), 'little')
    call('breakpoint', action='add', type='execute', address='0x8001eb0c'); call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address='0x8001eb0c')
    r = call('read_registers')
    print('post: parity', par, 'ot', hex(ot), 'primnext', hex(pn), '| draw: a0', r['a0'], 'a1', r['a1'],
          'parity', raw(0x8005E7C8, 4)[0], 'primnext', raw(0x80052E10, 4)[::-1].hex(), flush=True)
    call('continue'); time.sleep(.5)
