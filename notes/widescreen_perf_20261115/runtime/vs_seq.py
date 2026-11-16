"""vs_seq.py <tag>: VS Comet vs Shorty on Shorty's stage, WIDESCREEN on, a screenshot every 2 beats-ish (1.5 s) for 36 s."""
import sys
from boot import *
sys.path.insert(0, str(MY.parents[1] / 'css_variants_20261101/runtime'))
from css import two_player, SELECT
tag = sys.argv[1]; SHOTS = MY / 'shots'; SHOTS.mkdir(exist_ok=True)
ensure_emulator(); boot(); set_ws(True)
two_player(); time.sleep(1); choose(2, side=0); choose(5, side=1)
tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
for _ in range(20):
    if read(SELECT) == 3: break
    time.sleep(.3)
time.sleep(1)
for _ in range(30):
    if read(0x80096F59, 1) == 5: break
    tap('Right', .4)
tap('Cross', .3)
for _ in range(200):
    if state() != 13 and read(0x8005FC06, 1): break
    time.sleep(.3)
set_ws(True)
for k in range(24):
    time.sleep(1.5)
    call('take_screenshot', path=str(SHOTS / f'seq_{tag}_{k:02d}.png')); print(k, read(0x8005F7C0, 2), flush=True)
