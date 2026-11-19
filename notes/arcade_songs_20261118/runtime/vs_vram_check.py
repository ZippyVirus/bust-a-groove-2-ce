"""Is every VRAM rectangle the SOUNDTRACK preloader writes free on the VERSUS stage select? (2026-11-19, before letting
the preloader run in VS.) NEW CE probe: Debug Stage Select (VS presentation, both dancers' portraits uploaded) on the
given build, then a raw VRAM dump; prints, per target rectangle, how many words are non-zero. Writes vs_vram_check.json.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python vs_vram_check.py
"""
import json, subprocess, sys
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import numpy as np

subprocess.run([sys.executable, str(ME / 'stage_shot.py')], check=True)
import arcade_rt as A
A.call('dump_vram', path=str(ME / 'vram_vs.bin'), format='bin')
vram = np.frombuffer((ME / 'vram_vs.bin').read_bytes()[:1024 * 512 * 2], '<u2').reshape(512, 1024)
import select_soundtrack as SS
rects = {'band_a': (0, 240, 512, 16), 'band_b': (32, 496, 480, 16)}
_, uploads, _ = SS.art_layout()
for k, (r, _) in enumerate(uploads):
    rects[f'art{k}'] = tuple(r)
out = {}
for name, (x, y, w, h) in rects.items():
    block = vram[y:y + h, x:x + w]
    out[name] = dict(rect=[x, y, w, h], nonzero_words=int((block != 0).sum()), words=int(block.size))
    print(name, out[name])
(ME / 'vs_vram_check.json').write_text(json.dumps(out, indent=1) + '\n')
