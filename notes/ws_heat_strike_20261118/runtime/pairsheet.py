"""pairsheet.py out.png <prefix> k1 k2 ...: rows of [WIDESCREEN on | off squeezed to 4:3 and centred], magenta 4:3 edges."""
import sys
from PIL import Image, ImageDraw

out, prefix, ks = sys.argv[1], sys.argv[2], sys.argv[3:]


def pic(path):
    im = Image.open(path).convert('RGB')
    w, h = im.size
    px = im.load()
    rows = [y for y in range(h) if any(sum(px[x, y]) > 30 for x in range(0, w, 16))]
    return im.crop((0, rows[0], w, rows[-1] + 1))


sheet = Image.new('RGB', (1280, 360 * len(ks)))
for i, k in enumerate(ks):
    on = pic(f'{prefix}_{k}_on.png').resize((640, 360))
    off = pic(f'{prefix}_{k}_off.png').resize((480, 360))
    tile = Image.new('RGB', (640, 360)); tile.paste(off, (80, 0))
    for im, label in ((on, f'{k} on'), (tile, f'{k} off')):
        d = ImageDraw.Draw(im)
        for x in (80, 560):
            d.line([(x, 0), (x, 359)], fill=(255, 0, 255))
        d.text((6, 4), label, fill=(255, 255, 0))
    sheet.paste(on, (0, 360 * i)); sheet.paste(tile, (640, 360 * i))
sheet.save(out)
