"""sheet.py <prefix> <out> [cols=5] [k...]: crop 4:3 picture area of shots/<prefix>_NN.png into a contact sheet."""
import sys, glob
from PIL import Image, ImageDraw
pre, out = sys.argv[1], sys.argv[2]
cols = int(sys.argv[3]) if len(sys.argv) > 3 else 5
ks = [int(k) for k in sys.argv[4:]] or sorted(int(p[-6:-4]) for p in glob.glob(f'shots/{pre}_[0-9][0-9].png'))
W, H = 340, 256
ims = []
for k in ks:
    im = Image.open(f'shots/{pre}_{k:02d}.png').convert('RGB')
    w, h = im.size
    im = im.crop((0, int(h * 176 / 1314), w, int(h * 1136 / 1314))).resize((W, H))
    ImageDraw.Draw(im).text((4, 4), str(k), fill=(255, 0, 255))
    ims.append(im)
rows = (len(ims) + cols - 1) // cols
s = Image.new('RGB', (W * cols, H * rows))
for i, im in enumerate(ims): s.paste(im, ((i % cols) * W, (i // cols) * H))
s.save(f'shots/{out}.png')
