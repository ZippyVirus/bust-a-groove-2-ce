"""What the GPU draws in a match frame, frame after frame (2026-11-16): which primitives take the fill time.

    gpu_survey.py <stage> <tag> <ws 0|1> [frames] [accurate 0|1]

Every frame Game_Main hands the previous frame's ordering table to DrawOTagEnv (call at 8001EB0C: a0 = the list,
a1 = the DRAWENV) right after VSync, builds the next frame while the GPU draws, waits in DrawSync and stores the
GPU's finishing time in its timer (8005E6AC, relinked +0x14A0). The survey stops at that call, dumps RAM, walks the
list offline (every GP0 command in every packet, with the draw area and offset as the list sets them), then runs to
the next frame start and reads the GPU time that belongs to that list. Per frame it keeps the on-screen pixel area
(clipped to the draw area) by primitive kind and by texture page / palette, and the RAM dump of every frame whose GPU
time passes the limit (137,000 ticks). Output: gpu_<tag>.json (+ gpu_<tag>_<frame>.ram for the late ones).
Read-only: nothing in the game is changed.
"""
import sys, json, struct, collections, os
from boot import *
from ab import wait_paused, timers, SYNC

CALL = 0x8001EB0C           # jal DrawOTagEnv
LIM = 137000


def clip_area(pts, x0, y0, x1, y1):
    """Area of a polygon clipped to [x0, x1) x [y0, y1) (Sutherland-Hodgman, shoelace)."""
    def cut(poly, inside, inter):
        out = []
        for i, p in enumerate(poly):
            q = poly[i - 1]
            if inside(p):
                if not inside(q):
                    out.append(inter(q, p))
                out.append(p)
            elif inside(q):
                out.append(inter(q, p))
        return out

    def ix(c):
        return lambda a, b: (c, a[1] + (b[1] - a[1]) * (c - a[0]) / (b[0] - a[0]))

    def iy(c):
        return lambda a, b: (a[0] + (b[0] - a[0]) * (c - a[1]) / (b[1] - a[1]), c)
    poly = pts
    for inside, inter in ((lambda p: p[0] >= x0, ix(x0)), (lambda p: p[0] <= x1, ix(x1)),
                          (lambda p: p[1] >= y0, iy(y0)), (lambda p: p[1] <= y1, iy(y1))):
        poly = cut(poly, inside, inter)
        if not poly:
            return 0.0
    return abs(sum(poly[i - 1][0] * p[1] - p[0] * poly[i - 1][1] for i, p in enumerate(poly))) / 2


def s11(v):
    v &= 0x7FF
    return v - 0x800 if v & 0x400 else v


def walk(ram, head, env):
    """[(kind, pixels, tpage, clut, semi, address)] for every drawing command of the list."""
    w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
    # DRAWENV: clip rect (x, y, w, h halfwords), offset (2 halfwords), ... isbg at +0x18
    cx, cy, cw, ch, ox, oy = struct.unpack_from('<6h', ram, env & 0x1FFFFF)
    area = [cx, cy, cx + cw - 1, cy + ch - 1]
    off = [ox, oy]
    tpage_mode = 0
    out = []
    if ram[(env & 0x1FFFFF) + 0x18]:
        out.append(('envclear', cw * ch, -1, -1, 0, env))
    a, seen = head, 0
    while seen < 200000:
        seen += 1
        tag = w32(a)
        n = tag >> 24
        words = [w32(a + 4 + 4 * i) for i in range(n)]
        i = 0
        while i < n:
            w = words[i]
            c = w >> 24
            if 0x20 <= c < 0x40:
                quad, tex, shade, semi = c & 8, c & 4, c & 0x10, c & 2
                nv = 4 if quad else 3
                per = 1 + (1 if tex else 0) + (1 if shade else 0)
                size = 1 + nv * per - (1 if shade else 0)
                if i + size > n:
                    break
                vs, tp, clut, k = [], tpage_mode, -1, i
                for v in range(nv):
                    if shade and v:
                        k += 1
                    k += 1
                    xy = words[k]
                    vs.append((s11(xy) + off[0], s11(xy >> 16) + off[1]))
                    if tex:
                        k += 1
                        if v == 0:
                            clut = words[k] >> 16
                        if v == 1:
                            tp = words[k] >> 16
                px = clip_area(vs[:3], *area) + (clip_area([vs[1], vs[3], vs[2]], *area) if quad else 0)
                kind = f"poly{'G' if shade else 'F'}{'T' if tex else ''}{4 if quad else 3}"
                out.append((kind, px, tp if tex else -1, clut, 1 if semi else 0, a))
                i += size
            elif 0x60 <= c < 0x80:
                sz, tex, semi = (c >> 3) & 3, c & 4, c & 2
                size = 2 + (1 if tex else 0) + (1 if sz == 0 else 0)
                if i + size > n:
                    break
                xy = words[i + 1]
                x, y = s11(xy) + off[0], s11(xy >> 16) + off[1]
                if sz == 0:
                    wh = words[i + size - 1]
                    w, h = wh & 0x3FF, (wh >> 16) & 0x1FF
                else:
                    w = h = (1, 8, 16)[sz - 1]
                px = max(0, min(x + w, area[2] + 1) - max(x, area[0])) * max(0, min(y + h, area[3] + 1) - max(y, area[1]))
                out.append(('rect' + ('T' if tex else ''), px, tpage_mode if tex else -1,
                            (words[i + 2] >> 16) if tex else -1, 1 if semi else 0, a))
                i += size
            elif 0x40 <= c < 0x60:
                pl = c & 8
                if pl:
                    j = i + 1
                    while j < n and (words[j] & 0xF000F000) != 0x50005000:
                        j += 1
                    i = j + 1
                else:
                    i += 3 + (1 if c & 0x10 else 0)
                out.append(('line', 0, -1, -1, 1 if c & 2 else 0, a))
            elif c == 0x02:
                wh = words[i + 2] if i + 2 < n else 0
                out.append(('fill', (wh & 0x3FF) * ((wh >> 16) & 0x1FF), -1, -1, 0, a))
                i += 3
            elif c == 0xE1:
                tpage_mode = w & 0x7FF
                i += 1
            elif c == 0xE3:
                area[0], area[1] = w & 0x3FF, (w >> 10) & 0x3FF
                i += 1
            elif c == 0xE4:
                area[2], area[3] = w & 0x3FF, (w >> 10) & 0x3FF
                i += 1
            elif c == 0xE5:
                off = [s11(w), s11(w >> 11)]
                i += 1
            else:
                i += 1
        nxt = tag & 0xFFFFFF
        if nxt == 0xFFFFFF:
            break
        a = 0x80000000 | nxt
    return out


def summarize(prims):
    by_kind, by_tex = collections.Counter(), collections.Counter()
    count = collections.Counter()
    for kind, px, tp, clut, semi, a in prims:
        k = kind + ('/semi' if semi else '')
        by_kind[k] += px
        count[k] += 1
        if tp >= 0 or clut >= 0:
            by_tex[f'tp{tp & 0x1FF:03X}/clut{clut & 0xFFFF:04X}' + ('/semi' if semi else '')] += px
    return dict(pixels=round(sum(by_kind.values())), prims=len(prims),
                kind={k: [round(v), count[k]] for k, v in by_kind.most_common()},
                tex={k: round(v) for k, v in by_tex.most_common(25)})


if __name__ == '__main__':
    stage, tag, ws = int(sys.argv[1]), sys.argv[2], int(sys.argv[3])
    frames = int(sys.argv[4]) if len(sys.argv) > 4 else 300
    accurate = len(sys.argv) <= 5 or sys.argv[5] == '1'
    start(stage, ws=bool(ws)); call('set_speed', speed=1)
    time.sleep(3)
    call('pause'); wait_paused()
    if accurate:
        call('breakpoint', action='add', type='execute', address='0x80010000')
    tmp = MY / f'gpu_{tag}_tmp.ram'
    rows = []
    for k in range(frames):
        call('breakpoint', action='add', type='execute', address=hex(CALL))
        call('continue'); wait_paused()
        call('breakpoint', action='remove', type='execute', address=hex(CALL))
        regs = call('read_registers')
        # the call's delay slot (addu a1, a1, v0 with v0 = s0 - 0x18) has not run yet: add the DRAWENV base here
        head, env = int(regs['a0'], 16), int(regs['a1'], 16) + int(regs['s0'], 16) - 0x18
        fr = timers()[0]
        call('dump_ram', path=str(tmp))
        ram = tmp.read_bytes()
        call('breakpoint', action='add', type='execute', address=hex(SYNC))
        call('continue'); wait_paused()
        call('breakpoint', action='remove', type='execute', address=hex(SYNC))
        t = timers()
        row = dict(frame=fr, cpu=t[1], gpu=t[2], vblanks=t[4], **summarize(walk(ram, head, env)))
        if t[2] > LIM or os.environ.get('GPU_KEEP'):
            os.replace(tmp, MY / f'gpu_{tag}_{fr}.ram')
            row['dump'] = f'gpu_{tag}_{fr}.ram'
            row['head'], row['env'] = head, env
        rows.append(row)
        print(fr, t[1], t[2], row['pixels'], row['prims'], 'LATE' if t[2] > LIM else '', flush=True)
        if state() not in (15, 33):
            break
    if accurate:
        call('breakpoint', action='remove', type='execute', address='0x80010000')
    if tmp.exists():
        tmp.unlink()
    with open(MY / f'gpu_{tag}.json', 'w') as h:      # one compact row per line
        h.write('[\n' + ',\n'.join(json.dumps(r, separators=(',', ':')) for r in rows) + '\n]\n')
