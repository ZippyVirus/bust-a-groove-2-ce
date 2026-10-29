"""Node types of Gas-O's stage model (ST_GAS child 5). His stage reads node 16's mesh pointer
(BAG1 nodes + 16*0x100 + 0xDC) and its +4 data as 16 SVECTORs (4 quads), so node 16 must be a
type-3 point list of 16 points; bag1conv copies type 3 unchanged."""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
b = f.kids((f.BAG1/'STAGEE/ST_GAS.DFS').read_bytes())[5]
n = struct.unpack_from('<i', b, 0)[0]
nodes = [struct.unpack_from('<4i', b, 4+16*i) for i in range(n)]
types = {}
def load(i, p):
    while i >= 0:
        t = struct.unpack_from('<i', b, p)[0]
        if t == 0: q = p+4
        elif t == 2: q = p+8
        elif t == 3: q = p+0xC+8*struct.unpack_from('<i', b, p+8)[0]
        elif t == 4:
            c1 = struct.unpack_from('<i', b, p+0x10)[0]; c2, c3 = struct.unpack_from('<hh', b, p+0x14)
            q = p+0x4C+8*(c1+c2+c3)
        elif t == 1: q = f.conv.bag1_mesh_end(b, p)
        types[i] = (t, p, q)
        p = q+40
        p = load(nodes[i][1], p); i = nodes[i][2]
    return p
r, p = 0, 4+16*n
while r >= 0:
    p = load(r, p); r = nodes[r][3]
if __name__ == '__main__':
    print('nodes', n)
    for i in range(n):
        t, p, q = types[i]
        extra = ''
        if t == 3:
            cnt = struct.unpack_from('<i', b, p+8)[0]
            pts = [struct.unpack_from('<4h', b, p+0xC+8*k) for k in range(cnt)]
            extra = f'count {cnt} first {pts[:4]}'
        print(i, 'type', t, 'bytes', q-p, extra)
    m = f.conv.convert(b)
    print('converted', len(m), 'parse', f.conv.M.parse_model(m)[2] == len(m))
