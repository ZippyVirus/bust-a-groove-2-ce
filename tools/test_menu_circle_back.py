"""Tests for Circle as back in the menus (tools/menu_circle_back.py): the rewritten Pad_Read against retail's in unicorn.

Outside the menu states the new routine must leave exactly retail's results (g_Pad records, g_PadStatus, the controller
buffers it clears); in a menu state the same with Circle folded into Triangle before the edges.
"""
import random
import struct
import unittest

import menu_circle_back as M

STATE, PAD_STATUS, BUFFERS, PAD = 0x8005E7B4, 0x800606FC, 0x8005FD70, 0x8005FD60
RETURN, STACK = 0x80001000, 0x801FF000


def run(code, state, buffers, records):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
    from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
    u.mem_map(0, 0x200000)
    u.mem_write(M.PAD_READ & 0x1FFFFF, code)
    u.mem_write(STATE & 0x1FFFFF, struct.pack('<i', state))
    u.mem_write(BUFFERS & 0x1FFFFF, buffers)
    u.mem_write(PAD & 0x1FFFFF, records)
    u.reg_write(UC_MIPS_REG_A0, PAD)
    u.reg_write(UC_MIPS_REG_RA, RETURN)
    u.reg_write(UC_MIPS_REG_SP, STACK)
    u.emu_start(M.PAD_READ, RETURN, count=10000)
    rd = lambda a, n: bytes(u.mem_read(a & 0x1FFFFF, n))
    return rd(PAD, 16), rd(PAD_STATUS, 4), rd(BUFFERS, 0x44)


def fold(held):
    return (held & ~0x20 | (0x10 if held & 0x20 else 0)) & 0xFFFF


class PadRead(unittest.TestCase):
    def cases(self, n=300):
        rng = random.Random(7)
        for _ in range(n):
            buf = bytearray(rng.randrange(256) for _ in range(0x44))
            for side in (0, 1):
                b = 0x22 * side
                buf[b] = rng.choice((0x00, 0xFF, rng.randrange(256)))
                buf[b + 1] = rng.choice((0x41, 0x73, 0x12, 0x23, rng.randrange(256)))
            yield bytes(buf), bytes(rng.randrange(256) for _ in range(16))

    def test_outside_the_menus_it_is_retail(self):
        new, old = M.code(), M.retail()
        # every state but the menus (the table at 8004F778 has 34: srlv's 5-bit shift makes 32/33 alias 0/1, not a menu)
        for state in [s for s in range(34) if s not in M.MENU_STATES]:
            for buf, rec in self.cases(60):
                self.assertEqual(run(new, state, buf, rec), run(old, state, buf, rec), state)

    def test_in_the_menus_circle_is_triangle(self):
        new, old = M.code(), M.retail()
        for state in M.MENU_STATES:
            for buf, rec in self.cases(100):
                got, want = run(new, state, buf, rec), run(old, state, buf, rec)
                self.assertEqual(got[1:], want[1:])          # status words and buffers as retail
                pad = bytearray(16)
                for side in (0, 1):
                    held = struct.unpack_from('<H', want[0], 8 * side)[0]
                    prev = struct.unpack_from('<H', rec, 8 * side + 6)[0]
                    h = fold(held)
                    ch = h ^ prev
                    struct.pack_into('<4H', pad, 8 * side, h, h & ch, prev & ch, h)
                self.assertEqual(got[0], bytes(pad), state)

    def test_a_held_circle_presses_triangle_once(self):
        new = M.code()
        buf = bytearray(0x44)
        for side in (0, 1):
            buf[0x22 * side:0x22 * side + 4] = bytes((0x00, 0x41, 0xFF, 0xFF ^ 0x20))   # digital pad, Circle held
        rec = bytes(16)
        pad, _, _ = run(new, 13, bytes(buf), rec)
        self.assertEqual(struct.unpack_from('<4H', pad, 0), (0x10, 0x10, 0, 0x10))
        pad, _, _ = run(new, 13, bytes(buf), pad)
        self.assertEqual(struct.unpack_from('<4H', pad, 0), (0x10, 0, 0, 0x10))
        pad, _, _ = run(new, 15, bytes(buf), bytes(16))                       # a match: Circle stays Circle
        self.assertEqual(struct.unpack_from('<4H', pad, 0), (0x20, 0x20, 0, 0x20))

    def test_studio_has_the_edit(self):
        import hamm_studio as hs
        self.assertEqual(hs.Plan().get(M.EXE, M.PAD_READ, 4 * M.WORDS).hex(), M.code().hex())


if __name__ == '__main__':
    unittest.main()
