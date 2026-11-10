"""BAG1 navigation with a contact sheet: python bag1seq.py NAME step...   A step is KEY, KEY@2 (pad slot 2), w<seconds>,
or s (screenshot). Each screenshot is saved as shots/NAME_nn.png and pasted into a small sheet (argv SHEET env)."""
import os, sys, time
from pathlib import Path
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2373/mcp'
ROOT = Path(__file__).resolve().parents[3]
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/shorty1'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from PIL import Image
SHOTS = Path(__file__).resolve().parent / 'shots'
name, shots = sys.argv[1], []


def at_mode_select():
    """BAG1's MODE SELECT / select screens have a grey-noise backdrop: low saturation in the lower left corner."""
    p = SHOTS / '_probe.png'
    drv.call('take_screenshot', path=str(p))
    with Image.open(p) as im:
        im = im.convert('RGB'); w, h = im.size
        px = list(im.crop((int(w * .03), int(h * .62), int(w * .2), int(h * .74))).resize((16, 8)).getdata())
    sat = sum(max(c) - min(c) for c in px) / len(px)
    mean = sum(sum(c) for c in px) / len(px) / 3
    return sat < 14 and 60 < mean < 170


def to_mode_select():
    """The title only takes Start at some moments and falls into demos: press Start until MODE SELECT shows."""
    for _ in range(60):
        if at_mode_select():
            return
        drv.tap('Start', 1.4)
    raise SystemExit('MODE SELECT not reached')


for k in sys.argv[2:]:
    if k[0] == 'w' and k[1:].replace('.', '').isdigit():
        time.sleep(float(k[1:]))
    elif k == 'MODE':
        to_mode_select()
    elif k == 's':
        p = SHOTS / f'{name}_{len(shots):02d}.png'
        drv.call('take_screenshot', path=str(p)); shots.append(p)
    else:
        key, _, slot = k.partition('@')
        drv.tap(key, .5, int(slot) - 1 if slot else 0)
if shots and os.environ.get('SHEET'):
    W = int(os.environ.get('TILE', 256)); H = W * 3 // 4
    cols = min(len(shots), int(os.environ.get('COLS', 5))); rows = (len(shots) + cols - 1) // cols
    sheet = Image.new('RGB', (W * cols, H * rows))
    for i, p in enumerate(shots):
        with Image.open(p) as im:
            im = im.convert('RGB'); h = im.height          # the picture is the middle 4:3 band of a square shot
            im = im.crop((0, int(h * .23), im.width, int(h * .78)))
            sheet.paste(im.resize((W, H)), ((i % cols) * W, (i // cols) * H))
    sheet.save(os.environ['SHEET'])
print(name, len(shots))
