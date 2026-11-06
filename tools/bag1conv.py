"""bag1conv.py: convert Bust a Groove 1 (SCUS_942.63) model blocks to the Bust a Groove 2 layout.

BAG1's type-1 mesh fixup (SCUS_942.63 0x80029620) is BAG2's (SLUS_011.59 0x80021E24) with 24 primitive lists
instead of 32: list pointers +0x14..+0x73, counts (24 x s16) at +0x8C, data at +0xF0 (BAG2: +0x14..+0x93,
32 counts at +0xAC, data at +0x120). The 24 record sizes, the six header ints, the runtime word and the 6-SVECTOR
bounding box are the same, as are the node table, node types 0/2/3/4 and the 40-byte transform.
So a BAG2 mesh = BAG1[0:0x74] + 8 empty pointers + BAG1[0x74:0xBC] + 8 zero counts + BAG1[0xBC:].

Usage:
    python tools\bag1conv.py <BAG1 model block or DFS> <out file> [child]
        Input may be a raw model block or a DFS_ (child index, default 0). Writes the converted model block.
"""
import struct, sys, os, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('bag2model', os.path.join(HERE, 'bag2model.py'))
M = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(M)

BAG1_NK = 24
GROW = 0x30   # 8 pointers + 8 counts


def bag1_mesh_end(b, o):
    nv, x98, ga, gb, nco, nci = struct.unpack_from('<6i', b, o + 0x74)
    counts = struct.unpack_from(f'<{BAG1_NK}h', b, o + 0x8C)
    p = o + 0xF0 + 8 * nv
    for _ in range(ga + gb):
        p += 8 + 8 * struct.unpack_from('<i', b, p + 4)[0]
    p += 4 * (nco + nci)
    for k, n in enumerate(counts):
        p += M.PRIM_SIZE[k] * n
    return p


def expand_reused_meshes(model):
    """A BAG2 model block with every type-2 node (reuse the mesh of the node `idx` table entries after
    it: BAG2 80022304, BAG1 alike) turned into a type-1 node with its own copy of that mesh.

    For stage models. BAG2 draws a stage with 80029F04 -> 80029DBC, which only draws type 1 (80029E34);
    BAG1's stage path and BAG2's 8002A00C also take type 2. No native BAG2 stage has type-2 nodes, so
    the native path never needed them. Strike's stage is the first BAG1 one that does: 30 of its 44
    nodes, and without this they draw nothing (found 2026-11-02 against a BAG1 run).
    A mesh is position independent in the file (its pointers are offsets the loader's fixup adds to its
    own address), and its copy gets its own +0xEC and runtime lists from the loader."""
    n = struct.unpack_from('<i', model, 0)[0]
    nodes, _, _ = M.parse_model(model)
    links = [struct.unpack_from('<4i', model, 4 + 16 * i) for i in range(n)]
    out = bytearray(model[:4 + 16 * n])
    mesh = {}
    for i, nd in enumerate(nodes):
        if nd['type'] == 1:
            start = nd['mesh']['off']
            mesh[i] = model[start:M.parse_mesh1(model, start)[1]]
    p = 4 + 16 * n

    def load(i, p):
        while i >= 0:
            t = struct.unpack_from('<i', model, p)[0]
            if t == 0: q = p + 4; out.extend(model[p:q])
            elif t == 2:
                q = p + 8
                out.extend(mesh[i + struct.unpack_from('<i', model, p + 4)[0]])
            elif t == 1: q = M.parse_mesh1(model, p)[1]; out.extend(model[p:q])
            elif t == 3: q = p + 0xC + 8 * struct.unpack_from('<i', model, p + 8)[0]; out.extend(model[p:q])
            elif t == 4:
                c1 = struct.unpack_from('<i', model, p + 0x10)[0]; c2, c3 = struct.unpack_from('<hh', model, p + 0x14)
                q = p + 0x4C + 8 * (c1 + c2 + c3); out.extend(model[p:q])
            else:
                raise ValueError(f'node {i}: unknown type {t} at {p:#x}')
            out.extend(model[q:q + 40]); p = q + 40
            p = load(links[i][1], p)
            i = links[i][2]
        return p
    root = 0
    while root >= 0:
        p = load(root, p)
        root = links[root][3]
    assert p == len(model), (p, len(model))
    return bytes(out)


def convert(b):
    """BAG1 model block -> BAG2 model block (walks the node tree in load order, same as the game's loader)."""
    n = struct.unpack_from('<i', b, 0)[0]
    nodes = [struct.unpack_from('<4i', b, 4 + 16 * i) for i in range(n)]
    out = bytearray(b[:4 + 16 * n])
    p = 4 + 16 * n

    def load(i, p):
        while i >= 0:
            t = struct.unpack_from('<i', b, p)[0]
            if t == 0: q = p + 4; out.extend(b[p:q])
            elif t == 2: q = p + 8; out.extend(b[p:q])
            elif t == 3: q = p + 0xC + 8 * struct.unpack_from('<i', b, p + 8)[0]; out.extend(b[p:q])
            elif t == 4:
                c1 = struct.unpack_from('<i', b, p + 0x10)[0]; c2, c3 = struct.unpack_from('<hh', b, p + 0x14)
                q = p + 0x4C + 8 * (c1 + c2 + c3); out.extend(b[p:q])
            elif t == 1:
                q = bag1_mesh_end(b, p)
                out.extend(b[p:p + 0x74]); out.extend(bytes(32))
                out.extend(b[p + 0x74:p + 0xBC]); out.extend(bytes(16))
                out.extend(b[p + 0xBC:q])
            else:
                raise ValueError(f'node {i}: unknown type {t} at {p:#x}')
            out.extend(b[q:q + 40]); p = q + 40
            p = load(nodes[i][1], p)
            i = nodes[i][2]
        return p

    r = 0
    while r >= 0:
        p = load(r, p); r = nodes[r][3]
    if p != len(b):
        raise ValueError(f'BAG1 model parsed to {p:#x} of {len(b):#x}')
    return bytes(out)


def main():
    if len(sys.argv) < 3: print(__doc__); return
    b = open(sys.argv[1], 'rb').read()
    if b[:4] == b'DFS_':
        c = int(sys.argv[3]) if len(sys.argv) > 3 else 0
        o, s = struct.unpack_from('<II', b, 8 + 8 * c); b = b[o:o + s]
    out = convert(b)
    nodes, order, end = M.parse_model(out)
    assert end == len(out)
    open(sys.argv[2], 'wb').write(out)
    print(f'{len(b)} -> {len(out)} bytes, {len(nodes)} nodes; BAG2 parser consumed all of it')


if __name__ == '__main__':
    main()
