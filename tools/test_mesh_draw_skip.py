"""Run the retail call chain and the replacement loop on the same mesh and compare renderer calls.

A small R3000 interpreter (branch delay slots, one-instruction load delay) executes
0x80029740-0x80029C40 of each version. Renderers are modelled as the real ones behave at the
boundary: count 0 returns the packet pointer unchanged; otherwise the call is recorded with its
arguments and stack slots, clobbers the registers a renderer may clobber, and returns a new packet
pointer. Both versions must make the same non-empty calls in the same order and return the same
packet pointer.
"""
import random
import struct
import unittest

import mesh_draw_skip as m

SP, MESH, OT_BASE = 0x801FF000, 0x80100000, 0x80070000
RENDERERS = {f for _, _, f in m.original_chain(m.EXE.read_bytes())}
CLOBBER = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25]  # v0-v1, a0-a3, t0-t9


def simm(w):
    return (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF


def run(code, ot_offset, counts, rng):
    mem = {}

    def put(a, v, n):
        for i in range(n):
            mem[a + i] = (v >> (8 * i)) & 255

    def get(a, n):
        return sum(mem.get(a + i, 0) << (8 * i) for i in range(n))

    for i, b in enumerate(code):
        mem[m.START + i] = b
    for (c, l, _), n in zip(m.original_chain(m.EXE.read_bytes()), counts):
        put(MESH + c, n, 2)
        put(MESH + l, 0x80200000 + c * 0x100, 4)
    put(OT_BASE + ot_offset, 0x80180000, 4)
    reg = [0] * 32
    reg[16], reg[17], reg[18], reg[19], reg[23], reg[29] = MESH, 0x1F800200, OT_BASE, 0x80123450, 0x800C0000, SP
    for r in (20, 21, 22):
        reg[r] = rng.getrandbits(32)
    calls, pc, delayed, load = [], m.START, None, None
    for _ in range(5000):
        if pc == m.EPILOGUE:
            return calls, reg[2]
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
            pc, delayed = reg[31], None
            continue
        w = struct.unpack_from('<I', code, pc - m.START)[0]
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        addr = (reg[rs] + simm(w)) & 0xFFFFFFFF
        nxt, new_load, write = pc + 4, None, None
        if delayed is not None:
            nxt = delayed
        target = None
        if w == 0:
            pass
        elif op == 0 and fn == 0x21:
            write = rd, (reg[rs] + reg[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 9:
            write, target = (rd, pc + 8), reg[rs]
        elif op == 2:
            target = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op == 3:
            write, target = (31, pc + 8), (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
        elif op in (4, 5):
            if (reg[rs] == reg[rt]) == (op == 4):
                target = (pc + 4 + simm(w) * 4) & 0xFFFFFFFF
        elif op == 9:
            write = rt, (reg[rs] + simm(w)) & 0xFFFFFFFF
        elif op == 15:
            write = rt, (w & 0xFFFF) << 16
        elif op == 33:
            v = get(addr, 2)
            new_load = rt, (v - 0x10000 if v & 0x8000 else v) & 0xFFFFFFFF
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
    raise AssertionError('did not reach the epilogue')


class MeshDrawSkip(unittest.TestCase):
    def test_same_calls_and_result(self):
        exe = m.EXE.read_bytes()
        old = exe[m.START - 0x80010000 + 0x800:m.END - 0x80010000 + 0x800]
        for ot_offset in (-0x1178, 0x328):
            new = m.build(exe, ot_offset)
            old_code = old if ot_offset == -0x1178 else old.replace(
                struct.pack('<I', 0x8E42EE88), struct.pack('<I', 0x8E420328))
            rng = random.Random(1)
            for trial in range(300):
                counts = [rng.choice([0] * 9 + [rng.randrange(1, 300)]) for _ in range(32)]
                if trial == 0:
                    counts = [0] * 32
                elif trial == 1:
                    counts = [rng.randrange(1, 50) for _ in range(32)]
                seed = rng.getrandbits(32)
                a = run(old_code, ot_offset, counts, random.Random(seed))
                b = run(new, ot_offset, counts, random.Random(seed))
                self.assertEqual(a, b, (ot_offset, trial, counts))


if __name__ == '__main__':
    unittest.main()
