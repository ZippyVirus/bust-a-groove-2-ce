"""Guard Ghidra edits against wrong baselines, invalid ranges, and partial writes."""
import copy
import json
from pathlib import Path
import tempfile
import unittest
import struct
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

    def label_fixture(self):
        baseline = bytearray(0x900)
        baseline[0x20:0x34] = struct.pack('<III4H',16,0,1956,832,482,36,27)
        baseline[0x810] = 0x22
        preserved = self.root/'select_baseline.bin'
        preserved.write_bytes(baseline)
        component = dict(name='Select Extension',file='BUST2.BIN',
                         locator=dict(kind='entry',entry=40),size=len(baseline),
                         baseline_sha256=bridge.sha(baseline),
                         changes=[dict(offset=0x810,old='22',new='2c')])
        manifest = self.root/'workspace.json'
        manifest.write_text(json.dumps(dict(components=[dict(component,baseline=str(preserved))])))
        changed = bytearray(baseline)
        changed[0x39] = 0xF5
        return baseline, changed, component, manifest

    def test_generated_label_reconciles_without_changing_baseline_or_code_edits(self):
        baseline, changed, component, manifest = self.label_fixture()
        archive = bytearray(b'DF2_'+struct.pack('<I',41)+bytes(41*8))
        offset = len(archive)
        struct.pack_into('<II',archive,8+40*8,offset,len(changed))
        archive += changed
        source = self.root/'BUST2.BIN'
        source.write_bytes(archive)
        self.doc['components']=[component]
        self.write()
        copies={'BUST2.BIN':str(source)}
        with patch.object(bridge,'MANIFEST',manifest):
            bridge.apply_edits('USA',copies,self.root)
        output=Path(copies['BUST2.BIN']).read_bytes()[offset:]
        self.assertEqual(output[0x39],0xF5)
        self.assertEqual(output[0x810],0x2C)
        self.assertEqual(source.read_bytes(),archive)
        self.assertEqual((self.root/'select_baseline.bin').read_bytes(),baseline)

    def test_label_reconciliation_rejects_code_headers_size_and_wrong_baselines(self):
        baseline, changed, component, manifest = self.label_fixture()
        with patch.object(bridge,'MANIFEST',manifest):
            for offset in (0,0x20,0x28,0x32,0x7CC,0x810):
                invalid=bytearray(changed);invalid[offset]^=1
                self.assertFalse(bridge.generated_label_matches_baseline(component,invalid))
            self.assertFalse(bridge.generated_label_matches_baseline(component,changed+b'\0'))
            (self.root/'select_baseline.bin').write_bytes(changed)
            self.assertFalse(bridge.generated_label_matches_baseline(component,changed))

    def test_label_reconciliation_rejects_conflicting_ghidra_texture_edit(self):
        _, changed, component, manifest = self.label_fixture()
        component['changes'].append(dict(offset=0x34,old='00',new='01'))
        with patch.object(bridge,'MANIFEST',manifest):
            with self.assertRaisesRegex(ValueError,'overlap the generated Frida name label'):
                bridge.generated_label_matches_baseline(component,changed)

    def test_select_sprite_palette_and_pixels_reconcile_but_headers_and_code_do_not(self):
        baseline, _, component, manifest = self.label_fixture()
        baseline.extend(bytes(0xA000-len(baseline)))
        baseline[0x800:0x814]=struct.pack('<III4H',16,9,524,512,240,256,1)
        baseline[0xA14:0xA20]=struct.pack('<I4H',36492,512,0,76,240)
        baseline[0x9A00]=0x22
        preserved=self.root/'select_baseline.bin';preserved.write_bytes(baseline)
        component.update(size=len(baseline),baseline_sha256=bridge.sha(baseline),
                         changes=[dict(offset=0x9A00,old='22',new='2c')])
        manifest.write_text(json.dumps(dict(components=[dict(component,baseline=str(preserved))])))
        changed=bytearray(baseline);changed[0x814]=0x11;changed[0xA21]=0x12
        with patch.object(bridge,'MANIFEST',manifest):
            self.assertTrue(bridge.generated_label_matches_baseline(component,changed))
            for offset in (0x800,0x808,0x810,0xA14,0xA1C,0x98A0,0x9A00):
                bad=bytearray(changed);bad[offset]^=1
                self.assertFalse(bridge.generated_label_matches_baseline(component,bad))
            for offset in (0x814,0xA21):
                component['changes']=[dict(offset=offset,old='00',new='22')]
                with self.assertRaisesRegex(ValueError,'overlap the generated Frida sprite'):
                    bridge.generated_label_matches_baseline(component,changed)
        self.assertEqual(preserved.read_bytes(),baseline)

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
        bridge.validate_profile(['community'],[])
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

    def nested_archive(self):
        dbi=b'DBI_'+struct.pack('<II',len(self.body),0)+self.body
        nested=b'DFS_'+struct.pack('<III',1,16,len(dbi))+dbi
        return b'DF2_'+struct.pack('<III',1,16,len(nested))+nested

    def test_nested_stage_edit_changes_only_its_body(self):
        original=self.nested_archive();source=self.root/'archive';source.write_bytes(original)
        off,size=bridge.span(original,dict(kind='overlay',path=[0,0]))
        self.assertEqual((off,size),(44,4))
        self.component.update(file='BUST2.BIN',locator=dict(kind='overlay',path=[0,0]))
        self.write();copies={'BUST2.BIN':str(source)}
        bridge.apply_edits('USA',copies,self.root)
        expected=bytearray(original);expected[off]=0x2c
        self.assertEqual(Path(copies['BUST2.BIN']).read_bytes(),expected)
        self.assertEqual(source.read_bytes(),original)
        self.assertEqual(list(bridge.code_paths(original)),[[0,0]])

    def test_nested_bounds_cannot_escape_parent_container(self):
        data=bytearray(self.nested_archive());data+=bytes(100)
        # A child that fits the entire file but escapes its parent must fail.
        struct.pack_into('<I',data,28,100)
        with self.assertRaisesRegex(ValueError,'outside its container'):
            bridge.span(data,dict(kind='overlay',path=[0,0]))

    def test_nested_wrong_kind_and_invalid_path_are_rejected(self):
        for path in ([],[1],[0,1],[0,0,0],[-1],[None]):
            with self.subTest(path=path),self.assertRaises(ValueError):
                bridge.span(self.nested_archive(),dict(kind='overlay',path=path))

    def packed_fixture(self,payload,capacity=200,load=0x80200000):
        """A DBI body at 80100000 with a loader prologue at +0x10 and its stream at +0x40."""
        base=0x80100000;stream=base+0x40
        def la(register,value):
            hi=(value+0x8000)>>16&0xffff
            return struct.pack('<II',15<<26|register<<16|hi,9<<26|register<<21|register<<16|value&0xffff)
        loader=bytearray(48)
        for index,register,value in ((0,7,load-4),(6,4,stream),(8,5,load),(10,6,load+len(payload))):
            loader[4*index:4*index+8]=la(register,value)
        packed=bridge.lz_encode(payload)
        body=bytes(0x10)+bytes(loader)+bytes(0x40-0x10-48)+packed+bytes(capacity-len(packed))
        dbi=b'DBI_'+struct.pack('<II',len(body),0)+body
        archive=b'DF2_'+struct.pack('<III',1,16,len(dbi))+dbi
        locator=dict(kind='packed',codec=bridge.PACKED_CODEC,container=dict(kind='overlay',entry=0),
                     container_base=f'{base:08X}',loader=f'{base+0x10:08X}',stream=f'{stream:08X}',
                     load=f'{load:08X}',size=len(payload),capacity=capacity)
        source=self.root/'packed.bin';source.write_bytes(archive)
        return archive,locator,{'BUST2.BIN':str(source)}

    payload=bytes(range(40))*4+b'CE OPTIONS PAGES'*5

    def packed_component(self,locator,changes):
        return dict(name='CE Options Pages',file='BUST2.BIN',locator=locator,size=len(self.payload),
                    baseline_sha256=bridge.sha(self.payload),changes=changes)

    def test_packed_edit_is_repacked_and_round_trips(self):
        archive,locator,copies=self.packed_fixture(self.payload)
        self.doc['components']=[self.packed_component(locator,[dict(offset=200,old=self.payload[200:202].hex(),new='5858')])];self.write()
        bridge.apply_edits('USA',copies,self.root)
        built=Path(copies['BUST2.BIN']).read_bytes()
        edited=bytearray(self.payload);edited[200:202]=b'XX'
        self.assertEqual(bridge.read_packed(built,locator),edited)
        stream,capacity=bridge.packed_layout(built,locator)
        self.assertEqual(built[:stream],archive[:stream])
        self.assertEqual(built[stream+capacity:],archive[stream+capacity:])
        self.assertEqual(bridge.read_packed(archive,locator),self.payload)

    def test_container_edit_inside_packed_stream_conflicts(self):
        archive,locator,copies=self.packed_fixture(self.payload)
        off,_=bridge.span(archive,locator['container'])
        stream,_=bridge.packed_layout(archive,locator)
        body=archive[off:off+0x40+200]
        container=dict(name='Title and Options',file='BUST2.BIN',locator=locator['container'],size=len(body),
                       baseline_sha256=bridge.sha(body),
                       changes=[dict(offset=stream-off+150,old='00',new='01')])
        # An unchanged packed component is still exported and still owns its stream.
        for changes in ([dict(offset=0,old='00',new='01')],[]):
            self.doc['components']=[container,self.packed_component(locator,changes)];self.write()
            with self.assertRaisesRegex(ValueError,'Overlapping'):bridge.apply_edits('USA',copies,self.root)
            self.assertFalse((self.root/'files').exists())

    def test_unchanged_packed_component_leaves_stream_bytes(self):
        archive,locator,copies=self.packed_fixture(self.payload)
        self.doc['components']=[self.packed_component(locator,[])];self.write()
        bridge.apply_edits('USA',copies,self.root)
        self.assertEqual(Path(copies['BUST2.BIN']).read_bytes(),archive)

    def test_loader_constant_edit_invalidates_mapping(self):
        archive,locator,copies=self.packed_fixture(self.payload)
        off,_=bridge.span(archive,locator['container'])
        body=archive[off:off+0x40+200]
        # Change the low half of `la a1, load` (instruction 9): the unpacked address moves.
        container=dict(name='Title and Options',file='BUST2.BIN',locator=locator['container'],size=len(body),
                       baseline_sha256=bridge.sha(body),changes=[dict(offset=0x10+36,old='00',new='10')])
        self.doc['components']=[container,self.packed_component(locator,[dict(offset=0,old='00',new='01')])];self.write()
        with self.assertRaisesRegex(ValueError,'load differs'):bridge.apply_edits('USA',copies,self.root)

    def test_packed_capacity_and_baseline_are_guarded(self):
        archive,locator,copies=self.packed_fixture(self.payload,capacity=len(bridge.lz_encode(self.payload)))
        noise=bytes((i*73+11)&0xff for i in range(160))
        self.doc['components']=[self.packed_component(locator,[dict(offset=0,old=self.payload[:160].hex(),new=noise.hex())])]
        self.write()
        with self.assertRaisesRegex(ValueError,'exceeds'):bridge.apply_edits('USA',copies,self.root)
        component=self.packed_component(locator,[dict(offset=0,old='00',new='01')])
        component['baseline_sha256']='0'*64;self.doc['components']=[component];self.write()
        with self.assertRaisesRegex(ValueError,'baseline changed'):bridge.apply_edits('USA',copies,self.root)
        self.assertFalse((self.root/'files').exists())

    def test_malformed_streams_are_rejected(self):
        with self.assertRaisesRegex(ValueError,'before its start'):bridge.lz_decode(b'\x01\x05\x00',3)
        with self.assertRaisesRegex(ValueError,'truncated'):bridge.lz_decode(b'\x00ab',3)
        archive,locator,copies=self.packed_fixture(self.payload)
        data=bytearray(archive);stream,capacity=bridge.packed_layout(data,locator);data[stream+capacity-1]=1
        with self.assertRaisesRegex(ValueError,'not zero padding'):bridge.read_packed(data,locator)

    def test_real_packed_components_match_candidate(self):
        if not bridge.MANIFEST.exists():self.skipTest('Local Studio baseline is not installed')
        doc=json.loads(bridge.MANIFEST.read_text())
        packed=[c for c in doc['components'] if c['locator']['kind']=='packed']
        if not packed:self.skipTest('No packed component mapped')
        archive=(bridge.ROOT/'BAG2_build/candidate/prelink/BUST2.BIN').read_bytes()
        real=bridge.ROOT/'patches/ghidra/edits.json'
        edits={c['name']:c for c in (json.loads(real.read_text()) if real.exists() else {}).get('components',[])}
        for c in packed:
            with self.subTest(program=c['name']):
                baseline=Path(c['baseline']).read_bytes()
                self.assertEqual(bridge.sha(baseline),c['baseline_sha256'])
                if c['name'] not in edits:
                    self.assertEqual(bridge.read_packed(archive,c['locator']),baseline)

    def test_real_candidate_has_every_dbi_mapped(self):
        if not bridge.MANIFEST.exists():self.skipTest('Local Studio baseline is not installed')
        doc=json.loads(bridge.MANIFEST.read_text())
        archive=bridge.ROOT/'BAG2_build/candidate/prelink/BUST2.BIN'
        if not archive.exists():self.skipTest('Local candidate not built')
        actual={tuple(p) for p in bridge.code_paths(archive.read_bytes())}
        mapped={tuple(c['locator'].get('path',[c['locator'].get('entry')]))
                for c in doc['components'] if c['locator']['kind']=='overlay'}
        self.assertEqual(actual,mapped)
        for c in doc['components']:
            with self.subTest(program=c['project_path']):
                self.assertEqual(bridge.sha(Path(c['baseline']).read_bytes()),c['baseline_sha256'])


if __name__=='__main__':unittest.main()
