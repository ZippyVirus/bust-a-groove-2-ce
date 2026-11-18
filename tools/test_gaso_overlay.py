"""Gas-O's overlay C (decomp/gaso/overlay/): placement, dead range, MIPS-I hazards, resident references.

Run from tools/:  python -m pytest test_gaso_overlay.py   (or python -m unittest test_gaso_overlay)
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (SCUS_942.63, PLAYER1E/P_GAS_A1.DFS)
and the PSn00bSDK GCC (ce_c_functions.toolchain()). Static only: nothing here shows the jar in the
running game.
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import gaso_overlay as go  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402  (shared R3000 helpers and the exe call-site census)

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = tp.BAG2_EXE
BAG1_EXE = tp.BAG1_EXE
BAG2_BIN = tp.BAG2_BIN
BAG1_GAS = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_GAS_A1.DFS'
BIO = 9
GASO = 22
BAG1_BASE = 0x801DA778

# Resident BAG2 symbols the C may use: name -> (Studio address, size or None for code, source of truth).
ALLOWLIST = {
    **{k: v for k, v in tp.ALLOWLIST.items() if k in go.FUNCTIONS or k in go.GLOBALS or k == 'g_tex_slots'},
    'rsin': (0x80044FCC, None, 'BAG1 80049E1C, identical apart from its helper call (checked below)'),
    'rcos': (0x8004509C, None, 'BAG1 80049EEC, identical apart from the sin-table address (checked below)'),
    'Sprite_Billboard': (0x8002DDE4, None, 'BAG1 80035F10 (same arguments; matrix-free sibling of 8002DB48)'),
    'PropMatrices': (0x80013430, None, 'BAG1 80016988; Hamm burger (runtime); Bi-O prop'),
    'PropDraw': (0x80029D84, None, 'BAG1 8002DC18 = 80029D4C (checked below) behind a depth test; Hamm, Bi-O'),
    'SetColorMat': (0x80045FAC, None, 'Hamm burger prop draw'),
    'SetBackColor': (0x8004603C, None, 'Hamm burger prop draw'),
    'g_prop': (0x80060E20, 16, 'BAG1 80069380; loader FUN_80030A4C writes 80060E20/28'),
    'g_match_side': (0x8005FC18, 0x64, 'MatchSide [2], decomp/game_flow/readable/bag2_game_flow_types.h'),
    'g_judge_tick': (0x8005FBC8, 1, 'NEW CE parry reflect: g_JudgeTick, decomp/ports/port_reflect.h'),
    'g_light': (0x80060CB8, 4, 'Hamm burger prop draw'),
    'g_hud_tex': (0x80055FCC, 0xC0, 'BAG1 80058FF4; native stage 233 smoke draw'),
}


def text_words(code, text):
    return struct.unpack('<%dI' % (text // 4), code[:text])


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN, BAG1_GAS)), 'extracted discs not present')
class GasoOverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import build_frida_model as f
        retail = f.kids(BAG2_BIN.read_bytes())
        dbi = lambda row: next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')
        cls.dbi = {base: dbi(row) for row, base in zip(go.TEX_ROWS, go.BASES)}
        cls.alt = {base: dbi(row) for row, base in zip(go.ALT_TEX_ROWS, go.BASES)}
        cls.links = {base: go.link_side(base) for base in go.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        cls.resident = go.resident()
        gas = f.kids(BAG1_GAS.read_bytes())
        cls.bag1_ovl = next(c for c in gas if c[:4] == b'DBI_')[12:]

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + go.BODY_SIZE[base]]

    # ---- placement -------------------------------------------------------------------------
    def test_routines_in_bio_entry_points_and_rooms(self):
        for base in go.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(go.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    self.assertEqual(text % 4, 0)
                    if name in go.ROUTINES:
                        self.assertEqual((off, room), (go.offset(base, go.ROUTINES[name][0]), go.ROUTINES[name][1]))
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), go.effect(base))
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            self.assertLessEqual(spans[-1][1], go.BODY_SIZE[base])

    def test_wrappers(self):
        for base in go.BASES:
            names, blocks = self.names(base), self.blocks(base)
            for routine, target in (('gaso_attack', 'gas_attack'), ('gaso_frame', 'gas_frame')):
                self.assertEqual(blocks[routine][2], struct.pack('<II', j(names[target]), 0),
                                 f'{routine} is not `j {target}; nop`')
            self.assertEqual(blocks['gaso_handler_a'][2], struct.pack('<II', 0x03E00008, 0),
                             'HandlerA (Bi-O head update) is not an empty return')
            init = text_words(blocks['gaso_init'][2], blocks['gaso_init'][3])
            for callee in ('gaso_hand', 'gas_reset'):
                self.assertTrue({j(names[callee], 3), j(names[callee], 2)} & set(init), f'init does not call {callee}')
            hand = text_words(blocks['gaso_hand'][2], blocks['gaso_hand'][3])
            self.assertTrue({j(names['gas_puffs_start'], 3), j(names['gas_puffs_start'], 2)} & set(hand),
                            'hand code 0x76E does not start the gas jets')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in go.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)
        s1, s2 = (self.names(b)['__state_end'] - self.names(b)['__state_start'] for b in go.BASES)
        self.assertEqual(s1, s2)

    def test_p1_is_p2_shifted(self):
        """The P1 offsets are the P2 offsets + 0xB88: same entry code at both (relocated)."""
        p1, p2 = (self.body(b) for b in go.BASES)
        for name, off in go.LIVE_ENTRIES.items():
            a = p1[off + go.SHIFT[go.P1]:][:16]
            b = p2[off:][:16]
            with self.subTest(entry=name):
                self.assertEqual(a[:4], b[:4])          # same first instruction (prologue / lui)

    # ---- dead range ------------------------------------------------------------------------
    def test_effect_range_is_dead_in_bio_overlay(self):
        for base in go.BASES:
            counts = go.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)
            self.assertGreater(counts['replaced'], 0)     # the six replaced routines enter it
            self.assertGreater(counts['tables'], 0)       # Bi-O's switch table words in the header

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in go.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = go.P2
        lo, hi = go.effect(base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x2720, j(base + lo + 0x100, 3))     # Bi-O data after the routines
        with self.assertRaises(ValueError):
            go.audit_dead_range(bytes(body), base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x2720, base + go.BODY_SIZE[base] + 0x10)   # a bss pointer
        with self.assertRaises(ValueError):
            go.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[lo + 8] ^= 1
        with self.assertRaises(ValueError):
            go.audit_dead_range(bytes(changed), base)

    def test_p1_prefix_is_unreachable(self):
        """P1 +0x80..+0xBEC (calls into 8009xxxx) is entered only through its own header table
        +0xC..+0x1C, which only it reads; it is left as is."""
        base = go.P1
        refs = go.references(self.body(base), base)
        into = {(at, t) for at, t in refs if 0x80 <= t < 0xBEC and not 0x80 <= at < 0xBEC}
        self.assertTrue(into)
        self.assertTrue(all(0xC <= at < 0x20 for at, t in into), sorted(into))
        readers = {at for at, t in refs if 0xC <= t < 0x20}
        self.assertTrue(all(0x80 <= at < 0xBEC for at in readers), sorted(readers))
        lo, hi = go.effect(base)
        self.assertFalse([1 for at, t in refs if 0x80 <= at < 0xBEC and lo <= t < hi])

    def test_exe_tables_for_bio_are_the_six_entries(self):
        """id 22 copies Bi-O's rows (native_tables.TEMPLATES); each lands on a replaced entry."""
        import native_tables
        self.assertEqual(native_tables.TEMPLATES.get(native_tables.GASO), BIO)
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            for side, base in enumerate(go.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + BIO))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value, base + go.offset(base, go.LIVE_ENTRIES[name[len('CharOverlay_'):]]))
                    self.assertEqual(value, self.names(base)[go.ROLES[name[len('CharOverlay_'):]]])

    def test_command_tables_point_outside_the_code(self):
        """CommandTableShort/Long rows for id 9 point at Bi-O data the C does not touch."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (BIO * row + k))
                if not value:
                    continue
                base = go.P2 if value >= go.P2 else go.P1
                off = value - base
                with self.subTest(table=name, value=f'{value:08X}'):
                    for o, room, code, text in self.blocks(base).values():
                        self.assertFalse(o <= off < o + len(code))
                    self.assertGreaterEqual(off, go.offset(base, 0x2720))

    def test_exe_direct_calls_into_overlays_are_id_gated(self):
        n = (len(self.exe) - 0x800) // 4
        found = set()
        for i in range(n):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 in (2, 3):
                target = 0x80000000 | (w & 0x3FFFFFF) << 2
                if any(b <= target < b + go.WINDOW for b in go.BASES):
                    found.add(0x80010000 + 4 * i)
        self.assertEqual(found, set(tp.EXE_DIRECT_CALLS))
        self.assertFalse({BIO, GASO} & set(tp.EXE_DIRECT_CALLS.values()))

    def test_exe_reads_into_the_state_are_capoeira_only(self):
        """Absolute exe accesses into either window's state range: none (the only absolute data
        reads into the windows, 80028E68.., are Capoeira's, at +0x3EA7/+0x3EA8)."""
        words = struct.unpack('<%dI' % ((len(self.exe) - 0x800) // 4), self.exe[0x800:len(self.exe) // 4 * 4])
        hits = tp.lui_addresses(b''.join(struct.pack('<I', w) for w in words), 0x80010000)
        for base in go.BASES:
            lo, hi = self.names(base)['__state_start'], self.names(base)['__state_end']
            self.assertEqual([(hex(a), hex(t)) for a, t in hits if lo <= t < hi], [])
            self.assertFalse(lo <= base + 0x3EA7 < hi)

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in go.BASES:
            out = go.install(self.dbi[base], base)
            size, bss = struct.unpack_from('<II', out, 4)
            self.assertEqual((out[:4], size, len(out)), (b'DBI_', go.BODY_SIZE[base], len(self.dbi[base])))
            self.assertLessEqual(size + bss, go.WINDOW)
            self.assertGreaterEqual(base + size + bss, self.names(base)['__state_end'])
            body = out[12:12 + size]
            for off, room, code, text in self.blocks(base).values():
                self.assertEqual(body[off:off + len(code)], code)
            changed = [i for i in range(size) if body[i] != self.body(base)[i]]
            dead = go.dead_ranges(self.body(base), base)
            self.assertTrue(all(any(a <= i < b for a, b in dead) for i in changed))
            # no Bi-O bytes are left in the cleared ranges: only Gas-O's blocks or zeros
            blocks = [(o, o + len(c)) for o, r, c, t in self.blocks(base).values()]
            for a, b in dead:
                for i in range(a, b):
                    if not any(x <= i < y for x, y in blocks):
                        self.assertEqual(body[i], 0, f'+{i:#x}')
            self.assertEqual(len([r for r in dead if r[1] - r[0] == 4]), 13)    # Bi-O's switch table
            self.assertEqual(go.install(self.alt[base], base), out)
            with self.assertRaises(ValueError):
                go.install(out, base)                       # never patch twice

    # ---- R3000 rules -----------------------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in go.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    # ---- resident symbols ------------------------------------------------------------------
    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in go.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in go.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
        self.assertEqual(tool, {k: (a, s) for k, (a, s, _) in ALLOWLIST.items()})
        self.assertEqual(set(self.resident), set(ALLOWLIST))

    def test_linked_addresses(self):
        import relayout
        import native_tables
        for name, (address, size, _) in ALLOWLIST.items():
            got = self.resident[name][0]
            if size is None:
                self.assertEqual(got, address, name)
            elif name == 'g_tex_slots':
                native_tables.layout()
                t = next(t for t in native_tables.TABLES if t.name == 'CharTexSlots')
                self.assertEqual((got, t.new_dims), (t.new, (2, 32)))
            else:
                self.assertEqual(got, relayout.linked(address), name)
        self.assertEqual(self.resident['g_prop'][0], 0x80060E20 + relayout.SHIFT)
        self.assertEqual(self.resident['g_hud_tex'][0], 0x80055FCC)          # initialised data stays

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = go.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in go.SOURCES:
            out = subprocess.run([nm, '-u', str(go.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        self.assertLessEqual(undefined - {'gas_attack', 'gas_frame', 'gas_reset', 'gas_puffs_start'}, set(ALLOWLIST))
        for base in go.BASES:
            blocks, names = self.links[base]
            own = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
            own.append((names['__state_start'], names['__state_end']))
            calls = {self.resident[k][0] for k, v in ALLOWLIST.items() if v[1] is None}
            data = [(a, a + s) for k, (a, s) in self.resident.items() if s]
            inside = lambda a: any(lo <= a < hi for lo, hi in own)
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
        def body(exe, address, n):
            return struct.unpack_from('<%dI' % n, exe, address - 0x80010000 + 0x800)
        # rsin: identical but its internal j/jal (same distance)
        a, b = body(self.bag1, 0x80049E1C, 15), body(self.exe, 0x80044FCC, 15)
        for x, y in zip(a, b):
            if x != y:
                self.assertIn(x >> 26, (2, 3))
                self.assertEqual(x >> 26, y >> 26)
                self.assertEqual(((x & 0x3FFFFFF) << 2) - (0x80049E1C & 0xFFFFFFF),
                                 ((y & 0x3FFFFFF) << 2) - (0x80044FCC & 0xFFFFFFF))
        # rcos: identical but the table address: each lui/lh pair reads the same table offset
        a, b = body(self.bag1, 0x80049EEC, 40), body(self.exe, 0x8004509C, 40)
        moved, hi = set(), {}
        for k, (x, y) in enumerate(zip(a, b)):
            if x >> 26 == 0x0F:                               # lui at, table hi
                self.assertEqual(x & 0xFFFF0000, y & 0xFFFF0000)
                hi = {'a': (x & 0xFFFF) << 16, 'b': (y & 0xFFFF) << 16}
                continue
            if x >> 26 == 0x21 and (x >> 21) & 31 == 1:       # lh v0, lo(at)
                self.assertEqual(x & 0xFFFF0000, y & 0xFFFF0000)
                s16 = lambda v: (v & 0xFFFF ^ 0x8000) - 0x8000
                moved.add((hi['a'] + s16(x)) - (hi['b'] + s16(y)))
                continue
            if x >> 26 == 2:                                  # internal j: same distance
                self.assertEqual(((x & 0x3FFFFFF) << 2) - (0x80049EEC & 0xFFFFFFF),
                                 ((y & 0x3FFFFFF) << 2) - (0x8004509C & 0xFFFFFFF))
                continue
            self.assertEqual(x, y, f'+{4 * k:#x}')
        self.assertEqual(len(moved), 1)
        # the quarter-wave tables (0x401 entries; BAG1 8005BD60, BAG2 = BAG1 - delta) are identical
        delta = moved.pop()
        t1 = 0x8005BD60
        t2 = t1 - delta
        self.assertEqual(t2, 0x80058CE0)
        self.assertEqual(self.bag1[t1 - 0x80010000 + 0x800:][:0x802], self.exe[t2 - 0x80010000 + 0x800:][:0x802])
        # PropDraw: BAG1 8002DC18 = BAG2 80029D4C (stack-switch wrapper), reached by 80029D84
        a, b = body(self.bag1, 0x8002DC18, 14), body(self.exe, 0x80029D4C, 14)
        self.assertEqual([x for x in a if x >> 26 != 3], [y for y in b if y >> 26 != 3])
        self.assertIn(j(0x80029D4C, 3), body(self.exe, 0x80029D84, 12))
        # Sprite_Billboard's projection call is BAG1 RotTransPers 8004B47C's byte-identical twin
        self.assertIn(j(0x800460AC, 3), body(self.exe, 0x8002DDE4, 40))
        self.assertEqual(self.bag1[0x8004B47C - 0x80010000 + 0x800:][:0x30],
                         self.exe[0x800460AC - 0x80010000 + 0x800:][:0x30])

    # ---- BAG1 data the C carries -----------------------------------------------------------
    def rodata(self, base, symbol, size):
        names, blocks = self.names(base), self.blocks(base)
        address = names[symbol]
        for off, room, code, text in blocks.values():
            if base + off <= address < base + off + len(code):
                return code[address - base - off:][:size]
        self.fail(symbol)

    def test_node_map_data_is_bag1(self):
        import build_frida_model as f
        maps = json.loads(f.MAPS.read_text())['GAS_']['0']
        self.assertEqual(self.rodata(go.P2, 'track_map', 60), bytes(maps['roots12'] + maps['root3']))
        self.assertEqual(maps['extra'], {'0x36f2': 13, '0x36f3': 8})
        alias = self.rodata(go.P2, 'clip_alias', 2 * (len(f.ALIAS) + 1))
        self.assertEqual(alias, b''.join(bytes(p) for p in f.ALIAS) + bytes([0xFF, 0]))
        # BAG1 node map 801DA7BC writes +0x36F2 = 13 (t3) and +0x36F3 = 8 (a1)
        word = lambda a: struct.unpack_from('<I', self.bag1_ovl, a - BAG1_BASE)[0]
        self.assertEqual((word(0x801DA89C), word(0x801DA8A0)), (0xA08B36F2, 0xA08536F3))

    def test_jar_and_smoke_tables_are_bag1(self):
        word = lambda a: struct.unpack_from('<I', self.bag1_ovl, a - BAG1_BASE)[0]
        bag1_heights = [word(0x801DCECC + 4 * i) for i in range(14)]
        heights = struct.unpack('<32H', self.rodata(go.P2, 'jar_height', 64))
        twins = {0: 0, 1: 1, 4: 4, 5: 5, 7: 7, 8: 8, 10: 10, 11: 11, 12: 12, 19: 2, 20: 3, 21: 6, 22: 9}
        # NEW CE 2026-11-17: the BAG2 natives (0..17) are sized from their own models, never
        # below BAG1's value (low 12 bits), with a width boost in the top 4 bits; the ports
        # (19..22) keep BAG1's exactly.
        for bag2, bag1 in twins.items():
            if bag2 < 18:
                self.assertGreaterEqual(heights[bag2] & 0xFFF, bag1_heights[bag1], f'BAG2 id {bag2}')
            else:
                self.assertEqual(heights[bag2], bag1_heights[bag1], f'BAG2 id {bag2}')
        for i in range(32):
            if i not in twins:
                self.assertGreaterEqual(heights[i] & 0xFFF, 0x186, i)
                if i >= 18:
                    self.assertEqual(heights[i], 0x186, i)
        self.assertEqual((heights[9] & 0xFFF, heights[9] >> 12), (0x204, 5))   # Bi-O
        frames = self.rodata(go.P2, 'smoke_frame', 16 * 6)
        for k in range(16):
            u, pad, v, pad2, w, h = struct.unpack_from('<4B2h', self.bag1_ovl, 0x801DCE4C - BAG1_BASE + 8 * k)
            self.assertEqual(struct.unpack_from('<2B2h', frames, 6 * k), (u, v, w, h))
        offsets = struct.unpack('<16i', self.rodata(go.P2, 'jet_offset', 64))
        # the last pad word, 801DCF40, is the first bss word (zero)
        self.assertEqual(offsets, struct.unpack_from('<15i', self.bag1_ovl, 0x801DCF04 - BAG1_BASE) + (0,))
        dirs = struct.unpack('<8i', self.rodata(go.P2, 'jet_dir', 32))
        self.assertEqual(dirs, struct.unpack_from('<8i', self.bag1_ovl, 0x801DA79C - BAG1_BASE))

    def test_victim_pose_is_bag1_clip_70(self):
        """BAG1 attacker 9 -> victim state 0x7B (80022564) -> clip 70 (state table 8005589C - 100):
        one pose in all 14 BAG1 clip sets (same joint angles; only the root differs). The overlay
        carries BAG1 Heat's clip 70 byte for byte and lends it (gaso_attack.c pose_lend); pose_hip
        is BAG1's clip-70 / clip-60 root Y by BAG2 id, the median of the 14 for the others."""
        import statistics
        import bag2anim
        import build_frida_model as f
        self.assertEqual(self.bag1[0x800 + 0x8005589C - 0x80010000 + 0x7B - 100], 70)
        name = lambda i: self.bag1[0x800 + 0x800146F8 - 0x18 * i - 0x80010000:][:8].decode()
        clips = [bag2anim.clip_list(f.kids((f.BAG1 / 'PLAYER2' / f'{name(i)}.DFS').read_bytes())[1])[0]
                 for i in range(14)]
        self.assertEqual(name(0), 'P_HEATA2')
        pose = self.rodata(go.P2, 'bag1_pose', 348)
        self.assertEqual(pose, clips[0][70])
        decoded = [bag2anim.decode_clip(c[70]) for c in clips]
        bones = lambda d: {t: v for t, v in d['tracks'].items() if t != -1}
        for i, d in enumerate(decoded):
            self.assertEqual((d['frames'], sorted(bones(d))), (2, list(range(19))), name(i))
            # Strike (1, second key) and Kitty-N (7) bend one leg joint (track 5) differently;
            # the port lends the shared pose to every victim
            differ = [t for t in range(19) if bones(d)[t] != bones(decoded[0])[t]]
            self.assertEqual(differ, [5] if i in (1, 7) else [], name(i))
        root_y = lambda c: bag2anim.decode_clip(c)['tracks'][-1][0][1]
        hip = {i: round(root_y(c[70]) * 4096 / root_y(c[60])) for i, c in enumerate(clips)}
        median = int(statistics.median(hip.values()))
        twins = {0: 0, 1: 1, 4: 4, 5: 5, 7: 7, 8: 8, 10: 10, 11: 11, 12: 12, 19: 2, 20: 3, 21: 6, 22: 9}
        got = struct.unpack('<32H', self.rodata(go.P2, 'pose_hip', 64))
        self.assertEqual(got, tuple(hip[twins[i]] if i in twins else median for i in range(32)))
        # the pose's root streams sit where pose_lend's root_start finds them
        off = struct.unpack_from('<I', pose)[0]
        self.assertEqual(struct.unpack_from('<Hh', pose, off + 4 + 5), (5, 1443))

    def test_smoke_table_is_a_bag2_native_one(self):
        """The 16 smoke frames also sit in BAG2's native stage overlays (drawn with HUD record
        3's CLUT row 11): the HUD sheet has them."""
        frames = self.bag1_ovl[0x801DCE4C - BAG1_BASE:][:0x80]
        self.assertIn(frames[:16], BAG2_BIN.read_bytes())

    def test_sounds_are_his_renumbered_bank(self):
        import gaso_assets
        code = self.blocks(go.P2)['effect']
        words = set(text_words(code[2], code[3]))
        for bag1 in (0x1806, 0x180A):
            self.assertIn(0x24040000 | gaso_assets.SFX[bag1], words, f'addiu a0, zero, {gaso_assets.SFX[bag1]:#x}')

    def test_bag2_prop_loader_needs_two_copies_for_gaso(self):
        """BAG1 builds two one-node jars for Gas-O (800397E8: count 2, +0xEC link 800398B4); retail
        BAG2 FUN_80030A4C builds two only for ids 7/15 (80031164..80031174) and none for id 22.
        The prop-loader change is the asset/exe session's; this records the retail fact."""
        body = lambda a, n: struct.unpack_from('<%dI' % n, self.exe, a - 0x80010000 + 0x800)
        self.assertEqual(body(0x80031158, 8), (0x24020007, 0x0800C45E, 0x24110001, 0x10620003,
                                               0x2402000F, 0x14620002, 0x00000000, 0x24110002))
        bag1 = struct.unpack_from('<I', self.bag1, 0x800398B4 - 0x80010000 + 0x800)[0]
        self.assertEqual(bag1, 0xAE4200EC)                       # sw v0, 0xEC(s2): jar 1 -> jar 2


if __name__ == '__main__':
    unittest.main()
