"""BAG1 Strike's model TIMs (P_STRIA1 children 4/5), JP vs USA: headers and the differing pixel area."""
import struct, sys
from pathlib import Path
import numpy as np
ROOT = Path(__file__).resolve().parents[3]
from extract import kids

def tim(b):
    magic, flags = struct.unpack_from('<II', b, 0)
    bpp = flags & 3
    p = 8
    out = {'bpp': [4, 8, 16, 24][bpp]}
    if flags & 8:
        n, x, y, w, h = struct.unpack_from('<I4H', b, p)
        out['clut'] = (x, y, w, h)
        out['clut_data'] = np.frombuffer(b, '<u2', w * h, p + 12).reshape(h, w)
        p += n
    n, x, y, w, h = struct.unpack_from('<I4H', b, p)
    out['img'] = (x, y, w, h)
    raw = np.frombuffer(b, np.uint8, w * h * 2, p + 12).reshape(h, w * 2)
    if out['bpp'] == 4:
        px = np.zeros((h, w * 4), np.uint8); px[:, 0::2] = raw & 15; px[:, 1::2] = raw >> 4
    elif out['bpp'] == 8:
        px = raw
    else:
        px = raw
    out['px'] = px
    return out

for child in (4, 5):
    j = tim(kids((ROOT / 'extracted/BAG1_JPN/PLAYER1/P_STRIA1.DFS').read_bytes())[child])
    u = tim(kids((ROOT / 'extracted/BAG1_USA/PLAYER1E/P_STRIA1.DFS').read_bytes())[child])
    print('child', child, 'JP', j['bpp'], j.get('clut'), j['img'], '| US', u['bpp'], u.get('clut'), u['img'])
    if j['px'].shape == u['px'].shape:
        d = np.argwhere(j['px'] != u['px'])
        if len(d):
            print('   pixels differ: v', d[:, 0].min(), d[:, 0].max(), 'u', d[:, 1].min(), d[:, 1].max(), 'count', len(d))
        else:
            print('   pixels identical')
    if 'clut' in j and 'clut' in u:
        cj, cu = j['clut_data'], u['clut_data']
        if cj.shape == cu.shape:
            rows = [r for r in range(cj.shape[0]) if (cj[r] != cu[r]).any()]
            print('   clut rows differing', rows)
        else:
            print('   clut shapes', cj.shape, cu.shape)
