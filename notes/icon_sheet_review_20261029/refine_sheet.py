"""Palette-locked, centered, heavier sprite resampling for review only."""
from pathlib import Path
import json
import numpy as np
from PIL import Image, ImageFilter
from prepare_sheet import HQ, BASE, ROOT, BG, MAPPING, box, source_mask, BLANK, WHITE

PALETTE = np.unique(np.array(Image.open(ROOT / 'palette_input/palette.png').convert('RGBA')).reshape(-1, 4), axis=0)
RAMP = PALETTE[(PALETTE[:, 3] == 255) & (PALETTE[:, 0] >= 140)]
INK = np.array([140, 140, 140], dtype=float)

def refined_tile(n, radius=1, gamma=0.8):
    # Thicken in the high-resolution source before reducing it. This retains
    # connected strokes instead of growing already blurred output pixels.
    col, row = divmod(n - 1, 4)
    x, y = 35 + col * 130, 39 + row * 130
    src = np.array(HQ.crop((x, y, x + 108, y + 108))).astype(float)
    raw = np.array(source_mask(n)).copy()
    # The blue canvas visible around rounded panel corners is not icon ink.
    raw[np.abs(src[:, :, 0] - src[:, :, 1]) > 3] = 0
    blank_panel = np.array(HQ.crop((35, 429, 143, 537)))[:, :, :3].astype(float)
    # The HQ drop shadow shares the icon's gray. Use the empty panel as a
    # spatial mask so its exposed rounded corners never become glyph pixels.
    raw[np.max(np.abs(blank_panel - BG), axis=2) > 2] = 0
    mask = Image.fromarray(raw)
    if radius:
        mask = mask.filter(ImageFilter.MaxFilter(radius * 2 + 1))
    small = mask.resize((40, 24), Image.Resampling.LANCZOS)
    aa = np.array(small).astype(float) / 255
    aa[aa < 0.10] = 0
    aa = np.power(aa, gamma)
    aa[aa >= 0.87] = 1
    mask = Image.fromarray(np.round(aa * 255).astype('uint8'))
    bbox = mask.getbbox()
    glyph = mask.crop(bbox)
    if glyph.width > 36 or glyph.height > 22:
        factor = min(36/glyph.width, 22/glyph.height)
        glyph = glyph.resize((round(glyph.width * factor), round(glyph.height * factor)), Image.Resampling.LANCZOS)
    canvas = Image.new('L', (45, 28))
    # The rounded white face is 40x24. The remaining pixels are its drop shadow.
    canvas.paste(glyph, ((40-glyph.width)//2, (24-glyph.height)//2))
    a = np.array(canvas).astype(float) / 255
    rgb = BG[None, None, :] * (1-a[:, :, None]) + INK[None, None, :] * a[:, :, None]
    distances = np.sum((rgb[:, :, None, :] - RAMP[None, None, :, :3].astype(float))**2, axis=3)
    out = np.array(BLANK).copy()
    out[WHITE] = RAMP[np.argmin(distances, axis=2)][WHITE]
    return Image.fromarray(out)

def make(radius=1, gamma=0.8):
    output = BASE.copy()
    metrics = {}
    for s, d in MAPPING.items():
        tile = refined_tile(s, radius, gamma)
        output.paste(tile, box(d)[:2])
        arr = np.array(tile)
        glyph = WHITE & np.any(arr[:, :, :3] != BG, axis=2)
        ys, xs = np.where(glyph)
        bbox = [int(xs.min()), int(ys.min()), int(xs.max()+1), int(ys.max()+1)]
        metrics[str(d)] = dict(bbox=bbox, center=[(bbox[0]+bbox[2]-1)/2, (bbox[1]+bbox[3]-1)/2],
            darkest_pixels=int((np.all(arr[:, :, :3] == INK, axis=2) & WHITE).sum()))
    return output, metrics

def main():
    output, metrics = make()
    output.save(ROOT / 'BAG2_Icons_Updated.png')
    output.resize((712, 896), Image.Resampling.NEAREST).save(ROOT / 'BAG2_Icons_Updated_Preview.png')
    before, after = np.array(BASE), np.array(output)
    allowed = np.zeros(before.shape[:2], dtype=bool)
    for d in MAPPING.values():
        x0, y0, x1, y1 = box(d)
        allowed[y0:y1, x0:x1] = True
    assert np.array_equal(before[~allowed], after[~allowed])
    assert all(tuple(c) in set(map(tuple, PALETTE)) for c in np.unique(after.reshape(-1, 4), axis=0))
    for m in metrics.values():
        assert abs(m['center'][0] - 19.5) <= .5
        assert abs(m['center'][1] - 11.5) <= .5
    report = dict(mapping=MAPPING, supplied_palette=PALETTE.tolist(),
        exact_palette_only=True, unchanged_other_pixels=True, implemented=False,
        sheet_size=output.size, icon_metrics=metrics,
        source_stroke_expansion_pixels_per_side=1, edge_gamma=.8,
        style_reference_icons=[23,24,25,26,27])
    (ROOT / 'review_v2.json').write_text(json.dumps(report, indent=2))
    print(json.dumps(report, indent=2))

if __name__ == '__main__':
    main()
