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


def run(code, ot_offset, scene, rng):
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
        at = m.START - m.COPY_START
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


if __name__ == '__main__':
    unittest.main()
