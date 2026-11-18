"""polys() from tunnel_prims.py (walk of the list at DrawOTagEnv), importable."""
import struct
from gpu_survey import s11


def polys(ram, head, env):
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    cx, cy, cw, ch, ox, oy = struct.unpack_from('<6h', ram, env & 0x1FFFFF)
    off = [ox, oy]
    out, a, seen = [], head, 0
    while seen < 200000:
        seen += 1
        tag_ = w32(a); n = tag_ >> 24
        words = [w32(a + 4 + 4 * i) for i in range(n)]
        i = 0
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
                    vs.append((s11(words[k]) + off[0], s11(words[k] >> 16) + off[1]))
                    if tex:
                        k += 1
                out.append(dict(a=a, code=c, v=vs, words=[f'{x:08X}' for x in words[i:i + size]]))
                i += size
            elif c == 0xE5:
                off = [s11(words[i]), s11(words[i] >> 11)]; i += 1
            else:
                i += 1
        nxt = tag_ & 0xFFFFFF
        if nxt == 0xFFFFFF:
            break
        a = 0x80000000 | nxt
    return out, (ox, oy)
