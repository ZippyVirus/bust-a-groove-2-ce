"""Frame-stepped GIFs of the animated glows (NEW CE 2026-11-22). Test-only RAM writes, recorded in the output: P1's
meter at capacity and MatchSide[0].attack_stock = 2 (JAMMER R1 ready) and, with --status, P1 given that status from
P2's module (a trap: 6 1 with OBJ 1, Strike). The emulator is paused and stepped; every STEP frames a screenshot is
cropped to the P1 command row and hint and added to the GIF.

    python notes/combat_rebalance_20261117/runtime/glow_gif.py TAG [OBJ] [--status S LEVEL] [--frames 96] [--step 2]
Writes runtime/glow_<tag>.gif and glow_gif_<tag>.json.
"""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
CAP = json.loads((HERE.parents[2] / 'tools/combat/combat_tuning.json').read_text())['meter']['capacity'] * 256
BOX = (150, 600, 650, 760)


def hold(status):
    drv.call('write_memory', address=hex(T.COMBAT), data=CAP.to_bytes(2, 'little').hex())
    drv.write(0x8005FC18 + 0x1B, b'\x02')
    if status and T.side_state(drv.rt(T.COMBAT, 32), 0)['status'] != status[0]:
        b = T.COMBAT
        drv.call('write_memory', address=hex(b + 10), data=bytes([status[0], status[1], 4, 0, 1]).hex())
        drv.call('write_memory', address=hex(b + 8), data='0200')


def main(tag, obj, status, frames, step):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    hold(status)
    time.sleep(1.5)
    drv.call('pause')
    shots = []
    for k in range(frames):
        hold(status)
        drv.call('frame_step')
        if k % step == 0:
            shots.append(drv.shot(f'gif_{tag}_{k:03d}', HERE))
    drv.call('continue')
    ims = [Image.open(p).convert('RGB').crop(BOX) for p in shots]
    ims[0].save(HERE / f'glow_{tag}.gif', save_all=True, append_images=ims[1:], duration=33 * step, loop=0)
    for p in shots:
        Path(p).unlink()
    rec = dict(tag=tag, obj=obj, status=status, frames=frames, step=step,
               ram_writes=f'CE_Combat[0].meter = {CAP}, MatchSide[0].attack_stock = 2 every frame'
                          + (f'; P1 status {status} from P2\'s module' if status else ''))
    (HERE / f'glow_gif_{tag}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps(rec))


if __name__ == '__main__':
    a = sys.argv[1:]

    def opt(key, default, n=1):
        if key not in a:
            return default
        i = a.index(key)
        vals = [int(x) for x in a[i + 1:i + 1 + n]]
        del a[i:i + 1 + n]
        return vals

    status = opt('--status', None, 2)
    frames = opt('--frames', [96])[0]
    step = opt('--step', [2])[0]
    main(a[0], int(a[1]) if len(a) > 1 else 7, tuple(status) if status else None, frames, step)
