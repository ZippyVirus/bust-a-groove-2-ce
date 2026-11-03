"""bag2model.py: parse Bust a Groove 2 character/scene model blocks (layout taken from the game's own loader).

Layout (USA SLUS_011.59; loader 0x80022170 / 0x80022290 / 0x80021E24):
  u32 N                         node count
  N x {s32 a, b, c, d}          a=parent(+0x90) b=next sibling(+0x94) c=first child(+0x98) d=next root(+0x9C); -1 = none
  then per node, in load order (node, then subtree of b, then subtree of c):
     u32 type                   0 none | 1 full mesh | 2 reuse mesh of node[idx] | 3,4 small meshes
     type-specific data (type 0: nothing more; type 2: u32 idx, relative to this node: 80022304)
     40 bytes node transform    copied to node+0x00..0x27
"""
import struct, sys

# input record size of each of the 32 primitive lists (renderer strides 0x80036230..0x8003804C)
PRIM_SIZE = [8, 8, 16, 16, 20, 24, 12, 12, 24, 32, 16, 20, 20, 24, 16, 20,
             8, 8, 8, 8, 12, 16, 8, 8, 16, 20, 24, 32, 24, 32, 16, 20]


def s32(b, o): return struct.unpack_from('<i', b, o)[0]


def parse_mesh1(b, o):
    """Type-1 mesh starting at o (o points at the type word). Returns (mesh dict, end offset)."""
    nv, x98, ga, gb, nco, nci = struct.unpack_from('<6i', b, o + 0x94)
    counts = list(struct.unpack_from('<32h', b, o + 0xAC))
    m = {'type': 1, 'off': o, 'x98': x98, 'xec': s32(b, o + 0xEC),
         'bbox': [struct.unpack_from('<4h', b, o + 0xF0 + 8 * i) for i in range(6)]}
    p = o + 0x120
    m['verts'] = [struct.unpack_from('<3h', b, p + 8 * i) for i in range(nv)]; p += 8 * nv
    groups = []
    for _ in range(ga + gb):
        col = b[p:p + 4]; n = s32(b, p + 4); p += 8
        groups.append((col, [struct.unpack_from('<3h', b, p + 8 * i) for i in range(n)])); p += 8 * n
    m['ngroups'] = (ga, gb); m['normal_groups'] = groups
    m['copy_out'] = [struct.unpack_from('<I', b, p + 4 * i)[0] for i in range(nco)]; p += 4 * nco
    m['copy_in'] = [struct.unpack_from('<I', b, p + 4 * i)[0] for i in range(nci)]; p += 4 * nci
    prims = {}
    for k, n in enumerate(counts):
        if n:
            sz = PRIM_SIZE[k]
            prims[k] = [b[p + sz * i:p + sz * (i + 1)] for i in range(n)]
            p += sz * n
    m['prims'] = prims
    return m, p


def parse_model(b):
    n = s32(b, 0)
    nodes = [dict(zip('abcd', struct.unpack_from('<4i', b, 4 + 16 * i))) for i in range(n)]
    p = 4 + 16 * n
    order = []

    def load(i, p):
        while i >= 0:
            t = s32(b, p); nd = nodes[i]; nd['type'] = t; nd['mesh'] = None
            if t == 0:
                p += 4
            elif t == 2:
                nd['ref'] = s32(b, p + 4); p += 8
            elif t == 1:
                nd['mesh'], p = parse_mesh1(b, p)
            elif t == 3:
                cnt = s32(b, p + 8); nd['mesh'] = {'type': 3, 'off': p}; p = p + 0xC + 8 * cnt
            elif t == 4:
                c1 = s32(b, p + 0x10); c2, c3 = struct.unpack_from('<hh', b, p + 0x14)
                nd['mesh'] = {'type': 4, 'off': p}; p = p + 0x4C + 8 * (c1 + c2 + c3)
            else:
                raise ValueError(f'node {i}: unknown type {t} at {p:#x}')
            nd['xform'] = b[p:p + 40]; p += 40
            order.append(i)
            p = load(nd['b'], p)      # sibling subtree first (+0x94) ...
            i = nd['c']               # ... then child (+0x98), tail-iterated
        return p

    root = 0
    while root >= 0:                  # roots chained through d (+0x9C)
        p = load(root, p)
        root = nodes[root]['d']
    return nodes, order, p


if __name__ == '__main__':
    b = open(sys.argv[1], 'rb').read()
    nodes, order, end = parse_model(b)
    print(f'{len(nodes)} nodes, parsed to {end:#x} of {len(b):#x}')
