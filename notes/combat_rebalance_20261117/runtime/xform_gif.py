"""A GIF of P1's command row under a command transformation (NEW CE 2026-11-23: Comet / Sushi Boy's Transmutation now
circles the command over a counter-circling haze; Capoeira's Shrink Ray at half size). Test-only RAM writes, recorded
in the output (xform_shots.give: CombatSide[0] status 7, the level, 4 commands, owner P2, fx 2): FORCED status, the
command itself is the module's real transformation. Frame-stepped once a transformed command shows.

    python notes/combat_rebalance_20261117/runtime/xform_gif.py OBJ LEVEL [--frames 64] [--step 2]
Writes runtime/xform_<obj>_<level>.gif.
"""
import sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
import xform_shots as X
from defence_live import step
drv = T.drv


def main(obj, level, frames, every):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    X.give(level)
    end = time.monotonic() + 60
    while time.monotonic() < end:
        v = T.side_state(drv.rt(T.COMBAT, 32), 0)
        if v['status'] == 7 and v['purify'] & 1 and drv.read(0x8005FC18 + 2, 2):
            break
        time.sleep(.05)
    drv.call('pause')
    out = []
    for k in range(frames):
        step()
        if k % every:
            continue
        p = drv.shot(f'xg_{obj}_{k:03d}', HERE)
        im = Image.open(p).convert('RGB').crop((0, 297, 1278, 1015)).crop((0, 230, 700, 430)).resize((700, 200))
        ImageDraw.Draw(im).text((6, 3), f'obj {obj} level {level}: status FORCED by RAM, command transformed by the module',
                                fill=(255, 255, 0))
        out.append(im)
        Path(p).unlink()
    drv.call('continue')
    out[0].save(HERE / f'xform_{obj}_{level}.gif', save_all=True, append_images=out[1:], duration=33 * every, loop=0)
    print('wrote', len(out), 'frames')


if __name__ == '__main__':
    a = sys.argv[1:]
    main(int(a[0]), int(a[1]), int(a[a.index('--frames') + 1]) if '--frames' in a else 64,
         int(a[a.index('--step') + 1]) if '--step' in a else 2)
