"""Compiler round trips and guarded C/Ghidra merge tests. No emulator writes."""
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

import ce_c


class CTableTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.original, cls.compiler = ce_c.compile_tables()

    def test_integer_layout_matches_current_reviewed_import(self):
        reference = json.loads(ce_c.REFERENCE.read_text())['tables']
        # The initial snapshot stays frozen. Reviewed C table changes are
        # recorded by the guarded Studio import, not written over that snapshot.
        if ce_c.APPLIED.exists():
            reference = json.loads(ce_c.APPLIED.read_text())['tables']
        for name, data in self.original.items():
            self.assertEqual(data.hex(), reference[name], name)

    def test_invalid_grid_is_rejected(self):
        tables = dict(self.original)
        table = bytearray(tables['Select_Grid_ObjectIDs'])
        table[0:2] = table[2:4]
        tables['Select_Grid_ObjectIDs'] = bytes(table)
        with self.assertRaisesRegex(ValueError, 'exactly once'):
            ce_c.validate_values(tables)

    def test_invalid_atlas_rectangle_is_rejected(self):
        tables = dict(self.original)
        tables['Select_Icon_UV'] = b'\xff' + tables['Select_Icon_UV'][1:]
        with self.assertRaisesRegex(ValueError, 'atlas'):
            ce_c.validate_values(tables)

    def test_fourth_label_sheet_is_reserved_for_supplied_hamm(self):
        tables=dict(self.original)
        ce_c.validate_values(tables)
        for offset,value in ((18*8+4,3),(19*8+2,175),(19*8+4,4)):
            labels=bytearray(self.original['Select_NameLabels'])
            labels[offset]=value
            tables['Select_NameLabels']=bytes(labels)
            with self.assertRaisesRegex(ValueError,'Name label sheet'):
                ce_c.validate_values(tables)

    def compile_modified(self, suffix='', swap=False):
        with tempfile.TemporaryDirectory(dir=ce_c.WORK) as directory:
            root = Path(directory)
            source_dir = root / 'select_extension'
            source_dir.mkdir()
            source = source_dir / ce_c.SOURCE.name
            text = ce_c.SOURCE.read_text(encoding='utf-8')
            if swap:
                text = text.replace('12 /*[11]', '13 /*[11]').replace('13 /*[13]', '12 /*[13]')
            source.write_text(text + suffix, encoding='utf-8')
            (root / 'bag2_select_types.h').write_bytes(ce_c.HEADER.read_bytes())
            with patch.object(ce_c, 'SOURCE', source), patch.object(ce_c, 'WORK', root / 'output'):
                return ce_c.compile_tables()[0]

    def test_actual_c_swap_changes_only_two_grid_halfwords(self):
        tables = self.compile_modified(swap=True)
        for name, data in self.original.items():
            if name != 'Select_Grid_ObjectIDs':
                self.assertEqual(data, tables[name], name)
        expected = bytearray(self.original['Select_Grid_ObjectIDs'])
        struct.pack_into('<h', expected, 20, 13)
        struct.pack_into('<h', expected, 24, 12)
        self.assertEqual(tables['Select_Grid_ObjectIDs'], expected)

    def test_function_machine_code_is_never_imported(self):
        with self.assertRaisesRegex(ValueError, 'Function code'):
            self.compile_modified('\nint accidental_function(void) { return 42; }\n')

    def test_unmapped_symbol_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Unmapped C symbol'):
            self.compile_modified('\nint unexpected_table = 42;\n')

    def test_pointer_relocation_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Relocations'):
            self.compile_modified('\nshort *unexpected_pointer = &Select_Grid_ObjectIDs[0][0];\n')

    def test_malformed_object_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'ELF32'):
            ce_c.extract_tables(b'not an object')

    def planning_fixture(self, changed_c, changed_ghidra=False, previously_applied=False):
        manifest, components, images = ce_c.workspace_bytes(ce_c.ROOT / 'patches/ghidra/edits.json')
        # Unit fixtures must not depend on an in-progress live Ghidra import.
        for table_name, component_name, address, size in ce_c.TABLES:
            offset = address - int(components[component_name]['base'], 16)
            images[component_name][offset:offset + size] = self.original[table_name]
        tables = dict(self.original)
        name = 'Select_Grid_ObjectIDs'
        swap = bytearray(tables[name])
        a,b=struct.unpack_from('<h',swap,20)[0],struct.unpack_from('<h',swap,24)[0]
        struct.pack_into('<h', swap, 20, b)
        struct.pack_into('<h', swap, 24, a)
        swap = bytes(swap)
        if changed_c:
            tables[name] = swap
        component = components['Select Extension']
        start = 0x800A2800 - int(component['base'], 16)
        if changed_ghidra:
            # A different valid Ghidra-only swap: first two cells.
            images['Select Extension'][start:start + 4] = b'\x03\x00\x01\x00'
        if previously_applied:
            images['Select Extension'][start:start + 56] = swap
        with tempfile.TemporaryDirectory(dir=ce_c.WORK) as directory:
            root = Path(directory)
            applied = root / 'applied.json'
            receipt = dict(schema=1,tables={k:v.hex() for k,v in self.original.items()})
            if previously_applied:
                receipt['tables'][name] = swap.hex()
            applied.write_text(json.dumps(receipt))
            with patch.object(ce_c, 'APPLIED', applied), patch.object(ce_c, 'PLAN', root / 'plan.json'), \
                    patch.object(ce_c, 'compile_tables', return_value=(tables, self.compiler)), \
                    patch('ce_c_functions.plan_functions', return_value=({'symbols': {}}, [])), \
                    patch.object(ce_c, 'workspace_bytes', return_value=(manifest, components, images)):
                return ce_c.plan_import(root / 'unused.json')

    def test_changed_c_produces_guarded_import(self):
        plan = self.planning_fixture(changed_c=True)
        self.assertEqual(len(plan['changes']), 1)
        self.assertEqual(plan['changes'][0]['address'], '800A2800')
        self.assertEqual(plan['changes'][0]['old'], self.original['Select_Grid_ObjectIDs'].hex())

    def test_unchanged_c_preserves_ghidra_only_edits(self):
        plan = self.planning_fixture(changed_c=False, changed_ghidra=True)
        self.assertEqual(plan['changes'], [])

    def test_both_changed_conflict_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'changed in both C and Ghidra'):
            self.planning_fixture(changed_c=True, changed_ghidra=True)

    def test_reverting_c_restores_original_table(self):
        plan = self.planning_fixture(changed_c=False, previously_applied=True)
        self.assertEqual(len(plan['changes']), 1)
        self.assertEqual(plan['changes'][0]['new'], self.original['Select_Grid_ObjectIDs'].hex())


if __name__ == '__main__':
    unittest.main()
