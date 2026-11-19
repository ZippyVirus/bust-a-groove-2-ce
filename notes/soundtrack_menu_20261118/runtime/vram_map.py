"""Map empty VRAM (16-row x 8-word blocks, all zero) in x 512..1023 on the SOUNDTRACK select after a list was opened
and closed (the bands, tags and arrow uploaded)."""
import json, sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
import st
from PIL import Image

boot()
to_sound_options(0)
open_soundtrack()
choose(2); tap('Cross', 1.2); tap('Triangle', 1.0)
r = call('read_vram_region', x=512, y=0, width=512, height=512)
img = Image.open(r['output_path']).convert('RGBA')
px = img.load()
rows = []
for by in range(0, 512, 4):
    line = ''
    for bx in range(0, 512, 8):
        empty = all(px[bx + i, by + j][:3] == (0, 0, 0) for i in range(8) for j in range(4))
        line += '.' if empty else '#'
    rows.append(line)
print('\n'.join(f'{4 * k:3d} {l}' for k, l in enumerate(rows)))
(st.ME / 'vram_map.txt').write_text('\n'.join(rows) + '\n')
