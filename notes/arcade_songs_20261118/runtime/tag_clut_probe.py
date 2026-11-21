"""Round 8 probe (2026-11-19): the 2P tags' CLUTs on the VERSUS select. Reads SelectUiSprites[1] (the 96x28 1P/2P portrait
tags, 2P at v + 28) and [6] (the grid cursor sheet: 2P tag 20x8 at u + 40, v + 8), their CLUT rows and the texels of each
tag, and lists which CLUT entries the 2P tags use that the 1P tags do not. Writes tag_clut_probe.json.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, call, boot

UI = 0x80096820            # SelectUiSprites[0]; stride 0x30


def sprite(k):
    b = A.drv.rt(UI + 0x30 * k, 0x18)
    u, v = b[0x0E], b[0x0F]
    w, h, clut, tpage = struct.unpack_from('<hhHH', b, 0x10)
    return dict(u=u, v=v, w=w, h=h, clut=clut, tpage=tpage)


_DUMP = []


def vram(x, y, w, h):
    if not _DUMP:
        path = ME / 'vram_tags.bin'
        call('dump_vram', format='bin', path=str(path))
        time.sleep(1)
        _DUMP.append(path.read_bytes())
    d = _DUMP[0]
    return b''.join(d[((y + r) * 1024 + x) * 2:((y + r) * 1024 + x + w) * 2] for r in range(h))


def texels(s, du, dv, w, h):
    depth = (s['tpage'] >> 7) & 3                       # 0 4bpp, 1 8bpp
    px = (s['tpage'] & 15) * 64
    py = ((s['tpage'] >> 4) & 1) * 256
    u, v = s['u'] + du, s['v'] + dv
    if depth == 0:
        raw = vram(px + u // 4, py + v, (w + 3) // 4 + 1, h)
        stride = ((w + 3) // 4 + 1) * 2
        out = []
        for y in range(h):
            row = raw[y * stride:(y + 1) * stride]
            for x in range(w):
                t = u % 4 + x
                out.append(row[t // 2] >> (4 * (t & 1)) & 15)
        return out, 16
    raw = vram(px + u // 2, py + v, (w + 1) // 2 + 1, h)
    stride = ((w + 1) // 2 + 1) * 2
    return [raw[y * stride + u % 2 + x] for y in range(h) for x in range(w)], 256


def clut_row(clut, n):
    x, y = (clut & 0x3F) * 16, clut >> 6
    d = vram(x, y, n, 1)
    return [struct.unpack_from('<H', d, 2 * i)[0] for i in range(n)]


def rgb(c):
    return ((c & 31) << 3, (c >> 5 & 31) << 3, (c >> 10 & 31) << 3, c >> 15)


def main():
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)
    A.wait(0x8005E7B4, 13, 20); time.sleep(2)
    out = {}
    for name, k, parts in (('portrait_tag', 1, ((0, 0, 96, 28), (0, 28, 96, 28))),
                           ('grid_tag', 6, ((40, 0, 20, 8), (40, 8, 20, 8)))):
        s = sprite(k)
        t1, n = texels(s, *parts[0])
        t2, _ = texels(s, *parts[1])
        row = clut_row(s['clut'], n)
        used1, used2 = set(t1), set(t2)
        out[name] = dict(sprite=s, clut_xy=((s['clut'] & 0x3F) * 16, s['clut'] >> 6), bpp=4 if n == 16 else 8,
                         p2_only={i: rgb(row[i]) for i in sorted(used2 - used1)},
                         shared={i: rgb(row[i]) for i in sorted(used2 & used1)},
                         p1_only={i: rgb(row[i]) for i in sorted(used1 - used2)},
                         p2_counts={i: t2.count(i) for i in sorted(used2)})
    return out


if __name__ == '__main__':
    r = main()
    (ME / 'tag_clut_probe.json').write_text(json.dumps(r, indent=1) + '\n', newline='\n')
    print(json.dumps(r, indent=1))
