"""Hiro (1G)'s overlay C (decomp/hiro1/overlay/): placement, dead range, MIPS-I hazards, resident references,
and the BAG1 facts it reproduces.

NEW CE test (2026-11-13). Run from tools/:  python -m unittest test_hiro1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_JPN, extracted/BAG1_USA and the PSn00bSDK GCC
(the GTE-free node-map differential also needs unicorn).
"""
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import hiro1_overlay as ho  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_JP_EXE = ROOT / 'extracted/BAG1_JPN/SLPS_012.32'
BAG1_US_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_JP_P1 = ROOT / 'extracted/BAG1_JPN/PLAYER1/P_HIROA1.DFS'
BAG1_JP_P2 = ROOT / 'extracted/BAG1_JPN/PLAYER1/P_HIROB1.DFS'
BAG1_US_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_HIROA1.DFS'
BAG1_JP_MODEL = ROOT / 'extracted/BAG1_JPN/PLAYER2/P_HIROA2.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
HIRO = 8                                  # BAG1 id and BAG2 template id
ALLOWLIST = {
    'CompMatrix': (0x8004572C, None), 'SetRotMatrix': (0x80045F4C, None), 'SetTransMatrix': (0x80045FDC, None),
    'RotTransPers4': (0x8004619C, None), 'RotMatrix': (0x8004633C, None), 'TransMatrix': (0x80045DDC, None),
    'SetPolyFT4': (0x8004AE6C, None), 'SetSemiTrans': (0x8004AD9C, None), 'Rand': (0x8004B5DC, None),
    'Sfx_Play': (0x8002D230, None), 'RotTransPers': (0x800460AC, None), 'MoveImage': (0x800482F4, None),
    'ApplyMatrixSV': (0x80045D7C, None), 'RotTrans': (0x8004613C, None), 'SetPolyF4': (0x8004AE4C, None),
    'SetPolyGT4': (0x8004AEAC, None),
    'g_frame_step': (0x8006EE8C, 4), 'g_paused': (0x8005E7C4, 1), 'g_screen_mat': (0x8005E4D0, 0x20),
    'g_ot': (0x8006EE88, 4), 'g_prim_next': (0x80052E10, 4), 'g_sin': (0x8004F800, 0x2800),
    'g_tex_slots': (0x800548CC, 0x100),
    'g_actor': (0x80060E30, 16), 'g_match_side': (0x8005FC18, 0x64), 'g_judge_tick': (0x8005FBC8, 1),  # NEW CE reflect
}


def word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def dbi_of(path):
    import build_frida_model as f
    return next(c for c in f.kids(path.read_bytes()) if c[:4] == b'DBI_')


def body_of(path):
    d = dbi_of(path)
    return d[12:12 + struct.unpack_from('<I', d, 4)[0]]


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


def fn_words(exe, address):
    """Words of the exe function at address up to its first `jr ra` and the delay slot."""
    out, at = [], address
    while True:
        w = word(exe, at)
        out.append(w)
        at += 4
        if w == 0x03E00008:
            out.append(word(exe, at))
            return out


def calls(body, base):
    """{target: count} of every jal out of an overlay body."""
    out = {}
    for i in range(len(body) // 4):
        w = struct.unpack_from('<I', body, 4 * i)[0]
        if w >> 26 == 3:
            t = 0x80000000 | (w & 0x3FFFFFF) << 2
            if not base <= t < base + len(body):
                out[t] = out.get(t, 0) + 1
    return out


def block_lui_addresses(code, address):
    """tp.lui_addresses, forgetting every lui at a branch target and after an unconditional jump's delay slot
    (GCC's code reaches some labels with another value in the register than the linear scan last saw)."""
    n = len(code) // 4
    w = struct.unpack('<%dI' % n, code[:n * 4])
    labels, cuts = set(), set()
    for i, v in enumerate(w):
        op = v >> 26
        if op in (1, 4, 5, 6, 7):
            labels.add(i + 1 + ((v & 0xFFFF) ^ 0x8000) - 0x8000)
        if op == 2 or (op == 4 and (v >> 16) & 0x3FF == 0) or (op == 0 and v & 63 == 8):
            cuts.add(i + 2)
    out, start = [], 0
    for k in sorted({0, n} | {i for i in labels | cuts if 0 < i < n}):
        if k > start:
            out += tp.lui_addresses(code[4 * start:4 * k], address + 4 * start)
        start = k
    return out


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_JP_EXE, BAG1_US_EXE, BAG2_BIN, BAG1_JP_P1)),
                     'extracted discs not present')
class Hiro1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: ho.retail_dbi(row) for row, base in zip(ho.TEX_ROWS, ho.BASES)}
        cls.alt = {base: ho.retail_dbi(row) for row, base in zip(ho.ALT_TEX_ROWS, ho.BASES)}
        cls.links = {base: ho.link_side(base) for base in ho.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.jp = BAG1_JP_EXE.read_bytes()
        cls.us = BAG1_US_EXE.read_bytes()
        cls.jp_body = body_of(BAG1_JP_P1)
        cls.us_body = body_of(BAG1_US_P1)
        cls.resident = ho.resident()

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + ho.BODY_SIZE]

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_hiro_entry_points_and_rooms(self):
        for base in ho.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(ho.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in ho.ROUTINES:
                        self.assertEqual((off, room), ho.ROUTINES[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), ho.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            for a, b in spans:
                self.assertTrue(any(lo <= a and b <= hi for lo, hi in ho.DEAD))

    def test_entries_are_the_exe_table_entries(self):
        """His slot copies BAG2 Hiro's rows (template 8): the routines sit where the exe tables point."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(ho.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + HIRO))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, ho.LIVE_ENTRIES[role])
                    self.assertEqual(value, self.names(base)[ho.ROLES[role]])

    def test_no_direct_calls_for_hiro(self):
        """The BAG2 exe calls no Hiro overlay routine directly, and BAG1 calls none of his: no template branches."""
        self.assertNotIn(HIRO, tp.EXE_DIRECT_CALLS.values())
        found = {}
        for i in range((len(self.exe) - 0x800) // 4):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 == 3:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if ho.P1 <= t < ho.P1 + 2 * ho.WINDOW:
                    found[0x80010000 + 4 * i] = t
        self.assertEqual(set(found), set(tp.EXE_DIRECT_CALLS))
        # BAG1 USA: every jal into the character-overlay window and the id its branch is gated on (pose dispatch
        # 8003108C..800310C0: 4, 2, 5, 7; 800392A4: id 12, Columbo). None is Hiro's id 8.
        bag1_sites = {0x80031100: 4, 0x80031128: 4, 0x80031194: 5, 0x800311A4: 5, 0x80031208: 7, 0x80031230: 7,
                      0x80031294: 2, 0x800312BC: 2, 0x800392B8: 12, 0x800392C8: 12}
        got = set()
        for i in range((len(self.us) - 0x800) // 4):
            w = struct.unpack_from('<I', self.us, 0x800 + 4 * i)[0]
            if w >> 26 == 3 and ho.USA_BASES[0] <= 0x80000000 | (w & 0x3FFFFFF) << 2 < 0x801E3000:
                got.add(0x80010000 + 4 * i)
        self.assertEqual(got, set(bag1_sites))
        self.assertNotIn(HIRO, bag1_sites.values())
        for at, gate in ((0x80031090, 4), (0x800310A0, 2), (0x800310B4, 5), (0x800310BC, 7)):
            self.assertEqual(word(self.us, at), 0x24020000 | gate)

    def test_wrappers_are_tail_calls(self):
        for base in ho.BASES:
            names = self.names(base)
            for routine, target in (('hiro1_attack', 'hiro1_effect_attack'), ('hiro1_frame', 'hiro1_effect_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', j(names[target]), 0), f'{routine} is not `j {target}; nop`')
            self.assertEqual(self.blocks(base)['hiro1_handler_a'][2], struct.pack('<II', 0x03E00008, 0))
            init, text = self.blocks(base)['hiro1_init'][2:4]
            target = (names['hiro1_effect_reset'] >> 2) & 0x3FFFFFF
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} &
                            set(struct.unpack('<%dI' % (text // 4), init[:text])), 'init does not reset the effect')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in ho.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_hiro_overlay(self):
        for base in ho.BASES:
            counts = ho.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in ho.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = ho.P2
        for at, value in ((0x4400, j(base + 0x200, 3)), (0x4400, base + ho.BODY_SIZE + 0x10),
                          (0x4400, base + 0x2000), (0x0, base + 0x3000)):
            body = bytearray(self.body(base))
            struct.pack_into('<I', body, at, value)
            with self.subTest(at=hex(at), value=f'{value:08X}'), self.assertRaises(ValueError):
                ho.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x300] ^= 1
        with self.assertRaises(ValueError):
            ho.audit_dead_range(bytes(changed), base)

    def test_command_tables_point_into_the_kept_lists(self):
        """CommandTableShort/Long rows for id 8 point at his command data (+0x4CF8..), outside DEAD."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            seen = 0
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (HIRO * row + k))
                if not value:
                    continue
                base = ho.P2 if value >= ho.P2 else ho.P1
                seen += 1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertTrue(ho.COMMANDS[0] <= value - base < ho.COMMANDS[1])
            self.assertGreater(seen, 0)

    def test_template_command_lists_repack(self):
        """bag1_commands reads and repacks BAG2 Hiro's lists in place, outside DEAD."""
        import bag1_commands
        for side, base in enumerate(ho.BASES):
            body = self.body(base)
            lists = bag1_commands.read_lists(body, base, HIRO, side)
            self.assertEqual(set(lists), {0, 1, 2})
            new, allowed = bag1_commands.repack(body, base, HIRO, side, lists)
            self.assertEqual(bag1_commands.read_lists(new, base, HIRO, side), lists)
            self.assertEqual(ho.dead_bytes(new), ho.dead_bytes(body))
            self.assertTrue(all(not ho.in_dead(a) and not ho.in_dead(b - 1) for a, b in allowed), allowed)

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in ho.BASES:
            dbi = self.dbi[base]
            new = ho.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:12], dbi[:12], 'header (size, bss) unchanged')
            covered = [(o, o + len(c)) for o, c in ho.compile_side(base).items()]
            self.assertEqual(covered, list(ho.DEAD))
            for i in range(ho.BODY_SIZE):
                if not any(a <= i < b for a, b in covered) and new[12 + i] != dbi[12 + i]:
                    self.fail(f'+{i:#x} changed outside the dead ranges')
            for o, c in ho.compile_side(base).items():
                self.assertEqual(new[12 + o:12 + o + len(c)], c, hex(o))
            self.assertEqual(new[12:16], dbi[12:16], 'leading word kept')
            self.assertEqual(new[12 + ho.COMMANDS[0]:12 + ho.COMMANDS[1]], dbi[12 + ho.COMMANDS[0]:12 + ho.COMMANDS[1]])
        changed = bytearray(self.dbi[ho.P1])
        changed[12 + ho.EFFECT[0] + 8] ^= 1
        with self.assertRaises(ValueError):
            ho.install(bytes(changed), ho.P1)

    # ---- code and resident references ------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in ho.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in ho.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in ho.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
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

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = ho.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in ho.SOURCES:
            out = subprocess.run([nm, '-u', str(ho.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'hiro1_effect_attack', 'hiro1_effect_frame', 'hiro1_effect_reset', 'hiro1_face', 'hiro1_hand',
               'hiro1_set_hand'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in ho.BASES:
            blocks = self.blocks(base)
            mine = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
            fcalls = {self.resident[k][0] for k, v in ALLOWLIST.items() if v[1] is None}
            data = [(a, a + s) for k, (a, s) in self.resident.items() if s]
            inside = lambda a: any(lo <= a < hi for lo, hi in mine)
            for name, (off, room, code, text) in blocks.items():
                at = base + off
                for i in range(text // 4):
                    w = struct.unpack_from('<I', code, 4 * i)[0]
                    if w >> 26 in (2, 3):
                        target = 0x80000000 | (w & 0x3FFFFFF) << 2
                        with self.subTest(side=f'{base:08X}', at=f'{at + 4 * i:08X}', target=f'{target:08X}'):
                            self.assertTrue(inside(target) or target in fcalls)
                for site, address in block_lui_addresses(code[:text], at):
                    if not 0x80000000 <= address < 0x80200000:
                        continue
                    with self.subTest(side=f'{base:08X}', at=f'{site:08X}', address=f'{address:08X}'):
                        self.assertTrue(inside(address) or any(lo <= address < hi for lo, hi in data))
                for i in range(text, len(code) - 3, 4):
                    value = struct.unpack_from('<I', code, i)[0]
                    if 0x80000000 <= value < 0x80200000:
                        self.assertTrue(inside(value), f'{name}: data word {value:08X}')

    def test_resident_functions_are_bag1_twins(self):
        """Every BAG2 function the C calls is the twin of the BAG1 one the JP overlay calls (byte-identical, or
        masked-identical for those whose internal calls/tables moved, or the established Frida/Hamm mappings)."""
        mask = lambda w: (w >> 26) << 26 if w >> 26 in (2, 3) else w
        identical = ('ApplyMatrixSV', 'TransMatrix', 'SetRotMatrix', 'SetTransMatrix', 'RotTransPers', 'RotTrans',
                     'RotTransPers4', 'SetPolyF4', 'SetPolyFT4', 'SetPolyGT4', 'CompMatrix')
        for name in identical:
            b2, us = ho.FUNCTIONS[name][:2]
            with self.subTest(function=name):
                self.assertEqual(fn_words(self.exe, b2), fn_words(self.us, us))
                if name in ho.JP_FUNCTIONS:
                    self.assertEqual(fn_words(self.us, us), fn_words(self.jp, ho.JP_FUNCTIONS[name]))
        b2, us = ho.FUNCTIONS['SetSemiTrans'][:2]
        self.assertEqual([mask(w) for w in fn_words(self.exe, b2)], [mask(w) for w in fn_words(self.us, us)])
        self.assertEqual([mask(w) for w in fn_words(self.us, us)],
                         [mask(w) for w in fn_words(self.jp, ho.JP_FUNCTIONS['SetSemiTrans'])])
        # RotMatrix (rcossin tables), MoveImage, Rand, Sfx_Play: the mappings Pinky / Heat (1G) / Frida established
        for name in ('RotMatrix', 'MoveImage', 'Rand', 'Sfx_Play'):
            self.assertIn(name, ho.FUNCTIONS)

    def test_jp_overlay_calls_exactly_these_functions(self):
        """The JP overlay's exe calls are the JP functions mapped here, with BAG1's call counts."""
        got = calls(self.jp_body, ho.JP_BASES[0])
        self.assertEqual(set(got), set(ho.JP_FUNCTIONS.values()))
        self.assertEqual(got[ho.JP_FUNCTIONS['MoveImage']], 9)
        self.assertEqual(got[ho.JP_FUNCTIONS['Sfx_Play']], 1)
        # the USA overlay calls the USA twins of the same functions (another compile of the same source)
        us_got = calls(self.us_body, ho.USA_BASES[0])
        self.assertEqual(set(us_got), {ho.FUNCTIONS[n][1] for n in ho.JP_FUNCTIONS})
        self.assertEqual(set(ho.JP_FUNCTIONS), set(ho.FUNCTIONS) - {'CompMatrix'})

    def test_jp_globals(self):
        """Every resident data address the JP overlay reaches is one of JP_GLOBALS (or inside a mapped table)."""
        hits = tp.lui_addresses(self.jp_body, ho.JP_BASES[0])
        exe = {a for s, a in hits if 0x80010000 <= a < 0x80100000 and not ho.JP_BASES[0] <= a < 0x801E0000}
        spans = [(ho.JP_GLOBALS['g_sin'], ho.JP_GLOBALS['g_sin'] + 0x2800),
                 (ho.JP_GLOBALS['g_tex_slots'], ho.JP_GLOBALS['g_tex_slots'] + 0x70),
                 (ho.JP_GLOBALS['g_screen_mat'], ho.JP_GLOBALS['g_screen_mat'] + 0x20)]
        singles = {ho.JP_GLOBALS[k] for k in ('g_frame_step', 'g_paused', 'g_ot', 'g_prim_next')}
        dead_camera = {0x800760F8, 0x800760FC, 0x80076100}       # stored to the stack by 801D59F0, never read
        for a in sorted(exe):
            with self.subTest(address=f'{a:08X}'):
                self.assertTrue(a in singles | dead_camera or any(lo <= a < hi for lo, hi in spans))

    # ---- BAG1 facts ------------------------------------------------------------------------
    def test_bag1_tables_reach_the_routines_ported(self):
        for role, (jp_table, us_table) in ho.BAG1_TABLES.items():
            jp, us = ho.BAG1_ROUTINES[role]
            self.assertEqual(word(self.jp, jp_table + 4 * HIRO), jp, role)
            self.assertEqual(word(self.us, us_table + 4 * HIRO), us, role)
            self.assertEqual(word(self.jp, jp_table + 4 * (14 + HIRO)) - ho.JP_BASES[1], jp - ho.JP_BASES[0], role)

    def test_bag1_static_call_table(self):
        for table, targets in ho.BAG1_STATIC_TABLES.items():
            off = table - ho.JP_BASES[0]
            self.assertEqual(struct.unpack_from('<5I', self.jp_body, off), targets)
            self.assertEqual(struct.unpack_from('<I', self.jp_body, off - 4)[0], 0x12)

    def test_regions_share_the_data_and_layout(self):
        """USA and JP are compiles of one source: the data block is byte-identical and the bss is laid out alike."""
        jp_off = ho.BAG1_ROUTINES['data'][0] - ho.JP_BASES[0]
        us_off = ho.BAG1_ROUTINES['data'][1] - ho.USA_BASES[0]
        self.assertEqual(self.jp_body[jp_off:], self.us_body[us_off:])
        self.assertEqual(len(self.jp_body), ho.JP_BODY)
        self.assertEqual(len(self.us_body), ho.USA_BODY)
        self.assertEqual(struct.unpack_from('<I', dbi_of(BAG1_JP_P1), 8)[0], ho.JP_BSS)
        self.assertEqual(len(body_of(BAG1_JP_P2)), ho.JP_BODY)

    def test_data_constants_are_bag1s(self):
        """The C's tables equal BAG1's data block 801D773C..801D777D."""
        data = self.jp_body[ho.BAG1_ROUTINES['data'][0] - ho.JP_BASES[0]:]
        self.assertEqual(struct.unpack_from('<16h', data, 0),
                         (2400, 2000, 0, 0, -2400, 2000, 0, 0, 2400, -4000, 0, 0, -2400, -4000, 0, 0))
        self.assertEqual(struct.unpack_from('<4h', data, 0x20), (0, -5000, 0, 0))
        self.assertEqual(struct.unpack_from('<8h', data, 0x28), (-56, -64, 56, -64, -56, 64, 56, 64))
        self.assertEqual(data[0x38:0x3A], bytes((10, 11)))
        self.assertEqual(struct.unpack_from('<3h', data, 0x3C), (-120, 80, 4800))
        src = (ho.SOURCE_DIR / 'hiro1_attack.c').read_text()
        for text in ('{2400, 2000, 0, 0}, {-2400, 2000, 0, 0}, {2400, -4000, 0, 0}, {-2400, -4000, 0, 0}',
                     'card_grip = {0, -5000, 0, 0}', '{-56, -64}, {56, -64}, {-56, 64}, {56, 64}',
                     'ember_rows[2] = {10, 11}', 'smoke_tip = {-120, 80, 4800, 0}'):
            self.assertIn(text, src)

    def test_node_map_matches_bag1_by_execution(self):
        """Run BAG1 JP 801D6458 and the compiled hiro1_node_map in unicorn: same track map and hand nodes."""
        try:
            from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
            from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_RA, UC_MIPS_REG_SP
        except ImportError:
            self.skipTest('unicorn not installed')
        RET, CHR = 0x80100000, 0x80110000

        def run(code, base, entry, chr_size, setup):
            # kseg0 addresses run on physical memory 0..2 MB (as test_movement_stage_guard)
            mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
            mu.mem_map(0, 0x200000)
            mu.mem_write(base & 0x1FFFFF, code)
            setup(mu, CHR & 0x1FFFFF)
            mu.reg_write(UC_MIPS_REG_A0, CHR)
            mu.reg_write(UC_MIPS_REG_SP, 0x801F0000)
            mu.reg_write(UC_MIPS_REG_RA, RET)
            done = []

            def stop(uc, at, size, data):
                if at == RET:
                    done.append(at)
                    uc.emu_stop()
            mu.hook_add(UC_HOOK_CODE, stop)
            mu.emu_start(entry, 0, count=4000)
            self.assertEqual(done, [RET], 'the routine did not return')
            return bytes(mu.mem_read(CHR & 0x1FFFFF, chr_size))

        bag1 = run(self.jp_body, ho.JP_BASES[0], ho.BAG1_ROUTINES['node_map'][0], 0x3700,
                   lambda mu, c: mu.mem_write(c + 0x36B4, b'\xff' * 0x40))

        def bag2_setup(mu, c):
            mu.mem_write(c + 0x7CC, b'\xff' * 0x42)
            for k, at in enumerate((0x824, 0x828, 0x82C)):
                mu.mem_write(c + at, struct.pack('<I', 0x80140000 + k * 0x1000))
        p1 = self.blocks(ho.P1)
        image = bytearray(ho.BODY_SIZE)
        for off, room, code, text in p1.values():
            image[off:off + len(code)] = code
        bag2 = run(bytes(image), ho.P1, ho.P1 + ho.ROUTINES['hiro1_node_map'][0], 0x900, bag2_setup)
        self.assertEqual(bag2[0x7CC:0x7CC + 30], bag1[0x36B4:0x36B4 + 30])
        self.assertEqual(bag2[0x7EA:0x7EA + 30], bag1[0x36D2:0x36D2 + 30])
        self.assertEqual(bag1[0x36F2:0x36F4], bytes((12, 8)))
        self.assertEqual(bag2[0x80A:0x80C], bag1[0x36F2:0x36F4])
        self.assertEqual(bag2[0x80C:0x80E], bytes((7, 5)))

    def test_model_hands_and_feet(self):
        """BAG1 JP model: 39 nodes; arms 14/17 carry hands 15/18; 19..24 the other hands; feet 7 and 5 end the
        leg chains 2 -> 6 -> 7 and 3 -> 4 -> 5 (the +0x80C/+0x80D values)."""
        import build_frida_model as f
        import bag1conv
        import bag2model
        nodes, _, _ = bag2model.parse_model(bag1conv.convert(f.kids(BAG1_JP_MODEL.read_bytes())[0]))
        self.assertEqual(len(nodes), 39)
        self.assertEqual((nodes[15]['a'], nodes[18]['a']), (14, 17))
        self.assertEqual((nodes[7]['a'], nodes[6]['a'], nodes[5]['a'], nodes[4]['a']), (6, 2, 4, 3))
        self.assertEqual([nodes[n]['a'] for n in range(20, 25)], [19, 20, 21, 22, 23])

    def test_hand_codes_and_attack_events_are_bag1s(self):
        """His BAG1 clips (both regions) send hand codes 1..6, 1800, 1801 and attack events 0 / 2 (clip 63)."""
        import build_frida_model as f
        for path in (BAG1_JP_MODEL, ROOT / 'extracted/BAG1_USA/PLAYER2/P_HIROA2.DFS'):
            clips, _ = f.anim.clip_list(f.kids(path.read_bytes())[1])
            hand, attack, sounds = set(), {}, set()
            for i, c in enumerate(clips):
                if len(c) < 8 or not struct.unpack_from('<I', c)[0]:
                    continue
                o = struct.unpack_from('<I', c)[0]
                r = o + struct.unpack_from('<I', c, o)[0]
                q = r + 4 + 2 * struct.unpack_from('<H', c, r + 2)[0]
                while struct.unpack_from('<H', c, q)[0]:
                    t, frame, v = struct.unpack_from('<3H', c, q)
                    q += 6
                    if t == 1:
                        hand.add(v)
                    elif t == 0x10:
                        attack[(i, frame)] = v
                    elif t == 2 and v >= 0x100:
                        sounds.add(v)
            with self.subTest(path=path.name):
                self.assertEqual(hand, ho.CLIP_HAND_CODES)
                self.assertLessEqual(hand, ho.HAND_CODES)
                self.assertEqual(attack, {(63, 1): 0, (63, 60): 2})
                self.assertEqual(set(attack.values()), ho.ATTACK_EVENTS)
                self.assertTrue(all(0x1700 <= s < 0x1710 for s in sounds), sorted(map(hex, sounds)))
                self.assertEqual([i for i, c in enumerate(clips) if len(c) > 8 and f.clip_beats(c) == 32],
                                 list(ho.FEVER_CLIPS))

    def test_sounds_are_his_renumbered_bank(self):
        """The overlay plays 0x1703 (JP 801D5E28 `li a0, 0x1703`); the C plays its 0x2Axx renumbering."""
        imms = {struct.unpack_from('<I', self.jp_body, i)[0] for i in range(0, len(self.jp_body) - 3, 4)}
        self.assertIn(0x24041703, imms)
        self.assertEqual(ho.SFX, {0x1703: 0x2A03})
        self.assertIn('#define SFX_CARD         0x2A03', (ho.SOURCE_DIR / 'hiro1_attack.c').read_text())

    def test_bag1_per_id_facts(self):
        u8 = lambda d, a: d[a - 0x80010000 + 0x800]
        self.assertEqual(u8(self.us, 0x800558FC + HIRO), ho.BAG1_SCALE)
        self.assertEqual((u8(self.us, 0x80054E78 + 2 * HIRO), u8(self.us, 0x80054E78 + 2 * HIRO + 1)), ho.VICTIM)
        self.assertEqual(struct.unpack_from('<H', self.us, 0x80054E3C + 2 * HIRO - 0x80010000 + 0x800)[0],
                         ho.WINNER_VOICE)
        # JP tables (800516D8 scale, 800512EC victim) hold the same bytes
        self.assertEqual(u8(self.jp, 0x800516D8 + HIRO), ho.BAG1_SCALE)
        self.assertEqual((u8(self.jp, 0x800512EC + 2 * HIRO), u8(self.jp, 0x800512EC + 2 * HIRO + 1)), ho.VICTIM)
        # BAG2 Hiro's own HitReactionClip row is the same (retail table 800527D0)
        self.assertEqual((u8(self.exe, 0x800527D0 + 2 * HIRO), u8(self.exe, 0x800527D0 + 2 * HIRO + 1)), ho.VICTIM)

    def test_bag2_hiro_layout(self):
        """BAG2 Hiro's retail overlay: header, entry routines, commands after the code, the kept leading word."""
        for base in ho.BASES:
            dbi = self.dbi[base]
            self.assertEqual(struct.unpack_from('<II', dbi, 4), (ho.BODY_SIZE, ho.RETAIL_BSS))
            body = self.body(base)
            self.assertEqual(struct.unpack_from('<II', body, ho.CODE[1] - 8), (0x03E00008, 0x27BD0028))


if __name__ == '__main__':
    unittest.main()
