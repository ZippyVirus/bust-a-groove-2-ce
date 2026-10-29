"""Check the sprite conversion's fixed layout, transparency, black and aspect fit."""
from pathlib import Path
import struct
import tempfile
import unittest

import numpy as np
from PIL import Image, ImageDraw
from frida_assets.select_art import convert_art


class SelectArtTests(unittest.TestCase):
    def test_conversion_preserves_layout_alpha_black_and_aspect(self):
        template = bytearray(0x90A0)
        struct.pack_into('<III4H', template, 0,16,9,524,512,240,256,1)
        struct.pack_into('<I4H',template,0x214,36492,512,0,76,240)
        with tempfile.TemporaryDirectory() as directory:
            source=Path(directory)/'art.png'
            image=Image.new('RGBA',(10,20),(255,255,255,0))
            draw=ImageDraw.Draw(image);draw.rectangle((0,0,9,19),fill=(255,100,0,255))
            draw.rectangle((3,5,6,14),fill=(0,0,0,255));image.save(source)
            original=source.read_bytes()
            tim,fitted=convert_art(source,bytes(template))
            self.assertEqual(tim,convert_art(source,bytes(template))[0])
            self.assertEqual(source.read_bytes(),original)
        self.assertEqual(len(tim),len(template))
        self.assertEqual(tim[:0x14],template[:0x14])
        self.assertEqual(tim[0x214:0x220],template[0x214:0x220])
        self.assertEqual(fitted.getbbox(),(16,0,136,240))
        pixels=np.frombuffer(tim[0x220:],dtype=np.uint8).reshape(240,152)
        self.assertTrue(np.all(pixels[:,:16]==0))
        self.assertTrue(np.all(pixels[:,136:]==0))
        clut=struct.unpack_from('<256H',tim,0x14)
        self.assertEqual(clut[0],0)
        self.assertNotEqual(pixels[120,76],0)
        black=clut[pixels[120,76]]
        self.assertNotEqual(black,0)
        self.assertLessEqual(max(black&31,(black>>5)&31,(black>>10)&31),1)

    def test_top_left_150_keeps_canvas_origin_and_crops_right(self):
        template=bytearray(0x90A0)
        struct.pack_into('<III4H',template,0,16,9,524,512,240,256,1)
        struct.pack_into('<I4H',template,0x214,36492,512,0,76,240)
        with tempfile.TemporaryDirectory() as directory:
            source=Path(directory)/'art.png'
            image=Image.new('RGBA',(200,240))
            draw=ImageDraw.Draw(image)
            draw.rectangle((20,10,39,29),fill=(255,0,0,255))
            draw.rectangle((150,100,199,239),fill=(0,0,255,255))
            image.save(source)
            original=source.read_bytes()
            tim,fitted=convert_art(source,bytes(template),framing='top_left_150')
            self.assertEqual(original,source.read_bytes())
        pixels=np.asarray(fitted)
        ys,xs=np.where((pixels[:,:,0]>200)&(pixels[:,:,3]>200))
        self.assertAlmostEqual(xs.min(),30,delta=1)
        self.assertAlmostEqual(xs.max()-xs.min()+1,30,delta=2)
        self.assertEqual((ys.min(),ys.max()),(10,29))
        self.assertFalse(np.any(pixels[:,:,2]>200))
        self.assertEqual(fitted.size,(152,240))
        self.assertEqual(tim[:20],template[:20])
        self.assertEqual(tim[0x214:0x220],template[0x214:0x220])

    def test_reference_crop_has_no_second_zoom_or_centering(self):
        template=bytearray(0x90A0)
        struct.pack_into('<III4H',template,0,16,9,524,512,240,256,1)
        struct.pack_into('<I4H',template,0x214,36492,512,0,76,240)
        with tempfile.TemporaryDirectory() as directory:
            source=Path(directory)/'coordinates.png'
            y,x=np.indices((360,200))
            pixels=np.stack((x,y//2,np.full_like(x,40),np.full_like(x,255)),axis=-1).astype('uint8')
            Image.fromarray(pixels).save(source)
            tim,fitted=convert_art(source,bytes(template),framing='reference_crop')
        self.assertEqual(fitted.size,(152,240))
        self.assertAlmostEqual(fitted.getpixel((0,0))[0],42,delta=1)
        self.assertAlmostEqual(fitted.getpixel((151,239))[0],133,delta=1)
        self.assertAlmostEqual(fitted.getpixel((0,0))[1],1,delta=1)
        self.assertAlmostEqual(fitted.getpixel((151,239))[1],119,delta=1)
        self.assertEqual(tim[:20],template[:20])
        self.assertEqual(tim[0x214:0x220],template[0x214:0x220])

    def test_invalid_layout_rejected(self):
        with self.assertRaisesRegex(ValueError,'fixed 152x240'):
            convert_art('unused.png',bytes(0x90A0))

    def test_upper_body_crop_preserves_top_and_discards_lower_body(self):
        template=bytearray(0x90A0)
        struct.pack_into('<III4H',template,0,16,9,524,512,240,256,1)
        struct.pack_into('<I4H',template,0x214,36492,512,0,76,240)
        with tempfile.TemporaryDirectory() as directory:
            source=Path(directory)/'full_figure.png'
            image=Image.new('RGBA',(20,80),(0,0,255,255))
            ImageDraw.Draw(image).rectangle((0,0,19,39),fill=(255,0,0,255))
            image.save(source)
            tim,fitted=convert_art(source,bytes(template),framing='upper_body')
        self.assertEqual(fitted.size,(152,240))
        self.assertEqual(fitted.getbbox(),(0,0,152,240))
        self.assertEqual(fitted.getpixel((76,0)),(255,0,0,255))
        self.assertEqual(fitted.getpixel((76,239)),(255,0,0,255))
        self.assertEqual(tim[:20],template[:20])
        self.assertEqual(tim[0x214:0x220],template[0x214:0x220])

    def test_upper_body_keeps_square_marker_square_on_game_display(self):
        template=bytearray(0x90A0)
        struct.pack_into('<III4H',template,0,16,9,524,512,240,256,1)
        struct.pack_into('<I4H',template,0x214,36492,512,0,76,240)
        with tempfile.TemporaryDirectory() as directory:
            source=Path(directory)/'marker.png'
            image=Image.new('RGBA',(100,400),(255,0,0,255))
            ImageDraw.Draw(image).rectangle((40,20,59,39),fill=(0,0,255,255))
            image.save(source)
            _,fitted=convert_art(source,bytes(template),framing='upper_body')
        pixels=np.asarray(fitted)
        ys,xs=np.where((pixels[:,:,2]>200)&(pixels[:,:,0]<50))
        screen_width=(xs.max()-xs.min()+1)*5/8
        screen_height=ys.max()-ys.min()+1
        self.assertAlmostEqual(screen_width/screen_height,1,delta=.1)


if __name__=='__main__':unittest.main()
