"""Static checks of BAG1 Kitty-N's ported stage package (tools/kittyn1_stage.py). No candidate needed.

NEW CE test (2026-11-13, Kitty-N (1G)). Run from tools/: python -m unittest test_kittyn1_stage

Each test guards a pitfall from docs/PORTING_BAG1.md s6 / s7: the JP-vs-USA region decision, the two charts (USA at
BASE+0x40 for the host slot, JP at ALT_CHART), full code coverage with no indirect jump (Hamm's hype-2 crash class),
the field rewrites equal to an independent CFG scan (stage object, node 0's point list), no node-stride shift on an
argument-borne object (Kelly's 801E1E78 hang), no unrelocated lo half (Hiro's spilled lui), no unmapped exe data, byte
evidence for every exe call, the emulated game-flow bit, the common-sprite record map, the nine texture records and
the private layout without overlap, the type-2 node rule, the stage heap contract, the package limit, Gas-O's host
values except the per-frame call, and the relink dry run.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import kittyn1_stage as S
import bag1_stage_research as research
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT/'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT/'extracted/BAG1_USA/SCUS_942.63'


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


def tim_parts(t):
    flags = struct.unpack_from('<I', t, 4)[0]; o = 8; clut = None
    if flags & 8:
        n = struct.unpack_from('<I', t, o)[0]; clut = t[o:o+n]; o += n
    n = struct.unpack_from('<I', t, o)[0]
    return flags, clut, t[o:o+n]


class KittyN1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                        # loads at BASE
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.stage = research.Stage('KITY')

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    def test_research_tool_agrees(self):
        """The generic research tool derives the same entries and range (BAG1 tables 80056D7C[7] / 80058FC4[7])."""
        s = self.stage
        self.assertEqual((s.id, s.draw, s.init, s.code, s.end), (S.BAG1_ID, S.DRAW, S.INIT, S.CODE, S.END_CODE))
        self.assertEqual(s.indirect(), [])
        self.assertEqual(s.table, [])

    def test_region(self):
        """USA source; JP differs in the DBI_ only (a different compile against its own executable)."""
        jk = S.jp_source()
        self.assertEqual([i for i in range(13) if jk[i] != S.source()[i]], [0])

    def test_two_charts(self):
        """USA chart at BASE+0x40 (the host chart slot), JP chart at ALT_CHART; same sections and beat count."""
        cb, timing = S.chart()
        jcb, jtiming = S.jp_chart()
        self.assertEqual(timing[:3], S.CHART_TIMING)
        self.assertEqual(jtiming[:3], S.JP_CHART_TIMING)
        self.assertEqual(timing[3], jtiming[3])
        self.assertEqual(timing[3], [(72, 0), (16, 1), (16, 2), (80, 0), (16, 2), (16, 1), (16, 2), (16, 1), (8, 2),
                                     (8, 1), (8, 0)])               # the ten listed sections + the 8-beat tail
        self.assertEqual(self.at(S.CHART_AT, 0x40), cb)
        self.assertEqual(self.at(S.ALT_CHART, 0x40), jcb)
        self.assertEqual(self.slots[S.CHART_SLOT], S.CHART_AT)    # loader default; init re-chooses
        self.assertEqual(S.ALT_CHART, S.CHART_AT+0x40)
        self.assertLessEqual(S.ALT_CHART+0x40, self.slots[0x80052F78])   # below the stub
        for data, (start, frames, beats, sections) in ((cb, timing), (jcb, jtiming)):
            self.assertEqual(struct.unpack_from('<4H', data), (start, frames, beats, 0))      # intro_beats 0
            secs = struct.unpack_from(f'<{len(sections)}H', data, 8)
            self.assertEqual([(v & 255, v >> 8) for v in secs], [(n, 3 if t == 0 else t) for n, t in sections])
            self.assertEqual(struct.unpack_from('<H', data, 8+2*len(sections))[0], 0xFFFF)
        self.assertEqual(self.report['solo_ticks'], S.SOLO_TICKS)
        self.assertEqual(round(16*S.JP_CHART_TIMING[1]/S.JP_CHART_TIMING[2]), S.SOLO_TICKS)

    def test_init_chooses_the_chart_by_track(self):
        """NEW CE init entry: g_AddedStageTrack 195 (JP) -> 8004F280 = ALT_CHART, 193 (USA) or anything else ->
        BASE+0x40; hype bytes, flags and last beat cleared; then BAG1's INIT (stubbed here) with a0 untouched."""
        import build_kittyn1 as B
        import importlib.util
        self.assertEqual((S.TRACK, S.ALT_TRACK), (B.TRACK, B.ALT_TRACK))
        spec = importlib.util.spec_from_file_location('camera_cpu', ROOT/'notes/frida_port_research/test_camera_director.py')
        cpu = importlib.util.module_from_spec(spec); spec.loader.exec_module(cpu)
        init = self.slots[0x80055F98]
        for track, want in ((S.ALT_TRACK, S.ALT_CHART), (S.TRACK, S.CHART_AT), (0, S.CHART_AT), (206, S.CHART_AT)):
            c = cpu.CPU()
            c.blob(S.BASE, self.full)
            c.blob(S.INIT, struct.pack('<II', 0x03E00008, 0))          # BAG1's INIT -> jr ra (it calls the exe)
            c.put(S.ADDED_STAGE_TRACK, track, 1)
            c.put(S.CHART_SLOT, 0x12345678)
            c.put(S.HYPE, 0xFFFFFFFF); c.put(S.FLAGS, 0xFFFFFFFF); c.put(S.LAST_BEAT, 0xFFFFFFFF)
            c.run(init)
            self.assertEqual(c.get(S.CHART_SLOT), want, track)
            self.assertEqual((c.get(S.HYPE), c.get(S.FLAGS), c.get(S.LAST_BEAT)), (0, 0, 0), track)
        # the wrapper writes no argument / stack / return register, and ends `j INIT` with the store in its slot
        w = [word(self.full, init-S.BASE+4*i) for i in range(32)]
        end = next(i for i, x in enumerate(w) if x >> 26 == 2)
        self.assertEqual(0x80000000 | (w[end] & 0x3FFFFFF) << 2, S.INIT)
        self.assertEqual(w[end+1] >> 26, 43)                               # sw t4, ... in the delay slot
        self.assertFalse({S.reloc.writes(x) for x in w[:end+2]} & {4, 5, 6, 7, 29, 31})

    def test_track_read_is_kept_out_of_the_relink(self):
        """The init's g_AddedStageTrack read is one lbu off a lui (the native readers' form) and native_tables.EXCLUDE
        lists it: 80052684 is BaseCharacter's vacated slot, and the relink first sent the read to 8005F030 (runtime
        2026-11-13: the JP song kept the USA chart)."""
        import native_tables as N
        body = f.kids(S.build()[0])[0][12:]
        word = lambda a: struct.unpack_from('<I', body, a - S.BASE)[0]
        self.assertEqual(word(S.TRACK_READ), 0x912A0000 | (S.ADDED_STAGE_TRACK & 0xFFFF))       # lbu t2, 2684(t1)
        self.assertEqual(word(S.TRACK_READ - 4), 0x3C090000 | (S.ADDED_STAGE_TRACK + 0x8000) >> 16)   # lui t1, 8005
        self.assertIn(('Kitty-N (BAG1) - Stage', S.TRACK_READ), N.EXCLUDE)

    def test_charts_equal_the_song_tool(self):
        """build_kittyn1.song_chart packs the same 0x40 bytes for both regions."""
        import build_kittyn1 as B
        self.assertEqual(S.chart()[0], B.song_chart('USA')[0])
        self.assertEqual(S.jp_chart()[0], B.song_chart('JP')[0])

    def test_full_coverage(self):
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(S.code_pointers(self.orig)[0], ())
        self.assertEqual(S.indirect_jumps(self.orig), [])

    def test_fields_match_independent_scan(self):
        """Every stage-object access the scan finds is rewritten here or is a kept point-list access."""
        rows = research.fieldflow(self.stage, {S.DRAW: {4: 'obj'}})
        rewritten = {pc for pc, _, _, _ in S.FIELDS}
        expect = set()
        for pc, op, imm, tag in rows:
            tag = str(tag)
            if tag == 'obj':
                expect.add(pc)
            elif tag == 'obj+0xc':
                self.assertEqual((op, imm), ('lw', 0xDC), hex(pc))      # node 0 mesh pointer
                expect.add(pc)
            elif tag == 'obj+0xc+0xdc':
                self.assertIn((op, imm), (('lw', 4), ('lw', 8)), hex(pc))   # point pointer / count, same layout
            elif tag == 'obj+0xc+0xdc+0x4[]':
                self.assertIn((op, imm), (('lh', 0), ('lh', 2), ('lh', 4)), hex(pc))   # point x/y/z (stride 8)
            elif tag.startswith('ctab') or tag == 'char':
                self.fail(f'{pc:08X}: character access ({tag})')
            else:
                self.fail(f'{pc:08X} {op} {imm:#x} {tag}')
        self.assertEqual(rewritten, expect)

    def test_field_values(self):
        for pc, old, new, why in S.FIELDS:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, new, why)
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, old, why)
        self.assertEqual(len(S.FIELDS), 2)

    def test_no_argument_borne_object(self):
        """No BAG1 node-stride shift on an argument (Kelly's hang): the only `sll 8` is the 0x2D00 buffer stride
        (801E1B08..801E1B24: parity * 3 * 15 << 8)."""
        shifts = [pc for pc, t in research.arg_accesses(self.stage) if t.startswith('sll')]
        self.assertEqual(shifts, [0x801E1B24])
        self.assertEqual([word(self.orig, a-S.OLD) for a in (0x801E1B10, 0x801E1B14, 0x801E1B18, 0x801E1B1C)],
                         [0x00031040, 0x00431021, 0x00021900, 0x00621823])

    def test_exe_calls_have_evidence(self):
        used = self.report['stage_call_map']
        copies = dict(S.COPIES)
        for old, new in used.items():
            old, new = int(old, 16), int(new, 16)
            if old in copies:
                self.assertEqual(new, int(self.report['copies'][f'{old:08X}'], 16))
                continue
            if old in (0x8002A2B8, 0x8002ACA0):
                # light-fade update / light set-up: no byte twin; frida_stage_ovl.CALLS' map (same light-block fields
                # and arguments), runtime-tested on Frida's stage, which calls both the same way
                self.assertEqual(new, S.ov.CALLS[old])
                continue
            _, exact, masked = research.twins(old)
            self.assertTrue(new in exact or new in masked, f'{old:08X} -> {new:08X}')
        for old in S.EXTRA_CALLS:
            self.assertIn(f'{old:08X}', used)
        for name in ('copy_80035A30', 'copy_80035F10', 'copy_80036AE8'):
            for old, new in self.report[name+'_call_map'].items():
                self.assertEqual(int(new, 16), S.ov.CALLS[int(old, 16)], name)

    def test_copies_layout(self):
        at = S.PRIVATE
        for old, n in S.COPIES:
            self.assertEqual(int(self.report['copies'][f'{old:08X}'], 16), at)
            at += n
        self.assertLessEqual(at, int(self.report['camera_base'], 16))

    def test_globals_mapped(self):
        m = self.report['stage_mapped']
        self.assertEqual((m['80068714'], m['800979D0'], m['80068704']),
                         (f'{S.HYPE:08X}', f'{S.HYPE_PREV:08X}', f'{S.FLAGS:08X}'))
        self.assertEqual(m['800588D4'], f'{S.TEX:08X}')
        self.assertEqual(m['80058FF4'], f'{S.BAG2_HUD_SPRITES:08X}')
        self.assertEqual(self.report['stage_unmapped'], [])
        for name in ('copy_80035A30', 'copy_80035F10', 'copy_80036AE8'):
            self.assertEqual(self.report[name+'_unmapped'], [])

    def test_hype_reads(self):
        """Her three hype reads and the one previous-hype read now address the wrapper's bytes."""
        lo = lambda a: a & 0xFFFF
        for pc in (0x801E1DAC, 0x801E2488, 0x801E44B0):
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, lo(0x80068714) - 0x10000 & 0xFFFF)
            w = word(self.at(pc), 0)
            self.assertEqual(w >> 26, 32)                                    # lb
            self.assertEqual(w & 0xFFFF, lo(S.HYPE))
        self.assertEqual(word(self.at(0x801E44B4), 0) & 0xFFFF, lo(S.HYPE_PREV))

    def test_flag_bit(self):
        """One 80068704 load, bit 0x01 tested; the wrapper keeps the word from BAG2's beat index."""
        self.assertEqual(S.flag_tests(self.orig), [(0x801E3078, 0x01)])
        draw = self.full[0x500:0x700]
        self.assertIn(struct.pack('<I', 0x3C0D8006), draw)                  # lui t5, 0x8006 (beat index)

    def test_common_sprites_are_bag2_hud_sprites(self):
        """Her sparkles read kyotu00's record (BAG1 80058FF4: +0x14 CLUT, +0x16 tpage); BAG2's g_HudSprites record 0
        is the same TIM at the same VRAM place with the same 16 CLUT rows (Gas-O's / Kelly's map)."""
        self.assertEqual(word(self.orig, 0x801E2778-S.OLD), 0x94A20014)     # lhu v0, 0x14(a1)
        self.assertEqual(word(self.orig, 0x801E27AC-S.OLD), 0x94A30016)     # lhu v1, 0x16(a1)
        g = f.kids((f.BAG1/'DFS1/G_COMM_E.DFS').read_bytes())
        b2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[8])
        _, c1, p1 = tim_parts(g[1]); _, c2, p2 = tim_parts(b2[1])
        self.assertEqual(c1, c2)
        self.assertEqual(p1[:12], p2[:12])                                  # same VRAM rectangle

    def test_no_unrelocated_lo_half(self):
        """No load/store/addiu in her code still carries the lo half of a BAG1 address the relocation mapped (Hiro
        (1G)'s stage-22 freeze class)."""
        mapped = [int(k, 16) for k in self.report['stage_mapped']]
        self.assertEqual(S.unrelocated_lo_halves(self.full[S.OLD-S.BASE:], self.orig, mapped), [])

    def test_texture_records_and_private_layout(self):
        recs = self.full[S.TEX-S.BASE:S.TEX-S.BASE+(S.TEX_COUNT+1)*48]
        self.assertEqual([word(recs, 48*i) for i in range(S.TEX_COUNT+1)], [0x80010D54]*9+[0x80010D50])
        self.assertLessEqual(S.TEX+(S.TEX_COUNT+1)*48, S.PRIVATE)
        import stage_bonus_bridge
        self.assertLessEqual(int(self.report['private_end'], 16), stage_bonus_bridge.ADDRESS)
        self.assertEqual(self.kids[2:11], S.source()[2:11])
        # BAG1's own per-stage table and its terminator after nine records
        e = BAG1_EXE.read_bytes()
        self.assertEqual(word(e, 0x80058F94+4*S.BAG1_ID-0x80010000+0x800), S.TEX_RECORDS)
        self.assertEqual(e[S.TEX_RECORDS+9*48-0x80010000+0x800+4:][:12], bytes(12))

    def test_stage_heap(self):
        """INIT takes 0x5A00 B of the stage heap (two 16 x 18 grids of 0x28-byte primitives)."""
        self.assertEqual(word(self.orig, 0x801E2E60-S.OLD), 0x25825A00)
        self.assertEqual(S.HEAP_USE, 2*16*18*0x28)

    def test_model(self):
        model = self.kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')
        self.assertEqual(nodes[0].get('type'), 3)
        self.assertEqual(struct.unpack_from('<i', model, nodes[0]['mesh']['off']+8)[0], 48)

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
        """The global-data relink finds no unexplained use in her stage body."""
        import relayout as R
        import roster_scope as rs
        exe = next(m for m in rs.modules() if m[0] == 'Main Executable')
        prog = R.Program([exe, ('Kitty-N (BAG1) - Stage', S.BASE, self.full)], fixes=False)
        flagged = [fl for fl in R.all_flows(prog) if fl.m == 1 and fl.flags]
        self.assertEqual(flagged, [])


if __name__ == '__main__':
    unittest.main()
