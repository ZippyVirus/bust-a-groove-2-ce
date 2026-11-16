"""Run the retail dispatcher tail and the replacement on the same mesh and compare the results.

A small R3000 interpreter (branch delay slots, one-instruction load delay) executes
0x80029624-0x80029C40 of each version: the two seam-vertex copy loops, then the renderer calls.
Renderers are modelled as the real ones behave at the boundary: count 0 returns the packet pointer
unchanged; otherwise the call is recorded with its arguments and stack slots, clobbers the registers
a renderer may clobber, and returns a new packet pointer. Both versions must leave the same bytes in
every buffer, make the same non-empty calls in the same order, and return the same packet pointer.
"""
import random
import struct
import unittest

import mesh_draw_skip as m

SP, MESH, OT_BASE = 0x801FF000, 0x80100000, 0x80070000
WORK, SCRATCH, DEPTH = 0x80180000, 0x1F800000, 0x1F800200
WORK16 = WORK + 0x7800
TABLE1, TABLE2 = 0x80110000, 0x80111000
EXE = m.EXE.read_bytes()
CHAIN = m.original_chain(EXE)
RENDERERS = {f for _, _, f in CHAIN}
CLOBBER = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25]  # v0-v1, a0-a3, t0-t9


def simm(w):
    return (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF


def original(ot_offset):
    old = EXE[m.COPY_START - 0x80010000 + 0x800:m.END - 0x80010000 + 0x800]
    if ot_offset != -0x1178:
        old = old.replace(struct.pack('<I', 0x8E42EE88),
                          struct.pack('<I', 0x8E420000 | ot_offset & 0xFFFF))
    return old


def run(code, ot_offset, scene, rng, no_render=0):
    counts, table1, table2, fill = scene
    mem = {}

    def put(a, v, n):
        for i in range(n):
            mem[a + i] = (v >> (8 * i)) & 255

    def get(a, n):
        return sum(mem.get(a + i, 0) << (8 * i) for i in range(n))

    for i, b in enumerate(code):
        mem[m.COPY_START + i] = b
    for (c, l, _), n in zip(CHAIN, counts):
        put(MESH + c, n, 2)
        put(MESH + l, 0x80200000 + c * 0x100, 4)
    put(MESH + 0xA4, len(table1), 4); put(MESH + 0x0C, TABLE1, 4)
    put(MESH + 0xA8, len(table2), 4); put(MESH + 0x10, TABLE2, 4)
    for i, e in enumerate(table1):
        put(TABLE1 + 4 * i, e, 4)
    for i, e in enumerate(table2):
        put(TABLE2 + 4 * i, e, 4)
    for base, size in ((SCRATCH, 0x200), (DEPTH, 0x200), (WORK, 0x400), (WORK16, 0x200)):
        for a in range(base, base + size, 4):
            put(a, fill(a), 4)
    put(OT_BASE + ot_offset, 0x80180000, 4)
    put(SP + m.NO_RENDER, no_render, 4)
    reg = [0] * 32
    reg[16], reg[17], reg[19], reg[20], reg[21] = MESH, DEPTH, 0x80123450, WORK16, SCRATCH
    reg[22], reg[23], reg[29] = WORK, 0x800C0000, SP
    for r in (2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 18):
        reg[r] = rng.getrandbits(32)
    calls, pc, delayed, load = [], m.COPY_START, None, None
    for _ in range(200000):
        if pc == m.EPILOGUE:
            # The outgoing-argument area 0-0x1F(sp) is dead after the epilogue (the original also
            # stores slot 0x18 before empty calls, and renderers save s0/s1 at 0-8), so skip it.
            snapshot = {a: v for a, v in mem.items()
                        if not (m.COPY_START <= a < m.END or SP <= a < SP + 0x20)}
            return calls, reg[2], reg[18], snapshot
        if pc in RENDERERS:  # behave like the renderer and return to ra
            if reg[4]:
                calls.append((pc, reg[4], reg[5], reg[6], reg[7],
                              get(reg[29] + 0x10, 4), get(reg[29] + 0x14, 4), get(reg[29] + 0x18, 4)))
                result = (reg[5] + 0x40 * reg[4]) & 0xFFFFFFFF
                for r in CLOBBER:
                    reg[r] = rng.getrandbits(32)
                reg[2] = result
                put(reg[29], rng.getrandbits(32), 4)  # renderers save s0/s1 in the arg homes
            else:
                reg[11], reg[2] = 0, reg[5]
            pc, delayed, load = reg[31], None, None
            continue
        w = struct.unpack_from('<I', code, pc - m.COPY_START)[0]
        op, rs, rt, rd, sa, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
        addr = (reg[rs] + simm(w)) & 0xFFFFFFFF
        nxt = delayed if delayed is not None else pc + 4
        target, new_load, write = None, None, None
        if w == 0:
            pass
        elif op == 0 and fn == 0:
            write = rd, (reg[rt] << sa) & 0xFFFFFFFF
        elif op == 0 and fn == 2:
            write = rd, reg[rt] >> sa
        elif op == 0 and fn == 0x21:
            write = rd, (reg[rs] + reg[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 0x23:
            write = rd, (reg[rs] - reg[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 0x25:
            write = rd, reg[rs] | reg[rt]
        elif op == 0 and fn == 0x2A:
            sv = lambda v: v - (1 << 32) if v & 0x80000000 else v
            write = rd, int(sv(reg[rs]) < sv(reg[rt]))
        elif op == 0 and fn == 9:
            write, target = (rd, pc + 8), reg[rs]
        elif op == 2:
            target = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op == 3:
            write, target = (31, pc + 8), (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op in (4, 5):
            if (reg[rs] == reg[rt]) == (op == 4):
                target = (pc + 4 + simm(w) * 4) & 0xFFFFFFFF
        elif op == 6:
            if reg[rs] == 0 or reg[rs] & 0x80000000:
                target = (pc + 4 + simm(w) * 4) & 0xFFFFFFFF
        elif op == 9:
            write = rt, (reg[rs] + simm(w)) & 0xFFFFFFFF
        elif op == 10:
            sv = lambda v: v - (1 << 32) if v & 0x80000000 else v
            write = rt, int(sv(reg[rs]) < simm(w))
        elif op == 12:
            write = rt, reg[rs] & (w & 0xFFFF)
        elif op == 15:
            write = rt, (w & 0xFFFF) << 16
        elif op == 33:
            v = get(addr, 2)
            new_load = rt, (v - 0x10000 if v & 0x8000 else v) & 0xFFFFFFFF
        elif op == 37:
            new_load = rt, get(addr, 2)
        elif op == 35:
            new_load = rt, get(addr, 4)
        elif op == 41:
            put(addr, reg[rt], 2)
        elif op == 43:
            put(addr, reg[rt], 4)
        else:
            raise AssertionError(f'unhandled {w:08X} at {pc:08X}')
        if load and load[0]:
            reg[load[0]] = load[1]
        if write and write[0]:
            reg[write[0]] = write[1]
        load = new_load
        delayed, pc = target, nxt
    raise AssertionError('did not reach the epilogue')


def scenes(rng):
    for trial in range(400):
        counts = [rng.choice([0] * 9 + [rng.randrange(1, 300)]) for _ in range(32)]
        if trial % 3 == 0:
            counts[10:] = [0] * 22                  # the common case: no rare types
        if trial == 0:
            counts = [0] * 32
        elif trial == 1:
            counts = [rng.randrange(1, 50) for _ in range(32)]
        elif trial == 2:
            counts = [0] * 31 + [7]                 # only the last rare type
        n1, n2 = rng.choice([0, 0, 1, 5, 40]), rng.choice([0, 0, 1, 5, 40])
        table1 = [rng.randrange(0x100) << 16 | rng.randrange(0x100) for _ in range(n1)]
        table2 = [rng.randrange(0x100) << 16 | rng.randrange(0x100) for _ in range(n2)]
        seed = rng.getrandbits(32)
        yield counts, table1, table2, (lambda a, s=seed: (a * 2654435761 ^ s) & 0xFFFFFFFF)


UNR = [max(0, (0x40000 // (i + 0x100) + 1) // 2 - 0x101) for i in range(0x101)]


def rtps(rot, tr, v, h=384, ofx=256 << 16, ofy=120 << 16):
    """The GTE's RTPS (sf = 1, lm = 0) as psx-spx documents it, with the UNR divide: (sx, sy, sz3)."""
    sat = lambda x, lo, hi: max(lo, min(hi, x))
    mac = [(tr[i] * 0x1000 + sum(rot[i][j] * v[j] for j in range(3))) >> 12 for i in range(3)]
    ir = [sat(x, -0x8000, 0x7FFF) for x in mac]
    sz = sat(mac[2], 0, 0xFFFF)
    if h < sz * 2:
        z = 16 - sz.bit_length()
        n, d = h << z, sz << z
        u = UNR[(d - 0x7FC0) >> 7] + 0x101
        d = (0x2000080 - d * u) >> 8
        d = (0x0000080 + d * u) >> 8
        q = min(0x1FFFF, (n * d + 0x8000) >> 16)
    else:
        q = 0x1FFFF
    return sat((q * ir[0] + ofx) >> 16, -0x400, 0x3FF), sat((q * ir[1] + ofy) >> 16, -0x400, 0x3FF), sz


def execute(mem, reg, pc, stops, rot=None, limit=20000):
    """Run R3000 code from the byte dictionary `mem` until pc reaches one of `stops` (branch delay slots, one-instruction
    load delay, the GTE transfers and RTPS that CE_MeshBoxCull uses). Returns (pc, GTE control registers written)."""
    def put(a, v, n):
        for i in range(n):
            mem[a + i] = (v >> (8 * i)) & 255

    def get(a, n):
        return sum(mem.get(a + i, 0) << (8 * i) for i in range(n))

    ctl, data = {}, {}
    s16 = lambda v: (v & 0xFFFF) - 0x10000 if v & 0x8000 else v & 0xFFFF
    s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
    delayed, load = None, None
    for _ in range(limit):
        if pc in stops and delayed is None:
            if load and load[0]:
                reg[load[0]] = load[1]
            return pc, ctl
        w = get(pc, 4)
        op, rs, rt, rd, sa, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
        addr = (reg[rs] + simm(w)) & 0xFFFFFFFF
        nxt = delayed if delayed is not None else pc + 4
        target, new_load, write = None, None, None
        if w == 0:
            pass
        elif w == 0x4A180001:
            v = [s16(data[0]), s16(data[0] >> 16), s16(data[1])]
            sx, sy, sz = rtps(rot, [s32(ctl[r]) for r in (5, 6, 7)], v)
            data[14], data[19] = (sy & 0xFFFF) << 16 | sx & 0xFFFF, sz
        elif op == 0x12 and rs == 6:
            ctl[rd] = reg[rt]
        elif op == 0x12 and rs == 4:
            data[rd] = reg[rt]
        elif op == 0x12 and rs == 0:
            new_load = rt, data[rd]
        elif op == 0 and fn == 0:
            write = rd, (reg[rt] << sa) & 0xFFFFFFFF
        elif op == 0 and fn == 2:
            write = rd, reg[rt] >> sa
        elif op == 0 and fn == 3:
            write = rd, (s32(reg[rt]) >> sa) & 0xFFFFFFFF
        elif op == 0 and fn == 8:
            target = reg[rs]
        elif op == 0 and fn == 0x21:
            write = rd, (reg[rs] + reg[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 0x23:
            write = rd, (reg[rs] - reg[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 0x24:
            write = rd, reg[rs] & reg[rt]
        elif op == 0 and fn == 0x25:
            write = rd, reg[rs] | reg[rt]
        elif op == 0 and fn == 0x2B:
            write = rd, int(reg[rs] < reg[rt])
        elif op == 1 and rt == 1:
            if not reg[rs] & 0x80000000:
                target = (pc + 4 + simm(w) * 4) & 0xFFFFFFFF
        elif op == 2:
            target = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op == 3:
            write, target = (31, pc + 8), (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op in (4, 5):
            if (reg[rs] == reg[rt]) == (op == 4):
                target = (pc + 4 + simm(w) * 4) & 0xFFFFFFFF
        elif op == 9:
            write = rt, (reg[rs] + simm(w)) & 0xFFFFFFFF
        elif op == 10:
            write = rt, int(s32(reg[rs]) < simm(w))
        elif op == 12:
            write = rt, reg[rs] & (w & 0xFFFF)
        elif op == 13:
            write = rt, reg[rs] | (w & 0xFFFF)
        elif op == 14:
            write = rt, reg[rs] ^ (w & 0xFFFF)
        elif op == 15:
            write = rt, (w & 0xFFFF) << 16
        elif op == 33:
            new_load = rt, s16(get(addr, 2)) & 0xFFFFFFFF
        elif op == 37:
            new_load = rt, get(addr, 2)
        elif op == 35:
            new_load = rt, get(addr, 4)
        elif op == 43:
            put(addr, reg[rt], 4)
        else:
            raise AssertionError(f'unhandled {w:08X} at {pc:08X}')
        if load and load[0]:
            reg[load[0]] = load[1]
        if write and write[0]:
            reg[write[0]] = write[1]
        load = new_load
        delayed, pc = target, nxt
    raise AssertionError('no stop address reached')


def load(mem, address, code):
    for i, b in enumerate(code):
        mem[address + i] = b


def run_box_cull(code, rot, tr, lo, hi, seams=(0, 0), shared=15):
    """Execute CE_MeshBoxCull from the built range. seams = (copy-out, copy-in) counts, shared = the object's seam-side
    word before the call. Returns (word stored for the mesh draw's third argument, v0 = the box's own sides,
    the object's seam-side word afterwards, translation loaded into the GTE)."""
    MATRIX, RA, LIST, WORKHI, FRAME = 0x80120000, 0x80001000, 0x801F8000, 0x80190000, 0x801F0000
    mem = {}
    load(mem, m.COPY_START, code)
    put = lambda a, v, n: load(mem, a, (v & (1 << 8 * n) - 1).to_bytes(n, 'little'))
    for i in range(3):
        put(MATRIX + 0x14 + 4 * i, tr[i], 4)
        put(MESH + 0xF0 + 2 * i, lo[i], 2)
        put(MESH + 0xF8 + 2 * i, hi[i], 2)
    put(MESH + 0xA4, seams[0], 4); put(MESH + 0xA8, seams[1], 4)
    put(WORKHI + 0x5048, LIST, 4); put(LIST, shared, 4); put(FRAME + m.NODE_FLAG, 0x55555555, 4)
    reg = [0] * 32
    reg[4], reg[17], reg[18], reg[29], reg[31] = MATRIX, MESH, WORKHI, FRAME, RA
    pc, ctl = execute(mem, reg, m.BOX_CULL, {RA}, rot)
    s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
    word = lambda a: s32(sum(mem.get(a + i, 0) << (8 * i) for i in range(4)))
    return word(FRAME + m.NODE_FLAG), reg[2], word(LIST), [s32(ctl.get(r, 0)) for r in (5, 6, 7)]


def box_sides(rot, tr, lo, hi):
    """The rule of CE_MeshBoxCull's docstring on the eight corners, in the routine's order: sides shared by all."""
    sides = 15
    for k in range(7, -1, -1):
        c = [hi[i] if k >> i & 1 else lo[i] for i in range(3)]
        sx, sy, sz = rtps(rot, tr, c)
        if sz >= 0x8000:
            return 0
        sides &= (sx < -m.GUARD) | (sx >= 512 + m.GUARD) << 1 | (sy < -m.GUARD) << 2 | (sy >= 240 + m.GUARD) << 3
        if not sides:
            break
    return sides


def box_scenes(rng):
    """Camera-like matrices (4.12 rotations, the x row scaled 1.6 or 1.2) and boxes around and off the view."""
    import math
    for trial in range(1500):
        a, b, c = (rng.uniform(-math.pi, math.pi) for _ in range(3))
        ca, sa, cb, sb, cc, sc = math.cos(a), math.sin(a), math.cos(b), math.sin(b), math.cos(c), math.sin(c)
        r = [[cb * cc, -cb * sc, sb], [sa * sb * cc + ca * sc, -sa * sb * sc + ca * cc, -sa * cb],
             [-ca * sb * cc + sa * sc, ca * sb * sc + sa * cc, ca * cb]]
        scale = rng.choice([1.6, 1.2])
        rot = [[int(round(v * 4096 * (scale if i == 0 else 1))) for v in row] for i, row in enumerate(r)]
        span = rng.choice([300, 2000, 12000, 40000])
        tr = [rng.randrange(-span, span), rng.randrange(-span // 2, span // 2), rng.randrange(-span // 4, span)]
        size = rng.choice([40, 600, 4000, 15000])
        lo = [rng.randrange(-size, size) for _ in range(3)]
        hi = [v + rng.randrange(0, size) for v in lo]
        lo, hi = [max(-0x8000, v) for v in lo], [min(0x7FFF, v) for v in hi]
        yield rot, tr, lo, hi


class MeshDrawSkip(unittest.TestCase):
    def test_same_buffers_calls_and_result(self):
        for ot_offset in (-0x1178, 0x328):
            old, new = original(ot_offset), m.build(EXE, ot_offset)
            rng = random.Random(1)
            for i, scene in enumerate(scenes(rng)):
                seed = rng.getrandbits(32)
                a = run(old, ot_offset, scene, random.Random(seed))
                b = run(new, ot_offset, scene, random.Random(seed))
                self.assertEqual(a[0], b[0], (ot_offset, i, 'calls'))
                self.assertEqual(a[1:3], b[1:3], (ot_offset, i, 'v0/s2'))
                self.assertEqual(a[3], b[3], (ot_offset, i, 'memory'))

    def test_detects_reordered_calls(self):
        new = bytearray(m.build(EXE, -0x1178))
        at = m.CHAIN - m.COPY_START
        new[at:at + 36], new[at + 36:at + 72] = new[at + 36:at + 72], new[at:at + 36]
        scene = ([1] * 32, [], [], lambda a: a)
        self.assertNotEqual(run(original(-0x1178), -0x1178, scene, random.Random(3)),
                            run(bytes(new), -0x1178, scene, random.Random(3)))

    def test_detects_wrong_copy(self):
        new = bytearray(m.build(EXE, -0x1178))
        new[0x54:0x58] = struct.pack('<I', 0)       # drop loop 1's sh
        scene = ([0] * 32, [0x00030005, 0x00070001], [], lambda a: a * 7)
        self.assertNotEqual(run(original(-0x1178), -0x1178, scene, random.Random(3))[3],
                            run(bytes(new), -0x1178, scene, random.Random(3))[3])


    def test_box_cull_never_hides_a_visible_point(self):
        """Whenever CE_MeshBoxCull says "no renderers", no point of the box projects into the picture: corners, edge
        and face points and random interior points, through the same GTE model the routine's corners went through."""
        code, rng, culled, kept = m.build(EXE, -0x1178), random.Random(7), 0, 0
        for rot, tr, lo, hi in box_scenes(rng):
            flag, v0, shared, loaded = run_box_cull(code, rot, tr, lo, hi)
            self.assertEqual(loaded, tr)                          # SetTransMatrix's job is still done
            self.assertIn(flag, (0, -1))
            self.assertEqual(shared, 15)                          # no seam tables: the object's word is untouched
            if not flag:
                kept += 1
                continue
            culled += 1
            self.assertIn(v0, (1, 2, 4, 8, 5, 6, 9, 10))          # sides shared by all eight corners
            pts = [[rng.choice([lo[i], hi[i], rng.randint(lo[i], hi[i])]) for i in range(3)] for _ in range(300)]
            for pt in pts:
                sx, sy, sz = rtps(rot, tr, pt)
                self.assertFalse(0 <= sx <= 511 and 0 <= sy <= 239, (rot, tr, lo, hi, pt, sx, sy, sz, v0))
                if v0 & 1: self.assertLess(sx, -m.GUARD + 8)
                if v0 & 2: self.assertGreater(sx, 511 + m.GUARD - 8)
                if v0 & 4: self.assertLess(sy, -m.GUARD + 8)
                if v0 & 8: self.assertGreater(sy, 239 + m.GUARD - 8)
        self.assertGreater(culled, 300)                           # the property is not vacuous
        self.assertGreater(kept, 300)

    def test_box_cull_matches_the_rule_with_and_without_seams(self):
        """The stored word and the object's seam-side word equal the rule in the docstring for every combination of
        seam tables and of sides the object's earlier copy-out meshes were beyond."""
        code, rng, seen = m.build(EXE, -0x1178), random.Random(11), set()
        for rot, tr, lo, hi in box_scenes(rng):
            own = box_sides(rot, tr, lo, hi)
            out, cin, shared = rng.choice([0, 0, 3]), rng.choice([0, 0, 5]), rng.choice([15, 15, 0, 1, 2, 4, 8, 5, 10])
            effective = own & shared if cin else own
            flag, v0, after, _ = run_box_cull(code, rot, tr, lo, hi, seams=(out, cin), shared=shared)
            self.assertEqual(flag, -1 if effective else 0, (own, out, cin, shared))
            self.assertEqual(after, shared & own if out else shared, (own, out, cin, shared))
            seen.add((bool(own), bool(out), bool(cin), bool(effective)))
        self.assertEqual(len(seen), 10)                           # every reachable combination occurred

    def test_copy_in_mesh_needs_its_sources_off_the_same_side(self):
        rot = [[4096, 0, 0], [0, 4096, 0], [0, 0, 4096]]
        box = ([-100, -100, -100], [100, 100, 100])
        left = [-30000, 0, 2000]                                  # far left of the view
        self.assertEqual(run_box_cull(m.build(EXE, -0x1178), rot, left, *box)[:2], (-1, 1))
        code = m.build(EXE, -0x1178)
        self.assertEqual(run_box_cull(code, rot, left, *box, seams=(0, 4), shared=1)[0], -1)   # sources left too
        self.assertEqual(run_box_cull(code, rot, left, *box, seams=(0, 4), shared=0)[0], 0)    # a source is in view
        self.assertEqual(run_box_cull(code, rot, left, *box, seams=(0, 4), shared=2)[0], 0)    # sources right
        self.assertEqual(run_box_cull(code, rot, left, *box, seams=(6, 0), shared=15)[2], 1)   # copy-out narrows
        self.assertEqual(run_box_cull(code, rot, [0, 0, 2000], *box, seams=(6, 0), shared=15)[2], 0)

    def test_no_renderer_pass_copies_seams_and_calls_nothing(self):
        """Third argument -1: the seam loops leave every buffer as the full draw does, no renderer is called and the
        packet pointer comes back unchanged. Any other value takes the full path (covered above with 0)."""
        scene = ([3] * 32, [0x00030005, 0x00070001], [0x00020004], lambda a: a * 7 & 0xFFFFFFFF)
        for ot_offset in (-0x1178, 0x328):
            full = run(original(ot_offset), ot_offset, scene, random.Random(5))
            skip = run(m.build(EXE, ot_offset), ot_offset, scene, random.Random(5), no_render=0xFFFFFFFF)
            self.assertEqual(skip[0], [])
            self.assertEqual(skip[1], 0x800C0000)                 # s7, the packet pointer passed in
            self.assertEqual(skip[3], {a: v for a, v in full[3].items()} | {SP + m.NO_RENDER + i: 255 for i in range(4)})
            self.assertEqual(len(full[0]), 32)
            for other in (1, 0x80123456, 0xFFFFFFFE):
                self.assertEqual(run(m.build(EXE, ot_offset), ot_offset, scene, random.Random(5), no_render=other)[0], full[0])

    def test_stage_node_edits_replace_single_retail_instructions(self):
        (call, old_call, new_call), (arg, old_arg, new_arg) = m.stage_node_edits()
        at = lambda a, n: EXE[a - 0x80010000 + 0x800:][:n]
        self.assertEqual((at(call, 4), at(arg, 4)), (old_call, old_arg))
        self.assertEqual(struct.unpack('<I', new_call)[0], 0x0C000000 | m.BOX_CULL >> 2 & 0x3FFFFFF)
        self.assertEqual(struct.unpack('<I', new_arg)[0], 0x8FA60000 | m.NODE_FLAG)              # lw a2, 0x1c(sp)
        # Stage_DrawNode (80029DBC-80029F03) never touches frame word 0x1C in retail
        for a in range(0x80029DBC, 0x80029F04, 4):
            w = struct.unpack('<I', at(a, 4))[0]
            self.assertFalse(w >> 26 in (32, 33, 35, 36, 37, 40, 41, 43) and (w >> 21) & 31 == 29 and w & 0xFFFF == m.NODE_FLAG, hex(a))

    def test_prologue_keeps_the_depth_buffer_choice(self):
        """800295D8-800295FB: both versions leave s1/a2/s5 the same for a small and a large mesh; the new one also
        stores the third argument in the frame's unused last word."""
        address, old, new = m.prologue_edit()
        self.assertEqual(EXE[address - 0x80010000 + 0x800:][:len(old)], old)
        for small in (1, 0):
            out = []
            for code in (old, new):
                mem, reg = {}, [0] * 32
                load(mem, address, code)
                reg[2], reg[6], reg[29] = small, 0xCAFE0001, SP
                execute(mem, reg, address, {address + len(code)})
                out.append((reg[17], reg[6], reg[21], sum(mem.get(SP + m.NO_RENDER + i, 0) << 8 * i for i in range(4))))
            self.assertEqual(out[0][:3], out[1][:3])
            self.assertEqual(out[0][0], 0x1F800200 if small else SP + 0x20)
            self.assertEqual((out[0][3], out[1][3]), (0, 0xCAFE0001))

    def test_node_list_does_the_retail_work_and_starts_the_seam_word(self):
        address, old, new = m.edits(EXE)[-1]
        self.assertEqual(address, m.NODE_LIST)
        DRAW, RA, CALLER_SP = 0x80029DBC, 0x80001000, 0x801FE000
        results = []
        for code in (old, new):
            mem, reg = {}, [0] * 32
            load(mem, address, code)
            reg[4], reg[5], reg[6], reg[16], reg[29], reg[31] = 0x80111100, 0x80222200, 0x80333300, 0x12345678, CALLER_SP, RA
            execute(mem, reg, address, {DRAW})
            at_call = (reg[2], reg[4], reg[16], reg[29])       # v0 = work, a0 = node, s0, sp
            word = lambda a: sum(mem.get(a + i, 0) << 8 * i for i in range(4))
            work = reg[2]
            stored = (word(CALLER_SP + 4), word(CALLER_SP + 8), word(work + 0x15048), word(work + 0x15040))
            seam_word = word(CALLER_SP)
            load(mem, work + 0x15040, (41).to_bytes(4, 'little'))          # Stage_DrawNode walked 42 nodes
            reg[2] = reg[3] = 0xDEAD0000
            execute(mem, reg, reg[31], {RA})
            results.append((at_call, stored, (reg[2], reg[16], reg[29])))
            self.assertEqual(stored, (0x80222200, 0x80333300, CALLER_SP, 0xFFFFFFFF))
            self.assertEqual((reg[2], reg[16], reg[29]), (42, 0x12345678, CALLER_SP))
            self.assertEqual(seam_word, 15 if code is new else 0)
        self.assertEqual(results[0], results[1])

if __name__ == '__main__':
    unittest.main()
