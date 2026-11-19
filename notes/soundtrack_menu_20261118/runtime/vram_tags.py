"""Is VRAM x 0..31, y 496..511 (left of title band B) free on the SOUNDTRACK select? Cold boot, open it, move the
cursor and open lists; dump the region each step."""
import json, sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
import st


def band(x, y, w, h):
    from PIL import Image
    r = call('read_vram_region', x=x, y=y, width=w, height=h)
    return Image.open(r['output_path']).convert('RGBA')


def nonzero(img):
    rows = []
    for y in range(img.height):
        cols = [x for x in range(img.width) if img.getpixel((x, y))[:3] != (0, 0, 0)]
        if cols:
            rows.append((y, cols[0], cols[-1], len(cols)))
    return rows

boot()
to_sound_options(0)
open_soundtrack()
out = {}
for step, keys in enumerate(([], ['Right'], ['Down'], ['Cross'], ['Triangle', 'Down', 'Right'])):
    for k in keys:
        tap(k, .8)
    out[f'step{step}'] = nonzero(band(0, 496, 32, 16))
    print(step, keys, out[f'step{step}'][:4])
(st.ME / 'vram_tags.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
