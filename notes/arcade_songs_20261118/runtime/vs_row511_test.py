"""Does the VERSUS stage select read VRAM row 511, x 544..752 (the SOUNDTRACK Korean title block's last row)? NEW CE probe
(2026-11-19): with the stage select up (stage_shot.py ran), screenshot, zero that row, wait a few frames, screenshot,
and compare the two; then step the stage ring once (preview upload) and compare again. Writes vs_row511_test.json."""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import numpy as np
from PIL import Image
import arcade_rt as A

def grab(name):
    p = ME / 'shots' / f'{name}.png'
    p.unlink(missing_ok=True)
    A.shot(name, ME / 'shots')
    for _ in range(30):
        if p.exists() and p.stat().st_size:
            break
        time.sleep(.1)
    time.sleep(.3)
    return np.asarray(Image.open(p).convert('RGB')).astype(int)

A.drv.call('pause') if False else None
before = grab('row511_before')
zero = ME / 'row511_zero.raw'
zero.write_bytes(bytes(418))
A.call('write_vram_region', x=544, y=511, width=209, height=1, input_path=str(zero), format='raw')
time.sleep(1.0)
after = grab('row511_after')
diff = np.abs(before - after).sum(axis=2) > 30
out = dict(changed_pixels_after_zero=int(diff.sum()))
ys, xs = np.nonzero(diff)
if len(ys):
    out['changed_box'] = [int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())]
print(json.dumps(out))
(ME / 'vs_row511_test.json').write_text(json.dumps(out, indent=1) + '\n')
