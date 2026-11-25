"""Log the game state, beat and actors every second and a screenshot every N seconds (NEW CE helper, 2026-11-25).
    python watch.py <name> <seconds> [shot_every]"""
import os, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2481/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ME.parents[2] / 'BAG2_build/tests/columbo1'))
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
import drv
name, secs = sys.argv[1], float(sys.argv[2])
every = float(sys.argv[3]) if len(sys.argv) > 3 else 10
t0 = time.time(); last = -every
while time.time() - t0 < secs:
    t = time.time() - t0
    ids = []
    for side in range(2):
        a = drv.read(0x80060E30 + side * 8, 4)
        ids.append(drv.rt(a + 4, 1)[0] if 0x80000000 <= a < 0x80200000 else None)
    print(round(t), 'state', drv.read(0x8005E7B4, 1), 'beat', drv.read(0x8005F7C0, 2), 'gt', drv.read(0x8005E6A4, 2),
          'pause', drv.read(0x8005FC07, 1), 'ids', ids, flush=True)
    if t - last >= every:
        drv.shot(f'{name}_{int(t):03d}', ME / 'shots'); last = t
    time.sleep(1)
