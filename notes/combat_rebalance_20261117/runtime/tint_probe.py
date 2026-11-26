"""Phase 2 (plan 5.8) probe: does anything rewrite a dancer's colour matrix (char+0x157C, 3x3 s16 4.12)
and back colour (char+0x159C, 3 bytes) during a match? Writes a blue-weighted matrix on P1 once, then reads
it back over two seconds and saves screenshots before, during and after.

    python tint_probe.py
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

SHOTS = HERE / 'shots'
drv.boot(speed=1)
drv.debug_stage(0, obj=None, p1_cpu=80)
for _ in range(300):
    if drv.read(0x8005E7BC, 4) == 3:
        break
    time.sleep(.2)
time.sleep(3)
actor = drv.read(0x80060E30)
cm = actor + 0x157C


def mat():
    b = bytes.fromhex(drv.call('read_memory', address=hex(cm), size=0x23)['data'])
    return struct.unpack_from('<9h', b), tuple(b[0x20:0x23])


before = mat()
print('before', before, flush=True)
drv.shot('tint_before', SHOTS)
m, back = before
blue = [v // 3 for v in m[:6]] + [max(v, 0x1000) for v in m[6:9]]       # rows R, G scaled down; B kept
drv.call('write_memory', address=hex(cm), data=struct.pack('<9h', *blue).hex())
drv.call('write_memory', address=hex(cm + 0x20), data=bytes((back[0] // 3, back[1] // 3, min(255, back[2] + 0x40))).hex())
for k in range(8):
    time.sleep(.25)
    print(round(.25 * (k + 1), 2), mat(), flush=True)
    if k in (1, 6):
        drv.shot(f'tint_during{k}', SHOTS)
