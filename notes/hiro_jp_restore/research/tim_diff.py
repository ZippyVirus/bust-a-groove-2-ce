"""TIMs present in JPN BUST2 with no byte-identical copy in USA; grouped with USA TIMs of the same shape."""
import hashlib, struct, sys, collections
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
def leaves(data):
    toc = H.table(data); out = []
    for i in range(len(toc)):
        for off, leaf in H.walk(H.entry(data, toc, i), toc[i][0]):
            if leaf[:4] == b'\x10\0\0\0' and len(leaf) > 32:
                try: start, stride, h = H.tim_pixels(leaf)
                except Exception: continue
                flags = struct.unpack_from('<I', leaf, 4)[0]
                pos = 8 + (struct.unpack_from('<I', leaf, 8)[0] if flags & 8 else 0)
                x, y, w, hh = struct.unpack_from('<4H', leaf, pos+4)
                out.append((i, off, flags, x, y, w, hh, leaf))
    return out
U, J = leaves(us), leaves(jp)
uh = {hashlib.md5(l[-1]).hexdigest() for l in U}
print(len(U), len(J))
seen = set()
for l in J:
    h = hashlib.md5(l[-1]).hexdigest()
    if h in uh or h in seen: continue
    seen.add(h)
    i, off, flags, x, y, w, hh, leaf = l
    same = [u for u in U if u[2:7] == l[2:7]]
    print(f'JP entry {i} flags {flags} vram ({x},{y}) {w}x{hh} size {len(leaf)} USA same-shape entries {[u[0] for u in same][:6]}')
