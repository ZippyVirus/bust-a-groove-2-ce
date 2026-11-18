"""Is the song-title VRAM free on the character-select screen? Cold boot, Options > DEBUG > STAGE SELECT (the 1P select
layout), dump VRAM rows 240..255 (x 0..511) and 496..511 (x 32..511) a few times while moving the cursor."""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'notes/gaso_port/runtime'))
from drv import *          # noqa: F401,F403
import drv
import pick_rt


def band(x, y, w, h):
    """The region as a PIL image (the MCP writes a PNG)."""
    from PIL import Image
    r = call('read_vram_region', x=x, y=y, width=w, height=h)
    return Image.open(r['output_path']).convert('RGBA')


def nonzero(img, w=None):
    rows = []
    for y in range(img.height):
        cols = [x for x in range(img.width) if img.getpixel((x, y))[:3] != (0, 0, 0)]
        if cols:
            rows.append((y, cols[0], cols[-1], len(cols)))
    return rows


fix = pick_rt.hotfix()
pick_rt.boot_patched(fix) if fix else boot(speed=3)
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
drv.options_row(1)
tap('Cross', 1)
wait(0x8005E7B4, 13)
time.sleep(1.5)
out = {}
for step, key in enumerate(('', 'Right', 'Down', 'Right', 'Down')):
    if key:
        tap(key, .6)
    a = band(0, 240, 512, 16)
    b = band(32, 496, 480, 16)
    out[f'step{step}'] = dict(band_a=nonzero(a, 512), band_b=nonzero(b, 480))
    print(step, key, 'A', out[f'step{step}']['band_a'][:6], 'B', out[f'step{step}']['band_b'][:6])
shot('vram_select', ME / 'shots')
(ME / 'vram_select.json').write_text(json.dumps(out, indent=1) + '\n', newline='\n')
