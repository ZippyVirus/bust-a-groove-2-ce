"""The title's attract demonstration (NEW CE 2026-11-23, user: "the DEMONSTRATION text having purple behind it").
Cold boot to the title (harness boot), then no input until the idle timeout starts the demonstration (main state 11);
screenshots every --every seconds. Writes runtime/demo_<k>.png and demo_shots.png (a sheet).

    python notes/combat_rebalance_20261117/runtime/demo_shots.py [--shots 6] [--every 2]
"""
import sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv


def main(shots, every):
    sys.path.insert(0, str(HERE.parent / 'harness'))
    import harness
    with harness.Game() as g:
        g.boot()
        g.call('set_speed', speed=1)
    end = time.monotonic() + 180
    while time.monotonic() < end and drv.read(0x8005E7B4) != 11:
        time.sleep(.5)
    print('state', drv.read(0x8005E7B4), 'game type', drv.read(0x8005FBF4, 2) if False else '')
    time.sleep(3)
    out = []
    for k in range(shots):
        p = drv.shot(f'demo_{k}', HERE)
        out.append(Image.open(p).convert('RGB'))
        time.sleep(every)
    w, h = out[0].size
    W = Image.new('RGB', (w // 2 * 3, h // 2 * ((len(out) + 2) // 3)))
    for k, im in enumerate(out):
        W.paste(im.resize((w // 2, h // 2)), ((k % 3) * (w // 2), (k // 3) * (h // 2)))
    W.save(HERE / 'demo_shots.png')


if __name__ == '__main__':
    a = sys.argv[1:]
    main(int(a[a.index('--shots') + 1]) if '--shots' in a else 6, float(a[a.index('--every') + 1]) if '--every' in a else 2)
