"""Static checks of BAG1 Strike's ported stage package (tools/strike1_stage.py). No candidate needed.

Run from tools/: python -m unittest test_strike1_stage

Mirrors test_heat1_stage.py. Each test guards a pitfall from docs/PORTING_BAG1.md section 6 or the
Pinky/Hamm/Gas-O/Heat (BAG1) porting logs: the JP-vs-USA region decision (the USA body is a different
compile of the same code), full code coverage and the absence of any runtime-built `jalr`/switch target
(Hamm's hype-2 crash), no struct access (independent CFG field scan), no unmapped exe data, byte evidence
for every exe call (Pinky P1), the private copy of the BAG1 routine BAG2 lacks, the common smoke-puff
sprites and the record pixel rect his texture animation reads, the shared stage_sound_bank policy, the
shared camera.c with the score cap and angle jump, the BAG1 intro / retry / attack camera and event
handlers (executed on the retail exe), the two camera ABIs (28 paths, native result paths 22..27),
Hamm's 14 host-table slots and Gas-O's values except the per-frame call, the stage window limit, VRAM
placement, the JP chart and the song duration.
"""
import stage_bonus_bridge
import importlib.util
import math
import re
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import strike1_stage as S
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
RESEARCH = ROOT/'notes/strike1_port/research'
XA_CLOCK, MATCH_TIMER = 0x8008A354, 0x8006EE78


def _load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


def _research(name):
    return _load('strike1_'+name, RESEARCH/f'{name}.py')


def word(b, at):
    return struct.unpack_from('<I', b, at)[0]


class Strike1StageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.package, cls.slots, cls.report = S.build()
        cls.kids = f.kids(cls.package)
        cls.full = cls.kids[0][12:]                       # loads at BASE
        cls.orig, cls.size, cls.bss = S.dbi_body()
        cls.cpu = _load('camera_cpu', ROOT/'notes/frida_port_research/test_camera_director.py')
        cls.retail = (ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        cls.bag1 = (ROOT/'extracted/BAG1_USA/SCUS_942.63').read_bytes()[0x800:]

    def at(self, address, n=4):
        return self.full[address-S.BASE:address-S.BASE+n]

    def w(self, address):
        return word(self.full, address-S.BASE)

    def machine(self):
        c = self.cpu.CPU(); c.blob(0x80010000, self.retail); c.blob(S.BASE, self.full)
        return c

    # --- region ------------------------------------------------------------------------------
    def test_jp_and_usa_differ_only_in_the_stage_code(self):
        jp, us = S.jp_source(), S.source()
        self.assertEqual([i for i, (a, b) in enumerate(zip(jp, us)) if a != b], [0])
        self.assertEqual((len(jp[0]), len(us[0])), (5023, 4887))
        jexe = (ROOT/'extracted/BAG1_JPN/SLPS_012.32').read_bytes()[0x800:]
        # JP loads stages at 801DCDF8 (USA 801E17B0); entries from JP tables 80052AA8[1] / 80054CDC[1]
        self.assertEqual(word(jexe, 0x80010D30-0x80010000), S.JP_BASE)
        self.assertEqual(word(self.bag1, 0x800120A4-0x80010000), S.OLD)
        self.assertEqual(word(jexe, 0x80052AAC-0x80010000), S.JP_DRAW)
        self.assertEqual(word(jexe, 0x80054CE0-0x80010000), S.JP_INIT)
        self.assertEqual(word(self.bag1, 0x80056D80-0x80010000), S.DRAW)
        self.assertEqual(word(self.bag1, 0x80058FC8-0x80010000), S.INIT)

    def test_jp_stage_code_is_the_same_program(self):
        # Same 13 functions in the same order, same in-body call graph, exe calls to the same routines,
        # byte-identical literal data; only scheduling/allocation/addressing differ (STAGE.md section 2,
        # each differing function read side by side).
        cmp = _research('stage_region_compare')
        fu, fj, pairs, diffs = cmp.main(verbose=False)
        self.assertEqual((len(fu), len(fj)), (13, 13))
        exe_calls = {0x800277F8: 0x8002A2B8, 0x80028284: 0x8002ACA0, 0x80032BDC: 0x80035A30,
                     0x8004704C: 0x8004AFFC, 0x8004707C: 0x8004B02C, 0x800470DC: 0x8004B08C,
                     0x80048D3C: 0x8004FB0C, 0x80049ADC: 0x8004D044, 0x8004C758: 0x800500FC}
        for a, b in zip(fu, fj):
            self.assertEqual(len(a['calls']), len(b['calls']))
            for x, y in zip(a['calls'], b['calls']):
                self.assertEqual(x, exe_calls[y] if isinstance(y, int) else y)
            self.assertEqual(len(a['exe'] or []) > 0, len(b['exe'] or []) > 0)
        self.assertEqual(diffs, [0, 3, 4, 5, 6, 7, 10, 11])              # all reviewed: compile differences
        jb, jsize, _ = _research('stage_inventory').body('jp')
        ub = self.orig[:self.size]
        self.assertEqual(jb[S.JP_END_CODE-S.JP_BASE:jsize], ub[S.END_CODE-S.OLD:self.size])
        self.assertEqual(jsize-(S.JP_END_CODE-S.JP_BASE), 591)
        jp_code = bytearray(jb+bytes(-len(jb) % 4))
        self.assertEqual(S.indirect_jumps(jp_code, S.JP_BASE+4, S.JP_END_CODE, S.JP_BASE), [])

    # --- coverage --------------------------------------------------------------------------
    def test_every_code_word_is_reached(self):
        self.assertEqual(self.report['stage_code_words'], (S.END_CODE-S.CODE)//4)
        self.assertEqual(self.report['stage_words_reached'], self.report['stage_code_words'])
        self.assertEqual(self.report['stage_code_words'], 1070)

    def test_no_runtime_built_call_targets(self):
        # Hamm's hype-2 crash: code entered only through a runtime-built table kept BAG1 addresses.
        # His body has no jr (other than jr ra) or jalr, and no lui/addiu pair forms an in-code
        # address, so DRAW + INIT reach every word. The shipped code still has none.
        self.assertEqual(S.indirect_jumps(self.orig), [])
        targets, reached = S.jalr_targets(self.orig)
        self.assertEqual(targets, S.JALR_TARGETS)
        self.assertEqual(S.JALR_TARGETS, ())
        self.assertEqual(len(reached), (S.END_CODE-S.CODE)//4)
        self.assertEqual(S.indirect_jumps(bytearray(self.full[S.OLD-S.BASE:])), [])
        for old, n in S.COPIES:
            at = int(self.report['copies'][f'{old:08X}'], 16)
            for pc in range(at, at+n, 4):
                v = self.w(pc)
                self.assertFalse(v >> 26 == 0 and v & 63 in (8, 9) and v != 0x03E00008, hex(pc))

    # --- data references --------------------------------------------------------------------
    def test_no_unmapped_data_refs(self):
        self.assertEqual(self.report['stage_unmapped'], [])
        self.assertEqual(self.report['stage_mapped'], {
            '80051B74': '8004F800', '800580F4': '801DB9B8', '80058124': '801DB9E8', '80058FF4': '80055FCC',
            '800613B8': '8005E4D0', '800674A4': '8005E7C4', '80068714': '801DB8B8', '80069168': '80060710',
            '800691B0': '80060758', '80069210': '800607B8', '80069220': '800607C8', '800692F8': '800608A0',
            '80069308': '800608B0', '80069368': '80060CB8', '800774DC': '8006EE78', '800774E4': '8006EE88',
            '800774E8': '8006EE8C', '800774EC': '8006EE90', '800979D0': '801DB8B9'})
        self.assertEqual(self.report['copy_80035A30_mapped'], {'80056D48': '80052E10', '800613B8': '8005E4D0'})
        # the light block moves uniformly (frida_stage_ovl REMAP, -0x8A58), new offsets included
        for old in (0x80069168, 0x80069210, 0x800692F8):
            self.assertEqual(int(self.report['stage_mapped'][f'{old:08X}'], 16), old-0x8A58)

    def test_no_bag1_exe_addresses_remain(self):
        import frida_reloc as reloc
        import frida_stage_ovl as ov
        mem = ov.Mem(S.BASE, bytes(self.full)+bytes(4))
        uses, _, _ = reloc.analyse(mem, [S.DRAW, S.INIT], S.CODE, S.END_CODE)
        allowed = {int(v, 16) for v in self.report['stage_mapped'].values()}
        for k, pc, d, a, op in uses:
            if k == 'memoff' or not 0x80010000 <= a < 0x80100000:
                continue
            base = max((v for v in allowed if v <= a), default=None)
            self.assertTrue(base is not None and a-base < 0x200, f'{pc:08X} forms {a:08X}')

    def test_literal_data_holds_no_pointers(self):
        data = self.orig[S.END_CODE-S.OLD:self.size & ~3]
        words = struct.unpack(f'<{len(data)//4}I', data)
        self.assertFalse([hex(v) for v in words if 0x80000000 <= v < 0x80200000])

    def test_no_flags_beat_index_or_camera_matrix(self):
        # Unlike Heat (BAG1)/Gas-O he reads neither BAG1's game-flow flags 80068704 nor the beat index
        # 80068440, and of the camera/world matrices only the world-screen MATRIX 800613B8.
        self.assertEqual(S.flag_tests(self.orig), [])
        mapped = {int(k, 16) for k in self.report['stage_mapped']}
        self.assertFalse(mapped & {0x80068704, 0x80068440, 0x80068441})
        self.assertEqual(sorted(a for a in mapped if 0x80061398 <= a < 0x80061420), [0x800613B8])

    # --- hype -------------------------------------------------------------------------------
    def run_draw(self, scores, hype=0):
        c = self.machine()
        c.put(S.DRAW, 0x03E00008); c.put(S.DRAW+4, 0)     # his draw stubbed: only the wrapper runs
        c.put(0x8005FBE8, scores[0]); c.put(0x8005FBEC, scores[1])
        c.put(S.HYPE, hype, 1); c.put(S.HYPE_PREV, 0xEE, 1)
        c.run(self.slots[0x80052F44])
        return c.get(S.HYPE, 1), c.get(S.HYPE_PREV, 1)

    def test_draw_wrapper_keeps_hype(self):
        cases = [((0, 0), 0, (0, 0)), ((4999, 10), 0, (0, 0)), ((10, 5000), 0, (1, 1)),
                 ((4000, 0), 1, (1, 1)), ((14999, 0), 1, (1, 1)), ((15000, 0), 1, (2, 2)),
                 ((6000, 0), 2, (2, 2)), ((0, 0), 2, (0, 0))]    # only rises; 0 on a retry (scores 0)
        for scores, hype, want in cases:
            self.assertEqual(self.run_draw(scores, hype), want, (scores, hype))

    def test_draw_sees_the_hype_change_before_previous_catches_up(self):
        # His draw (801E2624..) compares hype 80068714 with previous 800979D0 to switch the light set:
        # the wrapper stores the new hype before `jal DRAW` and previous only after it returns.
        draw = self.full[0x500:0x600]
        ws = struct.unpack(f'<{len(draw)//4}I', draw)
        jal = ws.index(0x0C000000 | (S.DRAW >> 2) & 0x3FFFFFF)
        self.assertEqual(ws[jal+1], 0xA10C0000)                              # sb t4, 0(t0) (delay slot)
        self.assertIn(0xA1090001, ws[jal+2:])                                # sb t1, 1(t0) afterwards
        self.assertEqual(word(self.orig, 0x801E262C-S.OLD), 0x804487 << 8 | 0x14)   # lb a0, hype
        self.assertEqual(word(self.orig, 0x801E2630-S.OLD), 0x806279D0)            # lb v0, previous

    def test_init_wrapper_clears_private_state_and_keeps_the_heap_abi(self):
        import frida_reloc as reloc
        c = self.machine()
        c.put(S.INIT, 0x03E00008); c.put(S.INIT+4, 0)
        c.put(S.HYPE, 0xFFFF, 2)
        c.run(self.slots[0x80055F98])
        self.assertEqual(c.get(S.HYPE, 2), 0)
        # a0 (the stage heap) passes through untouched and his INIT's v0 comes back: a tail jump
        init = self.slots[0x80055F98]
        ws = [self.w(init+4*i) for i in range(5)]
        self.assertEqual(ws[3], 0x08000000 | (S.INIT >> 2) & 0x3FFFFFF)
        self.assertFalse({reloc.writes(v) for v in ws} & {2, 4, 31})
        # BAG2 calls the init slot with the stage heap pointer and keeps v0 - a0 (80031E30..38), as
        # BAG1; his INIT returns a0 + 0x4B00 (two 20x12 POLY_FT4 grids), below Heat (BAG1)'s 0x7D00.
        self.assertEqual(word(self.retail, 0x80031E38-0x80010000), 0x00511023)      # subu v0, v0, s1
        self.assertEqual(word(self.orig, 0x801E25D0-S.OLD), 0x24E24B00)             # addiu v0, a3, 0x4b00

    # --- sounds -----------------------------------------------------------------------------
    def test_no_sound_calls(self):
        calls = {int(k, 16) for k in self.report['stage_call_map']}
        self.assertFalse(calls & {0x80034F40, 0x800350E4})
        ids = [pc for pc in range(S.CODE, S.END_CODE, 4)
               if (lambda v: v >> 26 in (9, 13) and (v >> 21) & 31 == 0 and 0x3000 <= (v & 0xFFFF) < 0x5100)(word(self.orig, pc-S.OLD))]
        self.assertEqual(ids, [])
        # BAG1 plays his bank (0x4100..0x4102) from the exe only, swapping some dancers' move sounds
        # on stage 1 (stage object +0 == 1, s7 = 1 at 800319CC).
        self.assertEqual([word(self.bag1, a-0x80010000) for a in (0x80031BE8, 0x80031BF0, 0x80031BF4)],
                         [0x24104100, 0x24104101, 0x24104102])
        self.assertEqual(word(self.bag1, 0x800319CC-0x80010000), 0x24170001)

    def test_sound_bank_follows_the_shared_policy(self):
        sounds = _research('sound_banks')
        import build_frida_stage as bfs
        heat2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])[1]
        self.assertEqual(sounds.ids(S.source()[1]), [[0x4100, 0x4101, 0x4102]]+[[0x3000]]*5)
        self.assertEqual(self.kids[1], bfs.stage_sound_bank(S.source()[1], heat2))
        self.assertEqual(sounds.ids(self.kids[1]), sounds.ids(heat2))      # BAG2 Heat effects + announcers

    # --- calls ------------------------------------------------------------------------------
    def test_calls_have_byte_evidence(self):
        cm = _research('calls_map')
        used = {int(k, 16): int(v, 16) for k, v in self.report['stage_call_map'].items()}
        self.assertEqual(sorted(used), sorted(cm.CALLS))
        local = {old: int(self.report['copies'][f'{old:08X}'], 16) for old, n in S.COPIES}
        shared_light = {0x8002A2B8: 0x80022D48, 0x8002ACA0: 0x80023504}   # field-for-field (Frida/Hamm/Pinky)
        for old, new in used.items():
            if old in local:
                self.assertEqual(new, local.pop(old)); continue
            self.assertEqual(S.CALLS[old], new)
            if old in shared_light:
                self.assertEqual(shared_light[old], new); continue
            n = 12 if old == 0x800500FC else cm.length(cm.B1, old)
            exact, masked = cm.find(cm.B1, old, n)
            self.assertIn(new, exact+masked, f'{old:08X}: no byte match at {new:08X}')
        self.assertEqual(local, {})

    def test_private_copy_is_bag1_bytes(self):
        for old, n in S.COPIES:
            at = int(self.report['copies'][f'{old:08X}'], 16)
            for k in range(0, n, 4):
                o, s = word(self.bag1, old-0x80010000+k), self.w(at+k)
                if o == s:
                    continue
                if o >> 26 == 3:
                    t = 0x80000000 | (s & 0x3FFFFFF) << 2
                    self.assertIn(t, set(S.CALLS.values()), f'{old:08X}+{k:#x}')
                else:
                    self.assertEqual(o >> 16, s >> 16, f'{old:08X}+{k:#x}')
        # the same routine Heat (BAG1) copies, at the same size
        import heat1_stage
        self.assertIn(S.SPRITE_WORLD, heat1_stage.COPIES)

    def test_every_jump_lands_in_the_package_or_a_mapped_twin(self):
        twins = set(S.CALLS.values())
        lo, hi = S.BASE, S.BASE+len(self.full)
        copies = [(int(self.report['copies'][f'{o:08X}'], 16), n) for o, n in S.COPIES]
        pcs = [*range(S.CODE, S.END_CODE, 4), *(p for a, n in copies for p in range(a, a+n, 4))]
        for pc in pcs:
            v = self.w(pc)
            if v >> 26 in (2, 3):
                t = 0x80000000 | (v & 0x3FFFFFF) << 2
                self.assertTrue(lo <= t < hi or t in twins, f'{pc:08X} -> {t:08X}')

    # --- textures and sprites ----------------------------------------------------------------
    def test_common_sprite_records_match_bag2(self):
        # BAG1 kyotu00/kyotu12 (80058FF4 records 0 and 3) = BAG2 g_HudSprites: BAG2 80019878 reads
        # +0xA4 and +0x16 of 80055FCC exactly as his particle routine does on 80058FF4 (Gas-O).
        self.assertEqual(word(self.retail, 0x80019878-0x80010000), 0x96E300A4)
        self.assertEqual(word(self.retail, 0x80019888-0x80010000), 0x96E20016)
        self.assertEqual(word(self.orig, 0x801E2314-S.OLD), 0x24A58FF4)       # addiu a1, a1, -0x700c
        self.assertEqual(word(self.orig, 0x801E2320-S.OLD), 0x94A200A4)       # lhu v0, 0xa4(a1)
        self.assertEqual(word(self.orig, 0x801E2370-S.OLD), 0x94A20016)       # lhu v0, 0x16(a1)
        clut_equal, rows, _ = _research('common_sprites').compare()
        self.assertTrue(clut_equal)
        self.assertEqual(len(rows), 16)
        for k, (u, v, w, h), n in rows:                                       # same puffs, lightly retouched
            self.assertLess(n, w*h//10, k)

    def test_texture_animation_reads_the_loaders_pixel_rect(self):
        # 801E17B4 MoveImage()s a 16x24 frame inside record 1's page every 128 frames, from its
        # runtime pixel rect (+0x28/+0x2A). BAG2's stage loader fills it: 80032874 takes the
        # 80055F64[stage] records, 80032884 jal TimTable_DecompressUpload, whose core 8002FF80 stores
        # the pixel rect at +0x28 (80030270 swr a3, 0x28(s1)).
        self.assertEqual(word(self.orig, 0x801E17D8-S.OLD), 0x24848124)       # a0 = record 1
        self.assertEqual(word(self.orig, 0x801E17F0-S.OLD), 0x94850028)       # lhu a1, 0x28(a0)
        self.assertEqual(word(self.orig, 0x801E1818-S.OLD), 0x9486002A)       # lhu a2, 0x2a(a0)
        self.assertEqual(self.report['stage_mapped']['80058124'], f'{S.TEX+0x30:08X}')
        self.assertEqual(word(self.retail, 0x80032874-0x80010000), 0x24635F64)
        self.assertEqual(word(self.retail, 0x80032884-0x80010000), 0x0C000000 | 0x800302CC >> 2 & 0x3FFFFFF)
        self.assertEqual(word(self.retail, 0x800302EC-0x80010000), 0x0C000000 | 0x8002FF80 >> 2 & 0x3FFFFFF)
        self.assertEqual(word(self.retail, 0x80030270-0x80010000), 0xBA270028)
        # the source frames and the destination stay inside record 1's 64 x 256 page (TIM child 3)
        table = self.orig[0x801E2A28-S.OLD:0x801E2A28-S.OLD+6]
        frames = [(table[2*i], table[2*i+1]) for i in range(3)]
        self.assertEqual(frames, [(0x30, 0x50), (0x20, 0x68), (0x30, 0x68)])
        tims = _research('stage_tims')
        _, _, _, (x, y, w, h), _ = tims.rects(self.kids)[1]
        for u, v in frames+[(8, 0x40)]:
            self.assertTrue(u+16 <= w and v+24 <= h, (u, v))

    def test_tims_stay_in_the_native_stage0_vram(self):
        tims = _research('stage_tims')
        mine = tims.rects(self.kids)
        native = tims.rects(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234]))
        self.assertEqual([r[3] for r in mine], [(512, 0, 64, 256), (576, 0, 64, 256), (640, 0, 8, 256)])
        npix = [r[3] for r in native if r[3][2]]
        for _, _, _, (x, y, w, h), _ in mine:
            self.assertTrue(any(nx <= x and x+w <= nx+nw and ny <= y and y+h <= ny+nh for nx, ny, nw, nh in npix))
        nx = [c for *_, c, _, _ in native]
        lo_y, hi_y = min(c[1] for c in nx), max(c[1]+c[3] for c in nx)
        for i, fl, clut, pix, bpp in mine:
            x, y, w, h = clut
            self.assertTrue(960 <= x and x+w <= 1024 and lo_y <= y and y+h <= hi_y, (i, clut))

    # --- struct fields ----------------------------------------------------------------------
    def test_no_struct_access(self):
        self.assertEqual(S.FIELDS, [])
        self.assertEqual(_research('fieldflow').analyse(), [])

    def test_unchanged_except_explained(self):
        changed = [pc for pc in range(S.OLD, S.OLD+self.size & ~3, 4) if word(self.orig, pc-S.OLD) != self.w(pc)]
        self.assertTrue(changed)
        for pc in changed:
            o, n = word(self.orig, pc-S.OLD), self.w(pc)
            if o >> 26 in (2, 3):
                self.assertEqual(o >> 26, n >> 26, hex(pc))
            else:
                self.assertEqual(o >> 16, n >> 16, f'{pc:08X}: {o:08X} -> {n:08X}')
            self.assertTrue(S.CODE <= pc < S.END_CODE, hex(pc))
        bss = self.full[S.OLD+self.size-S.BASE:S.OLD+self.size+self.bss-S.BASE]
        self.assertEqual(bss, bytes(len(bss)), 'bss ships zeroed')
        tail = self.full[S.END_CODE-S.BASE:S.OLD+self.size-S.BASE]
        self.assertEqual(tail, self.orig[S.END_CODE-S.OLD:self.size], 'literal data unchanged')

    # --- camera -----------------------------------------------------------------------------
    def test_camera_uses_shared_presentation(self):
        from bag1_camera_policy import capped_words   # 2026-11-27: BAG1's score range, no cap
        cam, c = int(self.report['camera_base'], 16), self.report['camera_c']
        update, angle = int(c['FridaCamera_Update'], 16), int(c['FridaCamera_Angle'], 16)
        self.assertEqual(self.slots[0x80013E18], 0x0C000000 | (update >> 2) & 0x3FFFFFF)
        for a, old, new in capped_words('Strike (BAG1) - Stage', cam):
            self.assertEqual(self.at(a), old, hex(a))       # BAG1's own word
        old_angle = int(self.report['camera']['angle'], 16)
        self.assertEqual(struct.unpack('<II', self.at(old_angle, 8)), (0x08000000 | (angle >> 2) & 0x3FFFFFF, 0))
        code = self.at(update, int(c['bytes']))
        consts = {v & 0xFFFF for v in struct.unpack(f'<{len(code)//4}I', code) if v >> 26 in (9, 10, 11)}
        self.assertFalse(consts & {149, 150}, 'intro hold must come from the path header, not a fixed 150')
        from test_stage_actor_scale import execute       # 2026-11-27: BAG1's eye Y, no clamp
        state = int(self.report['camera']['state'], 16)
        shadow = lambda old: state+old-0x800612B0
        for y in (-2548, 0, 127, 128, 900):
            m = {}
            def put(a, v):
                for i, b in enumerate(struct.pack('<I', v & 0xFFFFFFFF)): m[a+i] = b
            get = lambda a: int.from_bytes(bytes(m.get(a+i, 0) for i in range(4)), 'little', signed=True)
            for a, v in ((shadow(0x80061418), -811), (shadow(0x80061418)+4, y), (shadow(0x80061418)+8, 2100),
                         (shadow(0x80061398), -700), (shadow(0x80061398)+4, 700), (shadow(0x80061438), 0)):
                put(a, v)
            calls = []
            execute(self.at(angle, 0x100), m, angle, calls, angle)
            self.assertEqual([get(0x8005E538+i*4) for i in range(3)], [-811, y, 2100])
            self.assertEqual(calls, [0x80017998])

    def test_solo_ticks_come_from_the_jp_chart(self):
        start, frames, beats, _ = self.report['chart']
        self.assertEqual(self.report['solo_ticks'], (16*frames+beats//2)//beats)
        self.assertEqual(self.report['solo_ticks'], 522)

    def test_intro_path_and_28_camera_paths(self):
        import build_frida_stage as bfs
        paths = bfs.clip_list(self.kids[-1])
        self.assertEqual(len(paths), 28)
        own = bfs.clip_list(S.source()[6])
        self.assertEqual(len(own), 1)
        self.assertEqual(paths[0], own[0])
        self.assertEqual(struct.unpack_from('<H', paths[0])[0], 150)
        self.assertEqual(self.report['intro_frames'], 150)
        common = bfs.clip_list(S.source('DFS1/G_COMM_E.DFS')[0])
        self.assertEqual(paths[1:22], common)
        heat = bfs.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])[-1])
        self.assertEqual(paths[22:28], heat[22:28], 'native result paths at 22..27')
        self.assertTrue(all(struct.unpack_from('<H', p)[0] == 60 for p in paths[24:27]))

    def camera_run(self, setup):
        from build_frida_stage import clip_list
        c = self.machine()
        c.blob(0x80110000, clip_list(self.kids[-1])[0])
        c.put(0x80100500, 0x80110000); c.put(0x800C0200+0xA4, 0x80100500)
        c.put(0x8008A2C8, 0x800C0200); c.put(0x8006EE8C, 1); c.put(0x8005FB5A, 600, 2)
        setup(c)
        c.run(int(self.report['camera_c']['FridaCamera_Update'], 16))
        return c

    def pose(self, c):
        return [self.cpu.signed(c.get(a+4*i)) for a in (0x8005E538, 0x8005E4A8) for i in range(3)]

    def test_intro_ends_on_the_bag1_home_shot(self):
        # BAG1 80019774: path 0 over 300 ticks, 30-tick blend to eye (0,752,4000) -> (0,752,0), held.
        extras = int(self.report['camera']['extras'], 16)
        poses = []
        for ticks in (0, 150, 299, 340):
            def setup(c, t=ticks):
                c.put(XA_CLOCK, 400); c.put(extras+0xF0, t)
            poses.append(self.pose(self.camera_run(setup)))
        self.assertEqual(poses[-1], [0, 752, 4000, 0, 752, 0])
        self.assertNotEqual(poses[0], poses[1], 'the fly-in must advance along his path')
        self.assertTrue(all(abs(v) < 30000 for p in poses for v in p), poses)

    def test_restarted_match_replays_the_intro(self):
        extras = int(self.report['camera']['extras'], 16)
        for timer, last, restarted in ((9, 433, True), (434, 433, False), (0, 0, False)):
            def setup(c):
                c.put(XA_CLOCK, 0); c.put(MATCH_TIMER, timer)
                c.put(extras+0xF0, 330); c.put(extras+0xF8, last)
            c = self.camera_run(setup)
            self.assertEqual(c.get(extras+0xF8), timer)
            self.assertEqual(c.get(extras+0xF0), 1 if restarted else 330)
            self.assertEqual(self.pose(c)[:3] == [0, 752, 4000], not restarted)

    def test_attacks_stay_with_the_bag1_director(self):
        extras = int(self.report['camera']['extras'], 16)
        # 2026-11-27 (BAG1_CAMERA.md item 4): BAG1's per-side records from BAG2's per-side states, not the shared
        # owner byte 8005E525: attack_state +0x2C -> 0x08; last_attacker +0x2F != 0xFF with recover_bars +0x22 > 0 -> 0x80.
        MS = 0x8005FC18
        cases = [(side, kind) for side in (0, 1) for kind in ('idle', 'attack', 'down')]
        for side, kind in cases:
            def setup(c):
                c.put(XA_CLOCK, 1000); c.put(extras+0x90, 0, 2)
                for s in (0, 1):
                    c.put(MS + 0x32 * s + 0x2F, 0xFF, 1)
                m = MS + 0x32 * side
                if kind == 'attack':
                    c.put(m + 0x2C, 1, 1)
                elif kind == 'down':
                    c.put(m + 0x2F, side ^ 1, 1); c.put(m + 0x22, 2, 2)
            c = self.camera_run(setup)
            want = {'idle': 0, 'attack': 8, 'down': 0x80}[kind]
            self.assertEqual(c.get(extras+0x46+0x14*side, 2), want, (side, kind))
            self.assertEqual(c.get(extras+0x46+0x14*(side ^ 1), 2), 0, (side, kind))
            self.assertNotEqual(c.get(extras+0x90, 2), 0, f'{side} {kind}: director bypassed')


    def test_director_exit_reaches_bag1s_event_handlers(self):
        # BAG1's win, lose and Fever handlers start at 80018CB4, in place (user requests 2026-11-02).
        from frida_camera import START, EVENTS_START
        base = int(self.report['camera_base'], 16)
        self.assertEqual(self.w(base + EVENTS_START - START) >> 26, 15, 'the handlers start with BAG1 lui v0')

    def test_director_exit_delay_slots_stay_nop(self):
        # docs/PORTING_BAG1.md: nothing may be placed inside the ported director (Hamm's camera C sat
        # in a delay slot of its exit: broken solos, then a bus error after relink). Here the handlers
        # stay in place (test above) and the camera C starts after the whole director block.
        from frida_camera import START, END
        base = int(self.report['camera_base'], 16)
        self.assertGreaterEqual(int(self.report['camera_c']['base'], 16), base+END-START)
        orig = self.bag1[0x80018CB4-0x80010000:0x800196B0-0x80010000]
        mine = self.at(base+0x80018CB4-START, len(orig))
        from frida_camera import BAG1_ONLY
        for i in range(0, len(orig), 4):
            o, n = word(orig, i), word(mine, i)
            if o == n or 0x80018CB4+i in BAG1_ONLY or 0x80019368 <= 0x80018CB4+i < 0x800193B4:
                continue      # frida_camera's documented edits (the Fever close-up targets, 2026-11-27: 19 words)
            if o >> 26 in (2, 3):
                self.assertEqual(o >> 26, n >> 26, hex(0x80018CB4+i))
            else:
                self.assertEqual(o >> 16, n >> 16, f'{0x80018CB4+i:08X}: {o:08X} -> {n:08X}')

    # --- host values ------------------------------------------------------------------------
    def test_slot_addresses_equal_hamms_table(self):
        src = (ROOT/'tools/hamm_stage.py').read_text()
        hamm = re.findall(r'(0x8[0-9A-Fa-f]{7}):', src[src.index('slots={'):src.index('report.update')])
        self.assertEqual([int(k, 16) for k in hamm], list(self.slots))
        s = self.slots
        self.assertEqual((s[0x8005674C], s[0x80056750], s[0x80056754]), (1536, 1536, 1536))
        self.assertEqual([struct.unpack_from('<i', self.bag1, 0x80059494-0x80010000+4*i)[0] for i in range(3)],
                         [1536]*3)
        self.assertEqual(s[0x80055F64], S.TEX)
        self.assertEqual(s[0x8004F280], S.BASE+0x40)
        self.assertEqual([s[k] for k in (0x80052E50, 0x80052E80, 0x80052EB0, 0x80052EE0)],
                         [S.BASE, S.BASE+4, S.BASE+0xC, S.BASE+0x14])
        self.assertEqual(s[0x80052F10], stage_bonus_bridge.ADDRESS)     # lamp bonus request, as native stages
        self.assertEqual(self.at(s[0x80052F10], len(stage_bonus_bridge.CODE)), stage_bonus_bridge.CODE)
        self.assertEqual(self.at(s[0x80052F78], 8), struct.pack('<II', 0x03E00008, 0))
        self.assertEqual(len(s), 14)

    def test_host_values_equal_gasos_except_the_call(self):
        # The added-stage list stores per entry only its per-frame call (AddedStage.call, the low half
        # of a jal into 801C0000..801FFFFF); everything else comes from a shared value block.
        import gaso_stage
        import added_stages
        mine, gaso = list(self.slots.values()), list(gaso_stage.build()[1].values())
        self.assertEqual([i for i in range(14) if mine[i] != gaso[i]], [added_stages.CALL_SLOT])
        self.assertEqual(list(self.slots)[added_stages.CALL_SLOT], 0x80013E18)
        self.assertEqual(mine[added_stages.CALL_SLOT] >> 16, 0x0C07)
        added_stages.low_call(mine[added_stages.CALL_SLOT], 'Strike (BAG1)')

    # --- package ----------------------------------------------------------------------------
    def test_package_fits_the_stage_window(self):
        end = S.BASE+len(self.full)
        self.assertEqual(int(self.report['end'], 16), end)
        self.assertLessEqual(end, S.PACKAGE_LIMIT)                     # the VS loading stack is above it
        import heat1_stage
        self.assertEqual(S.PACKAGE_LIMIT, heat1_stage.PACKAGE_LIMIT)
        self.assertEqual(end, (S.OLD+self.size+self.bss+3) & ~3)      # his body + bss come last
        self.assertEqual(end, 0x801E36D0)                              # 0x130B + 0xC13, word-aligned
        self.assertEqual(struct.unpack_from('<II', self.kids[0], 4), (len(self.full), 0))
        self.assertEqual(int(self.report['copies']['80035A30'], 16), S.PRIVATE)
        camera_end = int(self.report['camera_c']['base'], 16)+self.report['camera_c']['bytes']
        self.assertLessEqual(camera_end, S.OLD)                        # copy + camera stay in the gap
        self.assertLess(int(self.report['camera_base'], 16), int(self.report['camera_c']['base'], 16))
        self.assertGreaterEqual(int(self.report['camera_base'], 16), S.PRIVATE+S.SPRITE_WORLD[1])

    def test_package_children(self):
        fk = S.source()
        self.assertEqual(len(self.kids), 7)
        self.assertEqual(self.kids[2:5], fk[2:5])                  # three TIMs in record order
        self.assertEqual(self.kids[1][:4], b'SEDT')
        self.assertEqual(f.conv.M.parse_model(self.kids[5])[2], len(self.kids[5]))
        # every node keeps its transform; the 30 mesh-reusing nodes became copies of their mesh node
        retail = f.conv.convert(f.kids((S.ROOT/'extracted/BAG1_JPN/STAGE/ST_STRI.DFS').read_bytes())[5])
        was, _, _ = f.conv.M.parse_model(retail)
        now, _, _ = f.conv.M.parse_model(self.kids[5])
        self.assertEqual(sum(n['type'] == 2 for n in was), 30)
        self.assertEqual({n['type'] for n in now}, {1})
        for i, (a, b) in enumerate(zip(was, now)):
            self.assertEqual(a['xform'], b['xform'], i)
            source = was[i + a['ref']] if a['type'] == 2 else a
            for key in ('verts', 'prims'):
                self.assertEqual(source['mesh'][key], b['mesh'][key], (i, key))
        rec = self.at(S.TEX, 4*48)
        for i in range(3):
            self.assertEqual(struct.unpack_from('<I2B4h', rec, 48*i), (0x80010D54, 0, 0, -1, -1, -1, -1))
        self.assertEqual(struct.unpack_from('<I', rec, 3*48)[0], 0x80010D50)
        # BAG1's own block has three records and a terminator (the next stage's at 800581B4)
        self.assertEqual(word(self.bag1, 0x80058F98-0x80010000), S.TEX_RECORDS)
        self.assertEqual(word(self.bag1, 0x80058F9C-0x80010000), S.TEX_RECORDS+4*48)

    # --- chart and song ---------------------------------------------------------------------
    def test_chart_is_the_jp_one(self):
        start, frames, beats, sections = self.report['chart']
        self.assertEqual((start, frames, beats), (920, 6264, 192))
        self.assertEqual(sections, [(32, 0), (16, 1), (16, 2), (8, 1), (8, 2), (8, 1), (8, 2), (64, 0), (16, 2), (16, 1)])
        self.assertEqual(sum(n for n, t in sections), 192)
        self.assertEqual(self.at(S.BASE+0x40, 8), struct.pack('<4H', 920, 6264, 192, 0))
        # the USA chart (800513DC[1] = 800511A4) starts at 955: the JP song needs the JP chart
        usa = word(self.bag1, 0x800513DC+4*S.BAG1_ID-0x80010000)
        self.assertEqual(usa, 0x800511A4)
        self.assertEqual(struct.unpack_from('<3H', self.bag1, usa-0x80010000), (955, 6264, 192))
        draw = self.full[0x500:0x700]
        ws = struct.unpack(f'<{len(draw)//4}I', draw)
        self.assertIn(0x28000000 | 9 << 21 | 11 << 16 | S.HYPE1, ws)          # slti t3, t1, 5000
        self.assertTrue({0x24000000 | 11 << 16 | S.HYPE2, 0x34000000 | 11 << 16 | S.HYPE2} & set(ws))

    def test_song_duration_entry_can_outlast_the_chart(self):
        # BAG1 JP DANCEXA1.XA channel 1 (37.8 kHz stereo 4-bit, EOF on the last sector).
        src = (ROOT/'extracted/BAG1_JPN/XA/DANCEXA1.XA').read_bytes()
        sectors = [i for i in range(0, len(src), 2336) if src[i+1] == 1 and src[i+2] & 4]
        self.assertEqual(len(sectors), 2476)
        self.assertTrue(src[sectors[-1]+2] & 0x80)
        start, frames, beats, _ = self.report['chart']
        seconds = math.ceil(len(sectors)/18.75)
        self.assertEqual(seconds, 133)
        self.assertGreater(seconds*60, start+frames)


if __name__ == '__main__':
    unittest.main()
