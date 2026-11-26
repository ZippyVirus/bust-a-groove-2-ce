"""VS portraits of 1st Groove slots are drawn like their templates' (NEW CE gate test, 2026-11-25).

Scene_LoadStep decides, per side, whether to upload and draw Robo-Z Gold's / Sushi Boy's extra sprites and whether to
draw P2 mirrored. Retail asks the packed id (11, 13, 9..11); a roster slot (25 / 26) failed those tests and Robo-Z
(1G) as P2 was drawn mirrored, facing right (user report 2026-11-25). tools/vs_presentation.py install_portrait_rows
makes the tests ask which portrait row the side loaded. This checks the installed words and that every "portrait"
roster character's rows classify exactly as its template's.
"""
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import build_frida_model as f
import native_tables as N
import port_registry as P
import roster
import vs_presentation as VS


class VsPortraitTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        cls.archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.retail = f.BAG2_EXE.read_bytes()
        cls.p1, cls.p2 = VS.retail_rows(cls.retail)
        N.layout()

    def test_installed_words(self):
        """Re-running the install on the built executable's own guard words is not possible (they are replaced), so
        rebuild them from a retail-shaped copy and compare."""
        exe = bytearray(self.exe)
        want = bytearray(self.exe)
        # restore the retail-shaped words the install expects, then install again: the result must equal the build
        TBo = lambda a: 0x800 + a - 0x80010000
        for a in (VS.P1_SAVE, VS.P1_SAVE + 4, *VS.P2_SAVE):
            struct.pack_into('<I', exe, TBo(a), 0)
        for side, at in enumerate(VS.LOAD_TESTS):
            struct.pack_into('<6I', exe, TBo(at), *VS.LOAD_RETAIL)
        for at, words in VS.DRAW_TESTS:
            struct.pack_into('<4I', exe, TBo(at), *words)
        struct.pack_into('<6I', exe, TBo(VS.MIRROR_TEST), *VS.MIRROR_RETAIL)
        VS.install_portrait_rows(exe, self.retail, N.reserved('VsPortraitRows'))
        self.assertEqual(bytes(exe), bytes(want))

    def classify(self, side, row):
        """(extra sprites, drawn as is) the installed tests give a side that loaded this row."""
        key = row if side == 0 else row >> 1
        extra_ids = [VS._key(side, (self.p1, self.p2)[side][i]) for i in VS.EXTRA_IDS]
        mask = VS.mirror_mask(self.p2)
        as_is = side == 1 and bool((mask << (key & 31)) & 0x80000000)
        return key in extra_ids, as_is

    def test_natives_keep_their_retail_paths(self):
        for i in range(18):
            self.assertEqual(self.classify(0, self.p1[i]), (i in VS.EXTRA_IDS, False), i)
            self.assertEqual(self.classify(1, self.p2[i]), (i in VS.EXTRA_IDS, i in VS.OWN_P2_ART), i)

    def test_first_groove_slots_take_their_templates_paths(self):
        t = next(t for t in N.TABLES if t.name == 'LoadPortraits')
        st = t.strides(t.new_dims)
        checked = []
        for p in P.ROSTER:
            if p.get('vs_screen') != 'portrait':
                continue
            for bind in range(2):
                slot = roster.SLOT_FIRST + bind
                row = struct.unpack('<H', roster.bound_bytes(self.archive, p['id'], bind,
                                                             t.new + bind * st[0] + slot * st[1], 2))[0]
                tpl = (self.p1, self.p2)[bind][p['template']]
                self.assertEqual(row, tpl, (p['name'], bind))
                self.assertEqual(self.classify(bind, row), self.classify(bind, tpl), (p['name'], bind))
                checked.append((p['name'], bind))
        self.assertIn(('Robo-Z (BAG1)', 1), checked)
        self.assertIn(('Capoeira (BAG1)', 1), checked)


if __name__ == '__main__':
    unittest.main()
