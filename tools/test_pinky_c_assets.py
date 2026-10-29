"""Pinky's C asset sources compile to exactly the bytes of the Python producers.

Run from tools/:  python -m unittest test_pinky_c_assets
Needs the extracted discs (extracted/BAG1_USA, extracted/USA) and the data-only clang (ce_c.compiler()).
"""
import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))

import c_assets  # noqa: E402
import pinky_asset_export as export  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
DISCS = (ROOT / 'extracted/BAG1_USA/PLAYER1E/P_PINKA1.DFS', ROOT / 'extracted/USA/BUST2.BIN')


@unittest.skipUnless(all(p.exists() for p in DISCS), 'extracted discs not present')
class PinkyCAssetTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.built = c_assets.build_all()
        cls.target = export.sources()
        import pinky_assets
        cls.p = pinky_assets
        cls.f = pinky_assets.f
        cls.bag = pinky_assets.source('PLAYER1E/P_PINKA1.DFS')
        cls.retail = cls.f.kids(cls.f.BAG2_BIN.read_bytes())

    def test_every_asset_is_byte_identical(self):
        self.assertEqual(set(self.built), set(self.target))
        for key in self.target:
            with self.subTest(asset=key):
                self.assertEqual(len(self.built[key]), len(self.target[key]))
                self.assertTrue(self.built[key] == self.target[key], f'{key}: compiled C differs from the producer')

    def test_fever_clips_are_byte_identical_and_32_beats(self):
        """pinky_fever.c rebuilds pinky_assets' Fever routine list [events(own[j]) for j in FEVER_CLIPS]."""
        own, _ = self.f.anim.clip_list(self.p.source('PLAYER2/P_PINKA2.DFS')[1])
        want = [self.p.events(own[j]) for j in self.p.FEVER_CLIPS]
        by_bag1 = {export.FEVER_DISTINCT[k]: self.built[k] for k in ('fever_a', 'fever_b')}
        self.assertEqual(sorted(by_bag1), sorted(set(self.p.FEVER_CLIPS)))
        got = [by_bag1[j] for j in self.p.FEVER_CLIPS]
        for i, (g, w) in enumerate(zip(got, want)):
            with self.subTest(slot=i, bag1_clip=self.p.FEVER_CLIPS[i]):
                self.assertEqual(len(g), len(w))
                self.assertTrue(g == w, 'compiled Fever clip differs from events(own[j])')
                self.assertEqual(self.f.clip_beats(g), 32)
        for key in ('fever_a', 'fever_b'):
            self.assertEqual(self.f.clip_beats(self.built[key]), 32, key)
            c_assets.validate('clip', self.built[key])

    def test_name_call_bank_gives_identical_announcer_banks(self):
        """The reduced name-call SEDT in C yields the same BAG2 name banks as BAG1's whole SEDT."""
        rows = [(r, self.p.NAME_VOICE + side) for side, r in enumerate(self.p.TEX_ROWS)]
        rows += [(93, 0x3000), (94, 0x3001)]                         # Heat's banks too
        for side, (row, sfx) in enumerate(rows):
            bank = self.f.kids(self.retail[row])[-1]
            with self.subTest(row=row):
                want = self.f.name_bank(bank, sfx, self.bag[7], 0x2060 + side % 2)
                got = self.f.name_bank(bank, sfx, self.built['name_calls'], 0x2060 + side % 2)
                self.assertTrue(got == want)

    def test_producer_entries_contain_the_compiled_assets(self):
        """End to end: the archive entries pinky_assets builds hold exactly the C-built pieces."""
        f, b = self.f, self.built
        result = self.p.character_entries()
        for key, model in (('model', 'model'), ('alt_model', 'alt_model')):
            kids = f.kids(result[key])
            self.assertTrue(kids[0] == b[model], key)
            self.assertTrue(kids[1] == b['clips'], key)
        for side, row in enumerate(self.p.TEX_ROWS):
            base = f.kids(self.retail[row])
            tims = [i for i, ch in enumerate(base) if ch[:4] == b'\x10\0\0\0' and
                    struct.unpack_from('<4H', ch, 12 + struct.unpack_from('<I', ch, 8)[0])[:2] != (960, 200)]
            for key, tim0 in ((f'tex{side + 1}', 'tim_main0'), (f'alt_tex{side + 1}', 'tim_costume2')):
                ch = f.kids(result[key])
                with self.subTest(entry=key):
                    self.assertTrue(ch[tims[0]] == f.with_position(b[tim0], base[tims[0]]))
                    self.assertTrue(ch[-2] == b['sfx_bank'])
                    self.assertTrue(ch[-1] == f.name_bank(base[-1], self.p.NAME_VOICE + side,
                                                          b['name_calls'], 0x2060 + side))
                    # TIM 1 differs from the C asset only by the lettered HUD label rows.
                    want = f.with_position(b['tim_main1'], base[tims[1]])
                    got = ch[tims[1]]
                    self.assertEqual(len(got), len(want))
                    pix = 8 + struct.unpack_from('<I', want, 8)[0] + 12
                    rows = {(i - pix) // 128 for i in range(len(want)) if got[i] != want[i]}
                    self.assertTrue(rows <= set(range(self.p.LABEL_UV[1], self.p.LABEL_UV[1] + 7)), rows)

    def test_no_bag1_2d_art_in_exported_assets(self):
        """P_PINKA1 children 0-2 (portrait, name TIM, caption) appear in no compiled asset."""
        blobs = list(self.built.values())
        for child in export.FORBIDDEN_CHILDREN:
            art = self.bag[child]
            pix = art[8 + struct.unpack_from('<I', art, 8)[0]:] if art[:4] == b'\x10\0\0\0' else art
            windows = [pix[i:i + 32] for i in range(0, len(pix) - 32, 16)]
            windows = [w for w in windows if len(set(w)) >= 4]          # skip flat runs (zeros, fills)
            self.assertTrue(windows, f'child {child}: no distinctive data to search for')
            with self.subTest(child=child):
                hits = sum(1 for w in windows for blob in blobs if w in blob)
                self.assertEqual(hits, 0)
                self.assertFalse(any(art in blob for blob in blobs))
        text = '\n'.join(p.read_text(encoding='utf-8') for p in c_assets.PINKY.glob('*.c'))
        for child in export.FORBIDDEN_CHILDREN:
            self.assertNotIn(f'P_PINKA1.DFS child {child}', text)


class ExporterGuardTests(unittest.TestCase):
    def test_refuses_to_overwrite_existing_c(self):
        if not (c_assets.PINKY / 'pinky_model.c').exists():
            self.skipTest('C assets not exported yet')
        with patch.object(sys, 'argv', ['pinky_asset_export.py']), patch.object(export, 'sources') as src:
            with self.assertRaises(SystemExit) as cm:
                export.main()
            src.assert_not_called()
        self.assertIn('Refusing to overwrite', str(cm.exception))

    def test_only_mode_checks_and_writes_only_the_named_file(self):
        """--only pinky_fever.c refuses for that file alone and leaves the other files out of it."""
        if not (c_assets.PINKY / 'pinky_fever.c').exists():
            self.skipTest('Fever C not exported yet')
        with patch.object(sys, 'argv', ['pinky_asset_export.py', '--only', 'pinky_fever.c']), \
                patch.object(export, 'sources') as src:
            with self.assertRaises(SystemExit) as cm:
                export.main()
            src.assert_not_called()
        self.assertIn('pinky_fever.c', str(cm.exception))
        self.assertNotIn('pinky_model.c', str(cm.exception))
        # Into an empty folder, --only writes exactly the one file.
        with tempfile.TemporaryDirectory() as tmp, patch.object(
                sys, 'argv', ['pinky_asset_export.py', '--only', 'pinky_fever.c', '--out', tmp]), \
                patch.object(export, 'sources', return_value={}), \
                patch.dict(export.FILES, {'pinky_fever.c': lambda s: '/* stub */\n'}):
            export.main()
            self.assertEqual(sorted(p.name for p in Path(tmp).iterdir()), ['pinky_fever.c'])

    def test_inconsistent_edit_is_rejected(self):
        """A header count edited without its array no longer parses as a model."""
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            shutil.copytree(c_assets.PINKY / 'include', tmp / 'include')
            text = (c_assets.PINKY / 'pinky_model.c').read_text(encoding='utf-8')
            edited = text.replace('.vertex_count = 38,', '.vertex_count = 39,', 1)
            self.assertNotEqual(text, edited)
            (tmp / 'pinky_model.c').write_text(edited, encoding='utf-8')
            data = c_assets.compile_asset(tmp / 'pinky_model.c', 'pinky_model')
            with self.assertRaises(ValueError):
                c_assets.validate('model', data)


if __name__ == '__main__':
    unittest.main()
