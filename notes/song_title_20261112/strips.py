"""Research: render every BGM TEST strip (Options pack entry 11, children 13..) of the USA and JP discs
into one sheet, ink black on white, with child numbers (notes/song_title_20261112/strips_<region>.png)."""
import sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import song_title as S

for region in ('USA', 'JPN'):
    kids = S.kids(S.kids((ROOT/'extracted'/region/'BUST2.BIN').read_bytes())[S.OPTIONS_ENTRY])
    rows = []
    for i, k in enumerate(kids):
        try:
            px, cl = S.tim(k)
        except Exception:
            continue
        if px.shape == (20, 192):
            rows.append((i, px))
    sheet = Image.new('L', (40 + 192 * 3, 24 * 3 * len(rows) + 4), 255)
    d = ImageDraw.Draw(sheet)
    for n, (i, px) in enumerate(rows):
        img = Image.fromarray((px * 17).astype(np.uint8)).resize((192 * 3, 60), Image.NEAREST)
        sheet.paste(img, (40, n * 72 + 4)); d.text((2, n * 72 + 30), str(i), fill=0)
    sheet.save(Path(__file__).parent/f'strips_{region}.png')
    print(region, [i for i, _ in rows], 'kids', len(kids))
