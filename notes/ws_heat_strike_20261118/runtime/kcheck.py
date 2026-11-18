"""kcheck.py <stage>: the caller's K (s1) right after CE_WsCullFlag returns (8002F31C), WIDESCREEN off then on.

Expected (2026-11-18): the prison (18) 0xC0000 off / 0x240000 on; every other stage its g_StageCullScale value both ways.
"""
import sys, time
from sboot import *
sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
from ab import wait_paused

stage = int(sys.argv[1])
start(stage, ws=False)
call('set_speed', speed=1)
time.sleep(2)
out = {}
for ws in (False, True):
    set_ws(ws)
    time.sleep(1)
    call('breakpoint', action='add', type='execute', address=hex(0x8002F31C))
    wait_paused()
    out['on' if ws else 'off'] = call('read_registers')['s1']
    call('breakpoint', action='remove', type='execute', address=hex(0x8002F31C))
    call('continue')
print('stage', stage, out, 'track', rt(0x80052684, 1)[0], flush=True)
