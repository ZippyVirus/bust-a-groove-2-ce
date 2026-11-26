"""Static checks of BAG1 Hiro's ported stage package (tools/hiro1_stage.py). No candidate needed.

NEW CE test (2026-11-13, Hiro (1G)). Run from tools/: python -m unittest test_hiro1_stage

Each test guards a pitfall from docs/PORTING_BAG1.md s6 / s7: the JP-vs-USA region decision, full code coverage with
no indirect jump (Hamm's hype-2 crash class), the field rewrites equal to an independent CFG scan (stage object,
node 1's point list, the stage light/colour block, every character field), the BAG2-id emblem lookup, no node-stride
shift on an argument-borne object (Kelly's 801E1E78 hang), no unmapped exe data, byte evidence for every exe call,
no BAG1 game-flow flags, the five texture records and the private layout without overlap, the type-2 node expansion,
the stage heap contract, the package limit, Gas-O's host values except the per-frame call, and the relink dry run.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hiro1_stage as S
import bag1_stage_research as research
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT/'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT/'extracted/BAG1_USA/SCUS_942.63'


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


def exe_word(path, a):
    return struct.unpack_from('<I', path.read_bytes(), a-0x80010000+0x800)[0]


class Hiro1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                        # loads at BASE
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.stage = research.Stage('HIRO', code=S.CODE)

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    def test_research_tool_agrees(self):
        """The generic research tool derives the same entries and range (BAG1 tables 80056D7C[8] / 80058FC4[8])."""
        s = self.stage
        self.assertEqual((s.id, s.draw, s.init, s.end), (S.BAG1_ID, S.DRAW, S.INIT, S.END_CODE))
        self.assertEqual(s.indirect(), [])
        # the tool's default start (801E17B4) is the data head his draw copies: only DRAW/INIT-reached code counts
        self.assertEqual(research.Stage('HIRO').code, S.DATA_HEAD[0])

    def test_region_and_chart(self):
        """USA source; JP differs in the DBI_ and the floor logo (child 4) only; one chart for both regions."""
        jk = S.jp_source()
        self.assertEqual([i for i in range(9) if jk[i] != S.source()[i]], [0, 4])
        _, timing = S.chart()
        self.assertEqual(timing[:3], S.CHART_TIMING)
        self.assertEqual(sum(n for n, _ in timing[3]), 244)

    def test_full_coverage(self):
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(S.code_pointers(self.orig)[0], ())
        self.assertEqual(S.indirect_jumps(self.orig), [])

    def test_fields_match_independent_scan(self):
        """Every stage-object / character access the scan finds is rewritten here or is a kept element access."""
        rows = research.fieldflow(self.stage, {S.DRAW: {4: 'obj'}})
        rewritten = {pc for pc, _, _, _ in S.FIELDS}
        expect = set()
        for pc, op, imm, tag in rows:
            tag = str(tag)
            if tag in ('obj', 'char'):
                expect.add(pc)
            elif tag == 'obj+0xc':
                self.assertEqual((op, imm), ('lw', 0x1DC), hex(pc))     # node 1 mesh pointer
                expect.add(pc)
            elif tag == 'obj+0xc+0x1dc':
                self.assertEqual((op, imm), ('lw', 4), hex(pc))         # the mesh's point pointer, same layout
            elif tag == 'obj+0xc+0x1dc+0x4[]':
                self.assertIn(imm, (0, 2, 4, 0x80, 0x82, 0x84), hex(pc))  # points 0..15 and 16..19 x/y/z
            elif tag == 'obj+0x14':
                self.assertLess(imm, 0x12, hex(pc))                     # MATRIX elements of object 0
            elif tag == 'ctab':
                self.assertIn(imm, (0, 4, 8, 12), hex(pc))              # the four actor slots (80060E30)
            else:
                self.fail(f'{pc:08X} {op} {imm:#x} {tag}')
        self.assertEqual(rewritten-set(S.CHAR_ID), expect-set(S.CHAR_ID))
        self.assertTrue(set(S.CHAR_ID) <= expect)

    def test_field_values(self):
        for pc, old, new, why in S.FIELDS:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, new, why)
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, old, why)
        self.assertEqual(len(S.FIELDS), 2+2+1+8+8+3+2+3+32+2)

    def test_stage_light_block_is_0x3c_higher_in_bag2(self):
        """BAG1 copies its default light / colour matrices to stage object +0x20 / +0x40 (8003A6B0.., 8003A6FC..);
        BAG2 copies its own to +0x7C / +0x5C (800328E0.., 80032940..) and reads +0x9C back colour (8002F21C)."""
        b1 = lambda a: exe_word(BAG1_EXE, a)
        b2 = lambda a: exe_word(BAG2_EXE, a)
        self.assertEqual((b1(0x8003A6B0), b1(0x8003A6FC)), (0xAC680040, 0xAC680020))   # sw t0, 0x40/0x20(v1)
        self.assertEqual((b2(0x800328E0), b2(0x80032940)), (0xACA2007C, 0xACA3005C))   # sw v0, 0x7c(a1) / v1, 0x5c
        self.assertEqual((b1(0x80037A18), b2(0x8002F238)), (0x24840040, 0x2484007C))   # addiu a0, a0, 0x40 / 0x7c
        self.assertEqual((b1(0x80037C48), b2(0x8002F46C)), (0x24C20020, 0x24C2005C))   # light pointer +0x20 / +0x5c

    def test_character_light_matrix_offsets(self):
        """BAG1 char +0x4400 / BAG2 char +0x155C is the light matrix both draws take (80031084 / 8002BFC0), and BAG2
        writes the defaults (80032AC0, Scene_LoadStep 80034310) before the stage INIT (800329B4, 800344AC)."""
        self.assertEqual(exe_word(BAG1_EXE, 0x80031084), 0x26634400)       # addiu v1, s3, 0x4400
        self.assertEqual(exe_word(BAG2_EXE, 0x8002BFC0), 0x2643155C)       # addiu v1, s2, 0x155c
        self.assertEqual(exe_word(BAG2_EXE, 0x80034310), 0x0C00CAB0)       # jal 80032AC0
        self.assertEqual(exe_word(BAG2_EXE, 0x800344AC), 0x0C00CA6D)       # jal 800329B4

    def test_frame_globals(self):
        """BAG1's main-loop frame counter / parity and BAG2's: the same increment and toggle."""
        m = self.report['stage_mapped']
        self.assertEqual((m['800673A0'], m['800674A8']), ('8005E6C4', '8005E7C8'))
        self.assertEqual(exe_word(BAG1_EXE, 0x8001DA90), 0x8CE373A0)       # lw v1, 0x73a0(a3); +1 at 8001DA98
        self.assertEqual(exe_word(BAG2_EXE, 0x8001EA54), 0x8CC3E6C4)       # lw v1, -0x193c(a2); +1 at 8001EA60
        self.assertEqual(exe_word(BAG2_EXE, 0x8001E964), 0xAE62E7C8)       # sw v0, -0x1838(s3): g_FrameParity

    def test_emblem_lookup(self):
        """Case 3 of the floor machine reads the BAG2 id (+4) and the 256-entry table in the private gap."""
        table = int(self.report['emblems']['table'], 16)
        hi, lo = (word(self.at(pc), 0) & 0xFFFF for pc in S.EMBLEM_SITE)
        self.assertEqual((hi << 16) + (lo - 0x10000 if lo & 0x8000 else lo), table)
        self.assertEqual(word(self.orig, S.EMBLEM_SITE[0]-S.OLD), 0x3C02801E)
        got = self.at(table, 256)
        self.assertEqual(got, S.emblems())
        self.assertTrue(all(v < 12 for v in got))
        self.assertEqual((got[8], got[0], got[25], got[26]), (6, 0, 6, 6))
        self.assertLessEqual(table+256, int(self.report['camera_base'], 16))
        self.assertGreaterEqual(table, S.PRIVATE+S.SPRITE1[1])

    def test_no_argument_borne_object(self):
        """No BAG1 node-stride shift on an argument (Kelly's hang): every `sll 8` is arithmetic (colour bytes << 8,
        a random bit << 8, a sin-table index)."""
        shifts = [pc for pc, t in research.arg_accesses(self.stage) if t.startswith('sll')]
        self.assertEqual(shifts, [0x801E1DBC, 0x801E1DC0, 0x801E1DC4, 0x801E24BC, 0x801E33C0])
        self.assertEqual(word(self.orig, 0x801E33C4-S.OLD), 0x30630FFF)     # andi v1, v1, 0xfff

    def test_exe_calls_have_evidence(self):
        used = self.report['stage_call_map']
        for old, new in used.items():
            old, new = int(old, 16), int(new, 16)
            if old in dict(S.COPIES):
                self.assertEqual(new, S.PRIVATE)
                continue
            if old in (0x8001DED8, 0x8001E1A4):
                continue                                   # opcode-level twins, runtime-tested on Frida / Heat (BAG1)
            _, exact, masked = research.twins(old)
            self.assertTrue(new in exact or new in masked, f'{old:08X} -> {new:08X}')
        for old, new in S.EXTRA_CALLS.items():
            self.assertEqual(research.twins(old)[1], [new], hex(old))

    def test_globals_mapped(self):
        m = self.report['stage_mapped']
        self.assertEqual((m['80068714'], m['800979D0']), (f'{S.HYPE:08X}', f'{S.HYPE_PREV:08X}'))
        self.assertEqual(m['80058AB4'], f'{S.TEX:08X}')
        self.assertEqual(self.report['stage_unmapped'], [])
        self.assertEqual(S.flag_tests(self.orig), [])

    def test_no_unrelocated_lo_half(self):
        """No load/store/addiu in his code still carries the lo half of a BAG1 address the relocation mapped (the stage
        22 freeze, 2026-11-13: 0x6D48(t8) with t8 spilled to the stack kept BAG1's packet pointer at six sites)."""
        los = {int(k, 16) & 0xFFFF: int(k, 16) for k in self.report['stage_mapped']}
        left = []
        for pc in range(S.CODE, S.END_CODE, 4):
            w, o = word(self.at(pc), 0), word(self.orig, pc-S.OLD)
            if w >> 26 in (9, 32, 33, 35, 36, 37, 40, 41, 43) and w == o and w & 0xFFFF in los and (w >> 21) & 31 != 29:
                left.append(hex(pc))
        self.assertEqual(left, [])
        for pc in S.SPILLED_LO:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, 0x2E10, hex(pc))       # BAG2 packet pointer 80052E10
        self.assertEqual(word(self.at(S.SPILLED_HI[0]), 0), S.SPILLED_HI[1])      # lui t8, 0x8005 kept

    def test_tv_samples_only_visible_rows(self):
        """The frame-buffer TV never samples rows 240..255 (2026-11-25: the song-title text stored there showed as a
        stripe along the bottom of the TV until floor mode 0 first set its rectangle; STAGE.md s9)."""
        u, v, w, h = struct.unpack('<4H', self.at(S.TV_RECT, 8))
        self.assertEqual((u, v, w, h), S.TV_RECT_PRESET)
        self.assertEqual(self.orig[S.TV_RECT-S.OLD:S.TV_RECT-S.OLD+8], bytes(8))      # BAG1: bss zero
        self.assertLessEqual(v+h, S.VISIBLE_ROWS)
        self.assertEqual((u & 0xFF)+(w & 0xFF)-1 & 0xFF, 0xFF)                       # whole 256-wide half
        self.assertEqual(S.tv_rect_stores(self.full, base=S.BASE), list(S.TV_RECT_STORES))
        case0 = [word(self.at(pc), 0) for pc in (0x801E24C8, 0x801E24D4, 0x801E24E0)]  # addiu v0, zero, imm
        self.assertEqual(case0, [0x24020047, 0x24020100, 0x24020061])                 # rows 71..167 later
        self.assertLessEqual(0x47+0x61, S.VISIBLE_ROWS)
        # Exactly the four sites write it: GetTPage's x (801E299C/801E29B4) and the UV bytes read it.
        self.assertEqual(word(self.at(0x801E29C4), 0), 0xA6820016)                    # sh v0, 0x16(s4): tpage

    def test_texture_records_and_private_layout(self):
        recs = self.full[S.TEX-S.BASE:S.TEX-S.BASE+(S.TEX_COUNT+1)*48]
        self.assertEqual([word(recs, 48*i) for i in range(S.TEX_COUNT+1)], [0x80010D54]*5+[0x80010D50])
        self.assertLessEqual(S.TEX+(S.TEX_COUNT+1)*48, S.PRIVATE)
        self.assertLessEqual(int(self.report['private_end'], 16), S.OLD)
        self.assertEqual(self.kids[2:7], S.source()[2:7])

    def test_stage_heap(self):
        """INIT takes 0x2D00 B of the stage heap (two 12 x 12 grids of 0x28-byte primitives)."""
        self.assertEqual(word(self.orig, 0x801E1CA0-S.OLD), 0x24A22D00)

    def test_model(self):
        model = self.kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')
        self.assertEqual(nodes[1].get('type'), 3)
        self.assertGreaterEqual(struct.unpack_from('<i', model, nodes[1]['mesh']['off']+8)[0], 20)

    def test_package_limit_and_slots(self):
        self.assertLessEqual(S.BASE+len(self.full), S.PACKAGE_LIMIT)
        self.assertEqual(S.gaso_comparison(), [12])
        self.assertEqual(self.slots[0x80055F64], S.TEX)
        import stage_bonus_bridge
        at = lambda a, n: bytes(self.full[a - S.BASE:a - S.BASE + n])
        self.assertEqual(self.slots[0x80052F10], stage_bonus_bridge.ADDRESS)
        self.assertEqual(at(stage_bonus_bridge.ADDRESS, len(stage_bonus_bridge.CODE)), stage_bonus_bridge.CODE)
        self.assertEqual(at(self.slots[0x80052F78], 8), struct.pack('<II', 0x03E00008, 0))

    def test_relink_dry_run(self):
        """The global-data relink finds no unexplained use in his stage body."""
        import relayout as R
        import roster_scope as rs
        exe = next(m for m in rs.modules() if m[0] == 'Main Executable')
        prog = R.Program([exe, ('Hiro (BAG1) - Stage', S.BASE, self.full)], fixes=False)
        flagged = [fl for fl in R.all_flows(prog) if fl.m == 1 and fl.flags]
        self.assertEqual(flagged, [])


if __name__ == '__main__':
    unittest.main()
