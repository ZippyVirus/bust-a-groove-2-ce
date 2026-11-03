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
        for name in ('Hamm', 'Pinky', 'Gas-O'):
            self.assertTrue(all(v['portrait'] == -1 for v in variants if v['family'] == name))
        for name, record in (('Heat', 0), ('Frida', 18), ('Burger Dog', 22)):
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


if __name__ == '__main__':
    unittest.main()
