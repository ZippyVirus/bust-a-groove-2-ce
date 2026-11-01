"""Binary-format, font-loading and import-boundary checks for the lettering tool."""
import base64
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont

import bag2font as font
import build_frida_select_art as select_art


class FontPackTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.out = Path(cls.temp.name)
        cls.manifest = font.build_glyphs(cls.out)
        font.make_fonts(cls.out, cls.manifest)

    @classmethod
    def tearDownClass(cls):
        cls.temp.cleanup()

    def test_alphabet_and_provenance(self):
        for char in 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789&-!?.,:\'':
            self.assertIn(char, self.manifest['glyphs'])
        for char in 'JQXjqx0126789':
            self.assertEqual(self.manifest['glyphs'][char]['provenance']['kind'], 'reconstructed')
        self.assertEqual(self.manifest['glyphs']['h']['provenance']['name_record'], 14)
        with self.assertRaisesRegex(ValueError, 'Unsupported'):
            font.indexed_text('A@B', self.manifest, self.out)

    def test_tim_roundtrip_padding_and_coordinates(self):
        pixels = np.array([[0, 5, 15, 0, 15], [15, 5, 0, 15, 5]], dtype=np.uint8)
        data = font.write_outputs(self.out / 'roundtrip', pixels, self.manifest['palette'], (832, 482), (816, 256))
        decoded, palette, xy, clut = font.read_tim(data)
        self.assertEqual(decoded.shape, (2, 8))
        np.testing.assert_array_equal(decoded[:, :5], pixels)
        np.testing.assert_array_equal(decoded[:, 5:], 0)
        self.assertEqual((xy, clut), ((832, 482), (816, 256)))
        self.assertEqual(palette, self.manifest['palette'])
        self.assertEqual(len(data), 64 + 8)

    def test_template_preserves_every_palette_row_and_header(self):
        entries = font.children((font.ROOT / 'extracted/USA/BUST2.BIN').read_bytes())
        template = font.children(entries[13])[41]
        original, _, xy, clut = font.read_tim(template)
        pixels = font.indexed_text('Chichi\n&\nSally', self.manifest, self.out,
                                   (original.shape[1], original.shape[0]), (original.shape[1], original.shape[0]))
        data = font.write_outputs(self.out / 'template', pixels, self.manifest['palette'], template=template)
        header = 8 + struct.unpack_from('<I', template, 8)[0] + 12
        self.assertEqual(data[:header], template[:header])
        self.assertEqual(len(data), len(template))
        decoded, _, new_xy, new_clut = font.read_tim(data)
        self.assertEqual((xy, clut), (new_xy, new_clut))
        self.assertTrue((decoded > 0).any())

    def test_frida_label_blob_accepts_export_without_palette(self):
        pixels = font.indexed_text('Frida', self.manifest, self.out, (144, 27), (144, 27))
        path = self.out / 'frida.tim'
        data = font.write_outputs(path.with_suffix(''), pixels, self.manifest['palette'], (832, 482), no_clut=True)
        self.assertEqual(len(data), 1964)
        self.assertEqual(struct.unpack_from('<III4H', data), (16, 0, 1956, 832, 482, 36, 27))
        assets = self.out / 'select_assets'; assets.mkdir(exist_ok=True)
        entries = font.children((font.ROOT / 'extracted/USA/BUST2.BIN').read_bytes())
        (assets / 'select_bigart_from_select.tim').write_bytes(font.children(entries[13])[13])
        with patch.object(select_art, 'ASSETS', assets):
            blob = select_art.select_blob(path)
        self.assertEqual(font.children(blob)[0], data)
        # Supplying an explicit import must fail clearly if the file is missing.
        with self.assertRaises(FileNotFoundError):
            select_art.select_blob(self.out / 'missing.tim')
        invalid = self.out / 'bad_label.tim'; invalid.write_bytes(data[:4] + struct.pack('<I', 8) + data[8:])
        with self.assertRaisesRegex(ValueError, 'no-CLUT'):
            select_art.select_blob(invalid)

    def test_no_clut_template_roundtrip(self):
        pixels = font.indexed_text('Options', self.manifest, self.out, (144, 27), (144, 27))
        template = font.write_outputs(self.out / 'no_clut', pixels, self.manifest['palette'], (832, 482), no_clut=True)
        data = font.write_outputs(self.out / 'no_clut_copy', pixels, self.manifest['palette'], template=template)
        self.assertEqual(data, template)

    def test_fonts_load_in_real_rasterizer(self):
        for name, color in [('BAG2DisplayCE-Regular.ttf', False), ('BAG2DisplayCE-Color.ttf', True)]:
            path = self.out / name
            loaded = TTFont(path)
            self.assertTrue(all(ord(c) in loaded.getBestCmap() for c in 'AaHh0123!?'))
            self.assertIn('GPOS', loaded)
            if color:
                self.assertIn('COLR', loaded); self.assertIn('CPAL', loaded)
            image = Image.new('RGBA', (1600, 160))
            ImageDraw.Draw(image).text((10, 10), 'Options Frida Chichi & Sally',
                                      font=ImageFont.truetype(str(path), 60), fill='white', embedded_color=color)
            self.assertIsNotNone(image.getbbox())

    def test_bad_import_bounds(self):
        pixels = np.zeros((27, 144), np.uint8)
        with self.assertRaisesRegex(ValueError, 'VRAM'):
            font.write_outputs(self.out / 'bad', pixels, self.manifest['palette'], (1000, 500))
        with self.assertRaisesRegex(ValueError, 'aligned'):
            font.write_outputs(self.out / 'bad', pixels, self.manifest['palette'], clut=(1, 1))

    def test_curves_and_coverage_are_not_enlarged_pixel_rectangles(self):
        self.assertEqual(self.manifest['version'], 2)
        for char, glyph in self.manifest['glyphs'].items():
            mask = Image.open(self.out / glyph['file'])
            self.assertIsNotNone(mask.getbbox(), char)
            self.assertGreater(len(np.unique(np.asarray(mask))), 8, char)
        loaded = TTFont(self.out / 'BAG2DisplayCE-Regular.ttf')
        curved = loaded['glyf'][loaded.getBestCmap()[ord('C')]]
        self.assertTrue(any(not (flag & 1) for flag in curved.flags), 'C needs off-curve control points')
        self.assertLess(curved.numberOfContours, 12, 'A curve glyph should not consist of pixel-row rectangles')
        pixels = font.indexed_text('Options', self.manifest, self.out)
        self.assertTrue(any(i in np.unique(pixels) for i in range(7, 15)), 'Native palette AA ramp was discarded')

    def test_reference_crops_are_exact_retail_pixels(self):
        entries = font.children((font.ROOT / 'extracted/USA/BUST2.BIN').read_bytes())
        original = font.tim2png.tim_to_images(font.children(entries[11])[1])[0].crop((0, 0, 22, 25))
        saved = Image.open(self.out / 'references/crop_u004F.png')
        np.testing.assert_array_equal(np.asarray(original), np.asarray(saved))
        for char in '345!':
            self.assertEqual(self.manifest['glyphs'][char]['provenance']['kind'], 'retail_shape')

    def test_stacked_name_centers_ampersand_without_oversized_line_gaps(self):
        from bag2font_vectors import layout
        items,left,top,width,height=layout('Chichi\n&\nSally',self.manifest)
        top_line=items[:6]
        center=(min(x for c,x,y in top_line)+max(x+self.manifest['glyphs'][c]['width'] for c,x,y in top_line))/2
        amp=next((x,y) for c,x,y in items if c=='&')
        self.assertAlmostEqual(amp[0]+self.manifest['glyphs']['&']['width']/2,center,places=2)
        self.assertLess(height,95, 'A stacked name should not use paragraph-sized line gaps')

    def test_browser_encoder_matches_python_bytes(self):
        node = shutil.which('node')
        if not node:
            candidates = list((Path.home() / 'AppData/Local/OpenAI/Codex/runtimes/cua_node').glob('*/bin/node.exe'))
            node = str(candidates[0]) if candidates else None
        if not node:
            self.skipTest('Node runtime unavailable')
        text = (font.ROOT / 'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
        source = text[text.index('function encodeTim()'):text.index('\nfunction save(')]
        pixels = font.indexed_text('Frida', self.manifest, self.out, (144, 27), (144, 27))
        for no_clut,palette in ((n,p) for n in (False,True) for p in font.lettering_palettes().values()):
            script = ('const FONT=' + json.dumps({'palette': palette}) + ';\n'
                      'const last={pixels:new Uint8Array(' + json.dumps(pixels.flatten().tolist()) + '),width:144,height:27};\n'
                      'const $=()=>({checked:' + str(no_clut).lower() + '});\n'
                      'const metadata=()=>({image_xy_vram_words:[832,482],clut_xy:[816,256],palette_words:FONT.palette});\n'
                      + source + '\nprocess.stdout.write(Buffer.from(encodeTim()).toString("base64"));')
            result = subprocess.run([node, '-e', script], check=True, capture_output=True, text=True)
            expected = font.write_outputs(self.out / 'encoder', pixels, palette, (832, 482), (816, 256), no_clut=no_clut)
            self.assertEqual(base64.b64decode(result.stdout), expected)

    def test_studio_palettes_and_native_two_line_export(self):
        palettes = font.lettering_palettes()
        self.assertNotEqual(palettes['select'], palettes['options'])
        from lettering_font import studio_font, native_pixels
        data = studio_font(self.manifest)
        pixels = native_pixels('Burger\nDog', data, 177, 48)
        self.assertEqual(pixels.shape, (48, 177))
        for name, palette in palettes.items():
            raw = font.write_outputs(self.out / name, pixels, palette, (960,256))
            decoded, colors, _, _ = font.read_tim(raw)
            self.assertEqual(decoded.shape, (48,180))
            np.testing.assert_array_equal(decoded[:,:177], pixels)
            np.testing.assert_array_equal(decoded[:,177:], 0)
            self.assertEqual(colors, palette)

    def test_studio_preset_selection_and_svg_palette(self):
        node=shutil.which('node')
        if not node:self.skipTest('Node runtime unavailable')
        html=(font.ROOT/'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
        preset=html[html.index('const PRESETS='):html.index('\nfor(const id of fields)')]
        colors=html[html.index('function palette()'):html.index('function number(')]
        svg=html[html.index('function encodeSvg()'):html.index('\nfunction metadata()')]
        script='''const assert=require('assert');
const elements={};const $=id=>elements[id]??=( {value:'',checked:false} );
let renders=0;function render(){renders++;}
const FONT={palettes:PALETTES,outlines:{select:5,options:2},glyphs:{A:{path:'M0 0H1V1Z',border_path:'M0 0H2V2Z',options_border_path:'M0 0H1.5V1.5Z'}}};
const last={items:[{char:'A',x:0,y:0}],left:0,top:0,width:4,height:4,ox:0,oy:0,scaleX:1,scaleY:1};
'''.replace('PALETTES',json.dumps(font.lettering_palettes()))+colors+svg+preset+'''
for(const [name,w,h,p] of [['select-single',176,34,'select'],['select-double',177,48,'select'],['title',176,50,'options'],['options',220,25,'options'],['first-groove',132,16,'select']]){
 $('preset').value=name;$('preset').onchange();
 assert.equal($('width').value,w);assert.equal($('height').value,h);assert.equal($('palette').value,p);
 assert.equal($('noClut').checked,p==='select');
}
assert.equal($('text').value,'FIRST GROOVE');assert.equal($('x').value,960);assert.equal($('y').value,376);
assert.equal($('fit').value,'contain');assert($('importHelp').textContent.includes('first_groove.tim'));
$('palette').value='select';const a=encodeSvg();
$('palette').value='options';const b=encodeSvg();
assert.notEqual(a,b);assert(b.includes('fill="'+color(15)+'"'));assert(b.includes('fill="'+color(9)+'"'));assert.equal(renders,5);
assert(a.includes('M0 0H2V2Z'));assert(b.includes('M0 0H1.5V1.5Z'));assert.equal(outline(),2);
'''
        subprocess.run([node,'-e',script],check=True,capture_output=True,text=True)

    def test_options_outline_is_thinner_with_identical_letter_ink(self):
        from lettering_font import studio_font
        from bag2font_vectors import bounds
        regular=studio_font(self.manifest)
        thin=studio_font({**self.manifest,'outline':2})
        for char in 'Optionsbg':
            self.assertEqual(regular['glyphs'][char]['path'],thin['glyphs'][char]['path'])
            a=bounds(regular['glyphs'][char]['border_path'])
            b=bounds(thin['glyphs'][char]['border_path'])
            self.assertLess(b[2]-b[0],a[2]-a[0])
            self.assertLess(b[3]-b[1],a[3]-a[1])


if __name__ == '__main__':
    unittest.main()
