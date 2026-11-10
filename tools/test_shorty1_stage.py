"""Static checks of BAG1 Shorty's ported stage package (tools/shorty1_stage.py). No candidate needed.

NEW CE test (2026-11-09, Shorty (1G)). Run from tools/: python -m unittest test_shorty1_stage

Each test guards a pitfall from docs/PORTING_BAG1.md s6 / the Kelly (BAG1) s7 entry: the JP-vs-USA region decision,
full code coverage with the static switch table at the start of her body (Hamm's hype-2 crash class), the field
rewrites equal to an independent CFG scan that also follows argument-borne objects (Kelly's 801E1E78 hang), the
node stride and node type, the node matrix word +0x28 kept (BAG2 Strike's own code), no unmapped exe data, byte
evidence for every exe call, the BAG1 game-flow flags she tests, the thirteen texture records and the private copy
laid out without overlap, the type-2 node expansion, the stage heap contract, the package limit, Gas-O's host
values except the per-frame call, and the relink dry run.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import shorty1_stage as S
import bag1_stage_research as research
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


def NODE_SCALE(K, pc):
    return K.NODE_SCALE_BRANCH <= pc < K.NODE_SCALE_END


class Shorty1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                        # loads at BASE
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.stage = research.Stage('SYOW')

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    def test_research_tool_agrees(self):
        """The generic research tool derives the same entries and range (BAG1 tables 80056D7C[5] / 80058FC4[5])."""
        s = self.stage
        self.assertEqual((s.id, s.draw, s.init, s.code, s.end), (S.BAG1_ID, S.DRAW, S.INIT, S.CODE, S.END_CODE))
        self.assertEqual(tuple(s.table), S.STATIC_TARGETS)
        self.assertEqual(tuple(s.indirect()), S.INDIRECT)

    def test_region_and_chart(self):
        """USA source; JP differs only in the DBI_; one chart for both songs (871 / 7953 / 292)."""
        jk = S.jp_source()
        self.assertEqual([i for i in range(17) if jk[i] != S.source()[i]], [0])
        _, timing = S.chart()
        self.assertEqual(timing[:3], (871, 7953, 292))
        self.assertEqual(sum(n for n, _ in timing[3]), 292)

    def test_full_coverage(self):
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(S.code_pointers(self.orig)[0], ())

    def test_switch_table_kept(self):
        """The static table at the start of her body keeps its words (the body keeps its address)."""
        self.assertEqual(struct.unpack_from('<6I', self.at(S.STATIC_TABLE, 24)), S.STATIC_TARGETS)
        self.assertEqual(word(self.at(S.INDIRECT[0]), 0), 0x00400008)

    def test_fields_match_independent_scan(self):
        """Every stage-object access the scan finds is either rewritten here or a kept element access."""
        rows = research.fieldflow(self.stage, {S.DRAW: {4: 'obj'}})
        rewritten = {pc for pc, _, _, _ in S.FIELDS}
        expect = set()
        for pc, op, imm, tag in rows:
            tag = str(tag)
            if tag in ('obj', 'obj[]'):
                expect.add(pc)                             # +0x0C / +0x14 / +0x18 of the object
            elif tag.startswith('obj+0xc') and op == 'addiu':
                expect.add(pc)                             # node k * 0x100
            elif tag == 'obj+0xc' and imm == 0xF0:
                expect.add(pc)                             # node 0 type
            elif tag.startswith('obj+0xc~'):
                self.assertEqual((op, imm), ('lw', 0x28), hex(pc))   # node matrix word, kept
                self.assertIn(pc, S.NODE_MATRIX_READS)
            elif tag in ('obj+0x14', 'obj+0x18'):
                self.assertLess(imm, 0x20, hex(pc))        # matrix / position elements, same layout
            else:
                self.fail(f'{pc:08X} {op} {imm:#x} {tag}')
        self.assertEqual(rewritten, expect)

    def test_scan_sees_argument_borne_objects(self):
        """The scan reaches Kelly's 801E1E78 node-scale writes (stage object passed from DRAW through her jalr tables
        in a2, BAG1 stride: the hang fixed by kelly1_stage.NODE_SCALE_FIX), so its silence on Shorty's stage means
        something."""
        import kelly1_stage as K
        kelly = research.Stage('KERY', entries=K.STATIC_TARGETS)
        rows = research.fieldflow(kelly, {kelly.draw: {4: 'obj'}})
        found = {pc for pc, op, imm, tag in rows if NODE_SCALE(K, pc) and str(tag) == 'obj'}
        self.assertEqual(found, {0x801E2118, 0x801E2128, 0x801E2138, 0x801E2178, 0x801E2194, 0x801E21A4,
                                 0x801E21C4, 0x801E21D4, 0x801E21E4})

    def test_field_values(self):
        for pc, old, new, why in S.FIELDS:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, new, why)
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, old, why)
        self.assertEqual(sorted(k for _, k in S.NODE_INDEX), [2, 3, 4, 5, 12])

    def test_no_argument_borne_object(self):
        """Every a0..a3 access is on her bss struct (801E5BBC), her records, the OT or the stage object loaded at
        801E3160 (a1); there is no BAG1 node-stride shift (801E3098 `sll 8` is arithmetic: x*3*256 >> 12)."""
        shifts = [pc for pc, t in research.arg_accesses(self.stage) if t.startswith('sll')]
        self.assertEqual(shifts, [0x801E3098])
        self.assertEqual(word(self.orig, 0x801E3160-S.OLD), 0x8E0579D4)    # lw a1, 0x79d4(s0)

    def test_node_matrix_word_is_bag2s(self):
        """BAG2 Strike's native overlay (row 107, +0x1CB0) reads a node's +0x28 and calls 8001EEF8 then 80046AEC,
        the pattern her stage has with 8001DED8 / 8004BF7C: the word and the two mappings are BAG2's."""
        retail = f.kids(f.BAG2_BIN.read_bytes())
        dbi = next(c for c in f.kids(retail[107]) if c[:4] == b'DBI_')[12:]
        self.assertEqual(struct.unpack_from('<5I', dbi, 0x1CB0),
                         (0x8E050028, 0x0C007BBE, 0x02002021, 0x8E050028, 0x0C011ABB))
        self.assertEqual((S.CALLS[0x8001DED8], S.CALLS[0x8004BF7C]), (0x8001EEF8, 0x80046AEC))

    def test_exe_calls_have_evidence(self):
        """Exact or masked byte twins for every mapped call (8004B4AC is 800460DC, not the funcmap's 8004619C)."""
        used = self.report['stage_call_map']
        for old, new in used.items():
            old, new = int(old, 16), int(new, 16)
            if old in dict(S.COPIES):
                self.assertEqual(new, S.PRIVATE)
                continue
            if old in (0x8001DED8, 0x8002A2B8, 0x8002ACA0):
                continue                                   # shared table, runtime-tested on Frida/Kelly/Heat
            _, exact, masked = research.twins(old)
            self.assertTrue(new in exact or new in masked, f'{old:08X} -> {new:08X}')
        self.assertIn(0x800460DC, research.twins(0x8004B4AC)[1])

    def test_globals_mapped(self):
        m = self.report['stage_mapped']
        self.assertEqual(m['80068704'], f'{S.FLAGS:08X}')
        self.assertEqual((m['80068714'], m['800979D0']), (f'{S.HYPE:08X}', f'{S.HYPE_PREV:08X}'))
        self.assertEqual(m['800585A4'], f'{S.TEX:08X}')
        self.assertEqual(self.report['stage_unmapped'], [])

    def test_flag_bits(self):
        self.assertEqual({m for _, m in S.flag_tests(self.orig)}, set(S.FLAG_BITS))
        draw = self.full[0x500:0x700]
        self.assertIn(struct.pack('<I', 0x3C0D8006), draw)                  # lui t5, 0x8006 (beat index)

    def test_texture_records_and_private_layout(self):
        recs = self.full[S.TEX-S.BASE:S.TEX-S.BASE+(S.TEX_COUNT+1)*48]
        self.assertEqual([word(recs, 48*i) for i in range(S.TEX_COUNT+1)], [0x80010D54]*13+[0x80010D50])
        self.assertLessEqual(S.TEX+(S.TEX_COUNT+1)*48, S.PRIVATE)
        self.assertLessEqual(int(self.report['private_end'], 16), S.OLD)
        self.assertEqual(self.kids[2:15], S.source()[2:15])

    def test_stage_heap(self):
        """INIT takes 0x7D00 B of the stage heap, as Heat (BAG1)'s runtime-tested INIT."""
        self.assertEqual(word(self.orig, 0x801E39A0-S.OLD), 0x24A27D00)

    def test_model(self):
        model = self.kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')
        self.assertEqual(nodes[0].get('type'), 1)
        self.assertGreater(len(nodes), 12)

    def test_package_limit_and_slots(self):
        self.assertLessEqual(S.BASE+len(self.full), S.PACKAGE_LIMIT)
        self.assertEqual(S.gaso_comparison(), [12])
        self.assertEqual(self.slots[0x80055F64], S.TEX)
        # the lamp/lottery bonus callback of every ported stage (tools/stage_bonus_bridge.py), in the zero padding
        # before her body; the post-draw slot stays the empty stub
        import stage_bonus_bridge
        at = lambda a, n: bytes(self.full[a - S.BASE:a - S.BASE + n])
        self.assertEqual(self.slots[0x80052F10], stage_bonus_bridge.ADDRESS)
        self.assertEqual(at(stage_bonus_bridge.ADDRESS, len(stage_bonus_bridge.CODE)), stage_bonus_bridge.CODE)
        self.assertEqual(at(self.slots[0x80052F78], 8), struct.pack('<II', 0x03E00008, 0))

    def test_relink_dry_run(self):
        """The global-data relink finds no unexplained use in her stage body (Kelly's body: none either)."""
        import relayout as R
        import roster_scope as rs
        exe = next(m for m in rs.modules() if m[0] == 'Main Executable')
        prog = R.Program([exe, ('Shorty (BAG1) - Stage', S.BASE, self.full)], fixes=False)
        flagged = [fl for fl in R.all_flows(prog) if fl.m == 1 and fl.flags]
        self.assertEqual(flagged, [])


if __name__ == '__main__':
    unittest.main()
