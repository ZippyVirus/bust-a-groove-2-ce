"""blocks()/owner() from obj_map.py: packet blocks per stage node, importable."""
import struct


def blocks(ram, stage):
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    out = []
    obj, i = w32(stage + 0x20), 0
    while obj and i < 64:
        stack, seen = [obj], 0
        while stack and seen < 2000:
            nd = stack.pop(); seen += 1
            if not nd:
                continue
            if w32(nd + 0xA0) == 1:
                mesh = w32(nd + 0x8C)
                cnt = sum(struct.unpack_from('<32h', ram, (mesh + 0xAC) & 0x1FFFFF))
                for b in range(2):
                    a, k = w32(nd + 0xA8 + 4 * b), 0
                    start = a
                    for _ in range(cnt):
                        a += 4 + 4 * (w32(a) >> 24)
                    out.append((start, a, i, nd, cnt))
            stack += [w32(nd + 0x94), w32(nd + 0x98)]
        obj = w32(obj + 0x9C); i += 1
    return out


def owner(bl, a):
    for s, e, i, nd, cnt in bl:
        if s <= a < e:
            return i, nd
    return None, None
