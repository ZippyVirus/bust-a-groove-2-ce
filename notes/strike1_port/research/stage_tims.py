"""VRAM placement of BAG1 Strike's stage TIMs (ST_STRI children 2..4, identical in JP and USA) next to the runtime-tested ported
stages (Gas-O ST_GAS 2..4, Pinky ST_PINK 2..3, Hamm ST_HAM 2..11) and BAG2's native stage-0 TIMs (row
234, the host stage whose texture slots added stages replace). Prints pixel/CLUT rectangles, flags, and
overlaps between his rectangles and the native ones. Run: python notes/strike1_port/research/stage_tims.py"""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f


def tim(t):
    flags = struct.unpack_from('<I', t, 4)[0]; o = 8; clut = None
    if flags & 8:
        n, x, y, w, h = struct.unpack_from('<I4H', t, o); clut = (x, y, w, h); o += n
    n, x, y, w, h = struct.unpack_from('<I4H', t, o)
    bpp = {0: 4, 1: 8, 2: 16, 3: 24}[flags & 3]
    return flags, clut, (x, y, w, h), bpp


def rects(kids):
    out = []
    for i, t in enumerate(kids):
        if len(t) > 8 and t[:4] == b'\x10\0\0\0':
            out.append((i, *tim(t)))
    return out


def overlap(a, b):
    ax, ay, aw, ah = a; bx, by, bw, bh = b
    return ax < bx+bw and bx < ax+aw and ay < by+bh and by < ay+ah


if __name__ == '__main__':
    his = rects(f.kids((f.BAG1/'STAGEE/ST_STRI.DFS').read_bytes()))
    for name, kids in (('BAG1 Strike ST_STRI', None), ('BAG1 Heat ST_HEAT', 'STAGEE/ST_HEAT.DFS'), ('Gas-O ST_GAS', 'STAGEE/ST_GAS.DFS'),
                       ('Pinky ST_PINK', 'STAGEE/ST_PINK.DFS'), ('Hamm ST_HAM', 'STAGEE/ST_HAM.DFS')):
        rs = his if kids is None else rects(f.kids((f.BAG1/kids).read_bytes()))
        print(name)
        for i, fl, clut, pix, bpp in rs:
            print(f'  child {i}: flags {fl} {bpp}bpp pixels(x,y,w16,h) {pix} clut {clut}')
    native = rects(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234]))
    print('BAG2 row 234 (native host stage 0)')
    for i, fl, clut, pix, bpp in native:
        print(f'  child {i}: flags {fl} {bpp}bpp pixels {pix} clut {clut}')
    print('overlaps of his rectangles with the native stage-0 ones (same VRAM the host stage owns):')
    for i, _, clut, pix, _ in his:
        hits = [j for j, _, c2, p2, _ in native if overlap(pix, p2) or (clut and c2 and overlap(clut, c2))]
        print(f'  child {i}: native children {hits}')
