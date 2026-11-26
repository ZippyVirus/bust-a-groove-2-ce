"""BAG1 per-id table values for Columbo (BAG1 id 12) next to Shorty (5) and Burger Dog (13). Read-only on extracted/."""
import struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
U = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()
J = (ROOT/'extracted/BAG1_JPN/SLPS_012.32').read_bytes()
def w(m, a, f='<I'):
    return struct.unpack_from(f, m, a-0x80010000+0x800)[0]
def row(name, base, size, f, ids=(5, 12, 13)):
    print(f'{name:22s}', ' '.join(f'{i}:{w(U, base+size*i, f):#x}' for i in ids))
row('actor scale 800558FC', 0x800558FC, 1, '<B')
row('winner voice 80054E3C', 0x80054E3C, 2, '<H')
row('victim 80054E78', 0x80054E78, 2, '<BB'[:2] if False else '<H')
row('name calls 80059B78', 0x80059B78, 4, '<I')
for nm, a in (('node map 80057EC4', 0x80057EC4), ('hand 800593B4', 0x800593B4), ('attack 80059424', 0x80059424),
              ('frame 80055924', 0x80055924), ('init 80057F34', 0x80057F34)):
    row(nm, a, 4, '<I')
for i in (5, 12, 13):
    print('file', i, w(U, 0x800594B8+4*i), )
