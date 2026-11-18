"""Tests of the WIDESCREEN near-plane clipper on Heat's stage (tools/stage_speed/near_clip.c, NEW CE CODE 2026-11-18),
as installed from decomp/stage_overlays/heat_near_clip.json.

The compiled code runs in unicorn with the retail executable and Heat's retail stage overlay loaded (tools/
test_stage_speed.Machine), the GTE executed by tools/gte_model.py (RTPS with the UNR divide). Random scenes: stage
objects whose root node meshes hold FT3/FT4/GT3/GT4 packets as the renderer writes them (projected by the same GTE
model), cameras close enough that corners fall behind the near plane, saturate, or make triangles too large for the GPU.
A Python port of the algorithm (written from near_clip.c's description, projecting with the same GTE model) predicts
every changed byte: pieces in the packet buffer, links, neutralised originals, g_PrimNext; and the GTE rotation and
translation must be as before. Also: WIDESCREEN off and meshes the clipper must leave alone change nothing, every piece
fits the GPU, a short packet buffer keeps retail, the effect pass still runs, the hook and the grown overlay.
"""
import math
import random
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import heat_near_clip as N
import test_stage_speed as T
from gte_model import GTE

STAGE, VIS, OBJS, MESH, VERTS, RECS, PKTS = 0x800B0000, 0x800B0100, 0x800B1000, 0x800B4000, 0x800B8000, 0x800C0000, 0x800D0000
PRIM, PRIM_SIZE = 0x80080BA8, 0x4B80
WS = 0x8004F6D1
FRAME_START_TIME, FRAME_LIMIT = 0x12345678, 48000
H = 384
SHIFTS = {10: (8, 16, 24), 26: (8, 16, 24), 11: (24, 0, 16, 8), 27: (24, 0, 16, 8)}
SLOTS = {3: (0, 1, 2), 4: (0, 1, 3, 2)}
STRIDE = {10: 16, 11: 20, 26: 24, 27: 32}
WORDS = {10: 7, 11: 9, 26: 9, 27: 12}
GUARD_X, GUARD_Y, MAXV = 496, 240, 12
s32 = lambda v: ((v & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000
s16 = lambda v: ((v & 0xFFFF) ^ 0x8000) - 0x8000
u32 = lambda v: v & 0xFFFFFFFF


def program():
    data = N.receipt()
    return data, bytes.fromhex(data['code'])


def gte_rtps(rt_words, xy, z):
    """(MAC1..3, SXY2) of RTPS with the given control registers 0..7 (OFX/OFY/H as the game sets them)."""
    g = GTE()
    for r, w in enumerate(rt_words):
        g.ctc2(r, w)
    g.ctc2(24, 256 << 16); g.ctc2(25, 120 << 16); g.ctc2(26, H)
    g.mtc2(0, xy); g.mtc2(1, z)
    g.command(0x0180001)
    return g.mac[1:4], g.mfc2(14)


IDENT = (0x1000, 0, 0x1000, 0, 0x1000, 0, 0, 0)


# ---------------------------------------------------------------- the reference (Python port of near_clip.c)
def plane(v, k, h):
    x, y, z = v[0], v[1], v[2]
    return s32([z - (h >> 1) - 1, h * x + GUARD_X * z, GUARD_X * z - h * x, h * y + GUARD_Y * z,
                GUARD_Y * z - h * y][k])


def clip(poly, k, h):
    out, n = [], len(poly)
    db = plane(poly[0], k, h)
    for i in range(n):
        if len(out) >= MAXV - 1:
            break
        a, b = poly[i], poly[(i + 1) % n]
        da = db
        db = plane(b, k, h)
        if da >= 0:
            out.append(list(a))
        if (da < 0) != (db < 0):
            num = u32(-da if da < 0 else da)
            den = u32(num + u32(-db if db < 0 else db))
            while den >= 0x10000:
                den >>= 1
                num >>= 1
            t = u32((num << 16) // den) if den else 0
            out.append([s32(a[c] + s32((s32(b[c] - a[c]) * s32(t)) >> 16)) for c in range(8)])
    return out


def outcode(v, h):
    return sum((plane(v, k, h) < 0) << k for k in range(5))


def redraw(poly, flat, h, nxt, limit):
    """(original goes, pieces as (xy list, poly list) or None, new next)."""
    all_, any_ = 0x1F, 0
    for v in poly:
        o = outcode(v, h)
        all_ &= o
        any_ |= o
    if all_:
        return True, None, nxt
    for k in range(5):
        if not poly:
            break
        if any_ >> k & 1:
            poly = clip(poly, k, h)
    xy = []
    for v in poly:
        if not -0x7FFF <= v[0] <= 0x7FFF or not -0x7FFF <= v[1] <= 0x7FFF or v[2] > 0x7FFF:
            return False, None, nxt
        xy.append(gte_rtps(IDENT, (v[0] & 0xFFFF) | (v[1] & 0xFFFF) << 16, v[2] & 0xFFFF)[1])
    area = 0
    for i in range(len(xy)):
        a, b = xy[i], xy[(i + 1) % len(xy)]
        area += s16(a) * (s32(b) >> 16) - s16(b) * (s32(a) >> 16)
    n = len(poly)
    if n < 3 or area <= 0:
        return True, None, nxt
    step = 8 if flat else 10
    if nxt + 4 * step * (n - 2) > limit:
        return False, None, nxt
    return True, (xy, poly), nxt + 4 * step * (n - 2)


def drops(a, b, c):
    xs, ys = [s16(p) for p in (a, b, c)], [s32(p) >> 16 for p in (a, b, c)]
    return max(xs) - min(xs) >= 1024 or max(ys) - min(ys) >= 512


def clamped(p):
    return s16(p) in (-1024, 1023) or (s32(p) >> 16) in (-1024, 1023)


class Mem:
    """Words of a byte image, for the reference."""
    def __init__(self, m):
        self.m = m
        self.w = {}

    def get(self, a):
        if a in self.w:
            return self.w[a]
        return struct.unpack('<I', self.m.r(a, 4))[0]

    def put(self, a, v):
        self.w[a] = u32(v)


def box_quiet(o, h):
    """near_clip.c box_quiet: 'small', 'off' or None."""
    lo, hi = o['box']
    x0 = y0 = 0x7FFF
    x1 = y1 = -0x8000
    for k in range(8):
        c = [(hi if k >> b & 1 else lo)[b] for b in range(3)]
        mac, p = gte_rtps(o['rt'], (c[0] & 0xFFFF) | (c[1] & 0xFFFF) << 16, c[2] & 0xFFFF)
        sx, sy = s16(p), s32(p) >> 16
        if mac[2] <= (h >> 1) + 16 or not -1000 <= sx <= 1000 or not -1000 <= sy <= 1000:
            return None
        x0, x1, y0, y1 = min(x0, sx), max(x1, sx), min(y0, sy), max(y1, sy)
    if x1 - x0 < 1000 and y1 - y0 < 490:
        return 'small'
    if x1 < -16 or x0 >= 528 or y1 < -16 or y0 >= 256:
        return 'off'
    return None


def reference(m, world, use_box=True, record=None):
    """Expected word writes of one CE_NearClip_Stage call. record: a list that gets (object, box result, pieces' xy)
    per object walked."""
    mem = Mem(m)
    if not world.ws:
        return mem.w, world.start
    nxt = world.start
    limit = PRIM + PRIM_SIZE * (2 if world.parity else 1)
    clock = list(world.timer)
    for i, o in enumerate(world.objects):
        if not o['vis'] or o['type'] != 1:
            continue
        if clock[0] > FRAME_LIMIT:
            break                                       # the frame is late: no further object
        clock[0] += clock[1]
        if any(t not in (10, 11, 26, 27) for t, c in o['counts'].items() if c) or o['copy_in'] or len(o['verts']) > 96:
            continue
        quiet = box_quiet(o, H)
        if use_box and quiet:
            continue
        drawn = []
        if record is not None:
            record.append((i, quiet, drawn))
        pkt = world.blocks[i]
        stop = False
        for t in (10, 11, 26, 27):
            if stop:
                break
            quad, flat = t & 1, t < 26
            nv, per, words = 3 + quad, 2 if flat else 3, WORDS[t]
            for k, p in enumerate(o['prims'].get(t, [])):
                tag = mem.get(pkt)
                if tag >> 24 != words:
                    stop = True
                    break
                xy = [mem.get(pkt + 8 + 4 * per * c) for c in range(nv)]
                cand = any(clamped(q) for q in xy) or drops(xy[0], xy[1], xy[2]) or (quad and drops(xy[1], xy[2], xy[3]))
                fresh = True
                if cand:
                    poly = [None] * nv
                    for c in range(nv):
                        v = o['verts'][p['idx'][c]]
                        mac, sxy = gte_rtps(o['rt'], (v[0] & 0xFFFF) | (v[1] & 0xFFFF) << 16, v[2] & 0xFFFF)
                        fresh &= sxy == xy[c]
                        col = mem.get(pkt + 4) if flat else mem.get(pkt + 4 + 12 * c)
                        uv = mem.get(pkt + 12 + 4 * per * c)
                        poly[SLOTS[nv][c]] = [mac[0], mac[1], mac[2], uv & 0xFF, (uv >> 8) & 0xFF, col & 0xFF,
                                              (col >> 8) & 0xFF, (col >> 16) & 0xFF]
                if cand and fresh:
                    goes, pieces, new_next = redraw(poly, flat, H, nxt, limit)
                    if pieces:
                        pxy, ppoly = pieces
                        drawn.append(pxy)
                        code = (mem.get(pkt + 4) >> 24) & ~8 & 0xFF
                        clut = mem.get(pkt + 12) & 0xFFFF0000
                        tpage = mem.get(pkt + (20 if flat else 24)) & 0xFFFF0000
                        prev, at, step = pkt, nxt, 8 if flat else 10
                        for j in range(1, len(ppoly) - 1):
                            mem.put(at, (step - 1) << 24 | (mem.get(prev) & 0xFFFFFF))
                            mem.put(prev, (mem.get(prev) & 0xFF000000) | (at & 0xFFFFFF))
                            prev = at
                            q = at + 4
                            if flat:
                                mem.put(q, code << 24 | (mem.get(pkt + 4) & 0xFFFFFF)); q += 4
                            for jj in range(3):
                                c = 0 if jj == 0 else j + jj - 1
                                v = ppoly[c]
                                if not flat:
                                    mem.put(q, (code << 24 if jj == 0 else 0) | v[5] | v[6] << 8 | v[7] << 16); q += 4
                                mem.put(q, pxy[c]); q += 4
                                mem.put(q, v[3] | v[4] << 8 | (clut if jj == 0 else tpage if jj == 1 else 0)); q += 4
                            at += 4 * step
                        nxt = new_next
                    if goes:
                        mem.put(pkt + 8 + 4 * per, 0xFC000000)
                        mem.put(pkt + 8 + 8 * per, 0x03FF0000)
                pkt += 4 * (words + 1)
    return mem.w, nxt


# ---------------------------------------------------------------- scenes
class World:
    def __init__(self, rng, ws=True, used=None, near=True, true_boxes=False, stale=.15):
        self.rng, self.ws, self.true_boxes, self.stale = rng, ws, true_boxes, stale
        self.parity, self.buf = rng.randrange(2), rng.randrange(2)
        self.used = rng.randrange(0, 0x3000, 4) if used is None else used
        self.near = near
        self.timer = [0, 0]                             # Timer_Get32 offset from the frame start, step per read
        self.objects = [self.make(i) for i in range(4 + rng.randrange(6))]

    def make(self, i):
        rng = self.rng
        o = dict(type=1 if rng.random() < .9 else 0, vis=int(rng.random() < .9), copy_in=int(rng.random() < .08))
        a = rng.uniform(0, 6.283)
        c, s = math.cos(a), math.sin(a)
        sx = rng.choice((1.2, 1.6))
        rot = [[round(0x1000 * c * sx), 0, round(-0x1000 * s * sx)], [0, 0x1000, 0], [round(0x1000 * s), 0, round(0x1000 * c)]]
        tr = [rng.randrange(-1500, 1500), rng.randrange(-800, 800), rng.randrange(-300 if self.near else 2000, 3000)]
        if self.true_boxes and rng.random() < .5:
            tr[0], tr[2] = rng.choice((-1, 1)) * rng.randrange(0, 9000), rng.randrange(1500, 9000)   # farther / aside
        o['rt'] = (rot[0][0] & 0xFFFF | (rot[0][1] & 0xFFFF) << 16, rot[0][2] & 0xFFFF | (rot[1][0] & 0xFFFF) << 16,
                   rot[1][1] & 0xFFFF | (rot[1][2] & 0xFFFF) << 16, rot[2][0] & 0xFFFF | (rot[2][1] & 0xFFFF) << 16,
                   rot[2][2] & 0xFFFF, u32(tr[0]), u32(tr[1]), u32(tr[2]))
        o['matrix'] = struct.pack('<9hh3i', *(v for row in rot for v in row), 0, *tr)
        n = rng.randrange(6, 40) if rng.random() < .97 else rng.randrange(97, 120)   # over MAXVERTS: left alone
        size = rng.choice((3000, 600, 150)) if self.true_boxes else 3000
        o['verts'] = [[rng.randrange(-size, size) for _ in range(3)] for _ in range(n)]
        if self.true_boxes or rng.random() < .7:   # retail boxes: at most one unit short of the vertices
            o['box'] = ([min(v[b] for v in o['verts']) + rng.randrange(2) for b in range(3)],
                        [max(v[b] for v in o['verts']) - rng.randrange(2) for b in range(3)])
        else:
            o['box'] = ([rng.randrange(-4000, 4000) for _ in range(3)], [rng.randrange(-4000, 4000) for _ in range(3)])
        kinds = rng.choice(((10, 11), (26, 27), (27,), (11,), (10, 11, 26, 27)))
        o['counts'] = {t: rng.randrange(1, 10) for t in kinds}
        if rng.random() < .1:
            o['counts'][rng.choice((5, 12, 25))] = 1          # another primitive type: the mesh is left alone
        o['prims'] = {}
        for t in kinds:
            ps = []
            for _ in range(o['counts'][t]):
                ps.append(dict(idx=[rng.randrange(n) for _ in range(4)],
                               code={10: 0x24, 11: 0x2C, 26: 0x34, 27: 0x3C}[t] | (2 if rng.random() < .2 else 0),
                               cols=[rng.randrange(1 << 24) for _ in range(4)], uvs=[rng.randrange(1 << 16) for _ in range(4)],
                               clut=rng.randrange(1 << 16), tpage=rng.randrange(1 << 16), link=rng.randrange(1 << 24)))
            o['prims'][t] = ps
        return o

    def packet(self, o, t, p):
        flat, nv = t < 26, 4 if t & 1 else 3
        words = [p['code'] << 24 | p['cols'][0]] if flat else []
        for c in range(nv):
            v = o['verts'][p['idx'][c]]
            _, sxy = gte_rtps(o['rt'], (v[0] & 0xFFFF) | (v[1] & 0xFFFF) << 16, v[2] & 0xFFFF)
            uv = p['uvs'][c] | (p['clut'] << 16 if c == 0 else p['tpage'] << 16 if c == 1 else self.rng.randrange(1 << 16) << 16)
            if not flat:
                words.append(p['cols'][c] | (p['code'] << 24 if c == 0 else self.rng.randrange(256) << 24))
            words += [sxy, uv]
        if self.rng.random() < self.stale:                # not written this frame: another frame's corners
            per = 2 if flat else 3
            for c in range(nv):
                words[(1 if flat else 0) + per * c + (0 if flat else 1)] = self.rng.choice(
                    (0x03FF0000 | self.rng.randrange(1 << 16), self.rng.randrange(1 << 32)))
        if self.rng.random() < .01:
            words = words[:-1] + [0]                         # a packet of the wrong length (tag checked)
        return struct.pack(f'<{1 + len(words)}I', len(words) << 24 | p['link'], *words)

    def install(self, m):
        w32 = lambda a, v: m.w(a, struct.pack('<I', u32(v)))
        rng = self.rng
        w32(0x8008A2C8, STAGE)
        w32(0x8006EE84, H)
        w32(0x8005E7C8, self.parity)
        w32(0x8006EE90, self.buf)
        self.start = PRIM + self.parity * PRIM_SIZE + self.used
        w32(0x80052E10, self.start)
        w32(0x8005E68C, FRAME_START_TIME)
        m.w(WS, bytes((rng.randrange(256) & 0x7F | (0x80 if self.ws else 0),)))
        w32(STAGE + 0xC, VIS)
        w32(STAGE + 0x20, OBJS)
        m.w(VIS, bytes(o['vis'] for o in self.objects))
        m.w(PRIM, bytes(rng.randrange(256) for _ in range(2 * PRIM_SIZE)))
        self.blocks = []
        rec_at, pkt_at = RECS, PKTS
        for i, o in enumerate(self.objects):
            obj, mesh, verts = OBJS + i * 0xB0, MESH + i * 0x200, VERTS + i * 0x400
            m.w(obj, bytes(rng.randrange(256) for _ in range(0xB0)))
            w32(obj + 0x9C, OBJS + (i + 1) * 0xB0 if i + 1 < len(self.objects) else 0)
            w32(obj + 0xA0, o['type'])
            w32(obj + 0x8C, mesh)
            m.w(obj + 0x6C, o['matrix'])
            m.w(mesh, bytes(rng.randrange(256) for _ in range(0x120)))
            w32(mesh + 4, verts)
            m.w(mesh + 0xA8, struct.pack('<i', o['copy_in']))
            m.w(mesh + 0x94, struct.pack('<i', len(o['verts'])))
            m.w(mesh + 0xF0, struct.pack('<4h4h', *o['box'][0], 0, *o['box'][1], 0))
            counts = [0] * 32
            for t, c in o['counts'].items():
                counts[t] = c
            m.w(mesh + 0xAC, struct.pack('<32h', *counts))
            m.w(verts, b''.join(struct.pack('<4h', *v, 0) for v in o['verts']))
            blocks = [pkt_at, pkt_at + 0x1000]
            w32(obj + 0xA8, blocks[0]); w32(obj + 0xAC, blocks[1])
            pkt_at += 0x2000
            at = blocks[self.buf]
            self.blocks.append(at)
            m.w(blocks[1 - self.buf], bytes(rng.randrange(256) for _ in range(0x400)))
            for t in sorted(o['prims']):
                w32(mesh + 0x14 + 4 * t, rec_at)
                for k, p in enumerate(o['prims'][t]):
                    word = sum(p['idx'][c] << sh for c, sh in enumerate(SHIFTS[t]))
                    m.w(rec_at + k * STRIDE[t], struct.pack('<I', word) +
                        bytes(rng.randrange(256) for _ in range(STRIDE[t] - 4)))
                    m.w(at, self.packet(o, t, p))
                    at += 4 + 4 * WORDS[t]
                rec_at += STRIDE[t] * 16


def machine(world, gte_rt=None):
    data, code = program()
    m = T.Machine(N.CODE, code, 234)
    m.stub(N.EFFECTS, lambda mm: mm.reg('V0', 7), args=0)
    timer = world.timer                                 # Timer_Get32: the start time, plus each read's step
    def timer_get(mm):
        mm.reg('V0', FRAME_START_TIME + timer[0])
        timer[0] += timer[1]
    m.stub(0x800227EC, timer_get, args=0)
    g = GTE()
    for r, w in enumerate(gte_rt or (0x11112222, 0x33334444, 0x55556666, 0x77778888, 0x9999, 123, -456, 789)):
        g.ctc2(r, w)
    g.ctc2(24, 256 << 16); g.ctc2(25, 120 << 16); g.ctc2(26, H)
    g.attach(m, N.CODE, N.CODE + len(code))
    world.install(m)
    m.reg('SP', 0x801FF000)
    return m, g, data


REGIONS = ((PKTS, 0x2000 * 10), (PRIM, 2 * PRIM_SIZE), (0x80052E10, 4))


def snapshot(m):
    return {a: m.r(a, n) for a, n in REGIONS}


def changed_words(before, after):
    out = {}
    for a, b in before.items():
        c = after[a]
        for i in range(0, len(b), 4):
            if b[i:i + 4] != c[i:i + 4]:
                out[a + i] = struct.unpack('<I', c[i:i + 4])[0]
    return out


class NearClip(unittest.TestCase):
    def run_world(self, world):
        m, g, data = machine(world)
        rt_before = [g.cfc2(r) for r in range(8)]
        before = snapshot(m)
        want, nxt = reference(m, world)
        m.run(int(data['symbols']['CE_HeatClip_Post'], 16), limit=20_000_000)
        after = snapshot(m)
        got = changed_words(before, after)
        want = {a: v for a, v in want.items() if struct.unpack('<I', before_word(before, a))[0] != v}
        if nxt != world.start:
            want[0x80052E10] = nxt
        self.assertEqual({hex(a): hex(v) for a, v in got.items()}, {hex(a): hex(v) for a, v in want.items()})
        self.assertEqual([g.cfc2(r) for r in range(8)], rt_before, 'GTE rotation/translation restored')
        self.assertEqual(m.reg('V0'), 7, "the stage's effect pass result is returned")
        self.assertIn((N.EFFECTS,), m.calls, 'the effect pass still runs')
        return m, got, nxt

    def test_random_scenes_match_the_reference(self):
        rng = random.Random(20261118)
        redrawn = 0
        for n in range(60):
            m, got, nxt = self.run_world(World(rng))
            redrawn += (nxt - PRIM) % PRIM_SIZE != 0 and len(got) > 0
        self.assertGreater(redrawn, 20, 'scenes exercise the redraw path')

    def test_pieces_fit_the_gpu(self):
        rng = random.Random(7)
        pieces, worst = 0, -999
        for n in range(30):
            w = World(rng)
            m, got, nxt = self.run_world(w)
            a = w.start
            while a < nxt:
                tag = struct.unpack('<I', m.r(a, 4))[0]
                words = struct.unpack(f'<{tag >> 24}I', m.r(a + 4, 4 * (tag >> 24)))
                xy = [words[1], words[3], words[5]] if tag >> 24 == 7 else [words[1], words[4], words[7]]
                self.assertFalse(drops(*xy), 'a piece the GPU would drop')
                for p in xy:
                    worst = max(worst, -240 - s16(p), s16(p) - 752, -120 - (s32(p) >> 16), (s32(p) >> 16) - 360)
                a += 4 + 4 * (tag >> 24)
                pieces += 1
        self.assertGreater(pieces, 50)
        print('pieces', pieces, 'worst guard-band overshoot', worst)
        # Clipped corners round (the interpolation factor keeps 16 bits): 7 px seen. The guard band leaves 15 px a side
        # before the GPU limit (992 + 30 < 1024, 480 + 30 < 512); the drop test above is the binding check.
        self.assertLessEqual(worst, 15, 'clipped corners stay within the guard band margin')

    def test_box_test_skips_only_what_cannot_show(self):
        # True boxes: a mesh the box test calls small has no polygon to redraw; one it calls off the picture would only
        # have drawn pieces off the picture.
        rng = random.Random(13)
        small = off = 0
        for n in range(40):
            w = World(rng, true_boxes=True, stale=0)
            m, g, data = machine(w)
            rec = []
            reference(m, w, use_box=False, record=rec)
            for i, quiet, drawn in rec:
                if quiet == 'small':
                    small += 1
                    self.assertEqual(drawn, [], f'object {i}: the box test skipped a polygon to redraw')
                elif quiet == 'off':
                    off += 1
                    for xy in drawn:
                        xs, ys = [s16(p) for p in xy], [s32(p) >> 16 for p in xy]
                        self.assertTrue(max(xs) < 0 or min(xs) > 511 or max(ys) < 0 or min(ys) > 239)
        self.assertGreater(small + off, 20)

    def test_late_frame_stops_the_clipper(self):
        # Already late at the hook: nothing changes. Late after some objects: the rest stays retail (reference).
        rng = random.Random(17)
        for n in range(12):
            w = World(rng)
            w.timer = [FRAME_LIMIT + 1, 0]
            m, got, nxt = self.run_world(w)
            self.assertEqual(got, {})
        for n in range(12):
            w = World(rng)
            w.timer = [FRAME_LIMIT - 3 * 5000, 5000]
            self.run_world(w)

    def test_widescreen_off_changes_nothing(self):
        rng = random.Random(3)
        for n in range(10):
            m, got, nxt = self.run_world(World(rng, ws=False))
            self.assertEqual(got, {})

    def test_far_scenes_change_nothing(self):
        rng = random.Random(5)
        quiet = 0
        for n in range(20):
            w = World(rng, near=False)
            for o in w.objects:
                o['verts'] = [[x // 8 for x in v] for v in o['verts']]
            m, got, nxt = self.run_world(w)
            quiet += not got
        self.assertGreater(quiet, 10)

    def test_short_packet_buffer_keeps_retail(self):
        rng = random.Random(11)
        for n in range(15):
            self.run_world(World(rng, used=PRIM_SIZE - 40))

    def test_gte_model_rtps_matches_the_mesh_cull_reference(self):
        from test_mesh_draw_skip import rtps
        rng = random.Random(1)
        for _ in range(2000):
            rot = [[rng.randrange(-0x1A00, 0x1A00) for _ in range(3)] for _ in range(3)]
            tr = [rng.randrange(-5000, 5000) for _ in range(3)]
            v = [rng.randrange(-0x8000, 0x8000) for _ in range(3)]
            words = (rot[0][0] & 0xFFFF | (rot[0][1] & 0xFFFF) << 16, rot[0][2] & 0xFFFF | (rot[1][0] & 0xFFFF) << 16,
                     rot[1][1] & 0xFFFF | (rot[1][2] & 0xFFFF) << 16, rot[2][0] & 0xFFFF | (rot[2][1] & 0xFFFF) << 16,
                     rot[2][2] & 0xFFFF, u32(tr[0]), u32(tr[1]), u32(tr[2]))
            mac, sxy = gte_rtps(words, (v[0] & 0xFFFF) | (v[1] & 0xFFFF) << 16, v[2] & 0xFFFF)
            sx, sy, sz = rtps(rot, tr, v)
            self.assertEqual((s16(sxy), s32(sxy) >> 16), (sx, sy))
            self.assertEqual(mac, [(tr[i] * 0x1000 + sum(rot[i][j] * v[j] for j in range(3))) >> 12 for i in range(3)])

    def test_hook_and_grown_overlay(self):
        import stage_speed as S
        retail = S.overlay(234)
        dbi = b'DBI_' + struct.pack('<II', N.RETAIL_SIZE, N.RETAIL_BSS) + retail
        grown = N.overlay(dbi)
        size, bss = struct.unpack_from('<II', grown, 4)
        body = grown[12:]
        self.assertEqual((size, bss), (len(body), 0))
        self.assertEqual(body[:N.HOOK - N.BASE], retail[:N.HOOK - N.BASE])
        self.assertEqual(struct.unpack_from('<I', body, N.HOOK - N.BASE)[0], N.jal(N.CODE))
        self.assertEqual(body[N.HOOK - N.BASE + 4:N.RETAIL_SIZE], retail[N.HOOK - N.BASE + 4:N.RETAIL_SIZE])
        self.assertFalse(any(body[N.RETAIL_SIZE:N.CODE - N.BASE]), 'the retail BSS is zero in the file')
        self.assertEqual(body[N.CODE - N.BASE:], bytes.fromhex(N.receipt()['code']))
        self.assertLessEqual(N.BASE + size, N.PACKAGE_LIMIT)


def before_word(before, a):
    for base, b in before.items():
        if base <= a < base + len(b):
            return b[a - base:a - base + 4]
    raise KeyError(hex(a))


if __name__ == '__main__':
    unittest.main()
