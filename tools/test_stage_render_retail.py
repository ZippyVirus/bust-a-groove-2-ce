"""Differential tests: the UNTOUCHED USA retail stage-render routines vs decomp/main_executable/readable/stage_render_retail.c.

Each test runs retail bytes (extracted/USA/SLUS_011.59, sha256 pinned below) in unicorn with tools/gte_flag_model.py
executing every COP2 instruction, and runs a Python transliteration of the readable C on the same inputs and the same
GTE model. They must agree on every recorded call (address and arguments), every result byte, and the GTE state the
callees see. Inputs: random worlds plus hand-placed edge cases (depth window edges, behind the camera, GTE x/y
saturation, r-box boundaries, overrides, list longer than the count, back faces, clamped vertices).

    python tools/test_stage_render_retail.py -v
"""
import hashlib
import random
import struct
import unittest
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

from gte_flag_model import GTEFlag, S16, S32, U32

RETAIL = Path('C:/Bust a Groove 2 CE/extracted/USA/SLUS_011.59')
RETAIL_SHA256 = '9b30dfd0b3a9c1caf30397d83ea718b2638931004dd12c1518aeaea68a5d22ab'
RAM, PAD, RET, SP = 0x200000, 0x1F800000, 0x80001000, 0x801FF000
STUB_PRE, STUB_POST = 0x80002000, 0x80002010

# typical frame-setup GTE constants (the live values are recorded in TRACE.md; the tests also vary them)
H, OFX, OFY, DQA, DQB = 0x180, 0x100, 0x78, -0x1000 // 0x100, 0x1000000


def retail_exe():
    b = RETAIL.read_bytes()
    assert hashlib.sha256(b).hexdigest() == RETAIL_SHA256, 'not the pinned retail executable'
    return b[0x800:]


EXE = retail_exe()


class Machine:
    def __init__(self, gte):
        u = self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, RAM)
        u.mem_map(PAD, 0x1000)
        u.mem_write(0x10000, EXE)
        self.gte = gte
        gte.attach(self, 0x80010000, 0x80060000)
        self.calls, self.stubs = [], {}

    def w(self, a, data):
        self.u.mem_write(a if PAD <= a < PAD + 0x1000 else a & 0x1FFFFFFF, bytes(data))

    def r(self, a, n):
        return bytes(self.u.mem_read(a if PAD <= a < PAD + 0x1000 else a & 0x1FFFFFFF, n))

    def w32(self, a, v):
        self.w(a, struct.pack('<I', v & 0xFFFFFFFF))

    def r32(self, a):
        return struct.unpack('<I', self.r(a, 4))[0]

    def reg(self, name, value=None):
        k = getattr(R, 'UC_MIPS_REG_' + name)
        if value is None:
            return self.u.reg_read(k)
        self.u.reg_write(k, value & 0xFFFFFFFF)

    def stub(self, address, fn):
        self.stubs[address] = fn

    def run(self, start, args=(), limit=5_000_000):
        def hook(u, address, size, _):
            fn = self.stubs.get(address)
            if fn is not None:
                fn(self)
                u.reg_write(R.UC_MIPS_REG_PC, u.reg_read(R.UC_MIPS_REG_RA))
        if self.stubs:
            self.u.hook_add(UC_HOOK_CODE, hook, begin=min(self.stubs), end=max(self.stubs) + 4)
        for name, v in zip(('A0', 'A1', 'A2', 'A3'), args):
            self.reg(name, v)
        self.reg('SP', SP)
        self.reg('RA', RET)
        self.u.emu_start(start, RET, count=limit)
        assert self.reg('PC') == RET, f'stopped at {self.reg("PC"):08X}'
        return self.reg('V0')


def set_projection(g, h=H, ofx=OFX, ofy=OFY):
    g.ctc2(26, h); g.ctc2(24, ofx << 16); g.ctc2(25, ofy << 16); g.ctc2(27, DQA & 0xFFFF); g.ctc2(28, DQB)


def rand_rotation(rng):
    """A rotation-like matrix (entries 4096-scaled) or an arbitrary one."""
    import math
    a, b, c = (rng.uniform(-math.pi, math.pi) for _ in range(3))
    ca, sa, cb, sb, cc, sc = math.cos(a), math.sin(a), math.cos(b), math.sin(b), math.cos(c), math.sin(c)
    m = [[cb * cc, -cb * sc, sb], [sa * sb * cc + ca * sc, -sa * sb * sc + ca * cc, -sa * cb],
         [-ca * sb * cc + sa * sc, ca * sb * sc + sa * cc, ca * cb]]
    k = rng.choice((1.0, 1.6))
    return [[int(round(m[i][j] * 4096 * (k if i == 0 else 1))) for j in range(3)] for i in range(3)]


def put_matrix(m, a, rot, t):
    data = b''.join(struct.pack('<h', rot[i][j]) for i in range(3) for j in range(3)) + b'\0\0'
    data += b''.join(struct.pack('<i', v) for v in t)
    m.w(a, data)


# ================================================================================================================
# A. Exe_FrameUpdateB 8002F1EC: visibility, overrides, per-object matrix/draw calls
# ================================================================================================================
STAGE, ROOTS, VIS, NODES, BIAS, FLAGS, MATS, SCALES = (0x80100000, 0x80101000, 0x80108000, 0x80108100,
                                                       0x80108200, 0x80108400, 0x80109000, 0x8010A000)
CAMVIEW = 0x8005E4D0


def model_frame_update_b(world, g):
    """Transliteration of Exe_FrameUpdateB in stage_render_retail.c (the visibility part and the call sequence)."""
    kind, count, origins, list_len, nodes_per, stack_junk, flags = (world[k] for k in
        ('kind', 'count', 'origins', 'list_len', 'nodes_per', 'stack_junk', 'flags'))
    K = struct.unpack_from('<I', EXE, 0x80052E1C - 0x80010000 + kind * 4)[0]
    vis = list(stack_junk)
    for i in range(count):
        vis[i] = 0
        x, y, z = (S16(v) for v in origins[i])
        sx, sy, sz3, flag = g.rtps(x, y, z)
        otz = sz3 >> 2
        if U32(otz - 0x60) >= 0x1000:
            STATS['depth'] = STATS.get('depth', 0) + 1
            continue
        if flag & 0x80000000:
            STATS['flag'] = STATS.get('flag', 0) + 1
            continue
        r = K // otz
        if -r < sx < r + 0x200 and -r < sy < r + 0xF0:
            vis[i] = 1
            STATS['accept'] = STATS.get('accept', 0) + 1
        else:
            STATS['box'] = STATS.get('box', 0) + 1
    if kind == 5 and flags['k5']:
        vis[4:8] = [1, 1, 1, 1]
    elif kind == 6 and flags['k6']:
        vis[1] = vis[2] = 1
    elif kind == 12:
        vis[0] = 1
    calls, base = [], 0
    for i in range(list_len):
        if vis[i]:
            calls.append(('build', ROOTS + i * 0xB0, MATS + i * 0x20, SCALES + i * 0x10))
            calls.append(('draw', ROOTS + i * 0xB0, BIAS + base * 2, FLAGS + base))
            base += nodes_per[i]
        else:
            base += nodes_per[i]
    return vis[:list_len], calls


def load_gte_from(m_gte, rot, t):
    for r_ in range(4):
        m_gte.ctc2(r_, (rot[(2 * r_) // 3][(2 * r_) % 3] & 0xFFFF) | (rot[(2 * r_ + 1) // 3][(2 * r_ + 1) % 3] << 16))
    m_gte.ctc2(4, rot[2][2] & 0xFFFF)
    for i in range(3):
        m_gte.ctc2(5 + i, t[i])


def run_frame_update_b(world, h=H):
    g = GTEFlag(); set_projection(g, h)
    m = Machine(g)
    kind, count, list_len = world['kind'], world['count'], world['list_len']
    rot, t = world['cam']
    put_matrix(m, CAMVIEW, rot, t)
    m.w32(0x8008A2C8, STAGE)
    st = bytearray(0xA0)
    st[0], st[1], st[2] = kind, count, sum(world['nodes_per'])
    struct.pack_into('<IIII', st, 0x08, NODES, VIS, BIAS, FLAGS)
    struct.pack_into('<I', st, 0x20, ROOTS if list_len else 0)
    struct.pack_into('<II', st, 0x28, MATS, 0)
    struct.pack_into('<I', st, 0x30, SCALES)
    m.w(STAGE, st)
    for i in range(list_len):
        m.w32(ROOTS + i * 0xB0 + 0x9C, ROOTS + (i + 1) * 0xB0 if i + 1 < list_len else 0)
        m.w(NODES + i, bytes([world['nodes_per'][i]]))
        o = world['origins'][i] if i < len(world['origins']) else (0, 0, 0)
        # high halves of the translation words are junk: retail reads the low halves only
        put_matrix(m, MATS + i * 0x20, rand_rotation(world['rng']),
                   [S32((v & 0xFFFF) | (world['rng'].getrandbits(16) << 16)) for v in o])
    m.w(VIS, b'\xEE' * 0x80)
    m.w32(0x80052F44 + kind * 4, STUB_PRE)
    m.w32(0x80052F78 + kind * 4, STUB_POST)
    m.w(0x801E67D8, bytes([world['flags']['k5']]))
    m.w(0x801E53C7, bytes([world['flags']['k6']]))
    m.w(SP - 0xA0 + 0x10, bytes(world['stack_junk']))
    calls = []
    m.stub(0x8002FC80, lambda mm: calls.append(('timeline', mm.reg('A0'))))
    m.stub(STUB_PRE, lambda mm: calls.append(('pre',)))
    m.stub(STUB_POST, lambda mm: calls.append(('post',)))

    def draw(mm):
        a0 = mm.reg('A0')
        calls.append(('draw', a0, mm.reg('A1'), mm.reg('A2')))
        mm.reg('V0', world['nodes_per'][(a0 - ROOTS) // 0xB0])

    def build(mm):
        # the camera must still be loaded and g_LightSource set to stage+0x5C at this point
        assert mm.r32(0x80060CB8) == STAGE + 0x5C
        calls.append(('build', mm.reg('A0'), mm.reg('A1'), mm.reg('A2')))
    m.stub(0x80013430, build)
    m.stub(0x80029F04, draw)
    m.run(0x8002F1EC)
    vis = list(m.r(VIS, list_len))
    gm = GTEFlag(); set_projection(gm, h)
    load_gte_from(gm, rot, t)
    mvis, mcalls = model_frame_update_b(world, gm)
    core = [c for c in calls if c[0] in ('build', 'draw')]
    order = [c[0] for c in calls if c[0] in ('timeline', 'pre', 'post')]
    return vis, core, order, mvis, mcalls


def make_world(rng, kind=None, count=None, list_len=None, origins=None, cam=None):
    kind = rng.randrange(13) if kind is None else kind
    count = rng.randrange(0, 40) if count is None else count
    list_len = count + rng.choice((0, 0, 0, 1, 3)) if list_len is None else list_len
    list_len = min(list_len, 0x60)
    if origins is None:
        origins = []
        for _ in range(list_len):
            kindo = rng.random()
            if kindo < .5:
                o = (rng.randrange(-6000, 6000), rng.randrange(-3000, 3000), rng.randrange(-8000, 20000))
            else:
                o = tuple(rng.randrange(-0x8000, 0x8000) for _ in range(3))
            origins.append(o)
    cam = cam or (rand_rotation(rng), [rng.randrange(-20000, 20000) for _ in range(3)])
    return dict(kind=kind, count=count, list_len=list_len, origins=origins, cam=cam, rng=rng,
                nodes_per=[rng.randrange(1, 9) for _ in range(list_len)],
                stack_junk=[rng.randrange(2) * rng.randrange(1, 256) for _ in range(0x60)],
                flags=dict(k5=rng.randrange(2), k6=rng.randrange(2)))


class FrameUpdateB(unittest.TestCase):
    def check(self, world, h=H):
        vis, core, order, mvis, mcalls = run_frame_update_b(world, h)
        self.assertEqual(order, ['timeline', 'pre', 'post'])
        self.assertEqual(vis, mvis)
        self.assertEqual(core, mcalls)
        return vis

    def test_random_worlds(self):
        rng = random.Random(20261125)
        for _ in range(150):
            self.check(make_world(rng))

    def test_edges(self):
        """Origins on the camera axis (identity view, translation 0): depth window edges, behind, saturation,
        r-box edges; for kind 0 (K = 0xC0000) and kind 5 (K = 0x240000)."""
        ident = ([[4096, 0, 0], [0, 4096, 0], [0, 0, 4096]], [0, 0, 0])
        cases = []
        for z in (-100, 0, 191, 192, 383, 384, 385, 16767, 16768, 20000, 32767):
            cases.append((0, 0, z))
        # x saturation at z = 384: sx = 256 + x * 384/384 -> clamp past 1023 / -1024
        for x in (766, 767, 768, -1279, -1280, -1281):
            cases.append((x, 0, 384))
        # r-box: z = 4000 (otz 1000): K/otz = 786 (kind 0) / 2359 (kind 5); sx = 256 + x*0.096
        for x in (-10000, -10900, 10000, 13000, 30000):
            cases.append((x, 0, 4000))
        for kind in (0, 5):
            rng = random.Random(kind)
            w = make_world(rng, kind=kind, count=len(cases), list_len=len(cases), origins=cases, cam=ident)
            w['flags'] = dict(k5=0, k6=0)
            vis = self.check(w)
            self.assertEqual(vis[:11], [0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0])   # 384 <= z <= 16767
        # the GTE x clamp rejects even though r would admit it: kind 5, z=384, sx true value 1024
        rng = random.Random(9)
        w = make_world(rng, kind=5, count=2, list_len=2, origins=[(767, 0, 384), (768, 0, 384)], cam=ident)
        w['flags'] = dict(k5=0, k6=0)
        self.assertEqual(self.check(w), [1, 0])

    def test_overrides_and_list_longer_than_count(self):
        rng = random.Random(77)
        for kind in (5, 6, 12):
            for f in (0, 1):
                w = make_world(rng, kind=kind, count=6, list_len=9)
                w['flags'] = dict(k5=f, k6=f)
                self.check(w)

    def test_projection_variants(self):
        rng = random.Random(5)
        for h in (0x100, 0x180, 0x200):
            for _ in range(20):
                self.check(make_world(rng), h)


# ================================================================================================================
# B. Stage_DrawNodeList 80029F04 / Stage_DrawNode 80029DBC
# ================================================================================================================
NODE0, MESHES, OTBIAS, DFLAG, OTVAR = 0x80110000, 0x80120000, 0x80130000, 0x80130400, 0x80140000


def build_tree(rng, n):
    """Random tree: node i has optional sibling/child among later nodes; returns (sibling, child, type) lists."""
    sib, ch = [None] * n, [None] * n
    free = list(range(1, n))
    stack = [0]
    while free and stack:
        p = stack.pop(rng.randrange(len(stack)))
        for slot in (sib, ch):
            if free and rng.random() < .7:
                c = free.pop(0); slot[p] = c; stack.append(c)
    types = [rng.choice((0, 1, 1, 1, 2, 3, 4)) for _ in range(n)]
    return sib, ch, types


def model_draw_node_list(tree, bias, flags, buf, ot0):
    sib, ch, types = tree
    calls, idx = [], [-1]
    fl = [0]

    def walk(i):
        if i is None:
            return
        idx[0] += 1
        f = flags[fl[0]]; fl[0] += 1
        if f and types[i] == 1:
            node = NODE0 + i * 0xB0
            calls.append((MESHES + i * 0x100, 0x80150000 + i * 0x1000 + buf * 0x800, node + 0x2C,
                          (ot0 + 4 * bias[idx[0]]) & 0xFFFFFFFF))
        walk(sib[i]); walk(ch[i])
    walk(0)
    return calls, idx[0] + 1


class DrawNodeList(unittest.TestCase):
    def test_random_trees(self):
        rng = random.Random(42)
        for _ in range(120):
            n = rng.randrange(1, 40)
            tree = build_tree(rng, n)
            bias = [rng.choice((0, 0, 0x180, rng.randrange(-200, 200))) for _ in range(n)]
            flags = [rng.choice((0, 1, 1, 7)) for _ in range(n)]
            buf = rng.randrange(2)
            ot0 = 0x80070000 + rng.randrange(0, 0x1000) * 4
            g = GTEFlag(); m = Machine(g)
            for i in range(n):
                a = NODE0 + i * 0xB0
                put_matrix(m, a + 0x4C, rand_rotation(rng), [1, 2, 3])
                put_matrix(m, a + 0x6C, rand_rotation(rng), [rng.randrange(-9999, 9999) for _ in range(3)])
                m.w32(a + 0x8C, MESHES + i * 0x100)
                m.w32(a + 0x94, NODE0 + tree[0][i] * 0xB0 if tree[0][i] is not None else 0)
                m.w32(a + 0x98, NODE0 + tree[1][i] * 0xB0 if tree[1][i] is not None else 0)
                m.w32(a + 0xA0, tree[2][i])
                m.w32(a + 0xA8, 0x80150000 + i * 0x1000)
                m.w32(a + 0xAC, 0x80150000 + i * 0x1000 + 0x800)
            m.w(OTBIAS, b''.join(struct.pack('<h', v) for v in bias))
            m.w(DFLAG, bytes(flags))
            m.w32(0x8006EE90, buf)
            m.w32(0x8006EE88, ot0)
            calls = []

            def mesh_draw(mm):
                node_screen = None
                a1 = mm.reg('A1')
                sp = mm.reg('SP')
                calls.append((mm.reg('A0'), a1, mm.reg('A2'), mm.r32(0x8006EE88)))
                work = mm.reg('A3')
                assert work == SP - 0x15068 + 0x10, hex(work)
                assert mm.r32(sp + 0x10) == work + 0x7800 and mm.r32(sp + 0x14) == work + 0xB400
                # the GTE holds this node's screen matrix (rotation and translation) and light matrix
                i = (mm.reg('A2') - 0x2C - NODE0) // 0xB0
                scr = mm.r(NODE0 + i * 0xB0 + 0x6C, 0x20)
                rot = struct.unpack('<9h', scr[:18]); t = struct.unpack('<3i', scr[20:])
                assert tuple(g.rot) == rot and tuple(S32(g.c[5 + k]) for k in range(3)) == t
                mm.reg('V0', a1 + 0x40)
            m.stub(0x80029588, mesh_draw)
            v0 = m.run(0x80029F04, (NODE0, OTBIAS, DFLAG))
            mcalls, mcount = model_draw_node_list(tree, bias, flags, buf, ot0)
            self.assertEqual(calls, mcalls)
            self.assertEqual(v0, mcount)
            self.assertEqual(m.r32(0x8006EE88), ot0)        # restored after every node


# ================================================================================================================
# C. Mesh_Draw 80029588 with the real vertex transform and the real GT4 renderer (type 5)
# ================================================================================================================
MESH, VERTS, COPYO, COPYI, PRIMS, PKTS, LIT, WORKB, OTB = (0x80160000, 0x80160200, 0x80161000, 0x80161400,
                                                          0x80162000, 0x80170000, 0x80180000, 0x80190000, 0x801A0000)
ORDER = [0, 6, 2, 4, 8, 1, 7, 3, 5, 9] + list(range(10, 32))
# the jal targets at 80029760..80029C38, in call order (types ORDER)
RENDERERS_IN_CALL_ORDER = [0x80036230, 0x80036310, 0x80036424, 0x80036508, 0x80036618, 0x80036778, 0x80036874,
    0x800369B0, 0x80036AAC, 0x80036BE8, 0x80036D90, 0x80036E44, 0x80036F20, 0x8003703C, 0x80037188, 0x8003728C,
    0x800373B0, 0x80037464, 0x80037534, 0x80037614, 0x80037710, 0x80037824, 0x80037960, 0x80037A14, 0x80037AE4,
    0x80037B98, 0x80037C68, 0x80037D1C, 0x80037DF8, 0x80037EB8, 0x80037F98, 0x8003804C]
STATS = {}


def model_mesh_draw(mesh, screen, g, shared_xy, shared_z, lit, ot_base, pkts):
    """Transliteration of Mesh_Draw + Mesh_TransformVertices + Render_GT4 (stage_render_retail.c)."""
    rot, t = screen
    load_gte_from(g, rot, t)
    verts = mesh['verts']
    xy, z = [0] * 0x80, [0] * 0x80
    n = len(verts)
    i = 0
    while i + 3 <= n - 0 and n - i >= 3:
        for k in range(3):
            g.v[2 * k], g.v[2 * k + 1], g.vz[k] = verts[i + k]
        g.command(0x4A280030)
        for k in range(3):
            xy[i + k] = g.d[12 + k]; z[i + k] = g.d[17 + k]
        i += 3
    while i < n:
        g.v[0], g.v[1], g.vz[0] = verts[i]
        g.command(0x4A180001)
        xy[i] = g.d[14]; z[i] = g.d[19]
        i += 1
    for e in mesh['copy_out']:
        shared_xy[e >> 16] = xy[e & 0xFF]
        shared_z[e >> 16] = z[e & 0xFF] & 0xFFFF
    for e in mesh['copy_in']:
        xy[e >> 16] = shared_xy[e & 0xFFFF]
        z[e >> 16] = U32(S16(shared_z[e & 0xFFFF]))
    ot = dict()
    out = {}
    p = pkts
    for rec in mesh['gt4']:
        w, i01, i23 = rec[:3]
        a, b, c, d = w & 0xFF, (w >> 8) & 0xFF, (w >> 16) & 0xFF, w >> 24
        (x0, y0), (x1, y1), (x2, y2) = [(S16(xy[k]), S16(xy[k] >> 16)) for k in (b, c, d)]
        mac0 = S32(x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1)
        if mac0 > 0:
            slot = ot_base + (((z[b] + z[d]) & 0xFFFFFFFF) >> 3) * 4
            out[p] = dict(xy=(xy[d], xy[a], xy[c], xy[b]), lit=(lit[i01 & 0xFFFF] & 0xFFFFFF, lit[i01 >> 16],
                          lit[i23 & 0xFFFF], lit[i23 >> 16]), slot=slot & 0xFFFFFFFF)
        p += 0x34
    return xy[:n], z[:n], out


class MeshDraw(unittest.TestCase):
    def test_random_meshes(self):
        for qtype in (5, 27):                   # 5 GT4 lit (record 0x18); 27 GT4 baked RGB (record 0x20): the tunnel
            with self.subTest(qtype=qtype):
                self.run_meshes(qtype)

    def run_meshes(self, qtype):
        QREN = {5: 0x80036AAC, 27: 0x80037D1C}[qtype]
        RSZ = {5: 0x18, 27: 0x20}[qtype]
        rng = random.Random(7 + qtype)
        for it in range(60):
            n = rng.randrange(3, 100)
            near = it % 3 == 0          # every third mesh straddles the camera: behind/beside, clamped vertices
            verts = [(rng.randrange(-3000, 3000), rng.randrange(-3000, 3000),
                      rng.randrange(-2000 if near else 300, 8000)) for _ in range(n)]
            nshared = 0x40
            copy_out = [(rng.randrange(nshared) << 16) | rng.randrange(n) for _ in range(rng.randrange(0, 6))]
            copy_in = [(rng.randrange(n) << 16) | rng.randrange(nshared) for _ in range(rng.randrange(0, 6))]
            gt4 = []
            for _ in range(rng.randrange(1, 40)):
                w = sum(rng.randrange(n) << (8 * k) for k in range(4))
                gt4.append((w, rng.getrandbits(32) & 0x003F003F, rng.getrandbits(32) & 0x003F003F))
            counts = [0] * 32
            counts[qtype] = len(gt4)
            for k in rng.sample([k for k in range(32) if k not in (5, 27)], 3):
                counts[k] = rng.randrange(1, 5)
            screen = (rand_rotation(rng), [rng.randrange(-500, 500), rng.randrange(-500, 500), rng.randrange(-300, 3000)])
            g = GTEFlag(); set_projection(g)
            m = Machine(g)
            load_gte_from(g, *screen)
            hdr = bytearray(0x120)
            struct.pack_into('<IIIII', hdr, 0, 1, VERTS, 0x80163000, COPYO, COPYI)
            for k in range(32):
                struct.pack_into('<I', hdr, 0x14 + 4 * k, PRIMS + k * 0x1000)
            struct.pack_into('<iiiiii', hdr, 0x94, n, 3, 2, 0, len(copy_out), len(copy_in))
            struct.pack_into('<32h', hdr, 0xAC, *counts)
            m.w(MESH, hdr)
            m.w(VERTS, b''.join(struct.pack('<hhhh', *v, 0) for v in verts))
            m.w(COPYO, b''.join(struct.pack('<I', e) for e in copy_out))
            m.w(COPYI, b''.join(struct.pack('<I', e) for e in copy_in))
            m.w(PRIMS + qtype * 0x1000, b''.join(struct.pack('<IIIIII', w, a, b, 0, 0, 0) + bytes(RSZ - 0x18)
                                                 for w, a, b in gt4))
            lit = [rng.getrandbits(32) for _ in range(0x40)]
            shared_xy = [rng.getrandbits(32) for _ in range(nshared)]
            shared_z = [rng.randrange(0x4000) for _ in range(nshared)]   # negative z would index outside the OT
            m.w(LIT, b''.join(struct.pack('<I', v) for v in lit))
            m.w(WORKB, b''.join(struct.pack('<I', v) for v in shared_xy))
            m.w(WORKB + 0x7800, b''.join(struct.pack('<H', v) for v in shared_z))
            pk = bytes(rng.getrandbits(8) for _ in range(0x34 * len(gt4)))
            m.w(PKTS, pk)
            m.w(OTB, bytes(rng.getrandbits(8) for _ in range(0x2000)))
            ot_now = OTB + 0x180 + 0x40
            otmem = m.r(OTB, 0x10000)
            m.w32(0x8006EE88, ot_now)
            calls = []

            def light(mm):
                calls.append(('light', mm.reg('A0'), mm.reg('A1'), mm.reg('A2'), mm.reg('A3')))

            def other(addr):
                def f(mm):
                    sp = mm.reg('SP')
                    calls.append((addr, mm.reg('A0'), mm.reg('A1'), mm.reg('A2'), mm.reg('A3'),
                                  mm.r32(sp + 0x10), mm.r32(sp + 0x14), mm.r32(sp + 0x18)))
                    mm.reg('V0', mm.reg('A1'))
                return f
            m.stub(0x8003602C, light)
            renderers = RENDERERS_IN_CALL_ORDER
            for a in renderers:
                if a != QREN:
                    m.stub(a, other(a))
            # Mesh_Draw(mesh, packets, third, shared_xy, sp10 shared_z, sp14 lit)
            m.w32(SP + 0x10, WORKB + 0x7800); m.w32(SP + 0x14, LIT)
            v0 = m.run(0x80029588, (MESH, PKTS, 0xDEADBEEF, WORKB))
            gm = GTEFlag(); set_projection(gm)
            mxy, mz, out = model_mesh_draw(dict(verts=verts, copy_out=copy_out, copy_in=copy_in, gt4=gt4), screen, gm,
                                           list(shared_xy), list(shared_z), lit, ot_now - 0x180, PKTS)
            scratch_xy = list(struct.unpack('<%dI' % n, m.r(0x1F800000, 4 * n)))
            zbuf = 0x1F800200 if n + len(copy_in) < 0x81 else None
            if zbuf:
                self.assertEqual(list(struct.unpack('<%dI' % n, m.r(zbuf, 4 * n))), mz)
            self.assertEqual(scratch_xy, mxy)
            # renderer order and arguments (all 32 called, non-GT4 recorded)
            rec = [c for c in calls if c[0] != 'light']
            expect = [a for a in renderers if a != QREN]
            self.assertEqual([c[0] for c in rec], expect)
            for c in rec:
                k = ORDER[renderers.index(c[0])]
                self.assertEqual(c[1], counts[k])
                self.assertEqual((c[3], c[4], c[7]), (PRIMS + k * 0x1000, 0x1F800000, ot_now - 0x180))
            self.assertEqual(calls[0], ('light', 0x80163000, LIT + 3 * 4, 2, 0))
            # GT4 packets: submitted quads carry the model's xy/colours and are linked into the model's slot
            slots = {}
            for i in range(len(gt4)):
                a = PKTS + i * 0x34
                if a in out:
                    sl = out[a]['slot']
                    prev = slots.get(sl, struct.unpack_from('<I', otmem, sl - OTB)[0])
                    self.assertEqual(struct.unpack('<I', m.r(a, 4))[0] & 0xFFFFFF, prev & 0xFFFFFF)
                    slots[sl] = a & 0xFFFFFF
            for sl, v in slots.items():
                self.assertEqual(m.r32(sl), v)
            for i in range(len(gt4)):
                a = PKTS + i * 0x34
                words = struct.unpack('<13I', m.r(a, 0x34))
                old = struct.unpack('<13I', pk[i * 0x34:(i + 1) * 0x34])
                if a in out:
                    e = out[a]
                    self.assertEqual((words[2], words[5], words[8], words[11]), e['xy'])
                    if qtype == 5:
                        self.assertEqual(words[1] & 0xFFFFFF, e['lit'][0])
                        self.assertEqual((words[7], words[10], words[4]), e['lit'][1:])
                    else:                                  # baked colours: the renderer leaves them alone
                        self.assertEqual((words[1], words[4], words[7], words[10]), (old[1], old[4], old[7], old[10]))
                    self.assertEqual(words[0] >> 24, old[0] >> 24)
                else:
                    self.assertEqual(words, old)                  # culled: packet untouched
            self.assertEqual(v0, PKTS + 0x34 * len(gt4))


# ================================================================================================================
# D. Camera_BuildView 80017A50: conditions, call sequence, aspect scaling
# ================================================================================================================
class CameraBuildView(unittest.TestCase):
    def test_conditions_and_aspect(self):
        rng = random.Random(3)
        for it in range(200):
            g = GTEFlag(); m = Machine(g)
            kind = rng.choice((0, 2, 5, 5, 7))
            pos = [rng.randrange(-30000, 30000) for _ in range(3)]
            dist = rng.randrange(-0x8000, 0x8000)
            quarter = rng.randrange(2)
            roll, shake = rng.randrange(-4096, 4096), rng.randrange(-200, 200)
            sh1, sh2 = rng.choice((0, 0, 3)), rng.choice((0, 0, 5))
            e3e8, e3ea, e4cc = rng.choice((0, 0, 1)), rng.choice((0, 7)), rng.choice((0, 0, 1))
            for a, v in ((0x8005E538, pos[0]), (0x8005E53C, pos[1]), (0x8005E540, pos[2]), (0x8005E560, roll),
                         (0x8005E4C0, shake), (0x8005E4CC, e4cc)):
                m.w32(a, v)
            m.w(0x8005E548, struct.pack('<h', dist)); m.w(0x8005E4C4, bytes([quarter]))
            m.w(0x8005FC36, struct.pack('<h', sh1)); m.w(0x8005FC68, struct.pack('<h', sh2))
            m.w(0x8005E3E8, bytes([e3e8])); m.w(0x8005E3EA, struct.pack('<h', e3ea))
            m.w32(0x8008A2C8, STAGE); m.w(STAGE, bytes([kind]))
            rot = rand_rotation(rng)
            calls = []

            def rotmatrix(mm):
                calls.append(('RotMatrix', mm.reg('A0'), mm.reg('A1')))
                put_matrix(mm, mm.reg('A1'), rot, [0, 0, 0])

            def rotz(mm):
                calls.append(('RotMatrixZ', S32(mm.reg('A0')), mm.reg('A1')))

            def apply(mm):
                v = struct.unpack('<3i', mm.r(mm.reg('A1'), 12))
                calls.append(('ApplyMatrixLV', mm.reg('A0'), mm.reg('A1'), mm.reg('A2'), v))
                mm.w(mm.reg('A2'), struct.pack('<3i', v[1] // 3, v[2] // 5, v[0] // 7))

            def concat(mm):
                calls.append(('Concat', mm.reg('A0')))
            m.stub(0x8004633C, rotmatrix); m.stub(0x80046E2C, rotz); m.stub(0x8004588C, apply)
            m.stub(0x80017DE8, concat)
            m.run(0x80017A50)
            # model (stage_render_retail.c Camera_BuildView)
            d = (dist >> 2) if quarter else dist
            v = (-pos[0], -pos[1], S32(-pos[2] - d))
            r_ = roll + (shake if (sh1 or sh2) else 0)
            compose = (e3ea == 0) if e3e8 else (e4cc != 0 or kind != 5)
            exp = [('RotMatrix', 0x8005E530, 0x8005E500), ('RotMatrixZ', S32(r_), 0x8005E500),
                   ('ApplyMatrixLV', 0x8005E500, 0x1F800010, 0x1F800000, v)]
            if compose:
                exp.append(('Concat', STAGE + 0x34))
            self.assertEqual(calls, exp)
            t = (v[1] // 3, v[2] // 5, v[0] // 7)
            got = m.r(0x8005E4D0, 0x20)
            grot = struct.unpack('<9h', got[:18]); gt = struct.unpack('<3i', got[20:])
            aspect = (0x199A, 0x1000, 0x1000)
            mrot = tuple(max(-0x8000, min(0x7FFF, (aspect[i] * rot[i][j]) >> 12)) for i in range(3) for j in range(3))
            x = S32(t[0] * 0x199A)
            mt = (((x + 0xFFF) if x < 0 else x) >> 12, t[1], t[2])
            self.assertEqual(grot, mrot)
            self.assertEqual(gt, mt)




# ================================================================================================================
# E. All 32 primitive renderers 80036230..8003804C vs the layout table (tools/renderer_spec.py)
# ================================================================================================================
class Renderers(unittest.TestCase):
    """The layout of each renderer is inferred once from marker inputs; the table-driven model must then reproduce
    the retail renderer on random primitives: packet bytes (culled packets untouched), OT links and the returned
    cursor, including back faces, shared ordering-table slots and repeated vertices."""

    def test_all_types_random(self):
        import renderer_spec as RS
        for typ in range(32):
            with self.subTest(type=typ):
                spec = RS.infer(Machine, typ)
                rng = random.Random(1000 + typ)
                for it in range(25):
                    count = rng.randrange(1, 24)
                    nv = 40
                    prims = bytearray()
                    for _ in range(count):
                        w0 = sum(rng.randrange(nv) << (8 * k) for k in range(4))
                        rec = struct.pack('<I', w0) + b''.join(struct.pack('<H', rng.randrange(64))
                                                              for _ in range((spec['rec'] - 4) // 2))
                        prims += rec
                    xy = [((rng.randrange(-1024, 1024) & 0xFFFF) << 16) | (rng.randrange(-1024, 1024) & 0xFFFF)
                          for _ in range(nv)]
                    z = [rng.randrange(0, 0x8000) for _ in range(nv)]
                    lit = [rng.getrandbits(32) for _ in range(64)]
                    pk = bytes(rng.getrandbits(8) for _ in range(spec['pkt'] * count))
                    ot = bytes(rng.getrandbits(8) for _ in range(0x10400))
                    v0, rp, ro, _ = RS.run(Machine, typ, count, bytes(prims), xy, z, lit, pk, ot)
                    mv0, mp, mo = RS.model(spec, count, bytes(prims), xy, z, lit, pk, ot)
                    self.assertEqual(v0, mv0)
                    self.assertEqual(rp, mp)
                    self.assertEqual(ro, mo)



# ================================================================================================================
# F. Mesh_LightNormals 8003602C (hand-written) vs the readable C's per-normal loop
# ================================================================================================================
GROUPS, LITOUT = 0x80150000, 0x80158000


def model_light_normals(g, groups, ga, gb):
    """Transliteration of Mesh_LightNormals in stage_render_retail.c. groups: list of (kind, colour_word, normals)."""
    out = []
    for kind, colour, normals in groups:
        if kind == 'a':
            g.mtc2(6, colour)                          # RGBC = the group's colour word (its top byte is the GPU code)
            for (x, y, zz) in normals:
                g.v[0], g.v[1], g.vz[0] = x, y, zz
                g.command(0x4AE80413)                  # NCDS sf=1 lm=1 (NCDT does three of these)
                out.append(g.rgb[2])
        else:
            g.mtc2(6, colour & 0xFFFFFF)               # RGBC with code 0; top byte = power count
            power = colour >> 24
            for (x, y, zz) in normals:
                g.v[0], g.v[1], g.vz[0] = x, y, zz
                g.command(0x4A4A6412)                  # MVMVA LLM * V0, no translation, sf=1 lm=1
                for _ in range(power):
                    g.command(0x4AA80428)              # SQR
                g.command(0x4B280414)                  # CDP
                out.append(g.rgb[2])
    return out


class LightNormals(unittest.TestCase):
    def test_random_groups(self):
        rng = random.Random(11)
        for it in range(80):
            ga, gb = rng.randrange(0, 5), rng.randrange(0, 4)
            groups, blob = [], b''
            for k in range(ga + gb):
                kind = 'a' if k < ga else 'b'
                n = rng.randrange(1, 11) if kind == 'a' else rng.randrange(1, 6)
                colour = rng.getrandbits(24) | (rng.choice((0x30, 0x34, 0x3C)) << 24 if kind == 'a'
                                                  else rng.randrange(1, 4) << 24)
                normals = []
                for _ in range(n):
                    import math
                    a, b = rng.uniform(0, 6.283), rng.uniform(-1.5, 1.5)
                    normals.append((int(4096 * math.cos(a) * math.cos(b)), int(4096 * math.sin(b)),
                                    int(4096 * math.sin(a) * math.cos(b))))
                groups.append((kind, colour, normals))
                blob += struct.pack('<II', colour, n) + b''.join(struct.pack('<hhhh', *v, 0) for v in normals)
            blob += bytes(64)                          # retail reads a little past the last group (pipelined loads)
            seed = dict()
            for r in range(8, 13):
                seed[r] = rng.getrandbits(32)          # light matrix
            for r in range(16, 21):
                seed[r] = rng.getrandbits(32) & 0x0FFF0FFF   # colour matrix (modest gains)
            bk = [rng.randrange(0, 0x800) for _ in range(3)]
            fc = [rng.randrange(0, 0x100) for _ in range(3)]
            ir0 = rng.randrange(0, 0x1001)

            def setup(g):
                for r, v in seed.items():
                    g.ctc2(r, v)
                for i in range(3):
                    g.ctc2(13 + i, bk[i] << 4); g.ctc2(21 + i, fc[i] << 4)
                g.ir[0] = ir0
            g = GTEFlag(); setup(g)
            m = Machine(g)
            m.w(GROUPS, blob)
            m.w(LITOUT, bytes([0xEE]) * 0x400)
            m.run(0x8003602C, (GROUPS, LITOUT, ga, gb))
            nout = sum(len(x[2]) for x in groups)
            got = list(struct.unpack('<%dI' % nout, m.r(LITOUT, 4 * nout)))
            self.assertEqual(m.r(LITOUT + 4 * nout, 4), bytes([0xEE]) * 4)      # nothing written past the outputs
            gm = GTEFlag(); setup(gm)
            self.assertEqual(got, model_light_normals(gm, groups, ga, gb))



# ================================================================================================================
# G. Object_BuildMatrices 80013430 (game code) with the PsyQ matrix routines stubbed by the same Python maths
# ================================================================================================================
OBJN, LOCALM, PARENTM, SCALEV = 0x80110000, 0x80118000, 0x8011C000, 0x8011C100


def mat_read(m, a):
    b = m.r(a, 0x20)
    return [list(struct.unpack_from('<3h', b, 6 * i)) for i in range(3)], list(struct.unpack_from('<3i', b, 0x14))


def mat_write(m, a, rot, t):
    put_matrix(m, a, rot, t)


def comp(a, b):
    """PsyQ CompMatrix: r = a*b (rotation >> 12), r.t = a.rot * b.t >> 12 + a.t (model; same maths for both sides)."""
    (ar, at), (br, bt) = a, b
    rr = [[S16((sum(ar[i][k] * br[k][j] for k in range(3))) >> 12) for j in range(3)] for i in range(3)]
    rt = [S32(((sum(ar[i][k] * bt[k] for k in range(3))) >> 12) + at[i]) for i in range(3)]
    return rr, rt


def model_build(nodes, root, parent, scale, cam, light, writes):
    """Transliteration of Object_BuildMatrices (stage_render_retail.c) over a dict node -> fields."""
    if root is None:
        return
    n = nodes[root]
    child_scale = [(scale[k] * n['s'][k]) >> 12 for k in range(3)]
    lr, lt = n['local']
    wt = [S32((lt[k] * scale[k]) >> 12) for k in range(3)]
    composed = comp(parent, (lr, wt))
    world_r = [[S16((composed[0][i][j] * S16(child_scale[j])) >> 12) for j in range(3)] for i in range(3)]   # columns
    light_r = comp(light, (composed[0], [0, 0, 0]))[0]
    screen = comp(cam, (world_r, composed[1]))
    writes.append((root, composed, light_r, (world_r, composed[1]), screen))
    model_build(nodes, n['sib'], parent, scale, cam, light, writes)
    model_build(nodes, n['child'], composed, child_scale, cam, light, writes)


class BuildMatrices(unittest.TestCase):
    def test_random_trees(self):
        rng = random.Random(21)
        for it in range(60):
            n = rng.randrange(1, 16)
            tree = build_tree(rng, n)
            g = GTEFlag(); m = Machine(g)
            nodes = {}
            for i in range(n):
                a = OBJN + i * 0xB0
                lr = [[rng.randrange(-4096, 4097) for _ in range(3)] for _ in range(3)]
                lt = [rng.randrange(-3000, 3000) for _ in range(3)]
                sc = [rng.choice((4096, 4096, rng.randrange(2048, 8192))) for _ in range(3)]
                mat_write(m, LOCALM + i * 0x20, lr, lt)
                m.w(a + 8, struct.pack('<3i', *sc))
                m.w32(a + 0x28, LOCALM + i * 0x20)
                m.w32(a + 0x94, OBJN + tree[0][i] * 0xB0 if tree[0][i] is not None else 0)
                m.w32(a + 0x98, OBJN + tree[1][i] * 0xB0 if tree[1][i] is not None else 0)
                nodes[a] = dict(local=(lr, lt), s=sc, sib=OBJN + tree[0][i] * 0xB0 if tree[0][i] is not None else None,
                                child=OBJN + tree[1][i] * 0xB0 if tree[1][i] is not None else None)
            parent = ([[rng.randrange(-4096, 4097) for _ in range(3)] for _ in range(3)], [rng.randrange(-9000, 9000) for _ in range(3)])
            cam = (rand_rotation(rng), [rng.randrange(-9000, 9000) for _ in range(3)])
            light = ([[rng.randrange(-4096, 4097) for _ in range(3)] for _ in range(3)], [0, 0, 0])
            scale = [rng.choice((4096, rng.randrange(2048, 8192))) for _ in range(3)]
            mat_write(m, PARENTM, *parent); m.w(SCALEV, struct.pack('<3i', *scale))
            mat_write(m, 0x8005E4D0, *cam); mat_write(m, 0x80130000, *light); m.w32(0x80060CB8, 0x80130000)
            calls = []

            def stub_comp(mm):
                a0, a1, a2 = mm.reg('A0'), mm.reg('A1'), mm.reg('A2')
                r = comp(mat_read(mm, a0), mat_read(mm, a1))
                calls.append(('comp', a0, a1, a2)); mat_write(mm, a2, *r)

            def stub_mul0(mm):
                a0, a1, a2 = mm.reg('A0'), mm.reg('A1'), mm.reg('A2')
                (ar, _), (br, _) = mat_read(mm, a0), mat_read(mm, a1)
                rr = comp((ar, [0, 0, 0]), (br, [0, 0, 0]))[0]
                old_t = mat_read(mm, a2)[1]
                calls.append(('mul0', a0, a1, a2)); mat_write(mm, a2, rr, old_t)
            m.stub(0x8004572C, stub_comp); m.stub(0x8004561C, stub_mul0)
            m.run(0x80013430, (OBJN, PARENTM, SCALEV))
            writes = []
            model_build(nodes, OBJN, parent, scale, cam, light, writes)
            for (a, composed, light_r, world, screen) in writes:
                self.assertEqual(mat_read(m, a + 0x2C), (world[0], world[1]), hex(a))
                self.assertEqual(mat_read(m, a + 0x4C)[0], light_r, hex(a))
                self.assertEqual(mat_read(m, a + 0x6C), (screen[0], screen[1]), hex(a))
            self.assertEqual(len([c for c in calls if c[0] == 'comp']), 2 * len(writes))


if __name__ == '__main__':
    import atexit
    atexit.register(lambda: print('visibility decisions exercised:', STATS))
    unittest.main()
