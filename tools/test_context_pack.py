"""Check context packs against facts verified in Ghidra on 2026-10-22 (counter-2 timer, DFS_ helpers)."""
import tempfile
import unittest
from pathlib import Path

import context_pack as cp


@unittest.skipUnless(cp.EXE.exists(), "extracted/USA/SLUS_011.59 is needed")
class ContextPackTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.prog = cp.Program(cp.Exe(cp.EXE))

    def test_timer_get32(self):
        md, row = cp.build_pack(self.prog, 0x800227EC)
        self.assertEqual((row["instructions"], row["call_sites"], row["exact_boundary"]), (12, 7, True))
        self.assertIn("- Game_Main (0x8001E840):", md)
        self.assertIn("(0x8001ED54): 8001ED5C", md)  # caller reached only through a pointer
        self.assertIn("jal     0x8004b828  ; -> GetRCnt", md)
        self.assertIn("; = 0x8005FD30 g_TimerHigh", md)
        self.assertIn("also used by Timer_Reset, FUN_8002281C", md)  # handler outside every jal target

    def test_leaf(self):
        md, row = cp.build_pack(self.prog, 0x8001F8CC)
        self.assertEqual((row["name"], row["callees"], row["globals"]), ("Archive_GetChild", 0, 0))
        self.assertIn("- none (leaf)", md)

    def test_work_order(self):
        rows = [{"address": "0x1", "library": False, "named": True, "call_sites": 9},
                {"address": "0x2", "library": True, "named": False, "call_sites": 99},
                {"address": "0x3", "library": False, "named": False, "call_sites": 2},
                {"address": "0x4", "library": False, "named": False, "call_sites": 5}]
        self.assertEqual([r["address"] for r in cp.work_order(rows)], ["0x4", "0x3", "0x1", "0x2"])

    def test_writes_requested_packs_only(self):
        with tempfile.TemporaryDirectory() as d:
            cp.main(["0x800227EC", "--out", d])
            self.assertEqual(sorted(p.name for p in Path(d).iterdir()), ["800227EC.md"])


if __name__ == "__main__":
    unittest.main()
