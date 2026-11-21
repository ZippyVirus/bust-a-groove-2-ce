"""1st Groove label on the US VS screen (NEW CE test, 2026-11-18; tools/vs_first_groove.py, vs_first_groove.c).

Runs the built candidate's code in unicorn: the Scene_LoadStep call (Vs_PresentationDraw, through the real
CE_VsPresentationMode) for 1st Groove and native pairs, the compact VS portrait/name helpers against the native table
reads, and the call sites / name centre lines in the executable."""
import struct
import sys
import unittest
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / 'BAG2_build/generated/controller_remapping/test_deps'))
import relayout as R
import vs_first_groove as V

RET = 0x80010000
GAME_TYPE, PACKED, FRAME = R.linked(0x8005E6A4), R.linked(0x8008A318), R.linked(0x8008A2DC)
MODE = R.linked(0x8005FBBC)
OT_PTR, PRIM_NEXT = R.linked(0x8006EE88), 0x80052E10
OT, PRIMS = 0x80100000, 0x80140000
REC = (0x8005638C, 0x8005647C)


def at(a):
    return 0x800 + a - 0x80010000


class VsFirstGroove(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import ce_paths
        cls.exe = (ce_paths.CANDIDATE / 'files/SLUS_011.59').read_bytes()

    def emu(self):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_write(0x10000, bytes(self.exe[0x800:]))
        return u

    def run_draw(self, p1, p2, frame=0, game_type=2, h=(49, 31), modes=(1, 2)):
        import unicorn.mips_const as r
        u = self.emu()
        w = lambda a, b: u.mem_write(a & 0x1FFFFFFF, b)
        w(GAME_TYPE, struct.pack('<h', game_type))
        w(PACKED, bytes((p1, p2)))
        w(FRAME, bytes((frame,)))
        w(MODE, bytes(modes))
        w(OT_PTR, struct.pack('<I', OT))
        w(OT + 0xFFE * 4, struct.pack('<I', 0x00ABCDEF))
        w(PRIM_NEXT, struct.pack('<I', PRIMS))
        for side in range(2):
            w(REC[side] + 0x12, struct.pack('<H', h[side]))
            w(REC[side] + 0x14, struct.pack('<H', 0x3DA0 + side))
            w(REC[side] + 0x34, struct.pack('<H', 0x1234))
        u.reg_write(r.UC_MIPS_REG_RA, RET)
        u.reg_write(r.UC_MIPS_REG_SP, 0x801FF000)
        u.emu_start(V.REGIONS['Vs_PresentationDraw'][0], RET, count=2000)
        m = lambda a, n: bytes(u.mem_read(a & 0x1FFFFFFF, n))
        return dict(v0=u.reg_read(r.UC_MIPS_REG_V0), v1=u.reg_read(r.UC_MIPS_REG_V1),
                    y=[struct.unpack('<H', m(REC[s] + 0x34, 2))[0] for s in range(2)],
                    next=struct.unpack('<I', m(PRIM_NEXT, 4))[0], ot=struct.unpack('<I', m(OT + 0xFFE * 4, 4))[0],
                    prims=struct.unpack('<14I', m(PRIMS, 56)))

    def test_first_groove_side_gets_a_label_and_a_lifted_name(self):
        out = self.run_draw(23, 2)                      # Heat (1G) v Comet: the US screen
        self.assertEqual((out['v0'], out['v1']), (2, 2))
        top = 0xCC - 49 // 2 + 49 + V.LABEL_GAP
        over = top + 16 - 232
        self.assertEqual(out['y'], [0xCC - over, 0xCC])
        p = out['prims']
        self.assertEqual(out['next'], PRIMS + 28)
        self.assertEqual(p[1], 0xE100061F)                               # texture page 31
        self.assertEqual(p[2], 0x04ABCDEF)                               # sprite -> the OT entry's old head
        self.assertEqual(p[3], 0x64808080)
        self.assertEqual(p[4], (top - over) << 16 | (112 - 66))
        self.assertEqual(p[5], (0x3DA0 + 0x40) << 16 | 120 << 8)         # the name's CLUT row of command mode 1
        self.assertEqual(p[6], 16 << 16 | 132)
        self.assertEqual(p[0], 0x01000000 | (PRIMS + 8) & 0xFFFFFF)
        self.assertEqual(out['ot'], PRIMS & 0xFFFFFF)                    # OT entry -> the tpage, then the sprite
        self.assertLessEqual((top - over) + 16, 232)

    def test_both_sides_and_short_names(self):
        out = self.run_draw(0x18, 0x37, h=(31, 31))     # Strike (1G) v Heat (1G) costume 1
        top = 0xCC - 15 + 31 + V.LABEL_GAP
        y = 0xCC - max(0, top + 16 - 232)
        self.assertEqual(out['y'], [y, y])
        self.assertEqual(out['next'], PRIMS + 56)
        self.assertEqual((out['prims'][4] & 0xFFFF, out['prims'][11] & 0xFFFF), (112 - 66, 400 - 66))

    def test_native_pairs_and_other_frames_keep_the_retail_layout(self):
        out = self.run_draw(0, 2)                        # Heat v Comet
        self.assertEqual((out['y'], out['next']), ([0xCC, 0xCC], PRIMS))
        out = self.run_draw(23, 2, frame=2)              # not a drawn frame: nothing written
        self.assertEqual((out['y'], out['next']), ([0x1234, 0x1234], PRIMS))
        out = self.run_draw(22, 23)                      # Gas-O in the pair: the name-only screen (mode 1)
        self.assertEqual((out['v0'], out['next']), (1, PRIMS))

    def test_compact_helpers_read_the_native_tables(self):
        import unicorn.mips_const as r
        for k, (a0, v1, s0, side) in enumerate(((0x80100000, 0, 0, 0), (0, 0x80100000, 0, 1),
                                                (0, 0, 0x80100000, 0), (0, 0, 0x80100000, 1))):
            for packed in (0x00, 0x33, 0x14, 0x39, 0xFE):
                u = self.emu()
                table = bytes(range(256))
                u.mem_write(0x100000, table)
                u.reg_write(r.UC_MIPS_REG_A0, a0); u.reg_write(r.UC_MIPS_REG_V1, v1)
                u.reg_write(r.UC_MIPS_REG_S0, s0); u.reg_write(r.UC_MIPS_REG_V0, packed)
                u.reg_write(r.UC_MIPS_REG_RA, RET)
                u.emu_start(V.HELPERS + 24 * k, RET, count=50)
                i = packed & 0x1F
                if k == 0:
                    self.assertEqual(u.reg_read(r.UC_MIPS_REG_A0), struct.unpack_from('<H', table, i * 2)[0])
                elif k == 1:
                    self.assertEqual(u.reg_read(r.UC_MIPS_REG_A0), struct.unpack_from('<H', table, i * 2 + 0x40)[0])
                elif k == 2:
                    self.assertEqual(u.reg_read(r.UC_MIPS_REG_V1), struct.unpack_from('<I', table, i * 4)[0])
                else:
                    self.assertEqual(u.reg_read(r.UC_MIPS_REG_T0), struct.unpack_from('<I', table, i * 4)[0])

    def test_call_sites(self):
        word = lambda a: struct.unpack_from('<I', self.exe, at(a))[0]
        for a, (_, target, link) in V.CALLS.items():
            self.assertEqual(word(a), V._j(target, link), f'{a:08X}')
        for a, (_, new) in V.NAME_Y_LOADS.items():
            self.assertEqual(word(a), new)
        for a in V.NAME_Y_SLOTS:
            self.assertEqual(struct.unpack_from('<H', self.exe, at(a))[0], 0xCC)


if __name__ == '__main__':
    unittest.main()
