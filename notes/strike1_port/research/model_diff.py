"""Compare BAG1 Strike's JP and USA models node by node (P_STRIA2 / P_STRIA4 child 0) and the TIM children."""
import struct, sys, hashlib
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import bag1conv
from extract import kids

def nodes_of(b):
    n = struct.unpack_from('<i', b, 0)[0]
    table = [struct.unpack_from('<4i', b, 4 + 16 * i) for i in range(n)]
    out = {}
    p = 4 + 16 * n
    def load(i, p):
        while i >= 0:
            t = struct.unpack_from('<i', b, p)[0]
            if t == 0: q = p + 4
            elif t == 2: q = p + 8
            elif t == 3: q = p + 0xC + 8 * struct.unpack_from('<i', b, p + 8)[0]
            elif t == 4:
                c1 = struct.unpack_from('<i', b, p + 0x10)[0]; c2, c3 = struct.unpack_from('<hh', b, p + 0x14)
                q = p + 0x4C + 8 * (c1 + c2 + c3)
            elif t == 1: q = bag1conv.bag1_mesh_end(b, p)
            out[i] = (t, b[p:q], b[q:q + 40], table[i])
            p = q + 40
            p = load(table[i][1], p)
            i = table[i][2]
        return p
    r = 0
    while r >= 0:
        p = load(r, p); r = table[r][3]
    assert p == len(b), (p, len(b))
    return out

def mesh_info(blob):
    nv, x98, ga, gb, nco, nci = struct.unpack_from('<6i', blob, 0x74)
    counts = struct.unpack_from('<24h', blob, 0x8C)
    return f'nv={nv} ga={ga} gb={gb} nco={nco} nci={nci} prims={[ (k,c) for k,c in enumerate(counts) if c]}'

if __name__ == '__main__':
    for fa, fb, label in (('PLAYER2/P_STRIA2.DFS', 'PLAYER2/P_STRIA2.DFS', 'model A2'),
                          ('PLAYER4/P_STRIA4.DFS', 'PLAYER4/P_STRIA4.DFS', 'model A4')):
        jp = kids((ROOT / 'extracted/BAG1_JPN' / fa).read_bytes())
        us = kids((ROOT / 'extracted/BAG1_USA' / fb).read_bytes())
        print(label, 'children', [len(c) for c in jp], [len(c) for c in us],
              ['same' if a == b else 'DIFF' for a, b in zip(jp, us)])
        nj, nu = nodes_of(jp[0]), nodes_of(us[0])
        print('  nodes', len(nj), len(nu))
        for i in sorted(set(nj) | set(nu)):
            a, b = nj.get(i), nu.get(i)
            if a is None or b is None:
                print('  node', i, 'only in', 'JP' if a else 'US'); continue
            diffs = []
            if a[0] != b[0]: diffs.append(f'type {a[0]} vs {b[0]}')
            if a[1] != b[1]: diffs.append(f'body {len(a[1])} vs {len(b[1])}')
            if a[2] != b[2]: diffs.append('transform')
            if a[3] != b[3]: diffs.append(f'table {a[3]} vs {b[3]}')
            if diffs:
                print(f'  node {i:2d} type {a[0]} tbl {a[3]}:', '; '.join(diffs))
                if a[0] == 1:
                    print('     JP', mesh_info(a[1])); print('     US', mesh_info(b[1]))
                if a[2] != b[2]:
                    print('     JP xf', struct.unpack('<10i', a[2])); print('     US xf', struct.unpack('<10i', b[2]))
        if label == 'model A2':
            for i in sorted(nj):
                t, body, xf, tbl = nj[i]
                print(f'   node {i:2d} t{t} tbl{tbl} len {len(body)}', mesh_info(body) if t == 1 else '', struct.unpack('<10i', xf))
