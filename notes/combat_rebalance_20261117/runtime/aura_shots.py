"""The collecting aura in real play (NEW CE 2026-11-22, user: the aura sat on the dancer's starting pad). Cold boot,
VERSUS, both sides CPU 100; the emulator is stepped frame by frame and, whenever a side's MeterView.aura turns on (orbs
flying to it), a few frames are kept. Writes runtime/aura_shots.png (a sheet) and aura_shots.json.

    python notes/combat_rebalance_20261117/runtime/aura_shots.py [P1_OBJ] [P2_OBJ] [--events 6]
"""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step, VIEW
drv = T.drv


def main(p1, p2, events):
    T.harness_match(p1, p2, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    drv.call('pause')
    shots, log, prev = [], [], [1, 1]
    for _ in range(9000):
        step()
        v = drv.rt(VIEW, 24)
        now = [v[9], v[21]]
        hit = [s for s in (0, 1) if now[s] and not prev[s]]
        prev = now
        if not hit:
            continue
        for _ in range(4):                          # orbs leave the dancer slowly: the aura is up for their flight
            step()
        p = drv.shot(f'aura_{len(shots)}', HERE)
        im = Image.open(p).convert('RGB')
        im = im.crop((0, 297, im.width, 1015)).resize((480, 270))
        ImageDraw.Draw(im).text((6, 3), f'P{hit[0] + 1} collecting', fill=(255, 255, 255))
        shots.append(im)
        Path(p).unlink()
        log.append(dict(side=hit[0]))
        prev = [1, 1]
        if len(shots) >= events:
            break
    drv.call('continue')
    W = Image.new('RGB', (480 * 3, 270 * ((len(shots) + 2) // 3)))
    for k, f in enumerate(shots):
        W.paste(f, ((k % 3) * 480, (k // 3) * 270))
    W.save(HERE / 'aura_shots.png')
    (HERE / 'aura_shots.json').write_text(json.dumps(dict(p1=p1, p2=p2, events=log), indent=1))


if __name__ == '__main__':
    a = sys.argv[1:]
    pos = [int(x) for x in a if x.isdigit()]
    main(pos[0] if pos else 0, pos[1] if len(pos) > 1 else 7, int(a[a.index('--events') + 1]) if '--events' in a else 6)
