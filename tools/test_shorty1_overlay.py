"""Shorty (1G)'s overlay C (decomp/shorty1/overlay/): placement, dead range, MIPS-I hazards, resident references,
and the BAG1 facts it reproduces.

NEW CE test (2026-11-09). Run from tools/:  python -m unittest test_shorty1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA and the PSn00bSDK GCC
(ce_c_functions.toolchain()). Static only: nothing here shows the candies or the pigtails in the running game.
"""
import json
import re
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import shorty1_overlay as so  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_SYOWA1.DFS'
BAG1_P2 = ROOT / 'extracted/BAG1_USA/PLAYER2/P_SYOWA2.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
SHORTY = 5                                # BAG1 id and BAG2 template id
BAG1_BASE = so.USA_BASES[0]
ALLOWLIST = {
    'CompMatrix': (0x8004572C, None), 'SetRotMatrix': (0x80045F4C, None), 'SetTransMatrix': (0x80045FDC, None),
    'SetPolyFT4': (0x8004AE6C, None), 'SetSemiTrans': (0x8004AD9C, None), 'Rand': (0x8004B5DC, None),
    'Sfx_Play': (0x8002D230, None), 'Sfx_PlayOnVoice': (0x8002D050, None), 'RotTransPers': (0x800460AC, None),
    'MoveImage': (0x800482F4, None), 'VectorNormal': (0x8004540C, None), 'ratan2': (0x8004765C, None),
    'Dot3': (0x80035C48, None), 'TransposeMatrix': (0x800462FC, None), 'OrthoFromZ': (0x800478BC, None),
    'g_frame_step': (0x8006EE8C, 4), 'g_paused': (0x8005E7C4, 1), 'g_actor': (0x80060E30, 16),
    'g_screen_mat': (0x8005E4D0, 0x20), 'g_ot': (0x8006EE88, 4), 'g_prim_next': (0x80052E10, 4),
    'g_voices': (0x8006EEE8, 14 * 8), 'g_sin': (0x8004F800, 0x2800), 'g_sfx_pan': (0x80080676, 2),
    'g_tex_slots': (0x800548CC, 0x100), 'g_game_type': (0x8005E6A4, 2),
    'g_match_side': (0x8005FC18, 0x64), 'g_judge_tick': (0x8005FBC8, 1),     # NEW CE parry reflect
}


def word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def bag1_dbi(path):
    import build_frida_model as f
    return next(c for c in f.kids(path.read_bytes()) if c[:4] == b'DBI_')


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN, BAG1_P1)), 'extracted discs not present')
class Shorty1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: so.retail_dbi(row) for row, base in zip(so.TEX_ROWS, so.BASES)}
        cls.alt = {base: so.retail_dbi(row) for row, base in zip(so.ALT_TEX_ROWS, so.BASES)}
        cls.links = {base: so.link_side(base) for base in so.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        d = bag1_dbi(BAG1_P1)
        cls.body1 = d[12:12 + struct.unpack_from('<I', d, 4)[0]]
        cls.resident = so.resident()

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + so.BODY_SIZE]

    def bag1_words(self):
        return struct.unpack('<%dI' % (len(self.body1) // 4), self.body1[:len(self.body1) // 4 * 4])

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_shorty_entry_points_and_rooms(self):
        for base in so.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(so.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in so.ROUTINES:
                        self.assertEqual((off, room), so.ROUTINES[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), so.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            for a, b in spans:
                self.assertTrue(any(lo <= a and b <= hi for lo, hi in so.DEAD))

    def test_entries_are_the_exe_table_entries(self):
        """Her slot copies BAG2 Shorty's rows (template 5): the routines sit where the exe tables point."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(so.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + SHORTY))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, so.LIVE_ENTRIES[role])
                    if role in so.ROLES:
                        self.assertEqual(value, self.names(base)[so.ROLES[role]])

    def test_direct_calls_land_on_her_blocks(self):
        """BAG2 calls this overlay directly for id 5 (her hair, 8002C1EC/8002C1FC) and for an id-12 second actor
        (Columbo, 800308D8/E8 and 8002C0D4/E4): each lands on the matching block, P1 and P2."""
        sites = {'hair (id 5)': (0x8002C1EC, 0x8002C1FC), 'Columbo node map (id 12)': (0x800308D8, 0x800308E8),
                 'Columbo pose (id 12)': (0x8002C0D4, 0x8002C0E4)}
        for role, pair in sites.items():
            for site, base in zip(pair, so.BASES):
                target = 0x80000000 | (tp.word(self.exe, site) & 0x3FFFFFF) << 2
                with self.subTest(role=role, site=f'{site:08X}'):
                    self.assertEqual(tp.word(self.exe, site) >> 26, 3)
                    self.assertEqual(target - base, so.DIRECT_ENTRIES[role])
                    self.assertEqual(target, self.names(base)[so.DIRECT_ROLES[role]])
                    self.assertIn(site, tp.EXE_DIRECT_CALLS)
        self.assertEqual({tp.EXE_DIRECT_CALLS[s] for p in sites.values() for s in p}, {5, 12})
        # the id-5 branch: lbu v1, 4(s2) (id) compared with 5 at 8002C0F0/8002C0F4
        self.assertEqual(tp.word(self.exe, 0x8002C0F0), 0x24020005)
        self.assertEqual(tp.word(self.exe, 0x8002C0F4) >> 16, 0x1062)

    def test_wrappers_are_tail_calls(self):
        for base in so.BASES:
            names = self.names(base)
            for routine, target in (('shorty1_attack', 'shorty1_effect_attack'),
                                    ('shorty1_frame', 'shorty1_effect_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', j(names[target]), 0), f'{routine} is not `j {target}; nop`')
            self.assertEqual(self.blocks(base)['shorty1_columbo_pose'][2], struct.pack('<II', 0x03E00008, 0))
            # Columbo's node map (BAG1 801DA9F0, 2026-11-09): real code now, its BAG1 values as immediates
            off, room, code, text = self.blocks(base)['shorty1_columbo_map']
            words = set(struct.unpack('<%dI' % (text // 4), code[:text]))
            self.assertNotEqual(code[:8], struct.pack('<II', 0x03E00008, 0))
            self.assertLessEqual(len(code), room)
            imms = {w & 0xFFFF for w in words if w >> 26 == 9 and (w >> 21) & 31 == 0}   # addiu rt, zero, imm
            self.assertTrue({12, 8, 7, 5, 16, 14, 13} <= imms, sorted(imms))
            init, text = self.blocks(base)['shorty1_init'][2:4]
            target = (names['shorty1_effect_reset'] >> 2) & 0x3FFFFFF
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} &
                            set(struct.unpack('<%dI' % (text // 4), init[:text])), 'init does not reset the effect')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in so.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_shorty_overlay(self):
        for base in so.BASES:
            counts = so.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in so.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = so.P2
        for at, value in ((0x4700, j(base + 0x200, 3)), (0x4700, base + so.BODY_SIZE + 0x10), (0x4700, base + 0x2000),
                          (0x40, base + 0x3000)):
            body = bytearray(self.body(base))
            struct.pack_into('<I', body, at, value)
            with self.subTest(at=hex(at), value=f'{value:08X}'), self.assertRaises(ValueError):
                so.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x300] ^= 1
        with self.assertRaises(ValueError):
            so.audit_dead_range(bytes(changed), base)

    def test_command_tables_point_past_the_code(self):
        """CommandTableShort/Long rows for id 5 point at her command data (+0x4F64..), outside DEAD."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (SHORTY * row + k))
                if not value:
                    continue
                base = so.P2 if value >= so.P2 else so.P1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertFalse(so.in_dead(value - base))
                    self.assertGreaterEqual(value - base, so.DEAD[-1][1])
                    self.assertLess(value - base, so.BODY_SIZE)

    def test_template_command_lists_repack(self):
        """bag1_commands reads and repacks BAG2 Shorty's lists in place, outside DEAD."""
        import bag1_commands
        for side, base in enumerate(so.BASES):
            body = self.body(base)
            lists = bag1_commands.read_lists(body, base, SHORTY, side)
            self.assertEqual({k: len(v) for k, v in lists.items()}, {0: 74, 1: 74, 2: 74})
            new, allowed = bag1_commands.repack(body, base, SHORTY, side, lists)
            self.assertEqual(bag1_commands.read_lists(new, base, SHORTY, side), lists)
            self.assertEqual(so.dead_bytes(new), so.dead_bytes(body))
            self.assertTrue(all(not so.in_dead(a) and not so.in_dead(b - 1) for a, b in allowed), allowed)

    def test_exe_reads_into_the_window_are_capoeira_only(self):
        """Absolute exe data accesses into her window: only Capoeira's +0x3EA7/+0x3EA8 (id 10 only; they land in
        the hair block, which only her own overlay copy holds)."""
        hits = tp.lui_addresses(self.exe[0x800:], 0x80010000)
        for base in so.BASES:
            mine = [(a, t - base) for a, t in hits if base <= t < base + so.WINDOW]
            self.assertTrue(all(0x80028E68 <= a < 0x80028F40 and t in so.CAPOEIRA_READS for a, t in mine),
                            [(hex(a), hex(t)) for a, t in mine])

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in so.BASES:
            dbi = self.dbi[base]
            new = so.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:12], dbi[:12], 'header (size, bss) unchanged')
            covered = [(o, o + len(c)) for o, c in so.compile_side(base).items()]
            self.assertEqual(covered, list(so.DEAD))
            for i in range(so.BODY_SIZE):
                if not any(a <= i < b for a, b in covered) and new[12 + i] != dbi[12 + i]:
                    self.fail(f'+{i:#x} changed outside the dead ranges')
            for o, c in so.compile_side(base).items():
                self.assertEqual(new[12 + o:12 + o + len(c)], c, hex(o))
            self.assertEqual(new[12 + so.HANDLER_A[0]:12 + so.HANDLER_A[1]], struct.pack('<II', 0x03E00008, 0))
            self.assertEqual(new[12:12 + 0x184], dbi[12:12 + 0x184], 'leading word and table kept')
        changed = bytearray(self.dbi[so.P1])
        changed[12 + so.EFFECT[0] + 8] ^= 1
        with self.assertRaises(ValueError):
            so.install(bytes(changed), so.P1)

    # ---- code and resident references ------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in so.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in so.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in so.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
        self.assertEqual(tool, ALLOWLIST)
        self.assertEqual(set(self.resident), set(ALLOWLIST))

    def test_linked_addresses(self):
        import relayout
        import native_tables
        for name, (address, size) in ALLOWLIST.items():
            got = self.resident[name][0]
            if size is None:
                self.assertEqual(got, address, name)
            elif name == 'g_tex_slots':
                native_tables.layout()
                t = next(t for t in native_tables.TABLES if t.name == 'CharTexSlots')
                self.assertEqual((got, t.new_dims), (t.new, (2, 32)))
            else:
                self.assertEqual(got, relayout.linked(address), name)
        for name in ('g_sin', 'g_prim_next'):
            self.assertEqual(self.resident[name][0], ALLOWLIST[name][0], f'{name}: initialised data stays')

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = so.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in so.SOURCES:
            out = subprocess.run([nm, '-u', str(so.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'shorty1_effect_attack', 'shorty1_effect_frame', 'shorty1_effect_reset', 'shorty1_face',
               'shorty1_hand', 'shorty1_columbo_release', 'shorty1_hair_spring'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in so.BASES:
            blocks = self.blocks(base)
            mine = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
            calls = {self.resident[k][0] for k, v in ALLOWLIST.items() if v[1] is None}
            data = [(a, a + s) for k, (a, s) in self.resident.items() if s]
            inside = lambda a: any(lo <= a < hi for lo, hi in mine)
            for name, (off, room, code, text) in blocks.items():
                at = base + off
                for i in range(text // 4):
                    w = struct.unpack_from('<I', code, 4 * i)[0]
                    if w >> 26 in (2, 3):
                        target = 0x80000000 | (w & 0x3FFFFFF) << 2
                        with self.subTest(side=f'{base:08X}', at=f'{at + 4 * i:08X}', target=f'{target:08X}'):
                            self.assertTrue(inside(target) or target in calls)
                for site, address in tp.lui_addresses(code[:text], at):
                    if not 0x80000000 <= address < 0x80200000:
                        continue
                    with self.subTest(side=f'{base:08X}', at=f'{site:08X}', address=f'{address:08X}'):
                        self.assertTrue(inside(address) or any(lo <= address < hi for lo, hi in data))
                for i in range(text, len(code) - 3, 4):
                    value = struct.unpack_from('<I', code, i)[0]
                    if 0x80000000 <= value < 0x80200000:
                        self.assertTrue(inside(value), f'{name}: data word {value:08X}')

    def test_new_resident_functions_are_bag1_twins(self):
        """TransposeMatrix and the dot product byte-identical; VectorNormal and OrthoFromZ identical apart from
        their calls; ratan2 apart from five words (its tables)."""
        def body(data, address, n):
            return struct.unpack_from(f'<{n}I', data, address - 0x80010000 + 0x800)
        masked = lambda w: w & 0xFC000000 if w >> 26 == 3 else w
        self.assertEqual(body(self.bag1, 0x8004BA1C, 16), body(self.exe, 0x800462FC, 16))
        self.assertEqual(body(self.bag1, 0x80019D0C, 21), body(self.exe, 0x80035C48, 21))
        for a, b, n, same in ((0x8004A5BC, 0x8004540C, 12, 12), (0x8004A0A8, 0x800478BC, 71, 71),
                              (0x8004C45C, 0x8004765C, 93, 88)):
            x, y = body(self.bag1, a, n), body(self.exe, b, n)
            with self.subTest(bag1=f'{a:08X}'):
                self.assertEqual(sum(masked(p) == masked(q) for p, q in zip(x, y)), same)

    def test_sfx_pan_is_bag1s(self):
        """The clip-event sound player sets the pan before Sfx_Play: BAG1 8008760E (80031C7C), BAG2 80080676
        (8002AE50: sh v0, 0x676(s2), s2 = 0x80080000 from 8002ACF8)."""
        self.assertEqual(word(self.bag1, 0x80031C7C), 0xA462760E)
        self.assertEqual(word(self.exe, 0x8002AE50), 0xA6420676)
        self.assertEqual(word(self.exe, 0x8002ACF8), 0x3C128008)

    # ---- BAG1 facts ------------------------------------------------------------------------
    def test_bag1_tables_reach_the_routines_ported(self):
        for name, table in so.BAG1_TABLES.items():
            entry = so.BAG1_ROUTINES[name]
            self.assertEqual(word(self.bag1, table + 4 * SHORTY), entry, name)
            self.assertEqual(word(self.bag1, table + 4 * (14 + SHORTY)) - so.USA_BASES[1], entry - BAG1_BASE, name)

    def test_bag1_static_call_tables(self):
        for table, targets in so.BAG1_STATIC_TABLES.items():
            off = table - BAG1_BASE
            self.assertEqual(struct.unpack_from('<2I', self.body1, off), targets, f'{table:08X}')
        self.assertEqual(self.body1[0x801DD4E8 - BAG1_BASE:0x801DD4EB - BAG1_BASE], bytes((2, 6, 7)))
        self.assertIn('candy_colors[3] = {2, 6, 7}', (so.SOURCE_DIR / 'shorty1_attack.c').read_text())

    def test_bag1_exe_calls_her_overlay_directly(self):
        """BAG1 80031194 (id 5, side 0): jal 801DC6F4, the hair; 800392B8 (id 12, side 0): jal 801DA9F0, Columbo's
        node map (not ported)."""
        for site, target in so.BAG1_DIRECT.items():
            self.assertEqual(word(self.bag1, site), j(target, 3), f'{site:08X}')
        self.assertEqual(word(self.bag1, 0x800310B4), 0x24020005)          # li v0, 5 before the id-5 branch
        self.assertEqual(word(self.bag1, 0x800392A4), 0x2402000C)          # li v0, 12

    def test_columbo_jump_moves_his_pose_frame(self):
        """Columbo's jump writes the translation of the frame the pose branch passes to the pose: BAG1 +0x4388
        (+0x439C..), BAG2 +0x14A4 (+0x14B8..), which is also what BAG2 Shorty's own Columbo jump writes. The C is
        released (COLUMBO_RELEASE 1) and keeps both games' game-type test."""
        self.assertEqual(word(self.bag1, 0x800310E8), 0x26654388)        # addiu a1, s3, 0x4388 (Kelly's branch)
        self.assertEqual(word(self.bag1, 0x80031164), 0x26654388)        # the same frame on Shorty's branch
        self.assertEqual(word(self.exe, 0x8002C1AC), 0x264214A4)         # addiu v0, s2, 0x14a4 (id-5 pose branch)
        self.assertEqual(word(self.exe, 0x8002C1B0), 0x00402821)         # move a1, v0
        body = self.body(so.P1)
        at = lambda a: struct.unpack_from('<I', body, a - so.P1)[0]
        self.assertEqual(at(0x801CE950), 0xAC8214B8)                     # BAG2 Shorty's release: his +0x14B8/BC/C0
        self.assertEqual(at(0x801CE964), 0xAC8214BC)
        self.assertEqual(at(0x801CE978), 0xAC8214C0)
        self.assertEqual(at(0x801CE8E4) & 0xFFFF, 0xE6A4)                # lh a0, -0x195c(v0): game type 8005E6A4
        self.assertEqual(at(0x801CE8E8), 0x24030004)                     # == 4 -> return
        self.assertEqual(struct.unpack_from('<I', self.body1, 0x801DAEE0 - BAG1_BASE)[0] & 0xFFFF, 0x1560)
        self.assertEqual(struct.unpack_from('<I', self.body1, 0x801DAF80 - BAG1_BASE)[0], 0xAC62439C)
        src = (so.SOURCE_DIR / 'shorty1_attack.c').read_text(encoding='utf-8')
        self.assertIn('#define COLUMBO_RELEASE 1', src)
        self.assertIn('#define CHAR_POSE_X      0x14B8', src)
        self.assertFalse('CHAR_FRAME_Y' in src, 'no code on the old frame translation +0x14D8..')
        self.assertEqual(so.GLOBALS['g_game_type'][::2], (0x8005E6A4, 0x80061560))

    def test_normalize_uses_unshifted_gte_commands(self):
        """BAG1 801DC408 squares with SQR(0) and scales with GPF0 (sf = 0): no >> 12 on either product. The first C
        shifted both, which made every pigtail axis 64 times too short (found at runtime on Kelly (1G), 2026-11-10)."""
        at = lambda a: struct.unpack_from('<I', self.body1, a - BAG1_BASE)[0]
        self.assertEqual(at(0x801DC414), 0x4AA00428)
        self.assertEqual(at(0x801DC49C), 0x4B90003D)
        src = (so.SOURCE_DIR / 'shorty1_hair.c').read_text(encoding='utf-8')
        self.assertIn('sum = x * x + y * y + z * z;', src)
        self.assertIn('v[0] = (x * f) >> shift;', src)

    def test_columbo_gets_the_clip_aliases(self):
        """His actor has its own clip tables (Actor_LoadCompanion 80030704), built by the same loader routines as hers
        (800123E8 / 80012418 / 80012490: an empty slot of the clip block = null clip, 0 frames). Once released he
        repeats her clip requests, and an empty slot divides by 0 in 8002AA5C (`break` 8002AB14: the match froze at
        her clip 12, runtime 2026-11-10). Both node maps call the shared aliasing."""
        self.assertEqual(word(self.exe, 0x800307E8), j(0x800123E8, 3))        # companion: the same three builders
        self.assertEqual(word(self.exe, 0x80030818), j(0x80012418, 3))
        self.assertEqual(word(self.exe, 0x8003082C), j(0x80012490, 3))
        self.assertEqual(word(self.exe, 0x80030B28), j(0x800123E8, 3))        # main actor
        self.assertEqual(word(self.exe, 0x8002AB14) & 0xFC00003F, 0x0000000D)  # break after divu by the frame count
        for base in so.BASES:
            target = j(self.names(base)['clip_aliases'], 3)
            for routine in ('shorty1_node_map', 'shorty1_columbo_map'):
                code = self.blocks(base)[routine][2]
                words = struct.unpack(f'<{len(code) // 4}I', code[:len(code) // 4 * 4])
                self.assertIn(target, words, (hex(base), routine))

    def test_rsqrt_table_is_the_overlays(self):
        src = (so.SOURCE_DIR / 'shorty1_hair.c').read_text()
        table = re.search(r'rsqrt_table\[192\] = \{(.*?)\};', src, re.S).group(1)
        values = [int(v, 16) for v in re.findall(r'0x[0-9A-F]{4}', table)]
        self.assertEqual(values, list(struct.unpack_from('<192h', self.body1, 4)))
        self.assertEqual(self.body1[4:0x184], self.body(so.P1)[4:0x184])

    def test_node_map_data_is_bag1(self):
        maps = json.loads((ROOT / 'notes/frida_port_research/overlays/bag1_maps.json').read_text())['SYOW']
        for costume in ('0', '1'):
            self.assertEqual(maps[costume]['extra'], {'0x36f2': 12, '0x36f3': 8})
        names = self.names(so.P1)
        code = self.blocks(so.P1)['shorty1_node_map'][2]
        at = names['track_map'] - so.P1 - so.ROUTINES['shorty1_node_map'][0]
        self.assertEqual(list(code[at:at + 30]), maps['0']['roots12'])
        self.assertEqual(list(code[at + 30:at + 60]), maps['0']['root3'])
        self.assertIn('{12, 8, 7, 5}', (so.SOURCE_DIR / 'shorty1_overlay.c').read_text())

    def test_hand_codes_are_bag1s(self):
        """The codes 801DAA9C compares with: 0, 0x65..0x67, 0x6B..0x6D, 0x5DC, 0x10000, 0x10001."""
        words = self.bag1_words()
        lo, hi = (0x801DAA9C - BAG1_BASE) // 4, (0x801DAED0 - BAG1_BASE) // 4
        imm = {w & 0xFFFF for w in words[lo:hi] if w >> 26 in (9, 11) and (w >> 21) & 31 in (0, 5)}
        self.assertTrue({0x65, 0x66, 0x6B, 0x6C, 0x6D, 0x5DC} <= imm, sorted(map(hex, imm)))
        self.assertEqual(so.HAND_CODES, {0, 101, 102, 103, 107, 108, 109, 1500})

    def test_bag1_clips_send_1500_and_attack_1(self):
        import build_frida_model as f
        clips, _ = f.anim.clip_list(f.kids(BAG1_P2.read_bytes())[1])
        seen = {}
        for i, b in enumerate(clips):
            if len(b) < 8 or not struct.unpack_from('<I', b)[0]:
                continue
            o = struct.unpack_from('<I', b)[0]
            r = o + struct.unpack_from('<I', b, o)[0]
            p = r + 4 + 2 * struct.unpack_from('<H', b, r + 2)[0]
            while struct.unpack_from('<H', b, p)[0]:
                t, fr, v = struct.unpack_from('<3H', b, p)
                p += 6
                if t != 2:
                    seen.setdefault((t, v), []).append(i)
        self.assertEqual(seen, {(1, 1500): [44], (0x10, 1): [63]})
        self.assertLessEqual({v for (t, v) in seen if t == 1}, so.HAND_CODES)
        self.assertEqual({v for (t, v) in seen if t == 0x10}, so.ATTACK_EVENTS)

    def test_sounds_are_her_renumbered_bank(self):
        """Her overlay plays 0x1504 and 0x1507 (Sfx_Play 800350E4 x5, Sfx_PlayOnVoice 80034F40 x2); the C plays
        their 0x29xx numbers and nothing else."""
        words = self.bag1_words()
        calls = [0x80000000 | (w & 0x3FFFFFF) << 2 for w in words if w >> 26 == 3]
        self.assertEqual((calls.count(0x800350E4), calls.count(0x80034F40)), (5, 2))
        ids = {w & 0xFFFF for w in words if w >> 26 == 9 and (w >> 21) & 31 == 0 and 0x1500 <= w & 0xFFFF < 0x1600}
        self.assertEqual(ids, set(so.SFX))
        src = (so.SOURCE_DIR / 'shorty1_attack.c').read_text()
        self.assertIn('#define SFX_JUMP         0x2904', src)
        self.assertIn('#define SFX_LAND         0x2907', src)
        self.assertEqual(so.SFX, {k: k - 0x1500 + 0x2900 for k in so.SFX})

    def test_bag1_per_id_facts(self):
        """Actor scale 122, victim reaction (202, 1), winner voice 0x1506."""
        u8 = lambda a: self.bag1[a - 0x80010000 + 0x800]
        self.assertEqual(u8(0x800558FC + SHORTY), so.BAG1_SCALE)
        self.assertEqual((u8(0x80054E78 + 2 * SHORTY), u8(0x80054E78 + 2 * SHORTY + 1)), so.VICTIM)
        self.assertEqual(struct.unpack_from('<H', self.bag1, 0x80054E3C + 2 * SHORTY - 0x80010000 + 0x800)[0],
                         so.WINNER_VOICE)
        for name in ('shorty1_attack.c', 'shorty1_hair.c'):
            self.assertIn('BAG1_SHORTY_SCALE 122', (so.SOURCE_DIR / name).read_text())

    def test_bag1_layout(self):
        d = bag1_dbi(BAG1_P1)
        self.assertEqual(struct.unpack_from('<II', d, 4), (11660, 1226))


if __name__ == '__main__':
    unittest.main()
