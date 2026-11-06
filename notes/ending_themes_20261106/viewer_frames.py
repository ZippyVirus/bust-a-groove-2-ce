"""DEBUG > ENDING VIEWER pick, then screenshots every few seconds (normal speed). env as viewer_play.py.
python viewer_frames.py OUTDIR obj r1 count interval"""
import sys, time
from pathlib import Path
sys.path.insert(0, 'C:/workspace/ending-english-20261105/notes/css_variants_20261101/runtime')
from css import *   # noqa
import drv
out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
obj, r1, count, step = int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), float(sys.argv[5])
boot(speed=2); options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8); drv.options_row(1)
tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
choose(obj)
for _ in range(r1):
    tap('R1', .5)
time.sleep(.4); tap('Cross', 1.0)
start = int(sys.argv[6]) if len(sys.argv) > 6 else 0
call('set_speed', fast_forward=True)
t0 = time.time()
while read(0x801C9EA0, 4, signed=True) < start and time.time() - t0 < 120:
    time.sleep(.3)
call('set_speed', fast_forward=False)
time.sleep(1)
for k in range(count):
    shot(f'frames_{obj}_{r1}_{k:02d}_t{read(0x801C9EA0, 4, signed=True)}', out)
    time.sleep(step)
