"""Which BAG2 TIMs equal BAG1's common TIMs (G_COMM_E children 1..6 = kyotu00/10/20/12/13/controll,
the records at BAG1 80058FF4 that Gas-O's stage particles draw with: record 0 tpage, record 3 CLUT)."""
import sys, struct, hashlib
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
g = f.kids((f.BAG1/'DFS1/G_COMM_E.DFS').read_bytes())
def tim_parts(t):
    flags = struct.unpack_from('<I', t, 4)[0]; o = 8; clut = None
    if flags & 8:
        n = struct.unpack_from('<I', t, o)[0]; clut = t[o:o+n]; o += n
    n = struct.unpack_from('<I', t, o)[0]
    return flags, clut, t[o:o+n]
want = {i: tim_parts(g[i]) for i in range(1, 7)}
for i, (fl, c, p) in want.items():
    x, y, w, h = struct.unpack_from('<4H', p, 4)
    cx = struct.unpack_from('<4H', c, 4) if c else None
    print('BAG1 child', i, 'flags', fl, 'pix at', (x, y, w, h), 'clut at', cx)
game = f.kids(f.BAG2_BIN.read_bytes())
def walk(b, path):
    if b[:4] == b'\x10\0\0\0':
        yield path, b; return
    try:
        k = f.kids(b)
    except Exception:
        return
    if not (0 < len(k) < 400) or sum(map(len, k)) > len(b): return
    for i, c in enumerate(k):
        if len(c) >= 8: yield from walk(c, path+[i])
for r, row in enumerate(game):
    for path, t in walk(row, [r]):
        try: fl, c, p = tim_parts(t)
        except Exception: continue
        for i, (wf, wc, wp) in want.items():
            if (len(wp) > 16 and p[12:] == wp[12:]) or (c and wc and c[12:] == wc[12:]):
                print('match child', i, 'BAG2', path, 'pix' if p[12:] == wp[12:] else '', 'clut' if c and wc and c[12:] == wc[12:] else '',
                      'pos', struct.unpack_from('<4H', p, 4), struct.unpack_from('<4H', c, 4) if c else None)

# The particle strip Gas-O's stage draws (UV table 801E545C: u 0..232, v 0..2, up to 40x29) on the
# record-0 page, CLUT = record-3 CLUT + 0x2C0 (11 rows down). Compare with BAG2 row 8 (same layout).
b2 = f.kids(game[8])
for i in (1, 4):
    fl, c1, p1 = want[i]; _, c2, p2 = tim_parts(b2[i])
    print('child', i, 'clut equal', c1 == c2, 'pixels equal', p1 == p2)
fl, c1, p1 = want[1]; _, c2, p2 = tim_parts(b2[1])
rows = lambda p, lo, hi: p[12+128*lo:12+128*hi]      # 64 halfwords = 128 bytes per row
print('page rows 0..32 equal', rows(p1, 0, 32) == rows(p2, 0, 32))
c1 = want[4][1]; c2 = tim_parts(b2[4])[1]
print('CLUT row 11 equal', c1[12+32*11:12+32*12] == c2[12+32*11:12+32*12])
diff = [r for r in range(256) if rows(p1, r, r+1) != rows(p2, r, r+1)]
print('differing page rows', diff[:8], '...', len(diff))

def render(p, clut, path):
    import numpy as np
    from PIL import Image
    pix = np.frombuffer(p[12:12+128*40], np.uint8)
    idx = np.stack([pix & 15, pix >> 4], 1).reshape(40, 256)
    pal = np.frombuffer(clut, '<u2')
    col = pal[idx].astype(np.uint32)
    rgb = np.stack([(col & 31) << 3, ((col >> 5) & 31) << 3, ((col >> 10) & 31) << 3], -1).astype(np.uint8)
    Image.fromarray(rgb).resize((1024, 160), Image.NEAREST).save(path)
c1 = want[4][1]; c2 = tim_parts(b2[4])[1]
pal = lambda c: c[12+32*11:12+32*12]
out = Path(__file__).parent
render(want[1][2], pal(c1), out/'particles_bag1.png')
render(tim_parts(b2[1])[2], pal(c2), out/'particles_bag2.png')

import numpy as np
def idx(p):
    pix = np.frombuffer(p[12:12+128*256], np.uint8)
    return np.stack([pix & 15, pix >> 4], 1).reshape(256, 256)
a, b = idx(want[1][2]), idx(tim_parts(b2[1])[2])
dbi = f.kids((f.BAG1/'STAGEE/ST_GAS.DFS').read_bytes())[0][12:]
for k in range(9):
    e = 0x801E545C + 8*k - 0x801E17B0
    u, v = dbi[e], dbi[e+2]; w, h = struct.unpack_from('<2h', dbi, e+4)
    print('sprite', k, (u, v, w, h), 'texels differ', int((a[v:v+h, u:u+w] != b[v:v+h, u:u+w]).sum()))
