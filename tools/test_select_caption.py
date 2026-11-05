"""Guard the custom CSS punctuation against changes to existing font glyphs."""
from pathlib import Path
import struct
import unittest
import numpy as np
from build_frida_model import kids
from bag2font import read_tim
import select_caption as C

ROOT=Path(__file__).resolve().parents[1]


class CaptionTests(unittest.TestCase):
    def test_only_blank_punctuation_texels_change(self):
        original=(ROOT/'extracted/USA/BUST2.BIN').read_bytes()
        changed=C.install(original)
        a=kids(kids(original)[0])[0];b=kids(kids(changed)[0])[0]
        image=read_tim(a)[0];next_image=read_tim(b)[0]
        np.testing.assert_array_equal(next_image[C.HEIGHT:],image[C.HEIGHT:])
        np.testing.assert_array_equal(next_image[:C.HEIGHT,C.WIDTH*2:],image[:C.HEIGHT,C.WIDTH*2:])
        offset=8+struct.unpack_from('<I',a,8)[0]+12
        self.assertEqual(a[:offset],b[:offset]) # header, palette and dimensions
        self.assertEqual(len(original),len(changed))
        # Every byte outside the two modified font pixel columns stays exact.
        expected=bytearray(original)
        at=struct.unpack_from('<I',original,8)[0]+struct.unpack_from('<I',kids(original)[0],8)[0]
        for y in range(C.HEIGHT):
            p=at+offset+y*128
            expected[p:p+8]=changed[p:p+8]
        self.assertEqual(bytes(expected),changed)

    def test_no_native_font_record_uses_the_new_cells(self):
        exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        for address in (0x800520D8,0x800522BC,0x800524A0):
            o=0x800+address-0x80010000;h=exe[o+2]
            for c in range(96):
                u,v,w=exe[o+4+c*3:o+7+c*3]
                if u==255 or not w:continue
                self.assertFalse(u<16 and v<10 and u+w>0 and v+h>0,(hex(address),c))

    def test_both_glyphs_have_matching_fill_and_outline(self):
        colon,slash=C.glyphs()
        for a in (colon,slash):
            self.assertEqual(set(np.unique(a)),{0,7,15})
        self.assertTrue((colon[2:4]==15).any() and (colon[6:8]==15).any())
        self.assertLess(np.nonzero(slash[-2]==15)[0].mean(),np.nonzero(slash[1]==15)[0].mean())


if __name__=='__main__':unittest.main()
