"""Phase 2 cue probe: pause a Rebalance Debug match, put a heavy from P1 in flight at P2 and a Gravity status on
P2, frame-step, read the state back and screenshot (the heavy warning behind P2's DODGE hint, the Gravity band
over P2's command row, the status diamond by P2's circles)."""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
call = drv.call
COMBAT = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']['CE_Combat']
MS = 0x8005FC18
drv.boot(speed=1)
call('write_memory', address=hex(0x800527FE), data='00')
drv.debug_stage(0, obj=None, p1_cpu=80)
for _ in range(400):
    if drv.read(0x8005E7BC, 4) == 3 and drv.read(0x8005F7C0, 2) > 24:
        break
    time.sleep(.2)
def judged():
    for _ in range(800):
        if drv.read(0x8005FC01, 1) == 0:
            break
        time.sleep(.01)
    for _ in range(800):
        if drv.read(0x8005FC01, 1) == 1:
            return
        time.sleep(.005)


for shot_n in range(3):
    judged()
    if drv.read(0x8005FB4A, 1) != 3:
        continue
    drv.write(MS + 0x2C, bytes([1])); drv.write(MS + 0x26, struct.pack('<h', 1)); drv.write(MS + 0x1E, struct.pack('<h', 400))
    call('write_memory', address=hex(COMBAT + 7), data='02')
    call('write_memory', address=hex(COMBAT + 16 + 10), data='03'); call('write_memory', address=hex(COMBAT + 16 + 11), data='02')
    call('write_memory', address=hex(COMBAT + 16 + 12), data='03'); call('write_memory', address=hex(COMBAT + 16 + 9), data='00')
    time.sleep(.5)
    drv.shot(f'cue_probe_{shot_n}', Path(__file__).resolve().parent / 'shots')
    state = dict(p1_state=drv.read(MS + 0x2C, 1), p1_power=drv.read(MS + 0x26, 2), flight=drv.rt(COMBAT + 7, 1).hex(),
                 p2_status=drv.rt(COMBAT + 26, 3).hex())
    print(shot_n, state, flush=True)
