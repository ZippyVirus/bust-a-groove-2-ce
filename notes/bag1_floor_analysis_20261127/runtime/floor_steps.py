"""Frame-stepped low shots (NEW CE 2026-11-28): does a black floor go with an eye below the floor (BAG1's whole-floor
skip, by design) or with an eye above it (a regression)? Harness disc, VS Heat v Kitty-N CPU 100 on stage STAGE. When the
eye (8005E53C) is in -LOW..LOW: pause, then STEPS times: frame_step, read the eye, screenshot and measure the mean
brightness of the picture's bottom fifth. Writes NAME.json and NAME_steps.png.

    python floor_steps.py NAME [--stage 17] [--seconds 110] [--low 150] [--steps 4]
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
args = sys.argv[1:]
sys.argv = sys.argv[:1] + ['_steps']
import floor_ab as F
from PIL import Image, ImageDraw, ImageStat
drv, T = F.drv, F.T
NAME = args[0]
opt = lambda k, d: float(args[args.index(k) + 1]) if k in args else d
STAGE, SECONDS, LOW, STEPS = int(opt('--stage', 17)), opt('--seconds', 110), opt('--low', 150), int(opt('--steps', 4))
out = dict(disc=T.ENV['disc'], stage=STAGE, events=[])
tiles = []
with F.Game() as g:
    g.prepare_stage(0, 7, STAGE)
drv.call('set_speed', speed=1)
T.wait_dancing()
t0, last = time.monotonic(), 0
while time.monotonic() - t0 < SECONDS and drv.read(0x8005E7B4) == 19:
    eye = drv.read(0x8005E53C, 4, True)
    now = time.monotonic() - t0
    if -LOW <= eye <= LOW and now - last > 1.0:
        drv.call('pause')
        ev = dict(t=round(now, 1), eye0=eye, steps=[])
        for k in range(STEPS):
            drv.call('frame_step')
            e = drv.read(0x8005E53C, 4, True)
            p = drv.shot('_st', HERE / 'shots')
            im = Image.open(p).convert('RGB')
            w, h = im.size
            low = ImageStat.Stat(im.crop((0, h * 70 // 100, w, h * 85 // 100)).convert('L')).mean[0]
            ev['steps'].append(dict(eye=e, bottom=round(low, 1)))
            t = im.resize((240, 180)); ImageDraw.Draw(t).text((3, 2), f'{now:5.1f}s+{k} eye {e} b {low:.0f}', fill=(255, 255, 0))
            tiles.append(t)
        drv.call('continue')
        out['events'].append(ev)
        print(ev, flush=True)
        last = time.monotonic() - t0
    time.sleep(0.03)
(HERE / f'{NAME}.json').write_text(json.dumps(out, indent=1))
if tiles:
    s = Image.new('RGB', (240 * STEPS, 180 * ((len(tiles) + STEPS - 1) // STEPS)))
    for i, t in enumerate(tiles):
        s.paste(t, ((i % STEPS) * 240, (i // STEPS) * 180))
    s.save(HERE / 'shots' / f'{NAME}_steps.png')
