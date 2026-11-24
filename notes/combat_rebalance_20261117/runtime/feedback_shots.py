"""Score-status feedback in play (NEW CE 2026-11-23, ATTACK_FEEDBACK.md): Curse (Pinky), Siphon (Hiro), Copy (Columbo).

Cold boot, VERSUS, both sides CPU 100, the status character as P2. Once dancing, the status is put on P1 by RAM writes
(FORCED, labelled in the output): CombatSide[0] status / level / bars / budget / purify / owner 1 / fx 2 (P2's module).
The activation wash only plays from a real hit (the module's hit hook), so it is not shown here; every popup after that
comes from P1's real awards through the module's own points() hook, so its amounts are the game's. The emulator is
stepped frame by frame and a frame is kept whenever P1's score changes (its award, which the status acts on), then every 3rd frame for 60 frames.

    python notes/combat_rebalance_20261117/runtime/feedback_shots.py curse|siphon|copy [--events 3]
Writes runtime/feedback_<kind>.gif and feedback_<kind>.json (scores and status per kept frame).
"""
import json, sys
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step
drv = T.drv
KINDS = {'curse': (20, 2, 1500, 4),   # select object 20 = Pinky (21 is Gas-O)
          'siphon': (8, 1, 1200, 0), 'copy': (12, 5, 1200, 77)}   # P2 id, status, cap, purify
SCORE = 0x8005FBE8


def main(kind, events):
    p2, st, cap, purify = KINDS[kind]
    T.harness_match(0, p2, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    drv.call('pause')
    status = bytes([st, 2, 16, purify, 1, 0])            # +10 status, level, bars, purify, owner, tint
    drv.call('write_memory', address=hex(T.COMBAT + 4), data=cap.to_bytes(2, 'little').hex())
    drv.call('write_memory', address=hex(T.COMBAT + 8), data='02')
    drv.call('write_memory', address=hex(T.COMBAT + 10), data=status[:5].hex())
    out, log, seen = [], [], 0
    prev = [drv.read(SCORE, 4, True), drv.read(SCORE + 4, 4, True)]
    for _ in range(4000):
        step()
        sc = [drv.read(SCORE, 4, True), drv.read(SCORE + 4, 4, True)]
        if sc[0] == prev[0]:                        # P1 (the side under the status) has had no award
            prev = sc
            continue
        log.append(dict(scores_before=prev, scores=sc, status=list(drv.rt(T.COMBAT + 8, 8))))
        for k in range(60):
            if k % 3 == 0:
                p = drv.shot(f'fb_{kind}_{seen}_{k:02d}', HERE)
                im = Image.open(p).convert('RGB').crop((0, 297, 1278, 1015)).resize((640, 360))
                ImageDraw.Draw(im).text((6, 3), f'{kind} (status FORCED by RAM; amounts from real awards) '
                                                f'P1 {sc[0]} P2 {sc[1]}', fill=(255, 255, 0))
                out.append(im)
                Path(p).unlink()
            step()
        prev = [drv.read(SCORE, 4, True), drv.read(SCORE + 4, 4, True)]
        seen += 1
        if seen >= events:
            break
    drv.call('continue')
    if out:
        out[0].save(HERE / f'feedback_{kind}.gif', save_all=True, append_images=out[1:], duration=100, loop=0)
    (HERE / f'feedback_{kind}.json').write_text(json.dumps(dict(kind=kind, p2=p2, forced=True, events=log), indent=1))
    print(kind, len(log), 'events')


if __name__ == '__main__':
    a = sys.argv[1:]
    main(a[0], int(a[a.index('--events') + 1]) if '--events' in a else 3)
