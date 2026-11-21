"""Free VRAM for the scroll arrow on the SOUNDTRACK select? Dump x 432..447 rows 240..255 (band A CLUT area) and band B
page 20 words 314..319 rows 496..511, after the preloader uploaded the bands."""
import json, sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
import st


def words(x, y, w, h):
    from PIL import Image
    r = call('read_vram_region', x=x, y=y, width=w, height=h)
    img = Image.open(r['output_path']).convert('RGBA')
    return [[0 if img.getpixel((i, j))[:3] == (0, 0, 0) and img.getpixel((i, j))[3] in (0, 255) else 1
             for i in range(w)] for j in range(h)]


boot()
to_sound_options(0)
open_soundtrack()
out = dict(clut_area=words(432, 240, 16, 16), page20_tail=words(314, 496, 6, 16))
for k, v in out.items():
    print(k)
    for row in v:
        print(''.join('#' if c else '.' for c in row))
(st.ME / 'vram_arrow.json').write_text(json.dumps(out) + '\n', newline='\n')
