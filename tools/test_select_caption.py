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
        cell=(slice(C.GLYPH_V,C.GLYPH_V+C.HEIGHT),slice(C.COLON_U,C.COLON_U+C.WIDTH*2))
        outside=np.ones(image.shape,dtype=bool);outside[cell]=False
        np.testing.assert_array_equal(next_image[outside],image[outside])
        self.assertFalse(image[cell].any())
        offset=8+struct.unpack_from('<I',a,8)[0]+12
        self.assertEqual(a[:offset],b[:offset]) # header, palette and dimensions
        self.assertEqual(len(original),len(changed))
        # Every byte outside the two modified font pixel columns stays exact.
        expected=bytearray(original)
        at=struct.unpack_from('<I',original,8)[0]+struct.unpack_from('<I',kids(original)[0],8)[0]
        for y in range(C.GLYPH_V,C.GLYPH_V+C.HEIGHT):
            p=at+offset+y*128+C.COLON_U//2
            expected[p:p+C.WIDTH]=changed[p:p+C.WIDTH]
        self.assertEqual(bytes(expected),changed)

    def test_no_other_disc_upload_overwrites_the_glyphs(self):
        """Regression 2026-11-05: the font is loaded once, so any later TIM upload
        to the glyph cell (gameplay rows 8/246 cover the sheet's top left) erases
        the punctuation until the next boot."""
        font=kids(kids((ROOT/'extracted/USA/BUST2.BIN').read_bytes())[0])[0]
        fx,fy=struct.unpack_from('<2H',font,8+struct.unpack_from('<I',font,8)[0]+4)
        x0,y0=fx+C.COLON_U//4,fy+C.GLYPH_V;x1,y1=x0+C.WIDTH*2//4,y0+C.HEIGHT
        hits=[]
        for name in ('BUST2.BIN','SLUS_011.59'):
            data=(ROOT/'extracted/USA'/name).read_bytes();i=0
            while (i:=data.find(b'\x10\0\0\0',i))>=0 and i+40<=len(data):
                at=i;i+=4
                if struct.unpack_from('<I',data,at+4)[0] not in (0,1,2,3,8,9):continue
                o=at+8;rects=[]
                if data[at+4]&8:
                    n,x,y,w,h=struct.unpack_from('<I4H',data,o)
                    if n!=12+w*h*2:continue
                    rects.append((x,y,w,h));o+=n
                if o+12>len(data):continue
                n,x,y,w,h=struct.unpack_from('<I4H',data,o)
                if n!=12+w*h*2 or not w or not h:continue
                rects.append((x,y,w,h))
                if data[at:at+len(font)]==font:continue   # the font sheet itself
                hits+=[(name,hex(at),r) for r in rects
                       if r[0]<x1 and r[0]+r[2]>x0 and r[1]<y1 and r[1]+r[3]>y0]
        self.assertEqual(hits,[])

    def test_quad_uv_edges_fit_in_eight_bits(self):
        # Regression 2026-11-05: at (248,0) the slash quad's right edge u=256
        # wrapped to 0 and sampled the whole row backwards. The C table must
        # also name these exact cells.
        for u in (C.COLON_U,C.SLASH_U):self.assertLessEqual(u+C.WIDTH,255)
        self.assertLessEqual(C.GLYPH_V+C.HEIGHT,255)
        src=(ROOT/'decomp/character_select/readable/select_variants/select_variants.c').read_text()
        self.assertIn('caption_punctuation[2]={{%d,%d,%d},{%d,%d,%d}}'%(
            C.COLON_U,C.GLYPH_V,C.WIDTH,C.SLASH_U,C.GLYPH_V,C.WIDTH),src)

    def test_no_native_font_record_uses_the_new_cells(self):
        exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        for address in (0x800520D8,0x800522BC,0x800524A0):
            o=0x800+address-0x80010000;h=exe[o+2]
            for c in range(96):
                u,v,w=exe[o+4+c*3:o+7+c*3]
                if u==255 or not w:continue
                self.assertFalse(u<C.COLON_U+C.WIDTH*2 and v<C.GLYPH_V+C.HEIGHT and
                                 u+w>C.COLON_U and v+h>C.GLYPH_V,(hex(address),c))

    def test_both_glyphs_have_matching_fill_and_outline(self):
        colon,slash=C.glyphs()
        for a in (colon,slash):
            self.assertEqual(set(np.unique(a)),{0,7,15})
        self.assertTrue((colon[2:4]==15).any() and (colon[6:8]==15).any())
        self.assertLess(np.nonzero(slash[-2]==15)[0].mean(),np.nonzero(slash[1]==15)[0].mean())


if __name__=='__main__':unittest.main()
