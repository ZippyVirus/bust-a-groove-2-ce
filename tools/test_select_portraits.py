"""Supplied Heat artwork and explicit missing-art select variants."""
import unittest
import struct
import numpy as np
from PIL import Image
import select_variants as sv
from tim2png import tim_to_images


class SelectPortraitTests(unittest.TestCase):
    def test_missing_art_is_explicit_and_custom_art_is_retained(self):
        _, doc = sv.load_registry()
        _, variants, _ = sv.resolve(doc, sv.build_facts())
        for name in ('Hamm', 'Pinky'):
            self.assertTrue(all(v['portrait'] == -1 for v in variants if v['family'] == name))
        for name, record in (('Heat', 0), ('Frida', 18), ('Gas-O', 21), ('Burger Dog', 22)):
            self.assertTrue(all(v['portrait'] == record for v in variants if v['family'] == name))

    def test_heat_preserves_canvas_and_transparency(self):
        tim = sv.heat_portrait()
        self.assertEqual(len(tim), 0x90A0)
        self.assertEqual(struct.unpack_from('<III4H', tim), (16, 9, 524, 512, 240, 256, 1))
        self.assertEqual(struct.unpack_from('<I4H', tim, 0x214), (36492, 512, 0, 76, 240))
        source = np.asarray(Image.open(sv.ROOT/'tools/assets/heat/select_art.png').convert('RGBA'))
        rendered = np.asarray(tim_to_images(tim)[0].convert('RGBA'))
        np.testing.assert_array_equal(rendered[13:, :, 3] != 0, source[:, :, 3] >= 128)
        self.assertFalse(rendered[:13, :, 3].any())
        # RGB555 plus 255-color quantization preserves outlines and almost all channels within 9 levels.
        opaque = source[:, :, 3] >= 128
        error = np.abs(rendered[13:, :, :3].astype(int) - source[:, :, :3].astype(int))
        self.assertLessEqual(np.percentile(error[opaque], 99.9), 9)
        self.assertLessEqual(error[opaque].max(), 32)

    def test_gaso_is_top_aligned_with_the_same_tim_abi(self):
        tim = sv.gaso_portrait()
        self.assertEqual(len(tim), 0x90A0)
        self.assertEqual(struct.unpack_from('<III4H', tim), (16, 9, 524, 512, 240, 256, 1))
        self.assertEqual(struct.unpack_from('<I4H', tim, 0x214), (36492, 512, 0, 76, 240))
        alpha = np.asarray(tim_to_images(tim)[0].convert('RGBA'))[:, :, 3] != 0
        rows, cols = np.nonzero(alpha)
        self.assertEqual(rows.min(), 0)     # justified to the top of the slot
        self.assertEqual(rows.max(), 239)   # the upper leg runs off the bottom
        self.assertLessEqual(cols.min(), 1)
        self.assertGreaterEqual(cols.max(), 150)

    def test_gaso_crop_ends_at_the_upper_leg_and_keeps_the_mask(self):
        source = np.asarray(Image.open(sv.ROOT/'tools/assets/gaso/select_art.png').convert('RGBA'))[:, :, 3] > 128
        width = 152 * (sv.GASO_CROP_BOTTOM / 240) * 5 / 8
        self.assertLessEqual(sv.GASO_CROP_LEFT + width, source.shape[1])
        # The mask filter's furthest column stays inside the window (rows 170-240 hold the filter).
        self.assertLessEqual(np.nonzero(source[170:240].any(0))[0].max(), sv.GASO_CROP_LEFT + width)
        self.assertTrue(source[sv.GASO_CROP_BOTTOM].any())   # still on the body
        self.assertLess(sv.GASO_CROP_BOTTOM, 590)            # above the boots

    def test_gaso_upload_cannot_be_skipped_by_the_native_key(self):
        # The native cursor move leaves key [object] cached: replaced art needs bit 0x20 (runtime 2026-11-03).
        c = (sv.SOURCE_DIR/'select_variants.c').read_text()
        self.assertIn('v->portrait == GASO_PORTRAIT_RECORD ? 0x20 | v->portrait', c)
        self.assertIn(f'#define GASO_PORTRAIT          0x{sv.GASO_PORTRAIT:08X}u', c)

    def test_gaso_portrait_is_mirrored_from_the_asset(self):
        source = Image.open(sv.ROOT/'tools/assets/gaso/select_art.png').convert('RGBA')
        width = 152 * (sv.GASO_CROP_BOTTOM / 240) * 5 / 8
        box = (sv.GASO_CROP_LEFT, 0, sv.GASO_CROP_LEFT + width, sv.GASO_CROP_BOTTOM)
        plain = np.asarray(source.convert('RGBa').resize((152, 240), Image.LANCZOS, box=box).convert('RGBA'))
        np.testing.assert_array_equal(np.asarray(sv.gaso_portrait_image()), plain[:, ::-1])

    def test_gaso_tube_gaps_are_transparent(self):
        # Points in the source art's enclosed gaps: upper tube panel and inside the big arc.
        source = np.asarray(Image.open(sv.ROOT/'tools/assets/gaso/select_art.png').convert('RGBA'))
        for x, y in ((95, 121), (65, 180), (91, 172), (114, 178), (135, 193)):
            self.assertEqual(source[y, x, 3], 0, (x, y))
        # The tubes, shirt and the small gaps by the backpack and shoulder (user review) stay opaque.
        for x, y in ((99, 70), (173, 101), (166, 206), (82, 172),
                     (101, 174), (135, 200)):
            self.assertEqual(source[y, x, 3], 255, (x, y))


if __name__ == '__main__':
    unittest.main()
