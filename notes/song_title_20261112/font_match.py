"""Research: which installed font best reproduces the BGM TEST lettering (USA strips 13..24).
For each candidate font, render each one-line title at the size whose ink height matches the strip,
align by best x/y shift and score mean absolute coverage error. Writes font_match.png for the best."""
import sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import song_title as S

NAMES = {13: 'The Heat is On', 14: 'Here Comes Trouble', 15: 'Magic Tower', 16: 'Got To Be Happy',
         17: 'Moon Light Party', 18: 'Happy Heart In The Sunshine', 19: 'ENKA 1', 20: 'Hello Kitty',
         22: 'ZOMBIE HOPPER', 23: 'ALLEGRETTO BREAK', 24: 'ACID-LINE'}
FONTS = ['segoeuib', 'seguisb', 'calibrib', 'corbelb', 'candarab', 'tahomabd', 'verdanab', 'trebucbd', 'arialbd',
         'segoeui', 'corbel', 'calibri']
opts = S.retail_options()


def coverage(child):
    px, _ = S.tim(opts[child])
    return (15 - px.astype(float)) / 15            # 1 ink, 0 none (index 15 transparent)


def render(font, size, text, sx=1.0):
    f = ImageFont.truetype(f'C:/Windows/Fonts/{font}.ttf', size * 4)
    w = int(f.getlength(text)) + 16
    img = Image.new('L', (w, size * 8), 0)
    ImageDraw.Draw(img).text((8, size), text, font=f, fill=255)
    a = np.asarray(img)
    ys, xs = np.nonzero(a)
    a = a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    return a


def fit(font, text, target):
    ys, xs = np.nonzero(target > .2)
    th, tw = ys.max() - ys.min() + 1, xs.max() - xs.min() + 1
    t = target[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    best = None
    for size in range(10, 24):
        a = render(font, size, text)
        # scale to the target's box (4x supersampled -> box filter)
        img = Image.fromarray(a).resize((tw, th), Image.BOX)
        r = np.asarray(img, float) / 255
        err = np.abs(r - t).mean()
        ar = (a.shape[1] / a.shape[0]) / (tw / th)   # aspect mismatch: 1 = same proportions
        score = err + abs(np.log(ar)) * .5
        if best is None or score < best[0]:
            best = (score, size, err, ar, r, t)
    return best


res = {}
for font in FONTS:
    try:
        rows = [fit(font, n, coverage(c)) for c, n in NAMES.items()]
    except OSError:
        continue
    res[font] = (np.mean([r[2] for r in rows]), np.mean([abs(np.log(r[3])) for r in rows]), rows)
for font, (err, asp, _) in sorted(res.items(), key=lambda kv: kv[1][0] + kv[1][1] * .5):
    print(f'{font:10s} err {err:.3f} aspect-dev {asp:.3f}')
best = min(res, key=lambda k: res[k][0] + res[k][1] * .5)
rows = res[best][2]
sheet = Image.new('L', (420 * 2, 26 * len(rows)), 255)
for i, r in enumerate(rows):
    for j, a in enumerate((r[5], r[4])):
        im = Image.fromarray((255 - a * 255).astype(np.uint8)).resize((a.shape[1] * 2, a.shape[0] * 2), Image.NEAREST)
        sheet.paste(im, (j * 420, i * 26))
sheet.save(Path(__file__).parent/f'font_match_{best}.png')
print('best', best)
