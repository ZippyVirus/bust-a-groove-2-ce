"""Review-only resampling of supplied artwork. Does not touch build inputs."""
from pathlib import Path
import json
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parent
HQ = Image.open(ROOT / 'inputs/iconshires.png').convert('RGBA')
BASE = Image.open(ROOT / 'inputs/NEO_SpriteSheet.png').convert('RGBA')
BG = np.array([247, 247, 255], dtype=float)
INK = np.array([140, 140, 140], dtype=float)
XS = [0, 44, 89, 134]
MAPPING = {8: 17, 12: 18, 19: 16, 20: 15, 23: 20}
REFERENCES = {5: 23, 13: 24, 6: 25, 10: 26, 16: 27}
BLANK = BASE.crop((44, 168, 89, 196))
WHITE = np.all(np.array(BLANK)[:, :, :3] == BG, axis=2)
PALETTE = np.unique(np.array(BASE).reshape(-1, 4), axis=0)
# Limit artwork to the existing white and gray antialias ramp. Shadow stays intact.
RAMP = PALETTE[(PALETTE[:, 3] == 255) & (PALETTE[:, 0] >= 140)]

def box(n):
    col, row = divmod(n - 1, 7)
    x, y = XS[col], row * 28
    return x, y, x + 45, y + 28

def source_mask(n):
    col, row = divmod(n - 1, 4)
    x, y = 35 + col * 130, 39 + row * 130
    rgb = np.array(HQ.crop((x, y, x + 108, y + 108)))[:, :, :3].astype(float)
    coverage = np.clip(np.mean((BG - rgb) / (BG - [198, 198, 204]), axis=2), 0, 1)
    return Image.fromarray(np.round(coverage * 255).astype('uint8'))

def tile(n, size=(40, 24), filt=Image.Resampling.LANCZOS, offset=(0, 0)):
    coverage = source_mask(n).resize(size, filt)
    canvas = Image.new('L', (45, 28))
    canvas.paste(coverage, offset)
    a = np.array(canvas).astype(float) / 255
    rgb = BG[None, None, :] * (1-a[:, :, None]) + INK[None, None, :] * a[:, :, None]
    distances = np.sum((rgb[:, :, None, :] - RAMP[None, None, :, :3].astype(float))**2, axis=3)
    quantized = RAMP[np.argmin(distances, axis=2)]
    out = np.array(BLANK).copy()
    out[WHITE] = quantized[WHITE]
    return Image.fromarray(out)

def main():
    # Compare all five matching symbols to select one common resize geometry.
    scores = []
    ref = {s: np.array(BASE.crop(box(d))).astype(float) for s, d in REFERENCES.items()}
    for width in range(38, 43):
        for height in range(23, 26):
            for dx in range(-1, 2):
                for dy in range(-1, 2):
                    for filt in (Image.Resampling.BOX, Image.Resampling.BICUBIC, Image.Resampling.LANCZOS):
                        loss = np.mean([np.mean((np.array(tile(s, (width, height), filt, (dx, dy))).astype(float)[WHITE, :3] - ref[s][WHITE, :3])**2) for s in REFERENCES])
                        scores.append((float(loss), width, height, dx, dy, int(filt)))
    scores.sort()
    loss, w, h, dx, dy, filt = scores[0]
    output = BASE.copy()
    for s, d in MAPPING.items():
        output.paste(tile(s, (w, h), filt, (dx, dy)), box(d)[:2])
    output.save(ROOT / 'BAG2_Icons_Updated.png')
    output.resize((712, 896), Image.Resampling.NEAREST).save(ROOT / 'BAG2_Icons_Updated_Preview.png')
    before, after = np.array(BASE), np.array(output)
    allowed = np.zeros(before.shape[:2], dtype=bool)
    for d in MAPPING.values():
        x0, y0, x1, y1 = box(d)
        allowed[y0:y1, x0:x1] = True
    assert np.array_equal(before[~allowed], after[~allowed])
    assert output.size == BASE.size
    assert all(tuple(c) in set(map(tuple, PALETTE)) for c in np.unique(after.reshape(-1, 4), axis=0))
    report = dict(mapping=MAPPING, references=REFERENCES, source_index_rows=4,
                  destination_index_rows=7, size=output.size,
                  common_resize=[w,h], offset=[dx,dy], filter=Image.Resampling(filt).name,
                  reference_mse=loss, changed_pixels=int(np.any(before!=after,axis=2).sum()),
                  other_pixels_unchanged=True, original_palette_preserved=True,
                  implemented=False)
    (ROOT / 'review.json').write_text(json.dumps(report, indent=2))
    print(json.dumps(report, indent=2))

if __name__ == '__main__':
    main()
