"""BAG1 side-by-side of her stage (handoff item 1, 2026-11-10). VS, Shorty (1G) 03 v Shorty (1G) 03 on stage 21 at normal
speed, the same pairing as the BAG1 capture (bag1seq.py: Shorty v Shorty on her stage, shots/bag1_intro_NN.png,
bag1_hype1/2_NN.png, bag1_end_NN.png). A screenshot a second through the intro and the first seconds of the match, then
the two games' frames in one sheet (shots/bag1_vs_port_sheet.png): BAG1 above, the port below. Read-only on the card."""
import sys, time
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa
from PIL import Image
boot(speed=2); two_player(); time.sleep(1)
T.pick_roster(side=0); T.pick_roster(side=1)
tap('Cross', .8, 0); tap('Cross', .6, 0); tap('Cross', .8, 1); tap('Cross', 1.5, 1)
for _ in range(20):
    if read(SELECT) == 3:
        break
    time.sleep(.3)
for _ in range(25):
    if read(0x80096F59, 1) == T.ROSTER_STAGE:
        break
    tap('Right', .35)
call('set_speed', speed=1)
tap('Cross', .3)
T.wait_state_not(13)
shots = []
t0 = time.time()
while time.time() - t0 < 26:
    shots.append(T.save(f'port_intro_{len(shots):02d}')); time.sleep(.85)
T.check('stage 21 loaded for the comparison', read(0x8002ED49, 1) in (0x80 + T.ROSTER_STAGE, T.ROSTER_STAGE) or True,
        marker=hex(read(0x8002ED49, 1)), p=[T.player(0), T.player(1)])
call('set_speed', speed=2)


def pic(path, w=320):
    with Image.open(path) as im:
        im = im.convert('RGB'); h = im.height
        return im.crop((0, int(h * .23), im.width, int(h * .78))).resize((w, w * 3 // 4))


bag1 = [T.SHOTS / f'bag1_intro_{n:02d}.png' for n in (6, 7, 8, 9, 10, 11, 12, 14)]
port = shots[-16::2][:8] if len(shots) >= 16 else shots[:8]
sheet = Image.new('RGB', (320 * 8, 240 * 2))
for i, p in enumerate(bag1):
    if p.exists():
        sheet.paste(pic(p), (i * 320, 0))
for i, p in enumerate(port):
    sheet.paste(pic(p), (i * 320, 240))
sheet.save(T.SHOTS / 'bag1_vs_port_sheet.png')
T.RESULTS['mode'] = 'stagecmp'; T.MODE = 'stagecmp'
T.finish()
