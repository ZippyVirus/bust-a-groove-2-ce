"""g_EndPoseCount covers every character id; ports win with their BAG1 victories (NEW CE gate test, 2026-11-24/25).

Match_UpdateFrame D6e (Game Flow 8009BD30, Mode 1 8008F998) picks an end-of-section pose as clip 0x65 + rand() % count[id]
from the retail byte table 80052B48 (18 rows, then two zero pad bytes and the old WinPoseCount slot). The capacity
relayout had not moved it: id 19 (Frida) read the pad byte 0, divided by zero (break at 8009BD60, cause 9) and the game
hung at the end of a VERSUS song (notes/bag1_p2_voices_20261124/HANDOFF.md); ids 20..26 read stale WinPoseCount bytes.
native_tables now grows it in place to ID_MAJOR_CAPACITY rows (over the pad and WinPoseCount's vacated slot), new
ids copying their template's count.
"""
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_paths
import build_frida_model as f
import native_tables as N

OLD = 0x80052B48


def at(address):
    return 0x800 + address - 0x80010000


class EndPoseCountTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        cls.retail = f.BAG2_EXE.read_bytes()
        N.layout()
        cls.table = next(t for t in N.TABLES if t.name == 'EndPoseCount')

    def test_every_id_has_its_templates_count(self):
        t = self.table
        rows = self.exe[at(t.new):at(t.new) + N.ID_MAJOR_CAPACITY]
        retail = self.retail[at(OLD):at(OLD) + 18]
        self.assertEqual(rows[:18], retail)
        for i in range(18, N.ID_MAJOR_CAPACITY):
            self.assertEqual(rows[i], retail[N.TEMPLATES.get(i, 0)], i)
        self.assertNotIn(0, rows)

    def test_ports_win_poses_are_their_bag1_victories(self):
        """Win pose = logical 140 + rand() % WinPoseCount[id] -> physical 94.. (MatchEnd_DecideWinner). Every port has
        exactly its BAG1 victories there (bag1_animation_policy.WIN_SLOTS); BAG2 Hiro's count 4 had made Hiro (1G) reach
        physical 97, BAG1 clip 0 (his basic step), one win in four (user 2026-11-25)."""
        import bag1_animation_policy as B
        import port_registry as P
        import roster
        archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        t = next(t for t in N.TABLES if t.name == 'WinPoseCount')
        bad = []
        for p in P.characters():
            for side in range(2):
                if p['id'] >= roster.ROSTER_FIRST:
                    n = roster.bound_bytes(archive, p['id'], side, t.new + roster.SLOT_FIRST + side, 1)[0]
                else:
                    n = self.exe[at(t.new) + p['id']]
                if n != B.WIN_POSES:
                    bad.append((p['name'], side, n))
        self.assertEqual(bad, [])
        self.assertEqual(B.WIN_SLOTS, (94, 95, 96))

    def test_table_stays_in_place(self):
        """Its readers keep 80052B48 (in-place growth), so no reader can be left on a stale copy."""
        self.assertEqual(self.table.new, OLD)


if __name__ == '__main__':
    unittest.main()
