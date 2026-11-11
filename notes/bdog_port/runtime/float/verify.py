"""Floor-offset check (2026-11-07): Debug Stage Select, P1 Burger Dog (CPU 80) v CPU, on STAGE (default Hamm's 14).
Logs both dancers' scale, spawn/permanent Y and anchors, the slot's floor-offset byte, and saves shots in float/."""
import sys, struct, time, os
OUTD = os.path.dirname(os.path.abspath(__file__))
TAG = sys.argv[1] if len(sys.argv) > 1 else 'v'
STG = int(sys.argv[2]) if len(sys.argv) > 2 else None
sys.argv = ['bdog_rt.py', 'probe']
RT = os.path.join(os.path.dirname(OUTD), 'bdog_rt.py')
G = {'__file__': RT, '__name__': 'bdog'}
exec(compile(open(RT).read().split("\nglobals()[MODE]")[0], RT, 'exec'), G)
globals().update(G)
start_debug_match(stage=STG)
time.sleep(6)
print('stage marker', hex(read(0x8002ED49, 1)), 'offset bytes 80052C7C', rt(0x80052C7C, 15).hex(), flush=True)
for k in range(10):
    for side in range(2):
        a = read(0x80060E30 + side * 8, 4)
        b = rt(a, 0x1560)
        g = lambda o: struct.unpack_from('<i', b, o)[0]
        print(k, side, 'id', b[4], 'scale', g(0x1514), 'spawnY', g(0x1528), 'permY', g(0x14BC), 'rootY', g(0x814),
              'anchor dx', g(0x14B8) - g(0x1524), 'dz', g(0x14C0) - g(0x152C), 'clip', struct.unpack_from('<H', b, 0x154C)[0], flush=True)
    shot(f'{TAG}_{k}', OUTD)
    time.sleep(1.2)
