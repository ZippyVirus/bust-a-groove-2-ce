"""Registry and capacity invariants, in the mandatory gate (NEW CE, 2026-11-02, notes/character_capacity/DESIGN.md).

The registry is the source of the build's per-character data, so these check that what the build shipped is what the
registry says, and that nothing reaches past a measured limit. Fixtures are test-only: the gate fails if one is present
in a port build's environment.
"""
import json
import os
import struct
import unittest
from pathlib import Path

import archive_dir as D
import ce_paths
import native_tables as N
import port_registry as P
import relayout
import roster
import stage_ring

ROOT = Path(__file__).resolve().parents[1]
CANDIDATE = ce_paths.CANDIDATE


def at(address):
    return 0x800 + address - 0x80010000


class Limits(unittest.TestCase):
    def test_relink_shift_is_frozen(self):
        self.assertEqual(relayout.SHIFT, 0x14A0)

    def test_data_area_and_freed_ram_fit(self):
        self.assertLessEqual(N.layout(), relayout.SHIFT)
        self.assertLessEqual(N.layout_freed_end(), D.FREED_END)
        code, _ = roster.compile_code()
        self.assertLessEqual(roster.code_start() + len(code), D.FREED_END)

    def test_slots_have_rows_and_roster_ids_cannot_equal_them(self):
        self.assertEqual(N.ID_MAJOR_CAPACITY, roster.SLOT_FIRST + 2)
        self.assertGreater(roster.ROSTER_FIRST, roster.SLOT_FIRST + 1)
        for p in P.NATIVE:
            self.assertLess(p['id'], roster.SLOT_FIRST, p['name'])
        for p in P.ROSTER:
            self.assertGreaterEqual(p['id'], roster.ROSTER_FIRST, p['name'])
            self.assertLess(p['id'], roster.ROSTER_FIRST + roster.RECORD_ROWS, p['name'])

    def test_rows_are_unique_and_inside_the_directory(self):
        seen = {}
        for p in P.characters():
            for key, row in p['rows'].items():
                if row == 212:            # the select variant package, shared by design
                    continue
                if key == 'alt_model' and row == p['rows']['model']:   # Frida: one model for both costumes
                    continue
                self.assertNotIn(row, seen, f"{p['name']} {key} reuses {seen.get(row)}")
                seen[row] = p['name']
                self.assertLess(row, D.FILE_ROWS, f"{p['name']} {key}")
                if p in P.ROSTER:         # only its record has a RAM directory row
                    self.assertGreaterEqual(row, D.RAM_ROWS, f"{p['name']} {key}")
        for row in seen:
            self.assertFalse(roster.RECORD_FIRST_ROW <= row < roster.RECORD_FIRST_ROW + roster.RECORD_ROWS,
                             f'row {row} is a roster record row')

    def test_stage_ring_lists_every_added_stage(self):
        ring = P.STAGE_RING
        self.assertLessEqual(len(ring), stage_ring.MAX_SLOTS)
        for e in P.ADDED_STAGES:
            self.assertIn(e['stage'], ring, e['port'])

    def test_pool_entries_fit(self):
        self.assertLessEqual(len(P.POOL_ENTRIES), roster.POOL_ENTRY_MAX)   # 9 since 2026-11-25 (pool bits 23..31)

    def test_campaign_icon_calls_the_roster_routine(self):
        import campaign_icons
        _, entries = roster.compile_code()
        self.assertEqual(campaign_icons.ROSTER_MAP_ICON, entries["Roster_MapIcon"])

    def test_studio_addresses_of_freed_blocks(self):
        self.assertEqual(relayout.linked(0x8005E9A8), N.reserved('PoolEntries'))
        self.assertEqual(relayout.linked(0x8005EEC0), roster.SELECT_OBJECTS)


class Built(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = (CANDIDATE/'files/SLUS_011.59').read_bytes()
        cls.bin = (CANDIDATE/'files/BUST2.BIN').read_bytes()
        cls.pre = (CANDIDATE/'prelink/SLUS_011.59').read_bytes()

    def test_no_fixture_in_a_port_gate(self):
        if os.environ.get('BAG2CE_PORT_FIXTURE'):
            self.skipTest('fixture build: BUILD.json records it, it is never a port build')
        names = {p['name'] for p in P.characters()}
        self.assertFalse(names & {'Capacity Test'})
        self.assertEqual(P.ROSTER, json.loads(P.PATH.read_text()).get('roster', []))

    def test_directory_fits_its_format(self):
        D.check_limits(self.bin)
        count, rows = D.read_header(self.bin)
        self.assertLessEqual(count, D.FILE_ROWS)
        self.assertGreaterEqual(rows[0][0], D.HEADER_ROOM, 'row 0 is inside the directory')
        for row in range(roster.WINDOW, min(count, D.RAM_ROWS)):
            self.assertEqual(rows[row], (0, 0), f'window row {row} must be empty on disc')

    def test_directory_code_installed(self):
        code = D.compile_code()
        self.assertEqual(self.exe[at(D.OPEN):at(D.OPEN) + len(code['.open'])], code['.open'])
        self.assertEqual(self.exe[at(D.READ):at(D.READ) + len(code['.read'])], code['.read'])
        self.assertEqual(self.exe[at(D.POLL):at(D.POLL) + len(code['.poll'])], code['.poll'])

    def test_image_covers_the_baked_directory_and_startup_clears_after_it(self):
        # 2026-11-27: the RAM directory is baked into the image (tools/archive_dir.py bake), so the clear starts after it
        self.assertEqual(struct.unpack_from('<I', self.exe, 0x1C)[0], D.IMAGE_END - 0x80010000)
        hi, lo = struct.unpack_from('<2I', self.exe, at(D.STARTUP))
        start = ((hi & 0xFFFF) << 16) + ((lo & 0xFFFF) ^ 0x8000) - 0x8000
        self.assertEqual(start & 0xFFFFFFFF, D.DIR_END)

    def test_baked_directory_is_the_files_directory(self):
        data = (ce_paths.CANDIDATE / 'files/BUST2.BIN').read_bytes()
        count, rows = D.read_header(data)
        for i, (offset, size) in enumerate(rows[:D.RAM_ROWS]):
            want = D.ram_entry(offset, size) if size else bytes(4)
            self.assertEqual(self.exe[at(D.DIR_START) + 4 * i:at(D.DIR_START) + 4 * i + 4], want, f'row {i}')

    def test_scene_load_enters_the_bind_step(self):
        _, entries = roster.compile_code()
        word = struct.unpack_from('<I', self.exe, at(roster.SCENE_LOAD))[0]
        # 2026-11-18: Scene_LoadStep enters Song_SceneEntry (tools/soundtrack_pick.py: clears the rolled
        # soundtrack key on a new scene), which continues at Roster_SceneEntry.
        import soundtrack_pick
        regions, syms = soundtrack_pick.compile_code(entries['Roster_SceneEntry'])
        self.assertEqual(word, 0x08000000 | (syms['Song_SceneEntry'] >> 2) & 0x3FFFFFF)
        jump = struct.pack('<I', 0x08000000 | (entries['Roster_SceneEntry'] >> 2) & 0x3FFFFFF)
        entry = at(syms['Song_SceneEntry'])
        # 2026-11-19: 7 instructions (it also hands a VERSUS song choice, Song_Ram[3], to the new scene's roll)
        self.assertIn(jump, self.exe[entry:entry + 28])
        code, _ = roster.compile_code()
        self.assertEqual(self.exe[at(roster.code_start()):at(roster.code_start()) + len(code)], code)

    def test_pool_entries_table(self):
        at_table = at(N.reserved('PoolEntries'))
        table = self.exe[at_table:at_table + 20]
        for k, (obj, route) in enumerate(P.POOL_ENTRIES):
            self.assertEqual((table[k * 2], table[k * 2 + 1]), (obj, route))
        for k in range(len(P.POOL_ENTRIES), 10):
            self.assertEqual((table[k * 2], table[k * 2 + 1]), (0xFF, 0xFF))


if __name__ == '__main__':
    unittest.main()
