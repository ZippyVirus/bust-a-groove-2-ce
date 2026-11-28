"""Contact sheet + table for one end_rec run: python sheet.py TAG OUT.png [first last]"""
import json, sys
from PIL import Image
tag, out = sys.argv[1], sys.argv[2]
r = json.load(open(f'out/{tag}/{tag}.json'))
for i, x in enumerate(r, 1):
    a = x['actors']
    print(i, x['t'], x['step'], x['poses'], 'eye', x['eye'], 'tgt', x['target'], x.get('event'), 'play', x.get('playing'),
          'giant/1', [q['cur'] for q in a if q])
lo, hi = (int(sys.argv[3]), int(sys.argv[4])) if len(sys.argv) > 4 else (1, len(r))
idx = [i for i in range(lo, hi + 1)][:12]
ims = [Image.open(f'out/{tag}/{tag}_{i:02d}.png') for i in idx]
w, h = ims[0].size
ims = [im.crop((0, int(h * .22), w, int(h * .78))) for im in ims]; h2 = ims[0].height
cols = 4; rows = (len(ims) + cols - 1) // cols
s = Image.new('RGB', (w * cols, h2 * rows))
for k, im in enumerate(ims): s.paste(im, ((k % cols) * w, (k // cols) * h2))
s.resize((s.width * 2 // 5, s.height * 2 // 5)).save(out)
