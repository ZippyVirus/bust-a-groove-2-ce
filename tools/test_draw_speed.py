"""The stage draw speed-ups are installed exactly as their generators produce them (2026-11-15).

tools/test_mesh_draw_skip.py executes the generated code; this file ties the shipped bytes to that code:
  - Studio (this checkout's patches/ghidra/edits.json over the component baselines) holds tools/mesh_draw_skip.py's
    output, its four small edits and every GTE wait edit of tools/gte_waits.py: draw_speed_studio.plan() is empty;
  - the wait-loop list covers every such loop of the retail executable and of both stage overlays, and each edit only
    changes the loop count to 0;
  - the built executable (ce_paths.CANDIDATE) has the same code with the ordering-table pointer relinked, the padding
    that tools/added_stages.py owns is not touched, and the added-stage code is where it was.
"""
import struct
import unittest
from pathlib import Path

import ce_paths
import gte_waits as W
import stage_speed as SS
import mesh_draw_skip as M

RETAIL = M.EXE.read_bytes()


class DrawSpeed(unittest.TestCase):
    def test_wait_list_is_complete_and_minimal(self):
        exe = RETAIL[0x800:]
        W.check(exe, 0x80010000, W.EXECUTABLE)
        self.assertEqual(sorted(W.all_loops(exe, 0x80010000)), sorted(a for a, n, why in W.EXECUTABLE))
        for address, old, new, why in W.edits(W.EXECUTABLE + W.COMET_STAGE + W.SHORTY_STAGE):
            self.assertEqual(old[1:], new[1:])                    # only the count byte changes
            self.assertEqual((new[0], old[3], old[2]), (0, 0x24, 0x01), why)

    def test_studio_holds_the_generated_code(self):
        import draw_speed_studio as D
        if not D.g.MANIFEST.exists():
            self.skipTest('no Studio manifest in this checkout (BAG2_build/generated/ghidra/workspace.json)')
        plan = D.plan()
        self.assertEqual(plan.changes, {}, 'run tools/draw_speed_studio.py --apply (or --offline) and export')
        for name, (entry, sites) in W.OVERLAYS.items():
            base, body = plan.data[name]
            self.assertEqual(base, W.STAGE_BASE)
            self.assertEqual(sorted(a for a, n, why in sites),
                             sorted(a for a in W.all_loops(bytes(body), base)), name)   # shape intact, all listed

    def test_built_executable_has_the_relinked_code(self):
        path = ce_paths.CANDIDATE / 'files/SLUS_011.59'
        if not path.exists():
            self.skipTest(f'{path} not built')
        exe = path.read_bytes()
        at = lambda a, n: exe[a - 0x80010000 + 0x800:][:n]
        word = struct.unpack('<I', at(0x80029E6C, 4))[0]            # Stage_DrawNode: lw v0, ot(s0)
        self.assertEqual(word >> 16, 0x8E02)
        ot = (word & 0xFFFF) - 0x10000 if word & 0x8000 else word & 0xFFFF
        built = M.build(RETAIL, ot)
        cut = lambda lo, hi: built[lo - M.COPY_START:hi - M.COPY_START]
        self.assertEqual(at(M.COPY_START, M.COPY_LIMIT - M.COPY_START), cut(M.COPY_START, M.COPY_LIMIT))
        self.assertEqual(at(M.START, M.FREE_TAIL - M.START), cut(M.START, M.FREE_TAIL))   # then shorty_tunnel_clip's fan
        self.assertFalse(any(cut(M.COPY_LIMIT, M.START)))           # the generator leaves added_stages' room alone
        for address, old, new in M.edits(RETAIL):
            self.assertEqual(at(address, len(new)), new, hex(address))
        for address, old, new, why in W.edits(W.EXECUTABLE):
            if not SS.covers(SS.MAIN, address):         # else superseded by a tools/stage_speed.py routine
                self.assertEqual(at(address, 4), new, why)


if __name__ == '__main__':
    unittest.main()
