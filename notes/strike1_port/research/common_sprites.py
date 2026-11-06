"""Strike's stage particles (USA 801E1F5C, draw 801E2314..) use the BAG1 common sprite records 80058FF4
(record 0 tpage +0x16, record 3 CLUT +0xA4, +0x2C0 = 11 CLUT rows down), exactly as Gas-O's smoke
puffs, with a 16-entry UV table at 801E2A3C (D+0x1D0). Entries 0..8 equal Gas-O's 9 puffs; 9..15 are a
second row. This compares every one of the 16 rectangles between BAG1 G_COMM_E child 1 (the page) and
BAG2 row 8 child 1 (what g_HudSprites 80055FCC points at, Gas-O research/common_tims.py) and renders
both strips (particles_bag1.png / particles_bag2.png, CLUT row 11).
Run: python notes/strike1_port/research/common_sprites.py"""
import struct
import sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import numpy as np

UV = 0x801E2A3C


def tim_parts(t):
    flags = struct.unpack_from('<I', t, 4)[0]; o = 8; clut = None
    if flags & 8:
        n = struct.unpack_from('<I', t, o)[0]; clut = t[o:o+n]; o += n
    n = struct.unpack_from('<I', t, o)[0]
    return flags, clut, t[o:o+n]


def idx(p, rows=256):
    pix = np.frombuffer(p[12:12+128*rows], np.uint8)
    return np.stack([pix & 15, pix >> 4], 1).reshape(rows, 256)


def sprites():
    d = f.kids((f.BAG1/'STAGEE/ST_STRI.DFS').read_bytes())[0]
    body = d[12:]+bytes(8)                     # the last entry's top byte is the first bss byte (zero)
    out = []
    for k in range(16):
        e = UV+8*k-0x801E17B0
        out.append((body[e], body[e+2], *struct.unpack_from('<2h', body, e+4)))
    return out


def compare():
    g = f.kids((f.BAG1/'DFS1/G_COMM_E.DFS').read_bytes())
    b2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[8])
    a, b = idx(tim_parts(g[1])[2]), idx(tim_parts(b2[1])[2])
    c1, c2 = tim_parts(g[4])[1], tim_parts(b2[4])[1]
    clut_equal = c1[12+32*11:12+32*12] == c2[12+32*11:12+32*12]
    rows = [(k, s, int((a[s[1]:s[1]+s[3], s[0]:s[0]+s[2]] != b[s[1]:s[1]+s[3], s[0]:s[0]+s[2]]).sum()))
            for k, s in enumerate(sprites())]
    return clut_equal, rows, (g, b2)


def render(p, clut, path):
    from PIL import Image
    pix = idx(p, 64)
    pal = np.frombuffer(clut, '<u2')
    col = pal[pix].astype(np.uint32)
    rgb = np.stack([(col & 31) << 3, ((col >> 5) & 31) << 3, ((col >> 10) & 31) << 3], -1).astype(np.uint8)
    Image.fromarray(rgb).resize((1024, 256), Image.NEAREST).save(path)


if __name__ == '__main__':
    clut_equal, rows, (g, b2) = compare()
    print('CLUT row 11 equal', clut_equal)
    for k, s, n in rows:
        print('sprite', k, s, 'texels differ', n, 'of', s[2]*s[3])
    pal = lambda c: c[12+32*11:12+32*12]
    out = Path(__file__).parent
    render(tim_parts(g[1])[2], pal(tim_parts(g[4])[1]), out/'particles_bag1.png')
    render(tim_parts(b2[1])[2], pal(tim_parts(b2[4])[1]), out/'particles_bag2.png')
