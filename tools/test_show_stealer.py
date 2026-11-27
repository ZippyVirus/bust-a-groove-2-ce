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

    def test_twelve_letters_keep_the_art_fill_exactly(self):
        """Every fill / blend texel of the art is in exactly one letter, with its index (2026-11-26: letters are
        separate glyphs now; only their outlines are regenerated)."""
        px, _ = S.art()
        self.assertEqual(len(S.letters()), 12)
        got = np.concatenate([L['bitmap'][L['bitmap'] >= 7] for L in S.letters()])
        self.assertEqual(sorted(got.tolist()), sorted(px[px >= 7].tolist()))

    def test_each_letter_has_a_complete_outline(self):
        for k, L in enumerate(S.letters()):
            bm = L['bitmap']
            fill = bm >= 7
            near = S._dilate(fill, 1)
            self.assertFalse((near & (bm == 0)).any(), f'letter {k}: a fill texel touches a clear one')
            self.assertTrue(set(np.unique(bm[(bm > 0) & ~fill]).tolist()) <= {S.OUTLINE_INDEX})

    def test_letters_use_the_retail_spacing(self):
        """HudPopup_LayoutGlyphs places glyph rectangles one after another, PopupSpacing apart; CHILLIN' / FREEZE use
        -1..-4 between letters (median -3)."""
        self.assertEqual(S.spacing(), -3)
        for line in (0, 1):
            row = [L for L in S.letters() if L['line'] == line]
            self.assertEqual(len(row), (4, 8)[line])
            for a, b in zip(row, row[1:]):
                self.assertEqual(b['x0'] - (a['x0'] + a['bitmap'].shape[1]), S.spacing())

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


class Exit(unittest.TestCase):
    """The break-up exit (2026-11-26): shards() and meter_hud.c shards()."""

    def test_shards_rebuild_each_piece(self):
        P = S.pieces()
        for k, piece in enumerate(P):
            bm = piece['bitmap']
            canvas = np.zeros_like(bm)
            for d in S.shards():
                if d['piece'] == k:
                    self.assertLessEqual(d['w'], S.SHARD_W)
                    canvas[:, d['dx']:d['dx'] + d['w']] |= bm[:, d['dx']:d['dx'] + d['w']]
            self.assertTrue((canvas == bm).all(), f'piece {k}')

    def test_every_shard_leaves_the_screen(self):
        """A port of the C flight: the slowest shard (strongest upward kick, highest in the word) has dropped more
        than a whole screen (240 lines) below its start by FALL_END."""
        import re
        src = (S.ROOT / 'decomp/game_flow/match_judge/meter_hud.c').read_text()
        end = int(re.search(r'#define FALL_END (\d+)', src)[1])
        grav = int(re.search(r'#define GRAV_Q8 (\d+)', src)[1])
        top = -(S.box()[1] * 85 // 100)                  # half pixels above the word centre, at most
        vy = top * 8 - 1024 - 1023
        drop = (vy * end + grav // 2 * end * end) >> 8   # half pixels
        self.assertGreater(drop // 2, 240)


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


class Cheer(unittest.TestCase):
    """The crowd cheer (tools/show_stealer_cheer.py): SFX 0x19 in the boot-resident common bank."""
    @classmethod
    def setUpClass(cls):
        import show_stealer_cheer as C
        cls.C = C
        cls.bust2 = (S.ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
        cls.vag = C.cheer_sample()
        cls.new, cls.receipt = C.install(cls.bust2)

    def bank(self, archive):
        from build_frida_model import _sedt_bank, _vab_tones, _vab_vags
        sedt = S._kids(S._kids(archive)[1])[0]
        return sedt, _sedt_bank(sedt), _vab_tones, _vab_vags

    def test_the_bank_gains_only_the_cheer(self):
        old_sedt, (oh, ob, ot, oids), _, ovags = self.bank(self.bust2)
        new_sedt, (nh, nb, nt, nids), tones, nvags = self.bank(self.new)
        self.assertEqual(sorted(nids), sorted(oids) + [0x19])
        self.assertEqual(nids[0x19], 25)
        self.assertEqual(struct.unpack_from('<3H', nh, 0x12), (26, 26, 15))
        self.assertEqual(len(nh), len(oh) + 512, 'one more program: the header heap grows by 512 bytes')
        self.assertEqual(nvags(nh, nb)[:14], ovags(oh, ob), 'the 14 retail samples unchanged')
        for prog in range(25):                     # every retail tone unchanged
            self.assertEqual(nh[0x820 + 512 * prog:0x820 + 512 * prog + 512], oh[0x820 + 512 * prog:0x820 + 512 * prog + 512])
        t = tones(nh, 25)[0][0]
        self.assertEqual((nh[t + 4], struct.unpack_from('<hh', nh, t + 0x14)), (84, (25, 15)))
        self.assertEqual(nvags(nh, nb)[14], self.vag)
        self.assertEqual(S._kids(S._kids(self.new)[1])[1], S._kids(S._kids(self.bust2)[1])[1], 'announcer bank untouched')

    def test_plays_at_its_rate_and_fades_out(self):
        pcm = self.C.decode_vag(self.vag).astype(float)
        self.assertEqual(round(44100 * 2 ** ((60 - self.C.CENTER) / 12)), self.C.RATE)
        self.assertAlmostEqual(len(pcm) / self.C.RATE, self.C.CUT, delta=0.02)
        tail = pcm[-int(0.05 * self.C.RATE):]
        self.assertLess(abs(tail).max(), 0.02 * abs(pcm).max(), 'ends faded to silence')
        self.assertEqual((self.vag[1], self.vag[-15]), (0, 7))

    def test_other_entries_unchanged(self):
        a, b = S._kids(self.bust2), S._kids(self.new)
        self.assertEqual(len(a), len(b))
        self.assertTrue(all(x == y for i, (x, y) in enumerate(zip(a, b)) if i != 1))


if __name__ == '__main__':
    unittest.main()
