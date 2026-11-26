"""SHOW STEALER! lettering on the combo-word sheet (tools/show_stealer.py, NEW CE 2026-11-26).

    python tools/test_show_stealer.py
"""
import hashlib
import struct
import sys
import unittest
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import show_stealer as S  # noqa: E402


class Art(unittest.TestCase):
    def test_art_is_the_approved_texture(self):
        """The committed art is the user-approved preview (2026-11-26: A1, inner edge smoothed with the blend)."""
        px, pal = S.art()
        self.assertEqual(px.shape, (48, 180))
        self.assertEqual(pal[0], 0)
        self.assertEqual(pal[1:7], [26883] * 6)
        self.assertEqual(pal[15], 32767)
        self.assertEqual(hashlib.sha256(S.ART.with_name('show_stealer_studio.tim').read_bytes()).hexdigest()[:8],
                         'f55ab6ae', 'the Lettering Studio export the user saw')

    def test_twelve_letters_cover_the_art_exactly(self):
        px, _ = S.art()
        self.assertEqual(len(S.letters()), 12)
        canvas = np.zeros_like(px)
        for L in S.letters():
            h, w = L['bitmap'].shape
            region = canvas[L['y0']:L['y0'] + h, L['x0']:L['x0'] + w]
            ink = L['bitmap'] > 0
            self.assertTrue((L['bitmap'][ink] == px[L['y0']:L['y0'] + h, L['x0']:L['x0'] + w][ink]).all())
            region[ink] = L['bitmap'][ink]
        self.assertTrue((canvas == px).all())

    def test_slices_rebuild_each_letter(self):
        for k, L in enumerate(S.letters()):
            h, w = L['bitmap'].shape
            canvas = np.zeros((h, w), np.uint8)
            for P in S.pieces():
                if P['letter'] == k:
                    ph, pw = P['bitmap'].shape
                    self.assertLessEqual(ph, S.SLICE)
                    canvas[P['oy']:P['oy'] + ph, P['ox']:P['ox'] + pw] |= P['bitmap']
            self.assertTrue((canvas == L['bitmap']).all(), f'letter {k}')


class Sheet(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.bust2, cls.retail, cls.rects = S.retail_inputs()
        cls.sheet, cls.places, cls.clut = S.placed_sheet()

    def test_retail_texels_and_every_sampled_rectangle_unchanged(self):
        changed = self.sheet != self.retail
        self.assertFalse((self.retail[changed] != 0).any(), 'only zero texels change')
        for name, u, v, w, h in self.rects:
            self.assertTrue((self.sheet[v:v + h, u:u + w] == self.retail[v:v + h, u:u + w]).all(), name)

    def test_rects_include_all_retail_words(self):
        names = [r[0] for r in self.rects]
        for t, n in enumerate((6, 6, 6, 5, 8, 8)):        # PopupGlyphCount 8009E93C
            self.assertEqual(names.count(f'word{t}'), n)
        self.assertEqual(names.count('fever'), 9)
        self.assertEqual([r[0] for r in S.BANNERS], ['Ready', 'Go!', 'You', 'Lose', 'Win', 'Draw'])

    def test_pieces_hold_only_their_own_texels_and_fit_u8(self):
        for P, (u, v) in zip(S.pieces(), self.places):
            h, w = P['bitmap'].shape
            self.assertLessEqual(u + w, 255)
            self.assertLessEqual(v + h, 255)
            self.assertTrue((self.sheet[v:v + h, u:u + w] == P['bitmap']).all())
            self.assertFalse(self.retail[v:v + h, u:u + w].any())

    def test_clut_row(self):
        tx, ty = self.clut
        self.assertEqual(tx % 64, 0)
        row = self.sheet[ty, tx:tx + 64].astype(int)
        words = [sum(row[k * 4 + j] << (4 * j) for j in range(4)) for k in range(16)]
        self.assertEqual(words, S.art()[1])
        self.assertFalse(self.retail[ty, tx:tx + 64].any())
        x, y = S.SHEET_VRAM[0] + tx // 4, S.SHEET_VRAM[1] + ty
        self.assertEqual(S.clut_word(tx, ty), y << 6 | x >> 4)

    def test_header_is_current(self):
        self.assertEqual(S.HEADER.read_text(), S.header_text())

    def test_install_changes_only_child_3_pixels(self):
        new, receipt = S.install(self.bust2)
        self.assertEqual(len(new), len(self.bust2))
        diff = np.flatnonzero(np.frombuffer(new, np.uint8) != np.frombuffer(self.bust2, np.uint8))
        row = struct.unpack_from('<I', self.bust2, 8 + 8 * S.HUD_ENTRY)[0]
        hud = S._kids(S._kids(self.bust2)[S.HUD_ENTRY])
        child = struct.unpack_from('<I', S._kids(self.bust2)[S.HUD_ENTRY], 8 + 8 * S.SHEET_CHILD)[0]
        _, _, _, pix_at = S.read_tim4(hud[S.SHEET_CHILD])
        lo, hi = row + child + pix_at, row + child + len(hud[S.SHEET_CHILD])
        self.assertTrue(len(diff) and diff.min() >= lo and diff.max() < hi)
        px, _, _, _ = S.read_tim4(S._kids(S._kids(new)[S.HUD_ENTRY])[S.SHEET_CHILD])
        self.assertTrue((px == self.sheet).all())
        self.assertEqual(len(receipt['letters']), len(S.pieces()))


if __name__ == '__main__':
    unittest.main()
