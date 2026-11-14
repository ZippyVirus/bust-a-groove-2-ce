"""Static and executed checks of BAG1 Capoeira's ported stage package (tools/capoeira1_stage.py). No candidate needed.

NEW CE test (2026-11-13, Capoeira (1G)). Run from tools/: python -m unittest test_capoeira1_stage

Each test guards a pitfall from docs/PORTING_BAG1.md s6 / s7: the JP-vs-USA region decision, the one chart shared by
both regions' songs, full code coverage with no indirect jump (Hamm's hype-2 crash class), the field rewrites equal to
an independent CFG scan (stage object, node 0's point list, the spin loop's node stride), no node-stride shift on an
argument-borne object (Kelly's 801E1E78 hang), no unrelocated lo half (Hiro's spilled lui), no unmapped exe data, byte
evidence for every exe call, the stage-effect sound renumbering in code and bank, the BAG1 director phase read from the
shared camera block's shadow, the six texture records and the private layout without overlap, the type-2 node rule,
the stage heap contract, the package limit, Gas-O's host values except the per-frame call, and the relink dry run.
Executed (unicorn, R3000 delay slots): the spin routine walks BAG2-stride nodes and plays 0x5000; DRAW's tail writes
BAG1's background-clear values from the phase / hype / beat state.
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import capoeira1_stage as S
import bag1_stage_research as research
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT/'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT/'extracted/BAG1_USA/SCUS_942.63'
BG_CLEAR = 0x8005E6B4                     # BAG2 DRAWENV isbg/rgb word (BAG1 80061570, frida_stage_ovl REMAP)


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


def sedt_ids(blob):
    n = word(blob, 4); k = n//3
    offs = struct.unpack_from(f'<{n}I', blob, 8)
    return [[struct.unpack_from('<H', blob, t+4+8*j)[0] for j in range(word(blob, t))] for t in offs[2*k:]]


class Emu:
    """Unicorn MIPS32; kseg0 addresses run on physical memory 0..4 MB (as test_hiro1_overlay). Calls to stubbed exe
    routines return at once and log their arguments; the run ends when it returns to STOP."""
    STOP = 0x80300000
    PHYS = 0x1FFFFFFF

    def __init__(self, full, stubs=()):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        from unicorn import mips_const as M
        self.M = M
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x400000)
        self.u.mem_write(S.BASE & self.PHYS, bytes(full))
        self.calls, self.done = [], []
        for a in stubs:
            self.u.mem_write(a & self.PHYS, struct.pack('<II', 0x03E00008, 0))   # jr ra / nop
        self.u.mem_write(self.STOP & self.PHYS, struct.pack('<II', 0, 0))
        self.stubs = set(stubs)

        def hook(uc, address, size, _):
            if address == self.STOP:
                self.done.append(address)
                uc.emu_stop()
            elif address in self.stubs:
                self.calls.append((address, *[uc.reg_read(getattr(M, f'UC_MIPS_REG_A{i}')) for i in range(4)]))
        self.u.hook_add(UC_HOOK_CODE, hook)

    def put(self, a, v, n=4):
        self.u.mem_write(a & self.PHYS, (v & ((1 << 8*n)-1)).to_bytes(n, 'little'))

    def get(self, a, n=4, signed=False):
        return int.from_bytes(self.u.mem_read(a & self.PHYS, n), 'little', signed=signed)

    def call(self, pc, *args, sp=0x801FF000):
        M = self.M
        for i, v in enumerate(args):
            self.u.reg_write(getattr(M, f'UC_MIPS_REG_A{i}'), v)
        self.u.reg_write(M.UC_MIPS_REG_SP, sp)
        self.u.reg_write(M.UC_MIPS_REG_RA, self.STOP)
        self.u.emu_start(pc, 0, count=200000)
        assert self.done == [self.STOP], 'the routine did not return'


class Capoeira1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                        # loads at BASE
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.stage = research.Stage('KAPO')

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    def test_research_tool_agrees(self):
        """The generic research tool derives the same entries and range (BAG1 tables 80056D7C[10] / 80058FC4[10])."""
        s = self.stage
        self.assertEqual((s.id, s.draw, s.init, s.code, s.end), (S.BAG1_ID, S.DRAW, S.INIT, S.CODE, S.END_CODE))
        self.assertEqual(s.indirect(), [])
        self.assertEqual(s.table, [])

    def test_region(self):
        """USA source; JP differs in the DBI_ and in TIM child 2 (the redrawn hexagon floor tile, its CLUTs), at the
        same VRAM place and size: no lettering."""
        jk, uk = S.jp_source(), S.source()
        self.assertEqual([i for i in range(S.CHILDREN) if jk[i] != uk[i]], S.REGION_DIFF)
        self.assertEqual(uk[2][:8], jk[2][:8])
        cs = word(uk[2], 8)
        self.assertEqual(uk[2][8+cs:8+cs+12], jk[2][8+cs:8+cs+12])            # pixel block header: (512, 0) 64x256
        self.assertEqual(self.kids[2], uk[2])                                  # the USA TIM ships

    def test_one_chart(self):
        """USA and JP tables point at equal charts; packed at BASE+0x40 (host chart slot); both tracks use it."""
        cb, timing = S.chart()
        self.assertEqual(timing[:3], S.CHART_TIMING)
        self.assertEqual(timing[3], S.SECTIONS+[(80, 0)])                     # the eight listed + the 80-beat tail
        self.assertEqual(S.raw_chart(S.JP_EXE, S.JP_CHART_TABLE, S.JP_CHART),
                         S.raw_chart(BAG1_EXE, S.CHART_TABLE, S.CHART))
        self.assertEqual(self.at(S.CHART_AT, 0x40), cb)
        self.assertEqual(self.slots[S.CHART_SLOT], S.CHART_AT)
        start, frames, beats, sections = timing
        self.assertEqual(struct.unpack_from('<4H', cb), (start, frames, beats, 0))      # intro_beats 0
        secs = struct.unpack_from(f'<{len(sections)}H', cb, 8)
        self.assertEqual([(v & 255, v >> 8) for v in secs], [(n, 3 if t == 0 else t) for n, t in sections])
        self.assertEqual(self.report['solo_ticks'], S.SOLO_TICKS)
        self.assertEqual(S.SOLO_TICKS, (16*frames+beats//2)//beats)

    def test_tracks_match_the_song_tool(self):
        """build_capoeira1 (main session) places USA/JP on tracks 179/182 and packs the same chart."""
        try:
            import build_capoeira1 as B
        except ImportError:
            self.skipTest('build_capoeira1 not written yet')
        self.assertEqual((S.TRACK, S.ALT_TRACK), (B.TRACK, B.ALT_TRACK))
        if hasattr(B, 'song_chart'):
            self.assertEqual(S.chart()[0], B.song_chart('USA')[0])

    def test_init_clears_and_enters_bag1_init(self):
        """The init entry clears hype / flags / last beat and jumps to BAG1's INIT with a0 untouched."""
        e = Emu(self.full, stubs=(S.INIT,))
        e.put(S.HYPE, 0xFFFFFFFF); e.put(S.FLAGS, 0xFFFFFFFF); e.put(S.LAST_BEAT, 0xFFFFFFFF)
        e.call(self.slots[0x80055F98], 0x80123450)
        self.assertEqual((e.get(S.HYPE), e.get(S.FLAGS), e.get(S.LAST_BEAT)), (0, 0, 0))
        self.assertEqual(e.calls, [(S.INIT, 0x80123450, 0, 0, 0)])

    def test_full_coverage(self):
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(S.code_pointers(self.orig)[0], ())
        self.assertEqual(S.indirect_jumps(self.orig), [])

    def test_fields_match_independent_scan(self):
        """Every stage-object access the scan finds is rewritten here, a kept point-list access, or a kept node
        matrix pointer read (+0x28)."""
        rows = research.fieldflow(self.stage, {S.DRAW: {4: 'obj'}})
        rewritten = {pc for pc, _, _, _ in S.FIELDS if pc not in (S.SPIN_FIRST, S.SPIN_STEP)}
        expect, kept = set(), set()
        for pc, op, imm, tag in rows:
            tag = str(tag)
            if tag == 'obj':
                expect.add(pc)
            elif tag == 'obj+0xc':
                self.assertEqual((op, imm), ('lw', 0xDC), hex(pc))      # node 0 mesh pointer
                expect.add(pc)
            elif tag == 'obj+0xc[]':
                self.assertEqual((op, imm), ('lw', 0x28), hex(pc))      # indexed node's matrix pointer (kept)
                kept.add(pc)
            elif tag == 'obj+0xc+0xdc':
                self.assertIn((op, imm), (('lw', 4), ('lw', 8)), hex(pc))
            elif tag == 'obj+0xc+0xdc+0x4[]':
                self.assertIn((op, imm), (('lh', 0), ('lh', 2), ('lh', 4)), hex(pc))
            elif tag.startswith('ctab') or tag == 'char':
                self.fail(f'{pc:08X}: character access ({tag})')
            else:
                self.fail(f'{pc:08X} {op} {imm:#x} {tag}')
        self.assertEqual(rewritten, expect)
        self.assertEqual(kept, set(S.NODE_MATRIX_READS))

    def test_field_values(self):
        for pc, old, new, why in S.FIELDS:
            self.assertEqual(word(self.at(pc), 0) & 0xFFFF, new, why)
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, old, why)
        self.assertEqual(len(S.FIELDS), 5)
        # the loop counts 12 nodes: sltiu v0, s2, 12 after the step
        self.assertEqual(word(self.orig, 0x801E2DE4-S.OLD), 0x2E42000C)
        self.assertEqual(len(S.SPIN_NODES), 12)

    def test_spin_walks_bag2_nodes_and_plays_the_stage_sound(self):
        """801E2CF0(8): one 0x5000 sound (BAG2 8002D230), the speed accumulates, then RotMatrix / RotMatrixX get
        nodes 35, 32, .., 2 at the BAG2 stride (0xB0) and each node's +0x28 matrix pointer."""
        rot, rotx, sfx = 0x8001EEF8, 0x80046AEC, 0x8002D230
        e = Emu(self.full, stubs=(rot, rotx, sfx))
        obj, nodes = 0x80100000, 0x80110000
        e.put(0x8008A2C8, obj)                         # stage object pointer (BAG1 800979D4)
        e.put(obj+0x20, nodes)
        for k in range(43):
            e.put(nodes+k*0xB0+0x28, 0x80200000+k*0x20)
        e.put(0x8006EE8C, 2)                           # frame step
        e.call(0x801E2CF0, 8)
        sounds = [c for c in e.calls if c[0] == sfx]
        self.assertEqual([c[1] for c in sounds], [0x5000])
        self.assertEqual(e.get(0x801E46D0, 2, signed=True), 16)               # 8 * frame step
        r = [c for c in e.calls if c[0] == rot]; x = [c for c in e.calls if c[0] == rotx]
        self.assertEqual([c[1] for c in r], [nodes+k*0xB0 for k in S.SPIN_NODES])
        self.assertEqual([c[2] for c in r], [0x80200000+k*0x20 for k in S.SPIN_NODES])
        self.assertEqual([(c[1], c[2]) for c in x], [(16, 0x80200000+k*0x20) for k in S.SPIN_NODES])

    def test_sounds_renumbered_in_code_and_bank(self):
        for pc, old in S.SFX_SITES:
            self.assertEqual(word(self.orig, pc-S.OLD), 0x24040000 | old)
            self.assertEqual(word(self.at(pc), 0), 0x24040000 | S.SFX_IDS[old])
        self.assertEqual(sedt_ids(S.source()[1])[0], [0x4A00, 0x4A01])
        ids = sedt_ids(self.kids[1])
        self.assertEqual(ids[0], [0x5000, 0x5001])                            # bank 0 = her stage effects
        self.assertFalse({0x4A00, 0x4A01} & {i for b in ids for i in b})
        self.assertEqual(self.report['stage_call_map']['800350E4'], '8002D230')

    def test_director_phase_reads_the_camera_shadow(self):
        """BAG1 800613B0 (camera director phase) -> the frida_camera block's shadow, which the ported director
        itself writes (DIRECTOR 8001859C sw 1 / 80018878 sw 2). BAG1's intro reset (8001988C sw zero) is outside the
        copied director; camera.c's Bag1Camera_Restart zeroes the whole 0x200-byte state at every (re)start instead."""
        import frida_camera
        shadow = S.phase_shadow(int(self.report['camera_base'], 16))
        self.assertEqual(self.report['stage_mapped']['800613B0'], f'{shadow:08X}')
        self.assertEqual(int(self.report['camera']['state'], 16)+0x100, shadow)
        cam = int(self.report['camera_base'], 16)
        block = self.full[cam-S.BASE:cam-S.BASE+frida_camera.END-frida_camera.START]
        lo = shadow & 0xFFFF
        lo = lo-0x10000 if lo & 0x8000 else lo
        stores = [cam+i for i in range(0, len(block), 4)
                  if word(block, i) >> 26 == 43 and struct.unpack('<h', block[i:i+2])[0] == lo]
        self.assertEqual(len(stores), 2, [hex(a) for a in stores])
        c = (ROOT/'decomp/frida_stage/readable/camera.c').read_text(encoding='utf8')
        self.assertIn('#define CAMERA_STATE_BYTES 0x200', c)
        self.assertLess(S.DIRECTOR_PHASE-frida_camera.STATE_START, 0x200)

    def test_background_clear_values(self):
        """DRAW's tail (801E42F8..): director phase < 2 -> 0; hype 2 and 801E46D2 clear -> 0xC0C0C001; else 1."""
        shadow = S.phase_shadow(int(self.report['camera_base'], 16))
        for phase, hype, spin_flag, want in ((0, 2, 0, 0), (1, 0, 0, 0), (2, 0, 0, 1), (2, 1, 0, 1),
                                             (2, 2, 0, 0xC0C0C001), (2, 2, 1, 1)):
            e = Emu(self.full)
            e.put(shadow, phase); e.put(S.HYPE, hype, 1); e.put(0x801E46D2, spin_flag, 1)
            e.put(BG_CLEAR, 0x12345678)
            sp = 0x801FF000
            e.put(sp+0x154, Emu.STOP)                  # DRAW's saved ra
            e.call(0x801E42F8, sp=sp)
            self.assertEqual(e.get(BG_CLEAR), want, (phase, hype, spin_flag))

    def test_no_argument_borne_object(self):
        """No BAG1 node-stride shift on an argument (Kelly's hang): no `sll 8` reaches an argument-borne pointer."""
        shifts = [pc for pc, t in research.arg_accesses(self.stage) if t.startswith('sll')]
        self.assertEqual(shifts, [])

    def test_exe_calls_have_evidence(self):
        used = self.report['stage_call_map']
        copies = dict(S.COPIES)
        for old, new in used.items():
            old, new = int(old, 16), int(new, 16)
            if old in copies:
                self.assertEqual(new, int(self.report['copies'][f'{old:08X}'], 16))
                continue
            if old in (0x8002A2B8, 0x8002ACA0, 0x800350E4, 0x8001DED8, 0x8004BF7C):
                # light fade / light set-up / SFX play: frida_stage_ovl.CALLS' field-for-field maps (runtime-tested
                # on Frida's stage); RotMatrix / RotMatrixX: Shorty's maps (test_shorty1_stage)
                self.assertEqual(new, S.CALLS[old])
                continue
            _, exact, masked = research.twins(old)
            self.assertTrue(new in exact or new in masked, f'{old:08X} -> {new:08X}')
        for old in S.EXTRA_CALLS:
            self.assertIn(f'{old:08X}', used)
        self.assertEqual(used['8004B5EC'], self.report['copies']['8004B5EC'])

    def test_private_copy_has_no_bag2_twin(self):
        """8004B5EC: no BAG2 window equals it (so it is copied); the copy is position independent."""
        b1 = BAG1_EXE.read_bytes()[0x800:]; b2 = BAG2_EXE.read_bytes()[0x800:]
        old, n = S.PERSP3
        body = b1[old-0x80010000:old-0x80010000+n]
        self.assertEqual(b2.find(body[:64]), -1)
        at = int(self.report['copies'][f'{old:08X}'], 16)
        self.assertEqual(self.at(at, n), body)

    def test_copies_layout(self):
        at = S.PRIVATE
        for old, n in S.COPIES:
            self.assertEqual(int(self.report['copies'][f'{old:08X}'], 16), at)
            at += n
        self.assertLessEqual(at, int(self.report['camera_base'], 16))

    def test_globals_mapped(self):
        m = self.report['stage_mapped']
        self.assertEqual((m['80068714'], m['800979D0'], m['80068440']),
                         (f'{S.HYPE:08X}', f'{S.HYPE_PREV:08X}', f'{S.BAG2_BEAT_INDEX:08X}'))
        self.assertEqual(m['80058C94'], f'{S.TEX:08X}')
        self.assertEqual(m['80061570'], f'{BG_CLEAR:08X}')
        self.assertNotIn('80068704', m)
        self.assertEqual(self.report['stage_unmapped'], [])

    def test_hype_reads(self):
        """Her three hype reads and the one previous-hype read address the wrapper's bytes."""
        lo = lambda a: a & 0xFFFF
        for pc in (0x801E1920, 0x801E2EC4, 0x801E431C):
            self.assertEqual(word(self.orig, pc-S.OLD) & 0xFFFF, lo(0x80068714))
            w = word(self.at(pc), 0)
            self.assertEqual(w >> 26, 32)                                    # lb
            self.assertEqual(w & 0xFFFF, lo(S.HYPE))
        self.assertEqual(word(self.at(0x801E2EC8), 0) & 0xFFFF, lo(S.HYPE_PREV))

    def test_beat_index_matches_bag2(self):
        """BAG1 80068440 and BAG2 8005F7C0 index their beat-time tables the same way (Gas-O's evidence)."""
        b1 = BAG1_EXE.read_bytes()[0x800:]; b2 = BAG2_EXE.read_bytes()[0x800:]
        self.assertEqual(word(b1, 0x80021AD0-0x80010000), 0x8444_8440)
        self.assertEqual(word(b2, 0x80016FEC-0x80010000), 0x8462_F7C0)
        self.assertEqual(word(self.orig, 0x801E2F08-S.OLD), 0x8442_8440)     # lh v0, -0x7bc0(v0)

    def test_no_flag_reads(self):
        self.assertEqual(S.flag_loads(self.orig), [])

    def test_no_unrelocated_lo_half(self):
        mapped = [int(k, 16) for k in self.report['stage_mapped']]
        self.assertEqual(S.unrelocated_lo_halves(self.full[S.OLD-S.BASE:], self.orig, mapped), [])

    def test_texture_records_and_private_layout(self):
        recs = self.full[S.TEX-S.BASE:S.TEX-S.BASE+(S.TEX_COUNT+1)*48]
        self.assertEqual([word(recs, 48*i) for i in range(S.TEX_COUNT+1)], [0x80010D54]*S.TEX_COUNT+[0x80010D50])
        self.assertLessEqual(S.TEX+(S.TEX_COUNT+1)*48, S.PRIVATE)
        import stage_bonus_bridge
        self.assertLessEqual(int(self.report['private_end'], 16), stage_bonus_bridge.ADDRESS)
        self.assertEqual(self.kids[2:8], S.source()[2:8])
        e = BAG1_EXE.read_bytes()
        self.assertEqual(word(e, 0x80058F94+4*S.BAG1_ID-0x80010000+0x800), S.TEX_RECORDS)
        self.assertEqual(e[S.TEX_RECORDS+S.TEX_COUNT*48-0x80010000+0x800+4:][:12], bytes(12))   # terminator

    def test_stage_heap(self):
        """INIT takes 0x7D00 B of the stage heap (two 20 x 20 grids of 0x28-byte primitives)."""
        self.assertEqual(word(self.orig, 0x801E2C40-S.OLD), 0x24E27D00)
        self.assertEqual(S.HEAP_USE, 2*20*20*0x28)

    def test_model(self):
        model = self.kids[-2]
        nodes, _, _ = f.conv.M.parse_model(model)
        self.assertFalse([n for n in nodes if n.get('type') == 2], 'type-2 stage nodes vanish in BAG2')
        self.assertEqual(len(nodes), 43)
        self.assertEqual(nodes[0].get('type'), 3)
        self.assertEqual(struct.unpack_from('<i', model, nodes[0]['mesh']['off']+8)[0], 18)
        for k in S.SPIN_NODES:
            self.assertEqual(nodes[k].get('type'), 1, k)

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
        prog = R.Program([exe, ('Capoeira (BAG1) - Stage', S.BASE, self.full)], fixes=False)
        flagged = [fl for fl in R.all_flows(prog) if fl.m == 1 and fl.flags]
        self.assertEqual(flagged, [])


if __name__ == '__main__':
    unittest.main()
