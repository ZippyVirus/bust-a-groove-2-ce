"""Tests of tools/combat/fx_modules.py's install and its inverse (NEW CE 2026-11-21, combat rebalance Phase D).

grown() on BAG2 Heat's retail P1 overlay, then unmodule(): an exact install comes back to retail; any other change
(a byte in the explicit bss, a stub word, a second Setup jump, a store to the wrong side's slot, a body byte) is
not undone, so the "BAG2 X is untouched" port guards keep failing on it. check_tags() refuses a tag-like word at a
module address.

    python -m unittest tools.test_fx_modules -v
"""
import json
import struct
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE / 'combat'))
import fx_modules as FX     # noqa: E402
import hiro_jp as H         # noqa: E402

RETAIL = Path(H.ROOT) / 'extracted/USA/BUST2.BIN'
SYMS = json.loads(FX.RECEIPT.read_text())['symbols']


class FxModules(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        data = RETAIL.read_bytes()
        cls.retail = H.children(H.entry(data, H.table(data), 93))[1]           # BAG2 Heat, P1, costume 1
        size, bss = struct.unpack_from('<II', cls.retail, 4)
        cls.header = (size + bss + 3 & ~3) + 4 * FX.STUB_WORDS
        module = struct.pack('<I', FX.TAG | 0) + bytes(60)                    # a header-shaped stand-in
        cls.mine = FX.grown(cls.retail, 0, 0x3C80, module, cls.header, SYMS)
        cls.base = FX.BASE[0]

    def undo(self, mine):
        return FX.unmodule(mine, self.retail, self.base)

    def edit(self, offset, data):
        out = bytearray(self.mine)
        out[12 + offset:12 + offset + len(data)] = data
        return bytes(out)

    def test_exact_install_is_undone(self):
        self.assertEqual(self.undo(self.mine), self.retail)
        self.assertEqual(struct.unpack_from('<2I', self.mine, 12 + 0x3C80), (H.j(self.base + self.header - 4 * FX.STUB_WORDS), 0))

    def test_other_changes_are_kept(self):
        size = struct.unpack_from('<I', self.retail, 4)[0]
        stub = self.header - 4 * FX.STUB_WORDS
        cases = {
            'bss byte': self.edit(size + 7, b'\x01'),
            'stub word': self.edit(stub + 20, struct.pack('<I', 0x3C030000)),
            'other side slot': self.edit(stub + 32, struct.pack('<I', 0xAC620000 | (SYMS['CE_FxMod'] + 4) & 0xFFFF)),
            'no guard': self.edit(stub + 16, struct.pack('<I', 0)),
            'second jump': self.edit(0x100, struct.pack('<2I', H.j(self.base + stub), 0)),
            'no tag': self.edit(self.header, b'\0\0\0\0'),
        }
        for name, mine in cases.items():
            self.assertEqual(self.undo(mine), mine, name)
        body = self.edit(0x40, b'\xAA')                                         # undone, but the body change stays
        self.assertNotEqual(self.undo(body), self.retail)

    def test_tag_check(self):
        FX.check_tags(self.mine, ({self.header: 0}, {}), {self.mine})          # its own module: fine
        planted = self.edit(self.header, struct.pack('<I', FX.TAG | 5))
        with self.assertRaises(ValueError):
            FX.check_tags(planted, ({self.header: 0}, {}), set())

    def test_store_is_guarded(self):
        # 2026-11-25 (Pander's ending crash): the stub loads CE_FxModTag, compares it with FXMOD_MAGIC and branches
        # over the store unless they match; then Setup's two moved words, j Setup + 8.
        w = struct.unpack_from(f'<{FX.STUB_WORDS}I', self.mine, 12 + self.header - 4 * FX.STUB_WORDS)
        tag, slot = SYMS['CE_FxModTag'], SYMS['CE_FxMod']
        self.assertEqual(w[0], 0x3C030000 | FX.hi(tag))
        self.assertEqual(w[1], 0x8C790000 | FX.lo(tag))
        self.assertEqual(((w[2] & 0xFFFF) << 16) | (w[3] & 0xFFFF), FX.FXMOD_MAGIC)
        self.assertEqual(w[4], 0x17220004)                                     # bne t9, v0 -> word 9
        self.assertEqual(w[8], 0xAC620000 | FX.lo(slot))
        self.assertEqual((w[5] & 0xFFFF) << 16, FX.hi(slot) << 16)
        self.assertEqual(w[11], H.j(self.base + 0x3C80 + 8))

    def test_movable(self):
        self.assertTrue(FX.movable(0x27BDFFE8, 0xAFB00010))                     # addiu sp / sw s0 (retail Setup)
        self.assertTrue(FX.movable(0x08073EB8, 0))                              # Hamm-style j + delay slot
        for w0, w1 in ((0x0C000000, 0), (0x10000003, 0), (0x03E00008, 0), (0x27BDFFE8, 0x08000000)):
            self.assertFalse(FX.movable(w0, w1), (hex(w0), hex(w1)))


if __name__ == '__main__':
    unittest.main()
