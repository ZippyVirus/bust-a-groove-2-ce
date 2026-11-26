"""A labelled GIF of a character's defence animations (NEW CE 2026-11-22). The clips are the ones the battle plays
(combat.c Combat_Resolve, match_judge.c): Dodge = the R2 move clip 0xAA (a Just R2), Block = clip 0xAB (a Good R2),
Counter = clip 0xAB with the Rebel's Guard swirl at the feet (a Good R1, since 2026-11-22), Reflect = clip 0xAC (a Just
R1; in play it adds the ring effect 0x15, which a RAM write cannot start). Test-only RAM writes, recorded in the output:
right after a bar's judgement P1's SideAnim.next_clip = the clip and clip_param = 0xF8000000 (play to the end), and
CombatSide[0].tint as Combat_Resolve sets it (a bar's frames, capped at 127; bit 7 = the swirl, Counter only); P2's
meter is held at 0 so it cannot attack. For real defences in play, see defence_live.py. The emulator is stepped frame by frame and every STEP-th frame kept.

    python notes/combat_rebalance_20261117/runtime/defence_gif.py [P1_OBJ] [--frames 110] [--step 2]
Writes runtime/defence_<obj>.gif and defence_<obj>.json.
"""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
SA, BAR_BEAT, BAR_FRAMES = 0x8005E2E8, 0x8005FB74, 0x8005FC04
# since 2026-11-22: Block plays 0xAB with no colour change; Counter plays the same block clip with the Rebel's Guard
# swirl (CombatSide.tint bit 7); Reflect keeps 0xAC (its ring effect needs the real path)
CLIPS = [('Dodge (R2 Just)', 0xAA, False), ('Block (R2 Good)', 0xAB, False),
         ("Counter (R1 Good): Rebel's Guard", 0xAB, True), ('Reflect (R1 Just)', 0xAC, False)]


def step():
    drv.call('frame_step')
    drv.call('write_memory', address=hex(T.COMBAT + 16), data='0000')       # P2 meter 0: no attacks


def main(obj, frames, every):
    T.harness_match(obj, 7, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    drv.call('pause')
    out, log = [], []
    for name, clip, tint in CLIPS:
        bar = drv.read(BAR_BEAT, 2, True)
        for _ in range(400):                         # the next bar boundary: just after a judgement
            step()
            if drv.read(BAR_BEAT, 2, True) != bar:
                break
        step()
        drv.write(SA + 0x18, clip.to_bytes(2, 'little'))
        drv.write(SA + 0x1C, (0xF8000000).to_bytes(4, 'little'))
        drv.call('write_memory', address=hex(T.COMBAT + 15),
                 data=bytes([tint << 7 | min(127, drv.read(BAR_FRAMES, 2))]).hex())
        log.append(dict(name=name, clip=hex(clip), bar=drv.read(BAR_BEAT, 2, True)))
        for k in range(frames):
            step()
            if k % every == 0:
                p = drv.shot(f'def_{clip:02x}_{k:03d}', HERE)
                im = Image.open(p).convert('RGB')
                im = im.crop((0, 297, im.width, 1015)).resize((480, 270))
                d = ImageDraw.Draw(im)
                d.rectangle((0, 0, 480, 18), fill=(0, 0, 0))
                d.text((6, 3), f'Heat: {name}, clip {clip:#04x}', fill=(255, 255, 255))
                out.append(im)
                Path(p).unlink()
    drv.call('continue')
    out[0].save(HERE / f'defence_{obj}.gif', save_all=True, append_images=out[1:], duration=33 * every, loop=0)
    rec = dict(obj=obj, frames=frames, step=every, clips=log,
               ram_writes='P1 SideAnim.next_clip / clip_param after a judgement; CombatSide[0].tint as Combat_Resolve sets it; '
                          'P2 meter 0 every frame')
    (HERE / f'defence_{obj}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps(rec))


if __name__ == '__main__':
    a = sys.argv[1:]
    frames = int(a[a.index('--frames') + 1]) if '--frames' in a else 110
    every = int(a[a.index('--step') + 1]) if '--step' in a else 2
    obj = int(a[0]) if a and not a[0].startswith('--') else 0
    main(obj, frames, every)
