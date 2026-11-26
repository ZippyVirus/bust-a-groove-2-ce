"""PIERCED in play (NEW CE 2026-11-26; feature of 2026-11-25: "When an attacker pierces a defense, have a text display
PIERCED on the opponent screen in the same style as the EARLY, MISS, and LATE displays").

Harness disc (environment.json), cold boot, VERSUS Heat v Kitty-N, both CPU 100 (they attack and defend). Polls the
pool's CE_Pierced[2] (combat.c: set when an attack resolves as a hit through a Guard, Counter or finisher; cleared by
HudPopup_DrawMissText when it shows PIERCED). On a set byte the emulator pauses and the next 45 frames are screen-
shotted every 3rd (the PIERCED text shows over the pierced side's commands). Real play: nothing is forced.

    python pierced_probe.py [--events 2] [--minutes 5]      (real play)
    python pierced_probe.py --display                       (FORCED: idle P2, flag written)
Writes pierced.json and pierced_<n>.png beside this file.
"""
import json, sys, time
from pathlib import Path
from PIL import Image, ImageDraw
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
from defence_live import step
drv = T.drv
a = sys.argv[1:]
arg = lambda k, d: int(a[a.index(k) + 1]) if k in a else d
EVENTS, MINUTES = arg('--events', 2), arg('--minutes', 5)
PIERCED = T.SYM['CE_Pierced']                 # pool data: runtime address (drv.rt)
out = dict(disc=T.ENV['disc'], forced=None, events=[])


def say(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


DISPLAY = '--display' in a


def display():
    """FORCED display check: P2 a player who presses nothing (a MISS every bar); CE_Pierced[1] written 1; the next miss
    text on P2's side must read PIERCED (HudPopup_DrawMissText) and clear the flag when it ends."""
    out['forced'] = 'P2 idle; CE_Pierced[1] = 1 and a MISS popup on P2 written by the probe'
    T.harness_match(0, 7, [100, None])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    time.sleep(4)
    drv.call('pause')
    drv.call('write_memory', address=hex(PIERCED + 1), data='01')      # pool data: runtime address
    # an idle player gets no MISS text (pressing nothing is not judged a miss): inject one on P2's side, popup 1 of
    # g_HudPopups[1] (8009EF70 + 0x226, + 0x112): state 1, type -1 (text only), miss 1 -> HudPopup_StartMissText
    drv.write(0x8009EF70 + 0x226 + 0x112 + 0x104, bytes([1, 0xFF, 1]))
    frames, cleared = [], None
    for k in range(240):
        if k % 6 == 0 and len(frames) < 12:
            s = drv.shot(f'pd_{k}', HERE)
            im = Image.open(s).convert('RGB').crop((639, 297, 1278, 1015)).resize((320, 360))
            ImageDraw.Draw(im).text((6, 3), f'f{k} flag {drv.rt(PIERCED, 2)[1]}', fill=(255, 255, 0))
            frames.append(im)
            Path(s).unlink()
        step()
        if cleared is None and drv.rt(PIERCED, 2)[1] == 0:
            cleared = k
    sheet = Image.new('RGB', (320 * 6, 360 * 2))
    for i, im in enumerate(frames):
        sheet.paste(im, ((i % 6) * 320, (i // 6) * 360))
    sheet.save(HERE / 'pierced_display.png')
    out['cleared_after_frames'] = cleared
    out['verdict'] = f'flag cleared after {cleared} frames (PIERCED shown, see pierced_display.png)' if cleared is not None         else 'flag never cleared in 240 frames'
    drv.call('continue')


try:
    if DISPLAY:
        display()
        raise SystemExit
    say('VS Heat v Kitty-N, both CPU 100')
    T.harness_match(0, 7, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    t0, n = time.monotonic(), 0
    while time.monotonic() - t0 < MINUTES * 60 and n < EVENTS:
        p = drv.rt(PIERCED, 2)
        if drv.read(0x8005E7B4) != 19:            # play only: after the song the overlay memory is reused
            break
        if p[0] in (1,) or p[1] in (1,):
            drv.call('pause')
            side = 0 if p[0] else 1
            frames = []
            for k in range(45):
                if k % 3 == 0:
                    s = drv.shot(f'pc_{n}_{k}', HERE)
                    im = Image.open(s).convert('RGB').crop((0, 297, 1278, 1015)).resize((640, 360))
                    ImageDraw.Draw(im).text((6, 3), f'PIERCED: P{side + 1} pierced, frame {k}', fill=(255, 255, 0))
                    frames.append(im)
                    Path(s).unlink()
                step()
            sheet = Image.new('RGB', (640 * 3, 360 * 2))
            for i, im in enumerate(frames[:6]):
                sheet.paste(im, ((i % 3) * 640, (i // 3) * 360))
            sheet.save(HERE / f'pierced_{n}.png')
            out['events'].append(dict(n=n, side=side, at_s=round(time.monotonic() - t0, 1),
                                      cleared=list(drv.rt(PIERCED, 2))))
            say('pierced side', side + 1, 'flag now', list(drv.rt(PIERCED, 2)))
            n += 1
            drv.call('continue')
        time.sleep(0.03)
    out['verdict'] = f'{n} PIERCED event(s) captured' if n else 'no PIERCED in time (real play)'
finally:
    (HERE / 'pierced.json').write_text(json.dumps(out, indent=1))
    say('done', out.get('verdict'))
