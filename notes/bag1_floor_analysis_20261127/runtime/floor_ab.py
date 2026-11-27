"""The ported stages' floor clipper in play (NEW CE 2026-11-27, user: "Fix what's not covered";
notes/bag1_floor_analysis_20261127/FLOOR_CLIPPER.md).

Cold boot of the combat harness disc, VERSUS Heat v Kitty-N, both CPU 100, on stage STAGE (default 17, Heat (1G)'s).
Once dancing: reads the floor routine's hook site (FLOOR_AT[stage] + 0x14C; `jal 801FA030` with the clipper, BAG1's
`lw v0, 0x150(t0)` without). Then polls the rendered eye Y (8005E53C) every 30 ms for the song; whenever it lies in
0..LOW a screenshot is taken (at most one per 0.4 s), and every 6 s an ordinary one. Contact sheet NAME_low.png.

    python floor_ab.py NAME [--stage 17] [--seconds 150] [--low 300] [--pause]
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'notes/combat_rebalance_20261117/runtime'))
import trap_probe as T
drv = T.drv
sys.path.insert(0, str(ROOT / 'notes/combat_rebalance_20261117/harness'))
import harness
from PIL import Image, ImageDraw

a = sys.argv[1:]
NAME = a[0]
STAGE = int(a[a.index('--stage') + 1]) if '--stage' in a else 17
SECONDS = float(a[a.index('--seconds') + 1]) if '--seconds' in a else 150
LOW = int(a[a.index('--low') + 1]) if '--low' in a else 300
PAUSE = '--pause' in a          # frame-exact: pause, read the eye, screenshot, continue
FLOOR_AT = {14: 0x801E1928, 16: 0x801E1A7C, 17: 0x801E2984, 20: 0x801E1A1C, 21: 0x801E1AE8, 23: 0x801E19E8,
            24: 0x801E27E8}
out = dict(disc=T.ENV['disc'], stage=STAGE, low=LOW, site=[], shots=[])


class Game(harness.Game):
    def prepare_stage(self, p1, p2, stage):
        self.boot()
        self.tap('Down'); self.tap('Cross', wait=1)
        end = time.monotonic() + 20
        while self.val(0x8005E7B4) != 13:
            if time.monotonic() > end:
                raise RuntimeError('VS select timeout')
            time.sleep(.1)
        time.sleep(.5)
        self.choose(p1, 0); self.tap('Right', slot=1); self.choose(p2, 1)
        for side in (0, 1):
            self.tap('Cross', slot=side, wait=.5)
            self.tap('Cross', slot=side, wait=.6)
        time.sleep(1)
        ring = list(self.raw(0x800960F8, 32))
        slot = ring.index(stage)
        for _ in range(40):
            if self.val(0x80096F56, 1) == slot:
                break
            self.tap('Right')
        assert self.val(0x80096F56, 1) == slot
        self.call('press_button', button='Cross', slot=0, duration_frames=3)


def site():
    at = FLOOR_AT.get(STAGE)
    return None if at is None else drv.rt(at + 0x14C, 4)[::-1].hex()     # stage code: not relinked


if __name__ == '__main__':
    frames = []
    try:
        with Game() as g:
            g.prepare_stage(0, 7, STAGE)
        drv.call('set_speed', speed=1)
        T.wait_dancing()
        out['site'].append((0.0, site()))
        print('hook site', out['site'][-1], flush=True)
        t0 = last = time.monotonic()
        ordinary = t0
        while time.monotonic() - t0 < SECONDS and drv.read(0x8005E7B4) == 19:
            eye = drv.read(0x8005E53C, 4, True)
            now = time.monotonic()
            low = 0 <= eye <= LOW
            if (low and now - last > 0.4) or now - ordinary > 6:
                if PAUSE:
                    drv.call('pause')
                    eye = drv.read(0x8005E53C, 4, True)
                p = drv.shot('_fl', HERE / 'shots')
                eye2 = drv.read(0x8005E53C, 4, True)
                if PAUSE:
                    drv.call('continue')
                im = Image.open(p).convert('RGB').resize((320, 240))
                ImageDraw.Draw(im).text((4, 2), f'{now - t0:5.1f}s eye y {eye}->{eye2}', fill=(255, 255, 0))
                frames.append((low, im))
                out['shots'].append((round(now - t0, 1), eye, eye2, low))
                if low:
                    last = now
                else:
                    ordinary = now
            time.sleep(0.03)
        out['site'].append((round(time.monotonic() - t0, 1), site()))
        lows = [im for low, im in frames if low] or [im for _, im in frames]
        s = Image.new('RGB', (320 * 4, 240 * ((len(lows[:16]) + 3) // 4)))
        for i, im in enumerate(lows[:16]):
            s.paste(im, ((i % 4) * 320, (i // 4) * 240))
        s.save(HERE / 'shots' / f'{NAME}_low.png')
        print(NAME, len(frames), 'shots,', sum(1 for l, _ in frames if l), 'low; site', out['site'], flush=True)
    finally:
        (HERE / f'{NAME}.json').write_text(json.dumps(out, indent=1))
