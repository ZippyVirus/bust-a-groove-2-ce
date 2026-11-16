"""Capoeira (1G)'s overlay C (decomp/capoeira1/overlay/): placement on BAG2 Capoeira's layout, dead range,
MIPS-I hazards, resident references, the BAG1 facts it reproduces, the executable's pair bytes, and differential
runs of BAG1's own code against the compiled C in unicorn (node map, hand codes, init, the beam frame by frame
with its packets, the reflect).

NEW CE test (2026-11-13). Run from tools/:  python -m unittest test_capoeira1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (and BAG1_JPN for the region check), the PSn00bSDK
GCC (BAG2_MIPS_BIN) and unicorn (the differential runs skip without it).
"""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import capoeira1_overlay as co  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402
from test_kittyn1_overlay import Machine, kids, mask, word  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_US_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_US_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KAPOA1.DFS'
BAG1_US_P2 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KAPOB1.DFS'
BAG1_US_C2 = ROOT / 'extracted/BAG1_USA/PLAYER3E/P_KAPOA3.DFS'
BAG1_JP_P1 = ROOT / 'extracted/BAG1_JPN/PLAYER1/P_KAPOA1.DFS'
BAG1_US_MODEL = ROOT / 'extracted/BAG1_USA/PLAYER2/P_KAPOA2.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
CAPO = 10                                 # BAG1 id and BAG2 template id
BAG1_BASE = co.USA_BASES[0]


def dbi_of(path):
    return next(c for c in kids(path.read_bytes()) if c[:4] == b'DBI_')


def body_of(path):
    d = dbi_of(path)
    return d[12:12 + struct.unpack_from('<I', d, 4)[0]]


def j(target):
    return 0x08000000 | (target >> 2) & 0x3FFFFFF


def clip_events(clip):
    if len(clip) < 8 or not struct.unpack_from('<I', clip)[0]:
        return []
    o = struct.unpack_from('<I', clip)[0]
    r = o + struct.unpack_from('<I', clip, o)[0]
    p = r + 4 + 2 * struct.unpack_from('<H', clip, r + 2)[0]
    out = []
    while struct.unpack_from('<H', clip, p)[0]:
        out.append(struct.unpack_from('<3H', clip, p))
        p += 6
    return out


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_US_EXE, BAG2_BIN, BAG1_US_P1)),
                     'extracted discs not present')
class Capoeira1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: co.retail_dbi(row) for row, base in zip(co.TEX_ROWS, co.BASES)}
        cls.links = {base: co.link_side(base) for base in co.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.us = BAG1_US_EXE.read_bytes()
        cls.us_body = body_of(BAG1_US_P1)
        cls.images = {}

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + co.BODY_SIZE]

    def image(self, base):
        if base not in self.images:
            img = bytearray(self.body(base))
            for off, code in co.compile_side(base).items():
                img[off:off + len(code)] = code
            self.images[base] = bytes(img)
        return self.images[base]

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_capoeira_entry_points_and_rooms(self):
        for base in co.BASES:
            blocks, spec = self.blocks(base), co.routines(base)
            self.assertEqual(set(blocks), set(spec) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in spec:
                        self.assertEqual((off, room), spec[name][:2])
                        self.assertEqual(self.names(base)[name], base + off)
            self.assertEqual(blocks['effect'][0], 4)

    def test_entries_are_the_exe_table_entries(self):
        """His slot copies BAG2 Capoeira's rows (template 10): the routines sit where the exe tables point, the
        same offset on both sides."""
        seen = set()
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            seen.add(role)
            for side, base in enumerate(co.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + CAPO))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, co.entries(base)[role])
                    self.assertEqual(value, self.names(base)[co.ROLES[role]])
        self.assertEqual(seen, set(co.ROLES))

    def test_no_direct_exe_call_for_capoeira(self):
        self.assertNotIn(CAPO, set(tp.EXE_DIRECT_CALLS.values()))

    def test_wrappers_are_tail_calls(self):
        for base in co.BASES:
            names = self.names(base)
            for routine, target in (('capoeira1_attack', 'capoeira1_effect_attack'),
                                    ('capoeira1_frame', 'capoeira1_frame_hook'),
                                    ('capoeira1_handler_a', 'capoeira1_pair_pre_pose')):
                self.assertEqual(self.blocks(base)[routine][2], struct.pack('<II', j(names[target]), 0))

    def test_both_sides_are_the_same_code(self):
        a, b = (self.image(base)[4:co.CODE_END] for base in co.BASES)
        wa = struct.unpack(f'<{len(a) // 4}I', a)
        wb = struct.unpack(f'<{len(b) // 4}I', b)
        self.assertEqual([mask(w) for w in wa], [mask(w) for w in wb])

    def test_dead_range_audit(self):
        for base in co.BASES:
            counts = co.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 50)

    def test_audit_rejects_changed_bytes_and_a_live_reference(self):
        body = bytearray(self.body(co.P1))
        body[0x100] ^= 1
        with self.assertRaises(ValueError):
            co.audit_dead_range(bytes(body), co.P1)
        body = bytearray(self.body(co.P1))
        struct.pack_into('<I', body, co.CODE_END + 4, j(co.P1 + 0x200) | 0x04000000)   # a jal from live bytes
        with self.assertRaises(ValueError):
            co.audit_dead_range(bytes(body), co.P1)

    def test_costume2_rows_hold_the_same_overlay(self):
        for row, alt in zip(co.TEX_ROWS, co.ALT_TEX_ROWS):
            self.assertEqual(co.retail_dbi(row), co.retail_dbi(alt))

    def test_command_lists_kept_and_repack(self):
        import bag1_commands
        for side, base in enumerate(co.BASES):
            body = self.image(base)
            self.assertEqual(body[co.CODE_END:], self.body(base)[co.CODE_END:])
            _, allowed = bag1_commands.repack(body, base, CAPO, side, {})
            self.assertEqual(min(a for a, _ in allowed), co.CODE_END)

    def test_install(self):
        for base in co.BASES:
            out = co.install(self.dbi[base], base)
            self.assertEqual(out[:12], self.dbi[base][:12])
            self.assertEqual(out[12:12 + co.BODY_SIZE], self.image(base))
        with self.assertRaises(ValueError):
            co.install(self.dbi[co.P1], co.P2)

    def test_no_load_delay_or_hilo_hazards(self):
        for base in co.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                self.assertEqual(co.hazards(code[:text], base + off), [], name)

    def test_references_stay_in_the_window_or_resident(self):
        """Every jal in the compiled code goes to his own code or a resident function the tool names; every lui
        pair address is his own block, a resident global (linked) or his pair bytes."""
        res = co.resident(co.P2)
        funcs = {a for n, (a, s) in res.items() if s is None}
        for name, (off, room, code, text) in self.blocks(co.P2).items():
            for k in range(0, text, 4):
                w = struct.unpack_from('<I', code, k)[0]
                if w >> 26 == 3:
                    t = 0x80000000 | (w & 0x3FFFFFF) << 2
                    self.assertTrue(co.P2 <= t < co.P2 + co.CODE_END or t in funcs, f'{name}+{k:#x} jal {t:08X}')

    def test_pair_bytes_written_where_the_exe_reads_them(self):
        """Main 80028E64..80028F28 reads +0x3EA7 / +0x3EA8 of the side's window (P1 801D03B7/8, P2 801D7A0B/C) for
        raw id 10; BAG2 Capoeira's Event writes them; BAG1's exe reads its overlay's 801DB230/1 the same way."""
        reads = {0x80028E68: 0x801D03B7, 0x80028E8C: 0x801D03B7, 0x80028E98: 0x801D03B8, 0x80028EBC: 0x801D03B8,
                 0x80028ECC: 0x801D7A0B, 0x80028EF0: 0x801D7A0B, 0x80028EFC: 0x801D7A0C, 0x80028F20: 0x801D7A0C}
        for at, target in reads.items():
            self.assertEqual(tp.word(self.exe, at) & 0xFFFF, target & 0xFFFF, hex(at))
        for base in co.BASES:
            self.assertIn(base + co.PAIR_HANDS, (0x801D03B7, 0x801D7A0B))
            self.assertLess(co.PAIR_HANDS + 2, co.BODY_SIZE + co.RETAIL_BSS + 1, 'inside the bss')
        self.assertEqual(word(self.us, 0x800306F4), 0x9042B230)            # lbu v0, -0x4DD0(v0): 801DB230
        self.assertEqual(word(self.us, 0x80030704), 0x9063B231)            # lbu v1, -0x4DCF(v1): 801DB231

    # ---- BAG1 facts --------------------------------------------------------------------------------------------
    def test_resident_functions_are_bag1_twins(self):
        def fn(data, a, n):
            return [mask(word(data, a + 4 * k)) for k in range(n)]
        for name, (bag2, bag1, why) in co.FUNCTIONS.items():
            if bag1 is None or 'runtime-tested' in why:
                continue
            n = 0
            while word(self.us, bag1 + 4 * n) != 0x03E00008:
                n += 1
            with self.subTest(name=name):
                self.assertEqual(fn(self.exe, bag2, n + 2), fn(self.us, bag1, n + 2))

    def test_bag1_overlay_calls_exactly_these_functions(self):
        body = self.us_body
        called = {0x80000000 | (w & 0x3FFFFFF) << 2 for w in struct.unpack(f'<{len(body) // 4}I', body)
                  if w >> 26 == 3}
        exe = {t for t in called if not BAG1_BASE <= t < BAG1_BASE + len(body)}
        beam = ('SetRotMatrix', 'SetTransMatrix', 'Sfx_Play', 'RotTransPers', 'SetDrawMove', 'SetDrawTPage')
        self.assertEqual(exe, {co.FUNCTIONS[n][1] for n in beam})

    def test_bag1_tables_reach_the_routines_ported(self):
        for name, table in co.BAG1_TABLES.items():
            self.assertEqual(word(self.us, table + 4 * CAPO), co.BAG1_ROUTINES[name], name)
            self.assertEqual(word(self.us, table + 4 * (14 + CAPO)) - co.USA_BASES[1],
                             co.BAG1_ROUTINES[name] - BAG1_BASE, name)

    def test_bag1_overlay_copies(self):
        """P_KAPOA3 (costume 2) holds the same overlay; P_KAPOB1 is the same code linked at 801DDF94 that reads
        side 0's record (8006875E) where P1 reads side 1's (80068772); the JP overlay is another compile."""
        self.assertEqual(dbi_of(BAG1_US_C2), dbi_of(BAG1_US_P1))
        p2 = body_of(BAG1_US_P2)
        self.assertEqual(len(self.us_body), co.USA_BODY)
        self.assertEqual(len(p2), co.USA_BODY)
        n = len(p2) // 4
        self.assertEqual([mask(w) for w in struct.unpack_from(f'<{n}I', p2)][1:],
                         [mask(w) for w in struct.unpack_from(f'<{n}I', self.us_body)][1:])
        self.assertEqual(struct.unpack_from('<I', self.us_body, 0x801DA9D4 - BAG1_BASE)[0] & 0xFFFF, 0x8772)
        self.assertEqual(struct.unpack_from('<I', p2, 0x801DA9D4 - BAG1_BASE)[0] & 0xFFFF, 0x875E)
        if BAG1_JP_P1.exists():
            self.assertNotEqual(dbi_of(BAG1_JP_P1), dbi_of(BAG1_US_P1))

    def test_bag1_per_id_facts(self):
        b = lambda a, n: self.us[a - 0x80010000 + 0x800:a - 0x80010000 + 0x800 + n]
        self.assertEqual(b(0x800558FC + CAPO, 1)[0], co.BAG1_SCALE)
        self.assertEqual(tuple(b(0x80054E78 + 2 * CAPO, 2)), co.VICTIM)
        self.assertEqual(struct.unpack('<H', b(0x80054E3C + 2 * CAPO, 2))[0], co.WINNER_VOICE)
        # BAG1 80022590: effect 0xFF skips the effect call
        self.assertEqual(word(self.us, 0x80022590), 0x240200FF)
        self.assertEqual(word(self.us, 0x8002259C) >> 16, 0x1062)          # beq v1, v0
        # BAG2 Capoeira's own row is (200, 0): state 200 and no effect (Match_UpdateFrame: effect 0 = none)
        e = self.exe[0x800527D0 - 0x80010000 + 0x800 + 2 * CAPO:][:2]
        self.assertEqual(tuple(e), co.BAG2_VICTIM)

    def test_clip_events_are_bag1s(self):
        """His clips send hand codes 4, 5 (clip 62) and the attack event (type 0x10, value 0) at clip 63 frame 1;
        his overlay plays sound 0x1A05 (renumbered with his bank)."""
        import build_frida_model as f
        own, _ = f.anim.clip_list(kids(BAG1_US_MODEL.read_bytes())[1])
        hands = {(i, e[1], e[2]) for i, c in enumerate(own) for e in clip_events(c) if e[0] == 1}
        attacks = {(i, e[1], e[2]) for i, c in enumerate(own) for e in clip_events(c) if e[0] == 0x10}
        self.assertEqual({v for _, _, v in hands}, co.CLIP_HAND_CODES)
        self.assertEqual(attacks, {(*co.ATTACK_CLIP_FRAME, 0)})
        self.assertLessEqual(co.CLIP_HAND_CODES, co.HAND_CODES)
        self.assertEqual(struct.unpack_from('<I', self.us_body, 0x801DAA98 - BAG1_BASE)[0], 0x24041A05)
        self.assertIn(0x1A05, co.SFX)

    def test_second_alien_is_model_child_2(self):
        """BAG1 P_KAPOA2 = [model, clips, model]: child 2 is the second alien (byte-identical to child 0); BAG1's
        exe makes it a companion for id 10 (80039650) and BAG2's for id 10 (80030EE0); neither overlay draws it."""
        k = kids(BAG1_US_MODEL.read_bytes())
        self.assertEqual(len(k), 3)
        self.assertEqual(k[0], k[2])
        self.assertEqual(word(self.us, 0x80039650), 0x2402000A)
        self.assertEqual(word(self.exe, 0x80030EE0), 0x2402000A)

    # ---- differential runs: BAG1's own code against the C ---------------------------------
    C, OPP, NODES = 0x80100000, 0x80108000, 0x80110000

    def bag2_machine(self, base=None):
        base = base or co.P2
        m = Machine(self.exe)
        m.write(base, self.image(base))
        m.r = {k: v[0] for k, v in co.resident(base).items()}
        m.names = self.names(base)
        return m

    def test_node_map_matches_bag1_by_execution(self):
        try:
            m1, m2, m3 = Machine(self.us), self.bag2_machine(), Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        C = self.C
        m1.write(BAG1_BASE, self.us_body)
        m1.write(C + 0x36B4, b'\xff' * 0x40)
        m1.call(co.BAG1_ROUTINES['node_map'], C)
        bag1 = m1.read(C, 0x3700)
        m2.write(C + 0x7CC, b'\xff' * 0x42)
        for k, at in enumerate((0x824, 0x828, 0x82C)):
            m2.w32(C + at, 0x80140000 + k * 0x1000)
        m2.call(m2.names['capoeira1_node_map'], C)
        bag2 = m2.read(C, 0x900)
        self.assertEqual(bag2[0x7CC:0x7CC + 30], bag1[0x36B4:0x36B4 + 30])
        self.assertEqual(bag2[0x7EA:0x7EA + 30], bag1[0x36D2:0x36D2 + 30])
        self.assertEqual(bag1[0x36F2:0x36F4], bytes((12, 8)))
        self.assertEqual(bag2[0x80A:0x80E], bytes((12, 8, 7, 5)))
        m3.write(co.P2, self.body(co.P2))
        m3.write(C + 0x7CC, b'\xff' * 0x42)
        m3.call(co.P2 + co.ENTRIES['Init'], C)
        self.assertEqual(m3.read(C + 0x7CC, 0x42), bag2[0x7CC:0x7CC + 0x42], 'BAG2 Capoeira writes the same')

    def hand_state(self, m, c, nodes, stride, child, base_off, root3, pair):
        kids_ = []
        for arm in (14, 17):
            p = m.r32(nodes + arm * stride + child)
            kids_.append((p - nodes) // stride if p else None)
        return kids_, tuple(m.read(c + root3, 14)), tuple(m.read(pair, 2))

    def test_hand_codes_match_bag1_by_execution(self):
        """BAG1 801DAF60, the compiled capoeira1_hand and BAG2 Capoeira's own Event 801D64B0, codes 0..8 in a
        sequence: arm children, root-3 entries and the two pair bytes (BAG1 801DB230/1, BAG2 +0x3EA7/8)."""
        try:
            m1, m2, m3 = Machine(self.us), self.bag2_machine(), Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        C = self.C
        m1.write(BAG1_BASE, self.us_body)
        m3.write(co.P2, self.body(co.P2))
        for m in (m2, m3):
            m.w32(C + 0x28, self.NODES)
        seq = [0, 1, 4, 2, 5, 3, 6, 7, 8, 0, 6, 3]
        for code in seq:
            m1.call(co.BAG1_ROUTINES['hand'], C, code)
            m2.call(m2.names['capoeira1_hand'], C, code)
            m3.call(co.P2 + co.ENTRIES['Event'], C, code)
            a = self.hand_state(m1, C, C + 0x14, 0x100, 0xE8, 0, 0x36D2, co.BAG1_ROUTINES['pair_hands'])
            b = self.hand_state(m2, C, self.NODES, 0xB0, 0x98, 0, 0x7EA, co.P2 + co.PAIR_HANDS)
            n = self.hand_state(m3, C, self.NODES, 0xB0, 0x98, 0, 0x7EA, co.P2 + co.PAIR_HANDS)
            with self.subTest(code=code):
                self.assertEqual(a, b)
                self.assertEqual(n, b)

    def test_init_makes_bag1s_node_copies(self):
        try:
            m1, m2 = Machine(self.us), self.bag2_machine()
        except ImportError:
            self.skipTest('unicorn not installed')
        C = self.C
        m1.write(BAG1_BASE, self.us_body)
        for n in range(23):
            m1.write(C + 0x14 + n * 0x100, bytes((n * 7 + k) & 0xFF for k in range(0x2C)))
            m2.write(self.NODES + n * 0xB0, bytes((n * 7 + k) & 0xFF for k in range(0x2C)))
        m2.w32(C + 0x28, self.NODES)
        m1.call(co.BAG1_ROUTINES['init'], C)
        m2.call(m2.names['capoeira1_init'], C)
        for n in (19, 20, 21, 22):
            a = m1.read(C + 0x14 + n * 0x100, 0x2C)
            b = m2.read(self.NODES + n * 0xB0, 0x2C)
            self.assertEqual(a, b, n)
        self.assertEqual(m2.read(C, 3), b'\1\1\1', 'BAG2 Setup turns the actor (and the companion) on')

    # ---- the beam ---------------------------------------------------------------------------------------------
    PRIMS, OT = 0x80150000, 0x80160000
    SFX_LOG = []

    @staticmethod
    def rtp(m):
        vx, vy, vz = struct.unpack('<3h', m.read(m.reg('a0'), 6))
        sx, sy = (vx >> 2) + 256, (vy >> 3) + 120
        m.w32(m.reg('a1'), (sy & 0xFFFF) << 16 | sx & 0xFFFF)
        m.w32(m.reg('a3'), 0)
        return 0x200 + (vz >> 4)

    @staticmethod
    def draw_move(m):
        r = m.read(m.reg('a1'), 8)
        m.write(m.reg('a0'), struct.pack('<I', 5 << 24) + r + struct.pack('<4h', m.reg('a2') & 0xFFFF,
                                                                          m.reg('a3') & 0xFFFF, 0x7777, 0x1234)
                + bytes(4))

    @staticmethod
    def tpage(m):
        m.write(m.reg('a0'), struct.pack('<II', 1 << 24, 0xE1000000 | m.reg('a1') << 10 | m.reg('a2') << 9
                                         | m.reg('a3') & 0x1FF))

    def beam_machines(self):
        m1, m2 = Machine(self.us), self.bag2_machine()
        m1.write(BAG1_BASE, self.us_body)
        for m, sfx, rtp, mv, tpg, funcs in (
                (m1, 0x800350E4, 0x8004B47C, 0x8004FC1C, 0x8004FBEC, (0x8004AFFC, 0x8004B08C)),
                (m2, m2.r['Sfx_Play'], m2.r['RotTransPers'], m2.r['SetDrawMove'], m2.r['SetDrawTPage'],
                 (m2.r['SetRotMatrix'], m2.r['SetTransMatrix'], m2.r['CompMatrix']))):
            m.sfx = []
            m.stubs[sfx] = lambda mm: mm.sfx.append(mm.reg('a0') & 0xFFFF)
            m.stubs[rtp] = self.rtp
            m.stubs[mv] = self.draw_move
            m.stubs[tpg] = self.tpage
            for a in funcs:
                m.stubs[a] = lambda mm: None
        # BAG1 world
        m1.write(self.C + 3, b'\0')
        m1.write(self.OPP + 3, b'\1')
        m1.w32(0x80069390, self.C)
        m1.w32(0x80069398, self.OPP)
        m1.w32(0x800774E8, 1)
        m1.write(0x800674A4, b'\0')
        m1.w32(0x800774E4, self.OT)
        m1.w32(0x80056D48, self.PRIMS)
        m1.write(0x80051B74, self.us[0x80051B74 - 0x80010000 + 0x800:][:0x2800])
        # BAG2 world (linked globals)
        r = m2.r
        for c, side in ((self.C, 0), (self.OPP, 1)):
            m2.write(c + 5, bytes((side,)))
            m2.write(c + 0x14C4, struct.pack('<10h3i', 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0))
        m2.w32(r['g_actor'], self.C)
        m2.w32(r['g_actor'] + 8, self.OPP)
        m2.w32(r['g_frame_step'], 1)
        m2.write(r['g_paused'], b'\0')
        m2.write(r['g_judge_tick'], b'\0')
        m2.w32(r['g_ot'], self.OT)
        m2.w32(r['g_prim_next'], self.PRIMS)
        m2.write(r['g_sin'], self.exe[0x8004F800 - 0x80010000 + 0x800:][:0x2800])
        return m1, m2

    def set_frame(self, m1, m2, f, pos, paused, judge, hit, parity):
        m1.write(self.OPP + 0x36F4, struct.pack('<3i', *pos))
        m2.write(self.OPP + 0x810, struct.pack('<3i', *pos))
        m1.write(0x800674A4, bytes((paused,)))
        m2.write(m2.r['g_paused'], bytes((paused,)))
        m1.w32(0x800674A8, parity)
        m2.w32(m2.r['g_frame_parity'], parity)
        m1.w32(0x80068704, 2 if judge else 0)
        m1.write(0x80068772, struct.pack('<H', 0x80 if hit else 0))
        m2.write(m2.r['g_judge_tick'], bytes((judge,)))
        m2.write(m2.r['g_match_side'] + 0x32 + 0x2D, bytes((1 if hit and judge else 0,)))
        for m in (m1, m2):
            m.write(self.OT, struct.pack('<I', 0x00FFFFFF) * 0x1001)
        m1.w32(0x80056D48, self.PRIMS)
        m2.w32(m2.r['g_prim_next'], self.PRIMS)
        for m in (m1, m2):
            m.write(self.PRIMS, bytes(0x4000))

    def run_beam(self, frames, n, judge_at, hit, path, paused_at=()):
        m1, m2 = self.beam_machines()
        m2.call(m2.names['capoeira1_init'], self.C)
        m1.call(co.BAG1_ROUTINES['reset'])
        m1.call(co.BAG1_ROUTINES['attack'], self.C, 0, frames)
        m2.call(m2.names['capoeira1_attack'], self.C, 0, frames)
        s = m2.names['S']
        out = []
        for f in range(n):
            self.set_frame(m1, m2, f, path(f), f in paused_at, f == judge_at, hit, f & 1)
            m1.call(co.BAG1_ROUTINES['frame'], self.C)
            m2.call(m2.names['capoeira1_frame'], self.C)
            rec1 = m1.read(co.BAG1_ROUTINES['beams'], 0x1A)
            rec2 = m2.read(s, 0x1A)
            used1 = m1.r32(0x80056D48) - self.PRIMS
            used2 = m2.r32(m2.r['g_prim_next']) - self.PRIMS
            out.append((f, rec1, rec2, used1, used2, m1.read(self.PRIMS, used1), m2.read(self.PRIMS, used2),
                        m1.read(self.OT, 0x4004), m2.read(self.OT, 0x4004)))
        return out, m1, m2

    def test_beam_matches_bag1_frame_by_frame(self):
        """BAG1 801DA7C0 + 801DA818 against the C, frame by frame: the record (state, sound flag, frames, count,
        phase, width, victim position), the packet buffer (112 DR_MOVE + LINE pairs and the DR_TPAGE, byte for
        byte) and the ordering table; a hit (column stays open) and a dodge (it closes), a paused frame, both
        frame-buffer parities, a moving victim, and the end at frames * 3 / 2."""
        try:
            import unicorn  # noqa: F401
        except ImportError:
            self.skipTest('unicorn not installed')
        for frames, hit in ((40, True), (40, False), (27, True)):
            out, m1, m2 = self.run_beam(frames, frames * 3 // 2 + 4, frames // 2, hit,
                                        lambda f: (300 - 7 * f, 40, 1200 + 13 * f), paused_at=(frames - 3,))
            drawn = 0
            for f, r1, r2, u1, u2, p1, p2, o1, o2 in out:
                with self.subTest(frames=frames, hit=hit, frame=f):
                    self.assertEqual(r2.hex(), r1.hex())
                    self.assertEqual(u2, u1)
                    self.assertEqual(p2.hex(), p1.hex())
                    self.assertEqual(o2, o1)
                drawn += u1 > 0
            self.assertGreater(drawn, 5)
            self.assertEqual(out[-1][1][0], 0, 'BAG1: gone')
            self.assertEqual(m1.sfx, [0x1A05])
            self.assertEqual(m2.sfx, [0x2C05])
            self.assertEqual(out[-2][1][1], 2 if hit else 3)

    def test_reflect_moves_the_beam_onto_the_attacker(self):
        """NEW CE (port_reflect.h): a counter on the judgement frame retargets the waiting column to the attacker,
        timed on the native wait + flight (timer_0x24 / 5 * 4), and the next judgement decides it; hit and dodge
        keep BAG1's states."""
        try:
            m1, m2 = self.beam_machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, s, names = m2.r, m2.names['S'], m2.names
        m2.call(names['capoeira1_init'], self.C)
        m2.call(names['capoeira1_attack'], self.C, 0, 40)
        for _ in range(10):
            m2.call(names['capoeira1_frame'], self.C)
        m2.write(r['g_match_side'] + 0x24, struct.pack('<h', 100))           # timer_0x24: one bar of 100 frames
        m2.write(r['g_match_side'] + 0x2C, b'\x02')                          # his attack_state: countered
        m2.write(r['g_judge_tick'], b'\x01')
        m2.call(names['capoeira1_frame'], self.C)
        m2.write(r['g_judge_tick'], b'\0')
        rec = m2.read(s, 0x1C)
        self.assertEqual(rec[0], 1)
        self.assertEqual(rec[1], 0, 'still waiting for the next judgement')
        self.assertEqual(struct.unpack_from('<i', rec, 4)[0], 80)
        self.assertEqual(struct.unpack_from('<i', rec, 8)[0], 1, 'counted from the reflect frame')
        self.assertEqual(rec[0x1A], 0, 'the attacker (side 0) is the target now')
        # it follows him: his position is copied
        m2.write(self.C + 0x810, struct.pack('<3i', -444, 55, 666))
        m2.call(names['capoeira1_frame'], self.C)
        self.assertEqual(struct.unpack_from('<3h', m2.read(s + 0x14, 6)), (-444, 55, 666))
        # the next judgement: a hit on him keeps it open
        m2.write(r['g_match_side'] + 0x2C, b'\0')
        m2.write(r['g_match_side'] + 0x2D, b'\x01')
        m2.write(r['g_judge_tick'], b'\x01')
        m2.call(names['capoeira1_frame'], self.C)
        m2.write(r['g_judge_tick'], b'\0')
        m2.call(names['capoeira1_frame'], self.C)
        self.assertEqual(m2.read(s + 1, 1)[0], 2)

    def test_companion_calls_do_not_touch_the_beam(self):
        try:
            m1, m2 = self.beam_machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        names, s = m2.names, m2.names['S']
        comp = 0x80120000
        m2.write(comp + 5, b'\x02')
        m2.w32(comp + 0x28, self.NODES)
        m2.call(names['capoeira1_init'], self.C)
        m2.call(names['capoeira1_attack'], self.C, 0, 40)
        before = m2.read(s, 0x1C)
        m2.call(names['capoeira1_frame'], comp)
        m2.call(names['capoeira1_attack'], comp, 0, 40)
        m2.call(names['capoeira1_init'], comp)
        self.assertEqual(m2.read(s, 0x1C), before)
        self.assertEqual(m2.read(s + 0x1C, 1)[0], 0, 'no second record from the companion')


    # ---- the companion (capoeira1_pair.c) against BAG1's executable 80030090 (id 10) ----------------------------
    K, REC, KREC1 = 0x80120000, 0x80130000, 0x800693EC
    KNODES = 0x80114000

    @staticmethod
    def local(i):
        lm = [((((i * 37 + j * 11) % 9) - 4) * 900 + (4096 if j % 4 == 0 else 0)) for j in range(9)]
        lt = [i * 31 - 300, 400 - i * 17, (i * 53) % 200 - 100]
        return lm, lt

    @staticmethod
    def compose(f, lm, lt):
        """GTE-style frame * local: (F.m * L.m) >> 12, (F.m * L.t) >> 12 + F.t."""
        fm, ft = f[:9], f[10:13]
        m = [(sum(fm[3 * r + k] * lm[3 * k + c] for k in range(3)) >> 12) for r in range(3) for c in range(3)]
        t = [(sum(fm[3 * r + k] * lt[k] for k in range(3)) >> 12) + ft[r] for r in range(3)]
        return [max(-32768, min(32767, v)) for v in m], t

    def pose(self, m, actor, frame_off, node0, stride):
        """The pose stub on both sides: world = frame * local for 23 nodes; +0x4C = its rotation."""
        f = list(struct.unpack('<10h3i', m.read(actor + frame_off, 0x20)))
        for i in range(23):
            wm, wt = self.compose(f, *self.local(i))
            node = node0 + i * stride
            m.write(node + 0x2C, struct.pack('<10h3i', *wm, 0, *wt))
            m.write(node + 0x4C, struct.pack('<10h3i', *wm, 0, 0, 0, 0))

    @staticmethod
    def pair_inputs(side):
        frame = (3000, 0, 2000, 0, 4096, 0, -2000, 0, 3000, 0, -784 if side == 0 else 784, 0, 120)
        return frame, (-700 if side == 0 else 700, 30, 90)

    def bag1_pair(self, side, clip, kind, hands):
        m = Machine(self.us)
        m.write(BAG1_BASE, self.us_body)
        main, comp = self.C, self.K
        frame, pos = self.pair_inputs(side)
        for a in (main, comp):
            m.write(a, bytes(0x4500))
        m.write(main + 2, bytes((CAPO, side, 0, 0, 1)))                 # id, side, costume, +5, +6 shown
        m.write(main + 0x4388, struct.pack('<10h3i', *frame))
        m.write(main + 0x36F4, struct.pack('<3i', *pos))
        m.w32(main + 0x43F0, clip)
        m.write(main + 0x43A8, struct.pack('<4i', 4096, 4096, 4096, 0))
        m.write(comp, b'\1')
        m.w32(0x80069390 + 8 * side, main)
        m.w32(0x80069390 + 8 * side + 4, comp)
        m.w32(self.REC, main)
        m.w32(self.KREC1 + side * 0x88, comp)
        stage = 0x80140000
        m.write(stage, bytes((kind,)))
        m.w32(0x800979D4, stage)
        m.write(0x80061560, struct.pack('<h', 0))
        m.write((0x801DB230, 0x801DEA4C)[side], bytes(hands))
        m.draws = []
        m.stubs[0x800318D0] = lambda mm: self.pose(mm, mm.r32(mm.reg('a0')), 0x4388, mm.r32(mm.reg('a0')) + 0x14,
                                                    0x100)
        for a in (0x80030030, 0x8004B05C, 0x8004B1FC):
            m.stubs[a] = lambda mm: None
        m.stubs[0x8002DC18] = lambda mm: mm.draws.append(mm.reg('a0'))
        m.w32(0x801F0010, 0)                                           # the stacked argument
        m.call(0x80030090, self.REC, 0, 0, 0)
        nodes = [m.read(comp + 0x14 + i * 0x100 + 0x2C, 0x40) for i in range(23)]
        kids_ = [(m.r32(comp + 0x14 + arm * 0x100 + 0xE8) - comp - 0x14) // 0x100 for arm in (14, 17)]
        return dict(nodes=nodes, kids=kids_, tracks=tuple(m.read(comp + 0x36DD, 3)[::2]),
                    pos=struct.unpack('<3i', m.read(comp + 0x36F4, 12)), drawn=m.draws)

    def bag2_pair(self, side, clip, kind, hands, shadow=0):
        base = co.BASES[side]
        m = self.bag2_machine(base)
        r = m.r
        main, comp, nodes, knodes = self.C, self.K, self.NODES, self.KNODES
        frame, pos = self.pair_inputs(side)
        for a in (main, comp):
            m.write(a, bytes(0x1600))
        m.write(main + 4, bytes((25 + side, side, 0, 0, 1)))           # id, side, costume, +7, +8 shown
        m.write(comp + 4, bytes((CAPO, side + 2)))
        m.write(comp, b'\1')
        m.w32(main + 0x28, nodes)
        m.w32(comp + 0x28, knodes)
        m.write(main + 0x14A4, struct.pack('<10h3i', *frame))
        m.write(main + 0x14C4, struct.pack('<10h3i', 4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0, 5, 6, 7))
        m.write(main + 0x810, struct.pack('<3i', *pos))
        m.w32(main + 0x154C, clip)
        m.w32(main + 0x1514, co.BAG1_SCALE)
        m.write(main + 0x14E4, struct.pack('<12i', *([4096] * 12)))
        m.write(main + 0x155C, bytes(range(0x44)))
        m.w32(r['g_actor'] + 8 * side, main)
        m.w32(r['g_actor'] + 8 * side + 4, comp)
        stage = 0x80140000
        m.write(stage, bytes((kind,)))
        m.w32(r['g_stage'], stage)
        m.w32(r['g_shadow_on'], shadow)
        m.write(r['g_judge_tick'], b'\0')
        m.write(base + co.PAIR_HANDS, bytes(hands))
        m.log = []
        for name in ('CompMatrix', 'NodeScreenMatrices', 'SetColorMat', 'SetBackColor', 'DrawNodes', 'DrawShadow'):
            m.stubs[r[name]] = (lambda n: lambda mm: mm.log.append((n, mm.reg('a0'))))(name)
        m.call(m.names['capoeira1_handler_a'], main)
        turned = m.read(main + 0x14A4, 0x20)
        self.pose(m, main, 0x14A4, nodes, 0xB0)
        m.call(m.names['capoeira1_frame'], main)
        out = [m.read(knodes + i * 0xB0 + 0x2C, 0x40) for i in range(23)]
        kids_ = [(m.r32(knodes + arm * 0xB0 + 0x98) - knodes) // 0xB0 for arm in (14, 17)]
        return dict(nodes=out, kids=kids_, tracks=tuple(m.read(comp + 0x7F5, 3)[::2]),
                    pos=struct.unpack('<3i', m.read(comp + 0x810, 12)), log=m.log, turned=turned,
                    restored=m.read(main + 0x14A4, 0x20), frame=struct.pack('<10h3i', *frame),
                    lights=m.read(comp + 0x155C, 0x44), stage_mat=m.read(comp + 0x14C4, 0x20))

    def test_companion_follows_like_bag1(self):
        """BAG1 80030090 (id 10, ordinary clip: 8003055C..80030778) and the compiled HandlerA + HandlerB on the
        same main pose: the companion's 23 node matrices (both) with BAG1's world x offset (+-512 at BAG1 size,
        >> 3 on stage kind 11), its x / y / z, both arms' hand nodes and root-3 entries from the pair bytes, and one
        draw of its nodes (+ BAG2's shadow when shadows are on); both sides."""
        try:
            import unicorn  # noqa: F401
        except ImportError:
            self.skipTest('unicorn not installed')
        for side in (0, 1):
            for kind in (3, 0xB):
                a = self.bag1_pair(side, 10, kind, (19, 22))
                b = self.bag2_pair(side, 10, kind, (19, 22), shadow=1)
                with self.subTest(side=side, kind=kind):
                    for i in range(23):
                        self.assertEqual(b['nodes'][i].hex(), a['nodes'][i].hex(), f'node {i}')
                    self.assertEqual(b['kids'], a['kids'])
                    self.assertEqual(b['kids'], [19, 22])
                    self.assertEqual(b['tracks'], a['tracks'])
                    self.assertEqual(b['pos'], a['pos'])
                    self.assertEqual(a['drawn'], [self.K + 0x14])
                    names = [n for n, _ in b['log']]
                    self.assertEqual(names, ['CompMatrix', 'NodeScreenMatrices', 'SetColorMat', 'SetBackColor',
                                             'DrawNodes', 'CompMatrix', 'DrawShadow'])
                    self.assertEqual(dict(b['log'])['DrawNodes'], self.KNODES)
                    self.assertEqual(b['restored'], b['frame'], 'no turn outside clip 0x4D')
                    self.assertEqual(b['lights'], bytes(range(0x44)))
                    dx = a['pos'][0] - self.pair_inputs(side)[1][0]
                    self.assertEqual(dx, (512 if side else -512) >> (3 if kind == 0xB else 0))

    def test_companion_turns_like_bag1_on_clip_77(self):
        """BAG1 clip 0x4D (77, his BAG2 slot 95): the main posed with its frame turned by -fp, the companion with the
        main's frame turned by +fp (and x + s7); the C turns the main in HandlerA, restores it in HandlerB and
        derives the companion from the main's turned pose: node matrices equal to BAG1's within the pose's floor
        (1), x and z positions equal."""
        try:
            import unicorn  # noqa: F401
        except ImportError:
            self.skipTest('unicorn not installed')
        for side in (0, 1):
            a = self.bag1_pair(side, 0x4D, 3, (15, 18))
            b = self.bag2_pair(side, 95, 3, (15, 18))
            with self.subTest(side=side):
                self.assertNotEqual(b['turned'], b['frame'], 'HandlerA turned the main')
                self.assertEqual(b['restored'], b['frame'], 'HandlerB put it back')
                for i in range(23):
                    va = struct.unpack('<10h3i10h3i', a['nodes'][i])
                    vb = struct.unpack('<10h3i10h3i', b['nodes'][i])
                    self.assertTrue(all(abs(x - y) <= 1 for x, y in zip(va, vb)), (i, va, vb))
                self.assertEqual((b['pos'][0], b['pos'][2]), (a['pos'][0], a['pos'][2]))

    def test_companion_waits_until_on_and_shown(self):
        try:
            m = self.bag2_machine()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, main, comp = m.r, self.C, self.K
        m.write(main + 5, b'\1')
        m.w32(main + 0x28, self.NODES)
        m.w32(comp + 0x28, self.KNODES)
        m.w32(r['g_actor'] + 8, main)
        m.w32(r['g_actor'] + 12, comp)
        m.log = []
        m.stubs[r['DrawNodes']] = lambda mm: mm.log.append(1)
        for on, shown in ((0, 1), (1, 0)):
            m.write(comp, bytes((on,)))
            m.write(main + 8, bytes((shown,)))
            m.call(m.names['capoeira1_frame'], main)
        m.w32(r['g_actor'] + 12, 0)
        m.call(m.names['capoeira1_frame'], main)
        self.assertEqual(m.log, [])

    def test_exe_hooks_and_the_companion_paths(self):
        """The hook sites: HandlerA at 8002C0A8 (before the pose) and HandlerB at 8002C768 (after the draw), both for
        main sides only (+5 < 2) and skipped while paused (g_paused 8005E7C4 at 8002C04C / 8002C714); the companion's
        controller 80060D14 / 80060DAC is only addressed inside Actor_RequestClip (S4's id-5/6 mirror and the raw-id-10
        pair code), and S2 makes the companion for BRANCH 10 (80030EE0)."""
        e = self.exe
        self.assertEqual(tp.word(e, 0x8002C07C) & 0xFFFF, 0x2CE0)                  # CharOverlay_HandlerA
        self.assertEqual(tp.word(e, 0x8002C0A8), 0x0060F809)                       # jalr v1
        self.assertEqual(tp.word(e, 0x8002C750) & 0xFFFF, 0x2D78)                  # CharOverlay_HandlerB
        self.assertEqual(tp.word(e, 0x8002C768), 0x0060F809)
        self.assertEqual(tp.word(e, 0x8002C06C), 0x2C820002)                       # sltiu v0, a0, 2
        self.assertEqual(tp.word(e, 0x8002C72C), 0x2C820002)
        self.assertEqual(tp.word(e, 0x8002C04C) & 0xFFFF, 0xE7C4)                  # lbu g_paused
        self.assertEqual(tp.word(e, 0x8002C714) & 0xFFFF, 0xE7C4)
        refs = [a for a in range(0x80010004, 0x8004E000, 4)
                if tp.word(e, a) >> 26 == 9 and tp.word(e, a) & 0xFFFF in (0x0D14, 0x0DAC)
                and tp.word(e, a - 4) >> 16 & 0xFFE0 == 0x3C00 and tp.word(e, a - 4) & 0xFFFF == 0x8006]
        self.assertTrue(refs and all(0x80027B10 <= a < 0x80029100 for a in refs), [hex(a) for a in refs])


if __name__ == '__main__':
    unittest.main()
