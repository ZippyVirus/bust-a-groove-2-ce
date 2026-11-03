"""Character-select variants: registry resolution, fixtures, package layout and the FIRST GROOVE asset.

    python tools/test_select_variants.py

Static checks only. Runtime evidence (DuckStation, both players, every mode) is in
notes/css_variants_20261101/HANDOFF.md.
"""
import json
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import select_variants as sv

ROOT = sv.ROOT


class RegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.facts = sv.build_facts()

    def resolve(self, path):
        _, doc = sv.load_registry(ROOT / path)
        return sv.resolve(doc, self.facts)

    def test_release_registry_offers_only_available_variants(self):
        families, variants, dropped = self.resolve('tools/select_variants.json')
        counts = {f['name']: f['count'] for f in families}
        for name in ('Kelly', 'Hustle Kong', 'Frida', 'Hamm', 'Pinky', 'Gas-O', 'Burger Dog'):
            self.assertEqual(counts[name], 2, name)
        # Heat: BAG2 01/02, then BAG1 Heat (native id 23, registered 2026-11-02) as 03/04
        self.assertEqual(counts['Heat'], 4)
        heat = [v for v in variants if v['family'] == 'Heat']
        self.assertEqual([(v['game'], v['costume'], v['identity']) for v in heat],
                         [('bag2', 0, -1), ('bag2', 1, -1), ('bag1', 0, 23), ('bag1', 1, 23)])
        # Strike: the same, BAG1 Strike (native id 24, registered 2026-11-02) as 03/04
        self.assertEqual(counts['Strike'], 4)
        strike = [v for v in variants if v['family'] == 'Strike']
        self.assertEqual([(v['game'], v['costume'], v['identity']) for v in strike],
                         [('bag2', 0, -1), ('bag2', 1, -1), ('bag1', 0, 24), ('bag1', 1, 24)])
        self.assertEqual(counts['(reserved cell)'], 0)
        # BAG1 versions of BAG2 characters are declared but not ported: never offered.
        self.assertTrue(dropped)
        self.assertTrue(all(d['game'] == 'bag1' and 'not registered' in d['why'][0] for d in dropped))
        self.assertFalse(any(v['flags'] & (sv.FLAG_TEMP | sv.FLAG_SWAP_RB) for v in variants))
        bag1 = {v['family'] for v in variants if v['flags'] & sv.FLAG_FIRST_GROOVE}
        # 1st Groove only for a BAG1 version of a BAG2 character (user rule 2026-11-02): never for
        # the BAG1-only Frida, Hamm, Pinky, Gas-O, Burger Dog
        self.assertEqual(bag1, {'Heat', 'Strike'})
        self.assertEqual([v['flags'] & sv.FLAG_FIRST_GROOVE for v in heat], [0, 0, 1, 1])
        (flags, previews), _ = sv.resolve_stages(sv.load_registry()[1], self.facts)
        self.assertEqual([i for i, f in enumerate(flags) if f], [17, 18])
        self.assertEqual(previews[17], sv.HEAT1_PREVIEW)
        self.assertEqual(previews[18], sv.STRIKE1_PREVIEW)
        self.assertTrue(all(previews[i] for i in (13, 14, 15, 16)))
        self.assertFalse(any(v['flags'] & sv.FLAG_FIRST_GROOVE for v in heat if v['game'] == 'bag2'))

    def test_fixture_counts_one_three_four_five(self):
        families, variants, _ = self.resolve('tools/select_variants_fixture.json')
        counts = {f['name']: f['count'] for f in families}
        self.assertEqual((counts['Strike'], counts['Comet'], counts['Kelly'], counts['Heat']), (1, 3, 4, 5))
        heat = variants[families[0]['first']:families[0]['first'] + 5]
        self.assertEqual([v['identity'] for v in heat], [-1, -1, 0, 0, 0])
        self.assertEqual([v['costume'] for v in heat], [0, 1, 2, 3, 4])

    def test_no_fixed_maximum(self):
        _, doc = sv.load_registry(ROOT / 'tools/select_variants.json')
        doc = json.loads(json.dumps(doc))
        doc['fixture'] = True
        doc['families'][0]['variants'] = [dict(costume=c % 2, game='bag2', temp_portrait='swap_rb')
                                          for c in range(9)]
        families, variants, _ = sv.resolve(doc, self.facts)
        self.assertEqual(families[0]['count'], 9)
        self.assertEqual(families[1]['first'], 9)

    def test_unported_variant_is_dropped_not_remapped(self):
        _, doc = sv.load_registry(ROOT / 'tools/select_variants.json')
        doc = json.loads(json.dumps(doc))
        doc['families'][4]['variants'].append(dict(costume=0, game='bag1', identity='port',
                                                   requires=['port:Nobody (BAG1)']))
        families, variants, dropped = sv.resolve(doc, self.facts)
        self.assertEqual(families[4]['count'], 2)
        self.assertTrue(any('Nobody (BAG1)' in d['why'][0] and d['object'] == 4 for d in dropped))

    def test_temporary_art_is_fixture_only(self):
        _, doc = sv.load_registry(ROOT / 'tools/select_variants.json')
        doc = json.loads(json.dumps(doc))
        doc['families'][0]['variants'][0]['temp_portrait'] = 'swap_rb'
        with self.assertRaises(ValueError):
            sv.resolve(doc, self.facts)

    def test_bag2_costumes_are_zero_or_one(self):
        _, doc = sv.load_registry(ROOT / 'tools/select_variants.json')
        doc = json.loads(json.dumps(doc))
        doc['families'][2]['variants'][0]['costume'] = 2
        with self.assertRaises(ValueError):
            sv.resolve(doc, self.facts)


class AssetTests(unittest.TestCase):
    def test_first_groove_texture_is_the_studio_preset_export(self):
        pixels = sv.label_texture()
        self.assertEqual(len(pixels), 66 * 16)
        self.assertTrue(any(pixels))
        meta = json.loads(sv.LABEL_JSON.read_text())
        self.assertEqual(meta['palette'], 'select')
        self.assertIsNone(meta['clut_xy'])
        self.assertEqual(meta['image_xy_vram_words'], [960, 376])
        # Same palette as the Studio's character-select names (resident name CLUT).
        import bag2font
        self.assertEqual(meta['palette_words'], bag2font.lettering_palettes()['select'])

    def test_studio_template_has_the_preset(self):
        html = (ROOT / 'tools/font_assets/text_studio.html').read_text(encoding='utf-8')
        self.assertIn('<option value="first-groove">First Groove label · 132 × 16</option>', html)
        self.assertIn("'first-groove':{width:132,height:16,palette:'select',text:'1st Groove',x:960,y:376}", html)
        for other in ('options', 'title', 'select-single', 'select-double', 'auto', 'custom'):
            self.assertIn(f'<option value="{other}"', html)

    def test_number_palette_source_row(self):
        row = sv.font_palette_row(sv.NUMBER_SOURCE)
        self.assertEqual(row[0], 0)
        self.assertTrue(all(row[1:]))


class PackageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.blob, cls.report = sv.build(write=False)

    def test_header_and_budget(self):
        magic, frame, label, families, variants, state = struct.unpack_from('<6I', self.blob)
        self.assertEqual(magic, sv.MAGIC)
        end = sv.PACKAGE_ADDR + len(self.blob)
        for pointer in (frame, label, families, variants, state):
            self.assertTrue(sv.PACKAGE_ADDR < pointer < end, hex(pointer))
        self.assertLessEqual(end, sv.ROW_LIMIT)
        self.assertFalse(self.report['fixture'])

    def test_registry_table_in_package(self):
        _, _, _, families, variants, _ = struct.unpack_from('<6I', self.blob)
        fam = self.blob[families - sv.PACKAGE_ADDR:families - sv.PACKAGE_ADDR + 48]
        counts = [fam[2 * i + 1] for i in range(24)]
        self.assertEqual(counts[:23], [4, 4] + [2] * 21)   # Heat, Strike 01-04 (BAG1 versions 03/04)
        self.assertEqual(counts[23], 0)

    def test_relinked_globals(self):
        import relayout
        self.assertEqual(int(self.report['globals']['LINKED_PAD'], 16), relayout.linked(0x8005FD60))
        self.assertNotEqual(relayout.linked(0x8005FD60), 0x8005FD60)

    def test_no_load_delay_hazards(self):
        """A loaded register must not be read by the next instruction (DuckStation emulates the delay)."""
        dis = (sv.WORK / 'select_variants.dis.txt').read_text()
        prev = None
        for line in dis.splitlines():
            parts = line.split('\t')
            if len(parts) < 3:
                continue
            op, args = parts[2].strip(), parts[3].strip() if len(parts) > 3 else ''
            if prev and op not in ('nop',):
                reg = prev
                srcs = args.split(',')[1:] if op not in ('sw', 'sh', 'sb', 'beq', 'bne', 'jr', 'jalr') else args.split(',')
                self.assertFalse(any(reg == s.strip().split('(')[-1].rstrip(')') for s in srcs), line)
            prev = args.split(',')[0].strip() if op in ('lw', 'lh', 'lhu', 'lb', 'lbu') else None


class AttachTests(unittest.TestCase):
    def test_attach_places_package_at_offset(self):
        row = bytes(range(256)) * 10
        from unittest.mock import patch
        real = sv.build
        with patch.object(sv, 'build', lambda: real(write=False)):
            out = sv.attach(row)
        self.assertEqual(out[:len(row)], row)
        self.assertEqual(struct.unpack_from('<I', out, sv.PACKAGE_OFFSET)[0], sv.MAGIC)
        self.assertLessEqual(sv.ROW_BASE + len(out), sv.ROW_LIMIT)


if __name__ == '__main__':
    unittest.main(verbosity=2)
