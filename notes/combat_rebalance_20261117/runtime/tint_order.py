"""Phase 2 (plan 5.8) probe, part 2: who writes P1's colour matrix (char+0x157C) each frame, and in what
order that write, Match_UpdateFrame (8009A058) and the draw's SetColorMatrix call (the jal 80045FAC that
loads char+0x157C) run. A write watchpoint finds the writer; execute breakpoints log the order over a few
frames. Run after tint_probe.py has left a match running, or on its own (it starts one).
"""
import os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
call = drv.call

if drv.read(0x8005E7BC, 4) != 3:
    drv.boot(speed=1)
    drv.debug_stage(0, obj=None, p1_cpu=80)
    for _ in range(300):
        if drv.read(0x8005E7BC, 4) == 3:
            break
        time.sleep(.2)
    time.sleep(2)
actor = drv.read(0x80060E30)
cm = actor + 0x157C
print('P1 actor', hex(actor), 'matrix', hex(cm), flush=True)


def paused_pc(limit=5):
    end = time.monotonic() + limit
    while time.monotonic() < end:
        if call('get_status')['state'] == 'paused':
            r = call('read_registers')
            return int(r['pc'], 16), int(r.get('ra', '0'), 16)
        time.sleep(.02)
    return None, None


call('breakpoint', action='clear')
try:
    call('breakpoint', action='add', type='write', address=hex(cm), size=4)
except Exception as e:                       # noqa: BLE001
    print('write watchpoint refused:', e, flush=True)
writers = []
for _ in range(6):
    pc, ra = paused_pc()
    if pc is None:
        break
    writers.append((hex(pc), hex(ra)))
    call('continue')
print('writers (pc, ra):', writers, flush=True)
call('breakpoint', action='clear')
NAMES = {0x800233F0: 'light copy (writes 157C)', 0x8009A058: 'Match_UpdateFrame', 0x80093AD4: 'Hud_DrawMatchOverlay',
         0x8002C454: 'draw SetColorMatrix 8002C454', 0x80028F74: 'SetColorMatrix 80028F74', 0x8002F234: 'SetColorMatrix 8002F234'}
for a in NAMES:
    call('breakpoint', action='add', type='execute', address=hex(a))
call('continue')
order = []
for _ in range(40):
    pc, ra = paused_pc()
    if pc is None:
        break
    order.append(NAMES.get(pc, hex(pc)))
    call('continue')
print('order:', flush=True)
for o in order:
    print('  ', o, flush=True)
call('breakpoint', action='clear')
call('continue')
