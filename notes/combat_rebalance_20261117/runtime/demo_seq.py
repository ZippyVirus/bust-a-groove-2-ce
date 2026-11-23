"""The attract demonstration, frame-stepped from the title's idle timeout through VS, loading and the first seconds
of the match (NEW CE 2026-11-23, the purple behind DEMONSTRATION). Writes runtime/demo_seq.png (a sheet, every
--step frames) and keeps the frames as demo_seq_<k>.png.

    python notes/combat_rebalance_20261117/runtime/demo_seq.py [--frames 900] [--step 30]
"""
import sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv


def main(frames, step):
    sys.path.insert(0, str(HERE.parent / 'harness'))
    import harness
    with harness.Game() as g:
        g.boot()
        g.call('set_speed', speed=1)
    end = time.monotonic() + 180
    while time.monotonic() < end and drv.read(0x8005E7B4) == 7:     # the title, until the idle timeout
        time.sleep(.2)
    drv.call('pause')
    out = []
    for k in range(frames // step):
        for _ in range(step):
            drv.call('frame_step')
        p = drv.shot(f'demo_seq_{k}', HERE)
        im = Image.open(p).convert('RGB').crop((0, 297, 1278, 1015))
        im.save(p)
        sm = im.resize((320, 180))
        ImageDraw.Draw(sm).text((4, 2), f'{k * step} st {drv.read(0x8005E7B4)}', fill=(255, 255, 0))
        out.append(sm)
    drv.call('continue')
    W = Image.new('RGB', (320 * 6, 180 * ((len(out) + 5) // 6)))
    for k, f in enumerate(out):
        W.paste(f, ((k % 6) * 320, (k // 6) * 180))
    W.save(HERE / 'demo_seq.png')


if __name__ == '__main__':
    a = sys.argv[1:]
    main(int(a[a.index('--frames') + 1]) if '--frames' in a else 900, int(a[a.index('--step') + 1]) if '--step' in a else 30)
