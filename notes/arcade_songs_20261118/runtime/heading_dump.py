"""Dump VRAM while the select is up and cut out the heading strip (4-bit, page 576,256, 208x40: 'Stage Select' rows
0..19, 'Character Select' rows 20..39) and its CLUT (512,483) as raw words (2026-11-19, the SOUNDTRACK heading). NEW
CE probe; writes heading_indices.npy (40x208 indices) and heading_clut.json beside this file."""
import json, sys
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME.parents[2] / 'tools'))
from duckstation_http import NativeMCP
import numpy as np

with NativeMCP('http://127.0.0.1:2491/mcp', timeout=120) as m:
    r = m.call('dump_vram', {'path': str(ME / 'vram_select.bin'), 'format': 'bin'})
    print(str(r)[:300])
raw = (ME / 'vram_select.bin').read_bytes()
print('dump bytes', len(raw))
vram = np.frombuffer(raw[:1024 * 512 * 2], '<u2').reshape(512, 1024)
words = vram[256:296, 576:576 + 52]
idx = np.zeros((40, 208), np.uint8)
for k in range(4):
    idx[:, k::4] = (words >> (4 * k)) & 15
np.save(ME / 'heading_indices.npy', idx)
clut = [int(w) for w in vram[483, 512:528]]
(ME / 'heading_clut.json').write_text(json.dumps(clut) + '\n')
print('clut', [hex(c) for c in clut])
for row in range(20):
    print(''.join(' ' if v == 0 else '%x' % v for v in idx[row, :110]))
