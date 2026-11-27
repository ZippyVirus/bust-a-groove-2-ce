"""tools/vs_presentation.py: the VS screen route per character, run as MIPS (NEW CE test, 2026-11-17).

The Studio helper (as built into a candidate before this change, or the retail-relinked Studio words) and the
rewrite are executed side by side in unicorn for every packed pair, game type and slot byte."""
import os
import struct
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'BAG2_build/generated/controller_remapping/test_deps'))
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
import unicorn.mips_const as r
import port_registry
import roster_template_branches as TB
import vs_presentation as VS

RET = 0x80010000


def studio_exe():
    """A final executable whose helper is still the Studio version: the shipped candidate's, with the rewrite
    undone if the candidate already carries it."""
    import ce_paths
    exe = bytearray((ce_paths.CANDIDATE / 'files/SLUS_011.59').read_bytes())
    if TB._words(exe, VS.HELPER, 1)[0] == TB._j(VS.ROUTINE):
        raise unittest.SkipTest('the candidate already carries the rewrite; run against a pre-2026-11-17 image')
    return exe


class VsPresentation(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.old = studio_exe()
        cls.new = bytearray(cls.old)
        VS.install(cls.new, port_registry.NATIVE)
        old = TB._words(cls.old, VS.HELPER, 6)
        cls.game_type, cls.packed = VS._addr(old[0], old[1]), VS._addr(old[4], old[5])

    def run_helper(self, exe, game_type, p1, p2, slots=None):
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        u.mem_write(0x10000, bytes(exe[0x800:]))
        if slots is not None:
            u.mem_write((VS.TABLE + 6) & 0x1FFFFFFF, bytes(slots))
        u.mem_write(self.game_type & 0x1FFFFFFF, struct.pack('<h', game_type))
        u.mem_write(self.packed & 0x1FFFFFFF, bytes((p1, p2)))
        u.reg_write(r.UC_MIPS_REG_RA, RET)
        u.reg_write(r.UC_MIPS_REG_SP, 0x801FF000)
        u.emu_start(VS.HELPER, RET, count=500)
        self.assertEqual(u.reg_read(r.UC_MIPS_REG_PC), RET)
        v0, v1 = u.reg_read(r.UC_MIPS_REG_V0), u.reg_read(r.UC_MIPS_REG_V1)
        self.assertEqual(v0, v1, 'v1 = v0, as the Studio helper')
        return v0

    def test_routine_fits_the_freed_words_and_table_is_initialised(self):
        self.assertLessEqual(VS.ROUTINE + 4 * len(VS.routine(self.game_type, self.packed)), TB.FREED[1])
        self.assertGreaterEqual(VS.ROUTINE, TB.BRANCH + TB.BRANCH_SIZE)
        table = bytes(self.new[TB._off(VS.TABLE):TB._off(VS.TABLE) + VS.SIZE])
        self.assertEqual(table, bytes((1, 1, 1, 1, 0, 0, 1, 1)))   # 19, 20, Pinky, Gas-O, Heat/Strike (BAG1), slots

    def test_native_and_costume_ports_keep_the_old_route(self):
        """Every pair without ids 23..26 takes exactly the Studio helper's route, in every game type."""
        ids = list(range(0, 23)) + [0x40, 0x60, 0x80, 0xA0, 0x20, 0x31, 0x2B]
        for game_type in (0, 1, 2, 3, 4, 5):
            for p1 in ids:
                for p2 in (0, 0x40, 0x80, 21, 22, 11, 0x2B):
                    want = self.run_helper(self.old, game_type, p1, p2)
                    self.assertEqual(self.run_helper(self.new, game_type, p1, p2), want, (game_type, p1, p2))

    def test_first_groove_ids_take_the_us_screen(self):
        for p in (23, 24, 0x20 | 23, 0x20 | 24):
            self.assertEqual(self.run_helper(self.old, 2, p, 0), 1)       # before: name-only
            self.assertEqual(self.run_helper(self.new, 2, p, 0), 2)
            self.assertEqual(self.run_helper(self.new, 2, 4, p), 2)
            self.assertEqual(self.run_helper(self.new, 2, p, 0x80), 1)    # with Hamm on the other side: name-only

    def test_slots_follow_their_record(self):
        for slot in (25, 26):
            for value, want in ((0, 2), (1, 1)):
                bytes_ = [1, 1]
                bytes_[slot - 25] = value
                self.assertEqual(self.run_helper(self.new, 2, slot if slot == 25 else 3, 26 if slot == 26 else 7,
                                                 bytes_), want, (slot, value))

    def test_registry_marks_exactly_the_first_groove_characters(self):
        marked = {c['name'] for c in port_registry.NATIVE + port_registry.ROSTER if VS.slot_value(c) == 0}
        self.assertEqual(marked, {'Heat (BAG1)', 'Strike (BAG1)', 'Kelly (BAG1)', 'Shorty (BAG1)', 'Hiro (BAG1)',
                                  'Kitty-N (BAG1)', 'Capoeira (BAG1)', 'Robo-Z (BAG1)', 'Columbo (BAG1)'})
        bdog = next(c for c in port_registry.ROSTER if c['name'] == 'Burger Dog')
        self.assertEqual(VS.slot_value(bdog), 1)


if __name__ == '__main__':
    unittest.main()
