"""sheet.py out.png shot1 shot2 ...: 16:9 crops of DuckStation screenshots, 2 columns, magenta lines at the 4:3 edges."""
import sys
from PIL import Image, ImageDraw
out, names = sys.argv[1], sys.argv[2:]
tiles = []
for n in names:
    im = Image.open(n).convert('RGB')
    w, h = im.size
    px = im.load()
    rows = [y for y in range(h) if any(sum(px[x, y]) > 30 for x in range(0, w, 16))]
    im = im.crop((0, rows[0], w, rows[-1] + 1)).resize((640, 360))
    d = ImageDraw.Draw(im)
    for x in (80, 560):
        d.line([(x, 0), (x, 359)], fill=(255, 0, 255))
    d.text((6, 4), __import__('os').path.basename(n), fill=(255, 255, 0))
    tiles.append(im)
cols = 2
sheet = Image.new('RGB', (640 * cols, 360 * ((len(tiles) + cols - 1) // cols)))
for i, t in enumerate(tiles):
    sheet.paste(t, (640 * (i % cols), 360 * (i // cols)))
sheet.save(out)
