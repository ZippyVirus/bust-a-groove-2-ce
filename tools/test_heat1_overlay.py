"""BAG1 Heat's overlay C (decomp/heat1/overlay/): placement, dead range, MIPS-I hazards, resident
references, BAG1 data and the BAG1 facts the port relies on.

Run from tools/:  python -m unittest test_heat1_overlay   (pytest-compatible class)
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (SCUS_942.63, PLAYER1E/P_HEATA1.DFS,
PLAYER1E/P_HEATB1.DFS, PLAYER2/P_HEATA2.DFS) and the PSn00bSDK GCC (ce_c_functions.toolchain()).
Static only: nothing here shows the fire in the running game.
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import heat1_overlay as ho  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402  (shared R3000 helpers and the exe call-site census)

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = tp.BAG2_EXE
BAG1_EXE = tp.BAG1_EXE
BAG2_BIN = tp.BAG2_BIN
BAG1_HEAT = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_HEATA1.DFS'
BAG1_HEAT_B = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_HEATB1.DFS'
BAG1_HEAT_MODEL = ROOT / 'extracted/BAG1_USA/PLAYER2/P_HEATA2.DFS'
HEAT = 0
HEAT1 = 23
BAG1_BASE = 0x801DA778
# BAG1 per-id overlay tables (14 ids per side), id 0 = Heat: name -> (table, P1 entry)
BAG1_TABLES = {'node_map': (0x80057EC4, 0x801DC1A8), 'hand': (0x800593B4, 0x801DC29C),
               'init': (0x80057F34, 0x801DC894), 'attack': (0x80059424, 0x801DC6A8),
               'frame': (0x80055924, 0x801DC7EC)}

# Resident BAG2 symbols the C may use: name -> (Studio address, size or None for code, source of truth).
ALLOWLIST = {
    **{k: v for k, v in tp.ALLOWLIST.items() if k in ho.FUNCTIONS or k in ho.GLOBALS or k == 'g_tex_slots'},
    'rsin': (0x80044FCC, None, 'BAG1 80049E1C (test_gaso_overlay checks the twin)'),
    'rcos': (0x8004509C, None, 'BAG1 80049EEC (test_gaso_overlay checks the twin)'),
    'RotTransPers': (0x800460AC, None, 'BAG1 8004B47C, byte-identical (checked below)'),
    'MoveImage': (0x800482F4, None, 'BAG1 8004D044, identical but internal call/string (checked below)'),
}


def text_words(code, text):
    return struct.unpack('<%dI' % (text // 4), code[:text])


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


def word(data, address, base):
    return struct.unpack_from('<I', data, address - base)[0]


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN, BAG1_HEAT, BAG1_HEAT_MODEL)),
                     'extracted discs not present')
class Heat1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import build_frida_model as f
        retail = f.kids(BAG2_BIN.read_bytes())
        dbi = lambda row: next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')
        cls.dbi = {base: dbi(row) for row, base in zip(ho.TEX_ROWS, ho.BASES)}
        cls.alt = {base: dbi(row) for row, base in zip(ho.ALT_TEX_ROWS, ho.BASES)}
        cls.links = {base: ho.link_side(base) for base in ho.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        cls.resident = ho.resident()
        heat = f.kids(BAG1_HEAT.read_bytes())
        cls.bag1_ovl = next(c for c in heat if c[:4] == b'DBI_')[12:]

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + ho.BODY_SIZE]

    def bag1_word(self, address):
        return word(self.bag1_ovl, address, BAG1_BASE)

    # ---- placement -------------------------------------------------------------------------
    def test_routines_in_heat_entry_points_and_rooms(self):
        for base in ho.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(ho.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    self.assertEqual(text % 4, 0)
                    if name in ho.ROUTINES:
                        self.assertEqual((off, room), ho.ROUTINES[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), ho.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            self.assertGreaterEqual(spans[0][0], ho.DEAD[0])
            self.assertLessEqual(spans[-1][1], ho.DEAD[1])

    def test_wrappers(self):
        for base in ho.BASES:
            names, blocks = self.names(base), self.blocks(base)
            # BAG1 801DC6A8: `jal 801DAA10; move a1, a2` (the event value is dropped)
            self.assertEqual(blocks['heat1_attack'][2], struct.pack('<II', j(names['fire_launch']), 0x00C02825),
                             'heat1_attack is not `j fire_launch; move a1, a2`')
            self.assertEqual(blocks['heat1_frame'][2], struct.pack('<II', j(names['fire_frame']), 0),
                             'heat1_frame is not `j fire_frame; nop`')
            self.assertEqual(blocks['heat1_handler_a'][2], struct.pack('<II', 0x03E00008, 0),
                             'HandlerA is not an empty return')
            init = set(text_words(blocks['heat1_init'][2], blocks['heat1_init'][3]))
            for callee in ('heat1_hand', 'heat1_blink', 'fire_reset'):
                self.assertTrue({j(names[callee], 3), j(names[callee], 2)} & init, f'init does not call {callee}')
            hand = set(text_words(blocks['heat1_hand'][2], blocks['heat1_hand'][3]))
            self.assertTrue({j(names['heat1_eye'], 3), j(names['heat1_eye'], 2)} & hand,
                            'the hand handler does not show eye frames')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in ho.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)
        s1, s2 = (self.names(b)['__state_end'] - self.names(b)['__state_start'] for b in ho.BASES)
        self.assertEqual(s1, s2)

    def test_state_fits_heats_own_bss(self):
        """The effect state (BAG1 bss 3576 B) lies in BAG2 Heat's own bss: the DBI_ header stays."""
        for base in ho.BASES:
            names = self.names(base)
            self.assertEqual(names['__state_start'], base + ho.BODY_SIZE)
            self.assertLessEqual(names['__state_end'], base + ho.BODY_SIZE + ho.RETAIL_BSS)
            self.assertEqual(ho.bss_size(base, names), ho.RETAIL_BSS)
            self.assertLessEqual(ho.BODY_SIZE + ho.RETAIL_BSS, ho.WINDOW)

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_heat_overlay(self):
        for base in ho.BASES:
            counts = ho.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)
            self.assertGreater(counts['bss'], 0)

    def test_heat_code_has_no_outside_references(self):
        """Nothing but BAG2 Heat's own code reaches his code or bss: no header table, no data word,
        no switch table (his code has no `jr` through a register other than ra)."""
        for base in ho.BASES:
            body = self.body(base)
            words = struct.unpack_from('<%dI' % (len(body) // 4), body)
            jr = [4 * i for i, w in enumerate(words) if ho.CODE[0] <= 4 * i < ho.CODE[1]
                  and w >> 26 == 0 and w & 63 == 8 and (w >> 21) & 31 != 31]
            self.assertEqual(jr, [])
            refs = ho.references(body, base)
            self.assertFalse([1 for at, t in refs if ho.DEAD[0] <= t < ho.DEAD[1] and not ho.DEAD[0] <= at < ho.DEAD[1]])
            # the eight data bytes in DEAD past the code: read by two lui pairs of the code only
            readers = {at for at, t in refs if ho.CODE[1] <= t < ho.DEAD[1]}
            self.assertEqual(readers, {0x163C, 0x29D0})

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in ho.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = ho.P2
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x4200, j(base + 0x100, 3))      # Heat data calling dead code
        with self.assertRaises(ValueError):
            ho.audit_dead_range(bytes(body), base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x4200, base + ho.BODY_SIZE + 0x10)   # a bss pointer in data
        with self.assertRaises(ValueError):
            ho.audit_dead_range(bytes(body), base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x4200, base + 0x2000)           # a pointer into dead code
        with self.assertRaises(ValueError):
            ho.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x100] ^= 1
        with self.assertRaises(ValueError):
            ho.audit_dead_range(bytes(changed), base)

    def test_exe_tables_for_heat_are_the_six_entries(self):
        """id 23 copies Heat's rows (native_tables.TEMPLATES); each lands on a replaced entry."""
        import native_tables
        self.assertEqual(native_tables.TEMPLATES.get(HEAT1, HEAT), HEAT)   # integration: TEMPLATES[23] = 0
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(ho.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + HEAT))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value, base + ho.LIVE_ENTRIES[role])
                    self.assertEqual(value, self.names(base)[ho.ROLES[role]])

    def test_command_tables_point_outside_the_code(self):
        """CommandTableShort/Long rows for id 0 point at Heat's command data (+0x4AC8..), past DEAD."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (HEAT * row + k))
                if not value:
                    continue
                base = ho.P2 if value >= ho.P2 else ho.P1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertGreaterEqual(value - base, ho.DEAD[1])
                    self.assertLess(value - base, ho.BODY_SIZE)

    def test_exe_direct_calls_into_overlays_are_id_gated(self):
        n = (len(self.exe) - 0x800) // 4
        found = set()
        for i in range(n):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 in (2, 3):
                target = 0x80000000 | (w & 0x3FFFFFF) << 2
                if any(b <= target < b + ho.WINDOW for b in ho.BASES):
                    found.add(0x80010000 + 4 * i)
        self.assertEqual(found, set(tp.EXE_DIRECT_CALLS))
        self.assertFalse({HEAT, HEAT1} & set(tp.EXE_DIRECT_CALLS.values()))

    def test_exe_reads_into_the_windows_are_capoeira_only(self):
        """Absolute exe accesses into either window's dead range or state: only 80028E68.. (+0x3B7/8
        from 801D0000 = P1 +0x3EA7/+0x3EA8, and the P2 twins at 80028ECC..80028F20), gated by id 10
        (80028C84..80028C8C)."""
        words = struct.unpack('<%dI' % ((len(self.exe) - 0x800) // 4), self.exe[0x800:len(self.exe) // 4 * 4])
        hits = tp.lui_addresses(b''.join(struct.pack('<I', w) for w in words), 0x80010000)
        for base in ho.BASES:
            lo, hi = self.names(base)['__state_start'], self.names(base)['__state_end']
            self.assertEqual([(hex(a), hex(t)) for a, t in hits if lo <= t < hi], [])
            dead = [(a, t) for a, t in hits if base + ho.DEAD[0] <= t < base + ho.DEAD[1]]
            self.assertTrue(all(0x80028E68 <= a < 0x80028F40 and t - base in (0x3EA7, 0x3EA8) for a, t in dead),
                            [(hex(a), hex(t)) for a, t in dead])
        self.assertEqual(tp.word(self.exe, 0x80028C84) >> 16, 0x9223)          # lbu v1, 4(s1): id
        self.assertEqual(tp.word(self.exe, 0x80028C88), 0x2402000A)             # li v0, 10
        self.assertEqual(tp.word(self.exe, 0x80028C8C) >> 16, 0x1462)          # bne v1, v0

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in ho.BASES:
            out = ho.install(self.dbi[base], base)
            size, bss = struct.unpack_from('<II', out, 4)
            self.assertEqual((out[:4], size, bss, len(out)), (b'DBI_', ho.BODY_SIZE, ho.RETAIL_BSS, len(self.dbi[base])))
            body = out[12:12 + size]
            for off, room, code, text in self.blocks(base).values():
                self.assertEqual(body[off:off + len(code)], code)
            changed = [i for i in range(size) if body[i] != self.body(base)[i]]
            self.assertTrue(all(ho.DEAD[0] <= i < ho.DEAD[1] for i in changed))
            # no BAG2 Heat bytes are left in the cleared range: only BAG1 Heat's blocks or zeros
            blocks = [(o, o + len(c)) for o, r, c, t in self.blocks(base).values()]
            for i in range(*ho.DEAD):
                if not any(x <= i < y for x, y in blocks):
                    self.assertEqual(body[i], 0, f'+{i:#x}')
            self.assertEqual(body[:ho.DEAD[0]], self.body(base)[:ho.DEAD[0]])
            self.assertEqual(body[ho.DEAD[1]:], self.body(base)[ho.DEAD[1]:])
            self.assertEqual(ho.install(self.alt[base], base), out)
            with self.assertRaises(ValueError):
                ho.install(out, base)                       # never patch twice

    def test_no_bag2_heat_code_in_the_blocks(self):
        """Anti-clone: no 32-byte run of BAG2 Heat's code reappears in what is installed."""
        for base in ho.BASES:
            heat = self.body(base)[ho.CODE[0]:ho.CODE[1]]
            runs = {heat[i:i + 32] for i in range(0, len(heat) - 31, 4)}
            for name, (off, room, code, text) in self.blocks(base).items():
                for i in range(0, text - 31, 4):
                    self.assertNotIn(code[i:i + 32], runs, f'{name} +{i:#x}')

    # ---- R3000 rules -----------------------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in ho.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_hazard_check_rejects_a_load_delay(self):
        lw_v0 = 0x8C820000          # lw v0, 0(a0)
        use_v0 = 0x00401021         # addu v0, v0, zero
        self.assertTrue(ho.hazards(struct.pack('<II', lw_v0, use_v0), 0x801CC514))

    # ---- resident symbols ------------------------------------------------------------------
    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in ho.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in ho.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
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

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = ho.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in ho.SOURCES:
            out = subprocess.run([nm, '-u', str(ho.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'fire_launch', 'fire_frame', 'fire_reset', 'heat1_blink', 'heat1_eye', 'heat1_hand'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in ho.BASES:
            blocks, names = self.links[base]
            mine = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
            mine.append((names['__state_start'], names['__state_end']))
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
                    # (below 80010000: constants, e.g. a spark's first word 0x80000001)
                    if not 0x80010000 <= address < 0x80200000:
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
        # RotTransPers: 44 bytes, byte-identical
        self.assertEqual(body(self.bag1, 0x8004B47C, 11), body(self.exe, 0x800460AC, 11))
        # MoveImage: 184 bytes, identical but its internal j/jal and the low halves of three lui
        # pairs (its name string, its command buffer, the GPU driver table)
        a, b = body(self.bag1, 0x8004D044, 46), body(self.exe, 0x800482F4, 46)
        differ = [k for k, (x, y) in enumerate(zip(a, b)) if x != y]
        self.assertTrue(differ)
        for k in differ:
            self.assertIn(a[k] >> 26, (2, 3, 9, 0x23), f'+{4 * k:#x}')    # j / jal / addiu, lw of a lui pair
            self.assertEqual(a[k] >> 26, b[k] >> 26, f'+{4 * k:#x}')
            if a[k] >> 26 not in (2, 3):
                self.assertEqual(a[k] >> 16, b[k] >> 16, f'+{4 * k:#x}')   # same registers
        # SetShadeTex (BAG1 8004FA3C) has no BAG2 copy: BAG2's SetSemiTrans is followed by
        # SetPolyF3 (len 4, code 0x20); the C writes `code &= 0xFE` (a no-op after SetPolyFT4)
        self.assertEqual(body(self.bag1, 0x8004FA3C, 10)[:2], (0x10A00004, 0))
        self.assertEqual(body(self.exe, 0x8004ADCC, 2), (0x24020004, 0xA0820003))
        # the other functions: byte-identical to BAG1's (as in test_pinky_overlay)
        for name in ('SetRotMatrix', 'SetTransMatrix', 'RotTransPers4', 'SetPolyFT4', 'Rand'):
            bag2, bag1, _ = ho.FUNCTIONS[name]
            self.assertEqual(body(self.bag1, bag1, 8), body(self.exe, bag2, 8), name)

    # ---- BAG1 facts and data the C carries -------------------------------------------------
    def rodata(self, base, symbol, size):
        names, blocks = self.names(base), self.blocks(base)
        address = names[symbol]
        for off, room, code, text in blocks.values():
            if base + off <= address < base + off + len(code):
                return code[address - base - off:][:size]
        self.fail(symbol)

    def test_bag1_tables_reach_the_routines_ported(self):
        """BAG1's five per-id tables, id 0 (P1 side), point at the routines this port translates;
        P_HEATB1 is the same overlay linked at 801DDF94 (P2)."""
        for name, (table, entry) in BAG1_TABLES.items():
            self.assertEqual(tp.word(self.bag1, table), entry, name)
            self.assertEqual(tp.word(self.bag1, table + 14 * 4), entry - BAG1_BASE + 0x801DDF94, name)
        self.assertEqual((self.bag1_word(0x801DC6B0), self.bag1_word(0x801DC6B4)), (j(0x801DAA10, 3), 0x00C02821))
        self.assertEqual(len(self.bag1_ovl), 8896)

    def test_node_map_data_is_bag1(self):
        import build_frida_model as f
        maps = json.loads(f.MAPS.read_text())['HEAT']['0']
        self.assertEqual(self.rodata(ho.P2, 'track_map', 60), bytes(maps['roots12'] + maps['root3']))
        self.assertEqual(maps['extra'], {'0x36f2': 12, '0x36f3': 8})
        # hand_nodes compiles to immediates: li v0, n; sb v0, 0x80A+k(a0)
        off, room, code, text = self.blocks(ho.P2)['heat1_node_map']
        w = text_words(code, text)
        stores, v0 = {}, None
        for x in w:
            if x >> 16 == 0x2402:
                v0 = x & 0xFFFF
            elif x >> 16 == 0xA082 and v0 is not None:
                stores[x & 0xFFFF] = v0
        self.assertEqual(stores, {0x80A: 12, 0x80B: 8, 0x80C: 7, 0x80D: 5})
        alias = self.rodata(ho.P2, 'clip_alias', 2 * (len(f.ALIAS) + 1))
        self.assertEqual(alias, b''.join(bytes(p) for p in f.ALIAS) + bytes([0xFF, 0]))
        # BAG1 801DC1A8: t3 = 12, a1 = 8 stored to +0x36F2 / +0x36F3
        self.assertEqual(self.bag1_word(0x801DC1F0), 0x240B000C)
        self.assertEqual((self.bag1_word(0x801DC288), self.bag1_word(0x801DC28C)), (0xA08B36F2, 0xA08536F3))

    def test_hand_and_init_are_bag1(self):
        """BAG1 hand handler cases 1-6: node 15's / 18's child (+0xFE8 / +0x12E8 from +0x14) =
        node 16/20/21 / 19/22/23 and root-3 entries +0x36DD / +0x36DF; init copies 16->20,
        19->22, 16->21, 19->23."""
        cases = {1: (0xFE8, 0x1000, 0x36DD), 2: (0xFE8, 0x1400, 0x36DD), 3: (0xFE8, 0x1500, 0x36DD),
                 4: (0x12E8, 0x1300, 0x36DF), 5: (0x12E8, 0x1600, 0x36DF), 6: (0x12E8, 0x1700, 0x36DF)}
        for code, (link, node, root3) in cases.items():
            at = self.bag1_word(0x801DA794 + 4 * code)
            w = [self.bag1_word(at + 4 * k) for k in range(5)]
            self.assertEqual(w[0], 0x24820000 | node, code)          # addiu v0, a0, node*0x100
            self.assertEqual(w[1], 0xAC820000 | link, code)          # sw v0, link(a0)
            self.assertEqual(w[2], 0x24020000 | node >> 8, code)     # li v0, node
            self.assertEqual(w[4], 0xA2620000 | root3, code)         # sb v0, root3(s3)
        self.assertEqual(self.bag1_word(0x801DA794), 0x801DC5B4)     # code 0
        self.assertEqual({self.bag1_word(0x801DA794 + 4 * k) for k in range(7, 101)}, {0x801DC68C})
        copies = struct.unpack('<8B', self.rodata(ho.P2, 'node_copies', 8))
        self.assertEqual(copies, (16, 20, 19, 22, 16, 21, 19, 23))

    def test_fire_frames_are_bag1(self):
        """801DCA18: 14 fire frames {u, v}, the last data of the BAG1 overlay body."""
        self.assertEqual(self.rodata(ho.P2, 'fire_uv', 28), self.bag1_ovl[0x801DCA18 - BAG1_BASE:][:28])
        self.assertEqual(0x801DCA18 - BAG1_BASE + 32, len(self.bag1_ovl))

    def test_sound_is_his_renumbered_bank(self):
        self.assertEqual(self.bag1_word(0x801DABEC), 0x24041005)     # BAG1: addiu a0, zero, 0x1005
        code = self.blocks(ho.P2)['effect']
        self.assertIn(0x24040000 | ho.SFX[0x1005], set(text_words(code[2], code[3])))

    def test_bag1_attack_clip(self):
        """BAG1 Heat's attack is clip 63 (51 frames): one attack event (type 0x10, frame 1, value
        1); the clips carry hand codes 1..6 only (type 1); blink codes come from the overlay."""
        import build_frida_model as f
        import bag2anim
        clips = bag2anim.clip_list(f.kids(BAG1_HEAT_MODEL.read_bytes())[1])[0]

        def events(clip):
            off = struct.unpack_from('<I', clip, 0)[0]
            if len(clip) < 8 or off == 0 or off + 4 > len(clip):
                return []
            r = off + struct.unpack_from('<I', clip, off)[0]
            p = r + 4 + 2 * struct.unpack_from('<H', clip, r + 2)[0]
            out = []
            while struct.unpack_from('<H', clip, p)[0]:
                out.append(struct.unpack_from('<3H', clip, p))
                p += 6
            return out
        attacks = [(i, e) for i, c in enumerate(clips) for e in events(c) if e[0] == 0x10]
        self.assertEqual(attacks, [(63, (0x10, 1, 1))])
        self.assertEqual({e[2] for c in clips for e in events(c) if e[0] == 1}, set(range(1, 7)))

    def test_victim_reaction_is_bag1s_table_row(self):
        """BAG1 picks attacker 0's victim reaction from 80054E78[0] = (202, 1); only attacker 9 has
        its own branch (8002256C). Retail BAG2 Heat's HitReactionClip row is (202, 1) too."""
        self.assertEqual(tuple(self.bag1[0x800 + 0x80054E78 - 0x80010000:][:2]), (202, 1))
        self.assertEqual((tp.word(self.bag1, 0x8002256C), tp.word(self.bag1, 0x8002257C)), (0x24020009, 0x2412007B))
        self.assertEqual(tuple(self.exe[0x800 + 0x800527D0 - 0x80010000:][:2]), (202, 1))

    def test_bag2_heats_attack_is_not_bag1s(self):
        """BAG2 Heat's fire is a different effect, not BAG1's in new clothes: his attack reads the
        BAG2 attack result (MatchSide 8005FC18 hit_flag +0x2D, attack_state +0x2C) and plays 0x1009,
        his fire slots are 0x14 bytes in threes with 32 trail records; BAG1's is timed only by the
        request (no BAG1 result record 80068704 / 80068758 read), one 0x44-byte column per slot,
        sound 0x1005. (The port's own blocks read MatchSide only for the NEW CE parry reflect,
        decomp/ports/port_reflect.h, linked at the relinked address.)"""
        heat2 = self.body(ho.P1)
        lui = lambda code, base: {t for a, t in tp.lui_addresses(code, base)}
        self.assertIn(0x8005FC18, lui(heat2[:ho.CODE[1]], ho.P1))
        self.assertIn(0x24041009, struct.unpack_from('<%dI' % (ho.CODE[1] // 4), heat2))
        self.assertEqual(struct.unpack_from('<I', heat2, 0x3C4)[0], 0x9043002D)    # lbu v1, 0x2D(v0)
        bag1 = lui(self.bag1_ovl, BAG1_BASE)
        self.assertFalse({t for t in bag1 if 0x80068700 <= t < 0x80068800})
        import port_reflect_check
        self.assertNotIn(0x8005FC18, lui(b''.join(c for o, r, c, t in self.blocks(ho.P1).values()), ho.P1))
        self.assertTrue(port_reflect_check.reflects(self.blocks(ho.P1)['effect'][2]))


if __name__ == '__main__':
    unittest.main()
