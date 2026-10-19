"""Guard Ghidra edits against wrong baselines, invalid ranges, and partial writes."""
import copy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import ce_ghidra as bridge


class GhidraBridgeTests(unittest.TestCase):
    def setUp(self):
        bridge.WORK.mkdir(parents=True,exist_ok=True)
        self.temp=tempfile.TemporaryDirectory(dir=bridge.WORK,prefix='test_')
        self.root=Path(self.temp.name).resolve()
        self.assertTrue(self.root.is_relative_to((bridge.ROOT/'BAG2_build').resolve()))
        self.source=self.root/'input.exe'
        self.body=bytes.fromhex('22000624')
        self.source.write_bytes(b'PS-X EXE'+bytes(0x800-8)+self.body)
        self.copies={'SLUS_011.59':str(self.source)}
        self.component=dict(name='Main Executable',file='SLUS_011.59',locator=dict(kind='exe'),
                            size=4,baseline_sha256=bridge.sha(self.body),
                            changes=[dict(offset=0,old='22',new='2c')])
        self.edits=self.root/'edits.json'
        self.doc=dict(schema=1,profile=dict(experiments=['frida']),components=[self.component])
        self.mock=patch.object(bridge,'EDITS',self.edits)
        self.mock.start()

    def tearDown(self):
        self.mock.stop()
        self.temp.cleanup()

    def write(self):
        self.edits.write_text(json.dumps(self.doc),encoding='utf-8')

    def test_edit_applies_to_copy_and_leaves_input_unchanged(self):
        self.write()
        digest=bridge.apply_edits('USA',self.copies,self.root)
        self.assertEqual(digest,bridge.sha(self.edits.read_bytes()))
        self.assertEqual(Path(self.copies['SLUS_011.59']).read_bytes()[0x800:],bytes.fromhex('2c000624'))
        self.assertEqual(self.source.read_bytes()[0x800:],self.body)

    def test_stale_baseline_rejected_before_writing(self):
        self.component['baseline_sha256']='0'*64
        self.write()
        with self.assertRaisesRegex(ValueError,'baseline changed'):
            bridge.apply_edits('USA',self.copies,self.root)
        self.assertFalse((self.root/'files').exists())

    def test_invalid_ranges_and_expected_bytes_rejected(self):
        for change in (dict(offset=-1,old='22',new='2c'),dict(offset=4,old='22',new='2c'),
                       dict(offset=0,old='22',new='2c00'),dict(offset=0,old='23',new='2c')):
            self.component['changes']=[change];self.write()
            with self.assertRaises(ValueError):bridge.apply_edits('USA',self.copies,self.root)
            self.assertFalse((self.root/'files').exists())

    def test_later_component_failure_does_not_commit_earlier_edit(self):
        invalid=copy.deepcopy(self.component)
        invalid['baseline_sha256']='0'*64
        self.doc['components'].append(invalid);self.write()
        with self.assertRaises(ValueError):bridge.apply_edits('USA',self.copies,self.root)
        self.assertFalse((self.root/'files').exists())
        self.assertEqual(self.source.read_bytes()[0x800:],self.body)

    def test_overlap_rejected(self):
        self.component['changes'].append(dict(offset=0,old='2c',new='22'));self.write()
        with self.assertRaisesRegex(ValueError,'Overlapping'):
            bridge.apply_edits('USA',self.copies,self.root)

    def test_wrong_build_profile_rejected(self):
        self.write()
        bridge.validate_profile(['frida'],[])
        with self.assertRaises(ValueError):bridge.validate_profile([],[])
        with self.assertRaises(ValueError):bridge.validate_profile(['frida'],['0=other.glb'])

    def test_archive_overlay_locator_uses_current_entry_offset(self):
        data=bytearray(b'DF2_'+(6).to_bytes(4,'little')+bytes(6*8))
        data[48:52]=(56).to_bytes(4,'little');data[52:56]=(16).to_bytes(4,'little')
        data+=b'DBI_'+(4).to_bytes(4,'little')+bytes(4)+self.body
        self.assertEqual(bridge.span(data,dict(kind='overlay',entry=5)),(68,4))
        self.assertEqual(bridge.span(data,dict(kind='entry',entry=5)),(56,16))
        data[56:60]=b'XXXX'
        with self.assertRaises(ValueError):bridge.span(data,dict(kind='overlay',entry=5))

    def test_wrong_target_and_outside_output_rejected(self):
        self.write()
        with self.assertRaises(ValueError):bridge.apply_edits('JPN',self.copies,self.root)
        with self.assertRaises(ValueError):bridge.apply_edits('USA',self.copies,bridge.ROOT/'extracted')
        self.component['file']='../SLUS_011.59';self.write()
        with self.assertRaises(ValueError):bridge.apply_edits('USA',self.copies,self.root)


if __name__=='__main__':unittest.main()
