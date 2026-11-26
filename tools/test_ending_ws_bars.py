"""Tests for the WIDESCREEN ending-picture bars (tools/ending_ws_bars.py, Stage Play edits).

The edited overlay (Studio baseline + patches/ghidra/edits.json) runs in unicorn: the picture dispatch for display
types 0..3 and CE_EndingPictureFrame with a stand-in camera director that sets the 3D mark.
"""
import struct
import unittest

import ending_ws_bars as E
import hamm_studio as hs

MARK = E.CAMERA_MARK                  # Studio address; the relink moves it after these bytes
RETURN = 0x80001000
STACK = 0x801FFF00
PICTURES = {0: 0x80099A98, 1: 0x801C9E68, 2: 0x80099AA0, 3: 0x80099AA4}   # what each type loads into s5


def plan():
    if not hasattr(plan, 'p'):
        plan.p = hs.Plan()
    return plan.p


def refs_into(data, base, lo, hi):
    """Jumps, branches and pointer words into [lo, hi) from outside it."""
    out = []
    for i in range(0, len(data) - 3, 4):
        w, a = struct.unpack_from('<I', data, i)[0], base + i
        if lo <= a < hi:
            continue
        op, t = w >> 26, None
        if op in (2, 3):
            t = (a + 4) & 0xF0000000 | (w & 0x3FFFFFF) << 2
        elif op in (1, 4, 5, 6, 7):
            t = a + 4 + 4 * ((w & 0xFFFF) - ((w & 0x8000) << 1))
        if t is not None and lo <= t < hi or lo <= w < hi:
            out.append(f'{a:08X}')
    return out


class Edits(unittest.TestCase):
    def test_studio_has_the_edits(self):
        for a, new, _ in E.edits():
            self.assertEqual(plan().get(E.STAGE_PLAY, a, len(new)).hex(), new.hex(), f'{a:08X}')

    def test_sites_were_retail(self):
        retail = E.retail_overlay()
        r = lambda a: struct.unpack_from('<I', retail, a - E.BASE)[0]
        self.assertEqual([r(0x8008F7C4 + 4 * t) for t in range(8)],
                         [0x80093658, 0x80093668, 0x80093688, 0x80093698, 0x80093678, 0x800936F4, 0x800936A8, 0x800936B4])
        for a in E.PICTURE_JUMPS:
            self.assertEqual(r(a), 0x08000000 | E.PICTURE_COMMON >> 2 & 0x3FFFFFF)
        self.assertEqual(r(E.CAMERA_CALL), 0x0C000000 | E.FRAME_UPDATE >> 2 & 0x3FFFFFF)
        # type 4 is the image path: `addiu v0, zero, 4 / bne v1, v0, 80093634` before the table
        self.assertEqual((r(0x80093488), r(0x8009348C) & 0xFFFF0000), (0x24020004, 0x14620000))

    def test_nothing_enters_the_cave(self):
        stage_base = plan().data[E.STAGE_PLAY][0]
        for name, (base, data) in plan().data.items():
            # Overlays loaded into Stage Play's own slot (Mode 1, Game Flow, Title and Options, Character Select)
            # are never resident with it, so their words at the cave's addresses are their own code (Mode 1's
            # branch at 800922CC; the combat rebalance's compiled Game Flow branch at 8009268C, 2026-11-20;
            # CharacterSelect_LoadUnlocks' loop at 800927A8 since 2026-11-21's RANDOM cell).
            if name != E.STAGE_PLAY and (base == stage_base or name == 'Mode 1' or (
                    base <= E.CAVE and E.CAVE_END <= base + len(data) and name != 'Main Executable')):
                continue
            if name == E.STAGE_PLAY:
                data = bytearray(data)
                for a, new, _ in E.edits():
                    if a != E.CAVE:
                        data[a - base:a - base + len(new)] = new
                found = [x for x in refs_into(bytes(data), base, E.CAVE, E.CAVE_END)
                         if int(x, 16) != E.CAMERA_CALL]
            else:
                found = refs_into(bytes(data), base, E.CAVE, E.CAVE_END)
            self.assertEqual(found, [], name)
        base, data = plan().data[E.STAGE_PLAY]
        self.assertEqual(struct.unpack_from('<I', data, 0x800925E8 - base)[0], 0x08000000 | 0x80092708 >> 2 & 0x3FFFFFF)


class Run(unittest.TestCase):
    def machine(self):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn.mips_const import UC_MIPS_REG_SP
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        base, data = plan().data[E.STAGE_PLAY]
        data = bytearray(data)
        for a, new, _ in E.edits():
            data[a - base:a - base + len(new)] = new
        u.mem_write(base & 0x1FFFFF, bytes(data))
        for t, a in PICTURES.items():
            u.mem_write(a & 0x1FFFFF, struct.pack('<I', 0x80120000 + t))
        # stand-in camera director: mark "3D this frame", clobber the temporaries, return
        u.mem_write(E.FRAME_UPDATE & 0x1FFFFF, struct.pack('<6I', 0x3C0B8006, 0x240C0001, 0x24080077, 0x24090077,
                                                           0x03E00008, 0xA56CE4E2))
        u.reg_write(UC_MIPS_REG_SP, STACK)
        return u

    def flag(self, u):
        return u.mem_read(E.FLAG & 0x1FFFFF, 1)[0]

    def mark(self, u):
        return struct.unpack('<H', u.mem_read(MARK & 0x1FFFFF, 2))[0]

    def picture(self, u, t):
        from unicorn.mips_const import UC_MIPS_REG_S5
        u.emu_start([0x80093658, 0x80093668, 0x80093688, 0x80093698][t], E.PICTURE_COMMON)
        self.assertEqual(u.reg_read(UC_MIPS_REG_S5), 0x80120000 + t)

    def frame(self, u):
        from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP
        u.reg_write(UC_MIPS_REG_RA, RETURN)
        u.emu_start(E.CAVE, RETURN)
        self.assertEqual(u.reg_read(UC_MIPS_REG_SP), STACK)

    def test_full_screen_pictures_drop_the_mark(self):
        for t in (2, 3):
            u = self.machine()
            self.picture(u, t)
            self.assertEqual(self.flag(u), 1)
            self.frame(u)
            self.assertEqual((self.flag(u), self.mark(u)), (0, 0), t)
            self.frame(u)                 # the next frame without a picture keeps its 3D mark
            self.assertEqual((self.flag(u), self.mark(u)), (0, 1), t)

    def test_other_frames_keep_the_mark(self):
        u = self.machine()
        self.frame(u)
        self.assertEqual((self.flag(u), self.mark(u)), (0, 1))
        for t in (0, 1):
            self.picture(u, t)
            self.frame(u)
            self.assertEqual((self.flag(u), self.mark(u)), (0, 1), t)


if __name__ == '__main__':
    unittest.main()
