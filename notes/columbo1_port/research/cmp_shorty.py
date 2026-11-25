"""Match BAG1 Columbo's overlay routines against BAG1 Shorty's (USA P1) by masked instruction words."""
import struct, re
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o+s] for o, s in (struct.unpack_from('<II', b, 8+8*i) for i in range(n))]
def body(stem):
    f = kids((ROOT/f'extracted/BAG1_USA/PLAYER1E/P_{stem}A1.DFS').read_bytes())[3]
    return f[12:12+struct.unpack_from('<I', f, 4)[0]]
def funcs(B, base):
    # split at jr ra + delay slot
    out = []; start = 4
    for o in range(4, len(B)-4, 4):
        if struct.unpack_from('<I', B, o)[0] == 0x03E00008:
            out.append((base+start, B[start:o+8])); start = o+8
    return out
def mask(w):
    op = w >> 26
    if op in (2, 3): return w & 0xFC000000
    if op in (0x0F, 0x09, 0x23, 0x2B, 0x21, 0x25, 0x20, 0x24, 0x29, 0x28, 0x0D): return w & 0xFFFF0000
    if op in (4, 5, 1, 6, 7): return w & 0xFFFF0000
    return w
def sig(b): return [mask(struct.unpack_from('<I', b, i)[0]) for i in range(0, len(b), 4)]
P = funcs(body('PET_'), 0x801DA778); S = funcs(body('SYOW'), 0x801DA778)
import difflib
for a, b in P:
    best = max(((difflib.SequenceMatcher(None, sig(b), sig(c)).ratio(), sa, len(c)) for sa, c in S))
    print('%08X %5d B  best Shorty %08X %5d B  ratio %.2f' % (a, len(b), best[1], best[2], best[0]))
