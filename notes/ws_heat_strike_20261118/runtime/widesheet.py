"""widesheet.py out.png <prefix> k1 k2 ...: rows of [widescreen | wider camera], the widescreen frame's 4:3 edges in
magenta, and on the wide frame the widescreen picture's edges (middle 2/3) in cyan."""
import sys
from PIL import Image, ImageDraw

out, prefix, ks = sys.argv[1], sys.argv[2], sys.argv[3:]


def pic(path):
    im = Image.open(path).convert('RGB')
    w, h = im.size
    px = im.load()
    rows = [y for y in range(h) if any(sum(px[x, y]) > 30 for x in range(0, w, 16))]
    return im.crop((0, rows[0], w, rows[-1] + 1)).resize((640, 360))


sheet = Image.new('RGB', (1280, 360 * len(ks)))
for i, k in enumerate(ks):
    a, b = pic(f'{prefix}_{k}_ws.png'), pic(f'{prefix}_{k}_wide.png')
    d = ImageDraw.Draw(a)
    for x in (80, 560):
        d.line([(x, 0), (x, 359)], fill=(255, 0, 255))
    d.text((6, 4), f'{k} ws', fill=(255, 255, 0))
    d = ImageDraw.Draw(b)
    for x in (107, 533):
        d.line([(x, 0), (x, 359)], fill=(0, 255, 255))
    for x in (160, 480):
        d.line([(x, 0), (x, 359)], fill=(255, 0, 255))
    d.text((6, 4), f'{k} wider', fill=(255, 255, 0))
    sheet.paste(a, (0, 360 * i)); sheet.paste(b, (640, 360 * i))
sheet.save(out)
