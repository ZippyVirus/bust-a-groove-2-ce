"""2026-11-25 fix batch, runtime checks on the harness disc (environment.json). NEW CE.

1. onep: ONE PLAYER as Heat from a cold boot; the first 6 s of dancing screenshotted every 0.4 s; red popup pixels
   (the Circle red, R > 200, G < 120, B < 100) counted in the band above both score panels. Expect none: the start
   zeroes both scores, which is not a loss ("-9999", user 2026-11-25).
2. vs: VERSUS Heat (P1, CPU 100) v Kitty-N (P2, CPU 100) via the harness: once dancing, CE_FxMod[0] must point at a
   module whose tag word is 0xCEF10000 | 0 (Heat): the guarded stub still stores while Game Flow is loaded.
   After the song, Triangle back to the title and the attract demo: magenta pixels (R > 180, G < 90, B > 150) counted
   in the DEMONSTRATION banner band. Expect none after the VERSUS stage select (the Korean title block no longer
   reaches the font palettes at VRAM 944-945).

    python fix_batch_probe.py onep|vs
Writes fix_batch_<mode>.json and a contact sheet fix_batch_<mode>.png beside this file.
"""
import json, sys, time
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
MODE = sys.argv[1]
OUT = {'mode': MODE}
shots = []


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def picture(im):
    bb = im.convert('L').point(lambda v: 255 if v > 8 else 0).getbbox()
    return im.crop(bb) if bb else None


def count(im, box, test):
    w, h = im.size
    c = im.crop((int(box[0] * w), int(box[1] * h), int(box[2] * w), int(box[3] * h)))
    return sum(1 for p in c.getdata() if test(*p))


def sheet(name):
    if not shots:
        return
    W = Image.new('RGB', (320 * 4, 180 * ((len(shots) + 3) // 4)))
    for k, im in enumerate(shots):
        W.paste(im.resize((320, 180)), ((k % 4) * 320, (k // 4) * 180))
    W.save(HERE / name)


if MODE == 'onep':
    sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
    import os
    import trap_probe as T                       # sets DUCKSTATION_MCP_URL and BAG2CE_CANDIDATE for this disc
    from css import boot, one_player, choose, tap
    import drv
    say('cold boot'); boot(speed=1); one_player(); time.sleep(1)
    say('choose Heat'); choose(0); tap('Cross', 1.0); tap('Cross', 1.5)
    end = time.monotonic() + 120
    while time.monotonic() < end and drv.read(0x8005E7BC, 4) != 3:
        time.sleep(0.2)
    say('dancing:', drv.read(0x8005E7BC, 4) == 3, 'scores', drv.read(0x8005FBE8, 4, True), drv.read(0x8005FBEC, 4, True))
    reds = []
    for i in range(15):
        p = drv.shot(f'fb_onep_{i:02d}', HERE); im = picture(Image.open(p).convert('RGB')); Path(p).unlink()
        if im is None:
            continue
        shots.append(im)
        reds.append(count(im, (0.0, 0.62, 1.0, 0.86), lambda r, g, b: r > 200 and g < 120 and b < 100))
        time.sleep(0.4)
    OUT.update(red_pixels=reds, verdict='PASS' if max(reds or [1]) < 30 else 'CHECK the sheet')
    say('red popup pixels per frame', reds)
elif MODE == 'vs':
    import trap_probe as T
    drv = T.drv
    say('VS match Heat v Kitty-N, CPU 100')
    T.harness_match(0, 7, [100, 100]); T.wait_dancing()
    ptr = drv.read(T.SYM['CE_FxMod'], 4)
    tag = drv.read(ptr, 4) if 0x80000000 <= ptr < 0x80200000 else None
    OUT.update(fxmod=hex(ptr), tag=hex(tag) if tag is not None else None, module_ok=tag == 0xCEF10000)
    say('CE_FxMod[0]', hex(ptr), 'tag', OUT['tag'], 'ok' if OUT['module_ok'] else 'NOT REGISTERED')
    say('wait for the song end')
    end = time.monotonic() + 300
    while time.monotonic() < end and drv.read(0x8005E7BC, 4) == 3:
        time.sleep(1)
    say('back to the title')
    for _ in range(25):
        if drv.read(0x8005E7B4, 4) == 7:
            break
        drv.tap('Triangle'); time.sleep(1.5)
    say('state', drv.read(0x8005E7B4, 4), 'waiting for the demo')
    mags, end = [], time.monotonic() + 100
    while time.monotonic() < end and len(mags) < 6:
        if drv.read(0x8005E7B4, 4) != 11:
            time.sleep(1); continue
        time.sleep(1.5)
        p = drv.shot(f'fb_demo_{len(mags)}', HERE); im = picture(Image.open(p).convert('RGB')); Path(p).unlink()
        if im is None:
            continue
        shots.append(im)
        mags.append(count(im, (0.25, 0.36, 0.75, 0.52), lambda r, g, b: r > 180 and g < 90 and b > 150))
        say('demo frame', len(mags), 'magenta pixels', mags[-1])
        time.sleep(2.5)
    OUT.update(demo_magenta=mags, verdict='PASS' if OUT['module_ok'] and mags and max(mags) < 20 else 'CHECK')
(HERE / f'fix_batch_{MODE}.json').write_text(json.dumps(OUT, indent=1))
sheet(f'fix_batch_{MODE}.png')
say('result', OUT.get('verdict'))
