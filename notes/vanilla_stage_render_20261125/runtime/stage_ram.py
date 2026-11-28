"""Offline readers for a 2 MB RAM dump of the retail game (stage record, objects, nodes, meshes, ordering table)."""
import struct

S16 = lambda v: ((v & 0xFFFF) ^ 0x8000) - 0x8000
SO_ADDR = 0x8008A2C8                 # g_StageObject; trace scripts set the CE address (8008B768) on CE images


class Ram:
    def __init__(self, data):
        self.d = data

    def u8(self, a):  return self.d[a & 0x1FFFFF]
    def s8(self, a):  return struct.unpack_from('<b', self.d, a & 0x1FFFFF)[0]
    def u16(self, a): return struct.unpack_from('<H', self.d, a & 0x1FFFFF)[0]
    def s16(self, a): return struct.unpack_from('<h', self.d, a & 0x1FFFFF)[0]
    def u32(self, a): return struct.unpack_from('<I', self.d, a & 0x1FFFFF)[0]
    def s32(self, a): return struct.unpack_from('<i', self.d, a & 0x1FFFFF)[0]
    def matrix(self, a):
        return [[self.s16(a + 6 * i + 2 * j) for j in range(3)] for i in range(3)], [self.s32(a + 0x14 + 4 * k) for k in range(3)]


def stage_objects(ram):
    """Root objects of *g_StageObject in list order: index, root address, node list (preorder), origin."""
    st = ram.u32(SO_ADDR)
    out = []
    obj, i, base = ram.u32(st + 0x20), 0, 0
    mats = ram.u32(st + 0x28)
    while obj and i < 0x60:
        nodes = []

        def walk(n):
            if not n or len(nodes) > 500:
                return
            nodes.append(n)
            walk(ram.u32(n + 0x94)); walk(ram.u32(n + 0x98))
        walk(obj)
        rot, t = ram.matrix(mats + i * 0x20)
        out.append(dict(index=i, root=obj, nodes=nodes, node_base=base,
                        nodes_per=ram.u8(ram.u32(st + 0x08) + i), origin=[S16(v) for v in t],
                        origin_full=t))
        base += ram.u8(ram.u32(st + 0x08) + i)
        obj = ram.u32(obj + 0x9C); i += 1
    return st, out


def mesh_info(ram, node):
    if ram.u32(node + 0xA0) != 1:
        return None
    m = ram.u32(node + 0x8C)
    counts = [ram.s16(m + 0xAC + 2 * k) for k in range(32)]
    return dict(mesh=m, nverts=ram.s32(m + 0x94), counts={k: c for k, c in enumerate(counts) if c},
                box_min=[ram.s16(m + 0xF0 + 2 * k) for k in range(3)], box_max=[ram.s16(m + 0xF8 + 2 * k) for k in range(3)],
                packets=[ram.u32(node + 0xA8), ram.u32(node + 0xAC)])


PACKET_WORDS = {0: 5, 1: 6, 2: 8, 3: 10, 4: 10, 5: 13, 6: 7, 7: 9}     # not used for the walk (tag gives length)


def s11(v):
    v &= 0x7FF
    return v - 0x800 if v & 0x400 else v


def polys_in_packet(ram, a):
    """GPU polygons in one OT packet: list of (code, [(x, y)...])."""
    t = ram.u32(a); n = t >> 24
    words = [ram.u32(a + 4 + 4 * i) for i in range(n)]
    i, out = 0, []
    while i < n:
        c = words[i] >> 24
        if 0x20 <= c < 0x40:
            quad, tex, shade = c & 8, c & 4, c & 0x10
            nv = 4 if quad else 3
            size = 1 + nv * (1 + (1 if tex else 0) + (1 if shade else 0)) - (1 if shade else 0)
            if i + size > n:
                break
            vs, k = [], i
            for v in range(nv):
                if shade and v:
                    k += 1
                k += 1
                vs.append((s11(words[k]), s11(words[k] >> 16)))
                if tex:
                    k += 1
            out.append((c, vs))
            i += size
        else:
            i += 1
    return out


def walk_ot(ram, head, limit=400000):
    """Packets linked from `head` in order (address, length)."""
    a, seen, out = head, 0, []
    while seen < limit:
        seen += 1
        t = ram.u32(a)
        if t >> 24:
            out.append(a)
        nxt = t & 0xFFFFFF
        if nxt == 0xFFFFFF:
            break
        a = 0x80000000 | nxt
    return out


def gpu_drops(vs):
    """DuckStation/hardware rule per triangle: dx >= 1024 or dy >= 512 is not drawn."""
    tris = [vs[0:3]] + ([vs[1:4]] if len(vs) == 4 else [])
    return [max(x for x, _ in t) - min(x for x, _ in t) >= 1024 or max(y for _, y in t) - min(y for _, y in t) >= 512
            for t in tris]
