"""Actual MIPS compiler/linker, code validation and ownership tests."""
import copy
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import ce_c
import ce_c_functions as f


class FunctionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.payload, cls.symbols, cls.compiler = f.compile_functions()
        cls.elf = (f.WORK / 'select_functions.elf').read_bytes()

    def test_real_mips_symbols_and_budget(self):
        self.assertEqual(len(self.payload), f.BUDGET)
        self.assertEqual(set(self.symbols), set(f.FUNCTIONS) | set(f.IN_PLACE) | set(f.RELOCATED))
        # The reviewed source set already contains twenty translation units.
        self.assertEqual(self.compiler['compiled_translation_units'], 20)
        self.assertNotIn('StagePreview_UploadRetailPath', self.symbols)

    def test_pool_pointer_hook_in_select_exit_reservation(self):
        # State 13 points at the static pool update placed after SelectState_ExitFade.
        _, target, size, _ = f.RELOCATED['SelectState_ExitFade']
        f.linked_payload(self.elf)
        address = f.HOOK_ADDRESSES['CE_Pool_SelectUpdate']
        self.assertTrue(target < address < target + size and address % 4 == 0)

    def test_wrong_architecture_rejected(self):
        for offset, value in [(18, 3), (16, 1), (36, 0x10001000), (36,0x04001001), (36,0x1021)]:
            data = bytearray(self.elf)
            struct.pack_into('<I' if offset == 36 else '<H', data, offset, value)
            with self.assertRaises(ValueError):
                f.linked_payload(data)

    def test_oversized_or_relocated_placement_rejected(self):
        with patch.object(f, 'BUDGET', 16), self.assertRaises(ValueError):
            f.linked_payload(self.elf)
        with patch.object(f, 'CAVE', f.CAVE + 4), self.assertRaises(ValueError):
            f.linked_payload(self.elf)

    def test_truncated_object_rejected(self):
        for length in (0, 52, len(self.elf) - 40):
            with self.assertRaises(ValueError):
                f.linked_payload(self.elf[:length])

    def test_unknown_reachable_call_is_link_error(self):
        with tempfile.TemporaryDirectory(dir=f.WORK) as directory:
            root = Path(directory)
            shutil.copytree(f.READABLE, root / 'readable')
            source = root / 'readable/character_select/select_grid.c'
            text = source.read_text()
            text = text.replace('origin->x = x;', 'extern void UnboundFunction(void); UnboundFunction(); origin->x = x;')
            source.write_text(text)
            with patch.object(f, 'READABLE', root / 'readable'), patch.object(f, 'WORK', root / 'output'):
                with self.assertRaises(subprocess.CalledProcessError):
                    f.compile_functions()

    def fixture(self):
        manifest, components, images = ce_c.workspace_bytes(ce_c.ROOT / 'patches/ghidra/edits.json')
        for name, component in components.items():
            images[name] = bytearray(Path(component['baseline']).read_bytes())
        region = {'C_FunctionCode': dict(component='Select Extension', address=f'{f.CAVE:08X}', bytes=self.payload.hex())}
        return region, components, images

    def test_initial_import_refuses_existing_cave_edits(self):
        region, components, images = self.fixture()
        offset = f.CAVE - int(components['Select Extension']['base'], 16)
        images['Select Extension'][offset] = 99
        with self.assertRaisesRegex(ValueError, 'Conflict'):
            f.merge_regions(region, {}, components, images)

    def test_hamm_xa_binding_requires_exact_entry_and_complete_helper(self):
        _,components,images=self.fixture()
        base=int(components['Main Executable']['base'],16)
        entry=0x80035760-base;helper=0x80038e80-base
        image=images['Main Executable']
        image[entry:entry+16]=bytes.fromhex('c0ffbd272400b1afa0e300082000b0af')
        image[helper:helper+40]=bytes.fromhex('0700801405800e3c442fce8d1e800f3cb8b6ef250200cf15000000001b000424912a010800000000')
        with patch.object(f,'compile_functions',return_value=(self.payload,self.symbols,self.compiler)), \
             patch.object(f,'merge_regions',return_value=[]):
            result,_=f.plan_functions({},components,images)
            self.assertEqual(result['bindings']['Xa_Play']['bytes'],image[entry:entry+16].hex())
            for offset in (entry,entry+8,helper,helper+36):
                image[offset]^=1
                with self.assertRaisesRegex(ValueError,'binding entry changed.*Xa_Play'):
                    f.plan_functions({},components,images)
                image[offset]^=1

    def test_dance_view_xa_binding_pins_entire_route_and_wrapper(self):
        _,components,images=self.fixture()
        base=int(components['Main Executable']['base'],16)
        entry=0x80035760-base;helper=0x80038e80-base
        image=images['Main Executable']
        image[entry:entry+16]=bytes.fromhex('c0ffbd272400b1afa0e300082000b0af')
        code=bytes.fromhex('efff8d300b00a01505800e3c442fce8d1e800f3cb8b6ef250500cf115cfbef250400cf1500000000912a0108212000001b000424912a010800000000e8ffbd271000bfaf0680083ca4e6098504000a2404002a150980083c18a30b910000000019a30ba1f800010c1400a9af1400a98f04000a2403002a150980083cff000b2419a30ba11000bf8f000000000800e0031800bd27')
        image[helper:helper+len(code)]=code
        with patch.object(f,'compile_functions',return_value=(self.payload,self.symbols,self.compiler)), \
             patch.object(f,'merge_regions',return_value=[]):
            f.plan_functions({},components,images)
            for offset in (entry+8,helper,helper+60,helper+len(code)-4):
                image[offset]^=1
                with self.assertRaisesRegex(ValueError,'binding entry changed.*Xa_Play'):
                    f.plan_functions({},components,images)
                image[offset]^=1

    def test_previous_code_conflict_and_shrink_cleanup(self):
        region, components, images = self.fixture()
        offset = f.CAVE - int(components['Select Extension']['base'], 16)
        images['Select Extension'][offset:offset + f.BUDGET] = self.payload
        desired = copy.deepcopy(region)
        desired['C_FunctionCode']['bytes'] = bytes(f.BUDGET).hex()
        changes = f.merge_regions(desired, region, components, images)
        self.assertEqual(changes[0]['old'], self.payload.hex())
        self.assertEqual(changes[0]['new'], bytes(f.BUDGET).hex())
        images['Select Extension'][offset + 30] ^= 1
        with self.assertRaisesRegex(ValueError, 'Conflict'):
            f.merge_regions(region, region, components, images)

    def test_removed_regions_cannot_silently_leave_old_hooks(self):
        region, components, images = self.fixture()
        with self.assertRaisesRegex(ValueError, 'region set changed'):
            f.merge_regions(region, {'removed_hook': {}}, components, images)

    def test_expansion_preserves_preexisting_region_guards(self):
        region, components, images = self.fixture()
        prior = copy.deepcopy(region)
        offset = f.CAVE - int(components['Select Extension']['base'],16)
        images['Select Extension'][offset:offset + f.BUDGET] = self.payload
        region['CharacterCursor_Init'] = dict(component='Character Select',address='80092228',
            bytes=bytes(0x4c).hex())
        changes = f.merge_regions(region, prior, components, images)
        self.assertEqual([c['name'] for c in changes], ['CharacterCursor_Init'])

    def test_unreviewed_grid_changes_cannot_be_adopted(self):
        _, components, images = self.fixture()
        at,size = f.IN_PLACE['IconGrid_Initialize']
        offset = at-int(components['Character Select']['base'],16)
        region={'IconGrid_Initialize':dict(component='Character Select',address=f'{at:08X}',bytes=bytes(size).hex())}
        # Only the documented a2 -> a4 X centering edit may be adopted.
        images['Character Select'][offset+10] ^= 1
        with self.assertRaisesRegex(ValueError,'Conflict'):
            f.merge_regions(region, {}, components, images)

    def test_reviewed_grid_centering_is_adopted_without_resetting_baseline(self):
        _,components,images=self.fixture()
        at,size=f.IN_PLACE['IconGrid_Initialize']
        offset=0x80092620-int(components['Character Select']['base'],16)
        images['Character Select'][offset:offset+4]=bytes.fromhex('a4ff0524')
        region={'IconGrid_Initialize':dict(component='Character Select',address=f'{at:08X}',bytes=bytes(size).hex())}
        changes=f.merge_regions(region,{},components,images)
        self.assertEqual(bytes.fromhex(changes[0]['old'])[0x80092620-at:0x80092624-at],bytes.fromhex('a4ff0524'))

    def test_absolute_binding_cannot_be_moved_to_interior_address(self):
        data=bytearray(self.elf)
        at=struct.unpack_from('<I',data,32)[0]
        count=struct.unpack_from('<H',data,48)[0]
        sections=[struct.unpack_from('<10I',data,at+i*40) for i in range(count)]
        for section in sections:
            if section[1]!=2:continue
            strings=sections[section[6]]
            names=data[strings[4]:strings[4]+strings[5]]
            for offset in range(section[4],section[4]+section[5],16):
                name_at=struct.unpack_from('<I',data,offset)[0]
                if bytes(names[name_at:]).split(b'\0')[0]==b'LoadImage':
                    struct.pack_into('<I',data,offset+4,0x80048238)
                    with self.assertRaisesRegex(ValueError,'Incorrect absolute binding'):
                        f.linked_image(data)
                    return
        self.fail('LoadImage binding not present')

    def test_in_place_function_overflow_fails_link(self):
        # A non-select slot cannot spill: its body must fit or the link fails.
        with tempfile.TemporaryDirectory(dir=f.WORK) as directory:
            slots=dict(f.IN_PLACE)
            slots['Options_TransitionStart']=(0x8009636C,8)
            with patch.object(f,'IN_PLACE',slots), patch.object(f,'WORK',Path(directory)):
                with self.assertRaises(subprocess.CalledProcessError):
                    f.compile_functions()

    def test_select_overflow_spills_behind_an_entry_thunk(self):
        # A select body larger than its slot moves into spare select bytes; its entry holds j body; nop.
        with tempfile.TemporaryDirectory(dir=f.WORK) as directory:
            slots=dict(f.IN_PLACE)
            slots['SelectMusic_Start']=(0x80092928,16)
            with patch.object(f,'IN_PLACE',slots), patch.object(f,'WORK',Path(directory)):
                payload, symbols, compiler = f.compile_functions()
                self.assertIn('SelectMusic_Start', f.SPILLED)
                body = symbols['SelectMusic_Start']['address']
                self.assertNotEqual(body, 0x80092928)
                thunk = bytes.fromhex(compiler['in_place_bytes']['SelectMusic_Start'])[:8]
                self.assertEqual(thunk, struct.pack('<II', 0x08000000 | (body >> 2) & 0x3FFFFFF, 0))
        # A slot too small for the thunk itself is refused before linking.
        with tempfile.TemporaryDirectory(dir=f.WORK) as directory:
            slots=dict(f.IN_PLACE)
            slots['SelectMusic_Start']=(0x80092928,4)
            with patch.object(f,'IN_PLACE',slots), patch.object(f,'WORK',Path(directory)):
                with self.assertRaises(ValueError):
                    f.compile_functions()

    def test_ordinary_call_does_not_bind_analysis_placeholder(self):
        with tempfile.TemporaryDirectory(dir=f.WORK) as directory:
            root=Path(directory)
            shutil.copytree(f.READABLE,root/'readable')
            source=root/'readable/character_select/select_grid.c'
            source.write_text(source.read_text().replace('origin->x = x;',
                'StagePreview_UploadRetailPath((SelectCursor*)0); origin->x = x;'))
            with patch.object(f,'READABLE',root/'readable'),patch.object(f,'WORK',root/'output'):
                with self.assertRaises(subprocess.CalledProcessError):
                    f.compile_functions()


if __name__ == '__main__':
    unittest.main()
