"""BAG1 Strike's overlay C (decomp/strike1/overlay/): placement, dead range, MIPS-I hazards, resident
references, BAG1 (JP) data and the BAG1 facts the port relies on, incl. what the JP disc does
differently from the USA one.

Run from tools/:  python -m unittest test_strike1_overlay   (pytest-compatible class)
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_JPN (SLPS_012.32, PLAYER1/P_STRIA1.DFS,
PLAYER1/P_STRIB1.DFS, PLAYER2/P_STRIA2.DFS, PLAYER4/P_STRIA4.DFS), extracted/BAG1_USA (SCUS_942.63 and
the same Strike files under PLAYER1E/PLAYER2/PLAYER4) and the PSn00bSDK GCC (ce_c_functions.toolchain()).
Static only: nothing here shows the shots in the running game.
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import strike1_overlay as so  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402  (shared R3000 helpers and the exe call-site census)

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = tp.BAG2_EXE
BAG1_EXE = tp.BAG1_EXE                                   # USA SCUS_942.63
BAG1_JP_EXE = ROOT / 'extracted/BAG1_JPN/SLPS_012.32'
BAG2_BIN = tp.BAG2_BIN
JP = ROOT / 'extracted/BAG1_JPN'
US = ROOT / 'extracted/BAG1_USA'
JP_A1, JP_B1 = JP / 'PLAYER1/P_STRIA1.DFS', JP / 'PLAYER1/P_STRIB1.DFS'
US_A1 = US / 'PLAYER1E/P_STRIA1.DFS'
STRIKE = 1
STRIKE1 = 24
JP_BASE, US_BASE = so.JP_BASES[0], so.USA_BASES[0]

# Resident BAG2 symbols the C may use: name -> (Studio address, size or None for code, source of truth).
ALLOWLIST = {
    **{k: v for k, v in tp.ALLOWLIST.items() if k in so.FUNCTIONS or k in so.GLOBALS or k == 'g_tex_slots'},
    'RotTransPers': (0x800460AC, None, 'BAG1 8004B47C / JP 800474CC, byte-identical (checked below)'),
    'MoveImage': (0x800482F4, None, 'BAG1 8004D044 (test_heat1_overlay checks the twin)'),
    'Sprite_Billboard': (0x8002DDE4, None, 'BAG1 80035F10 / 80035A30 (Gas-O; same arguments)'),
    'ApplyMatrixSV': (0x80045D7C, None, 'BAG1 8004AE2C / JP 80046E8C, byte-identical (checked below)'),
    'VectorNormal': (0x8004540C, None, 'BAG1 8004A5BC / JP 8004662C (checked below)'),
    'NodeRotMatrix': (0x8001EEF8, None, 'BAG1 8001DED8 / JP 8001B84C; BAG2 Strike calls it the same way'),
    'RotMatrixX': (0x80046AEC, None, 'BAG1 8004BF7C / JP 80047FDC (checked below)'),
}
# the hand codes the C handles (JP 801D66D0 compare tree)
HANDLED = set(range(7)) | set(range(1100, 1105)) | set(range(1110, 1118)) | {1120, 1121}


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def dbi_body(path):
    d = next(c for c in kids(path.read_bytes()) if c[:4] == b'DBI_')
    size, bss = struct.unpack_from('<II', d, 4)
    return d[12:12 + size], size, bss


def text_words(code, text):
    return struct.unpack('<%dI' % (text // 4), code[:text])


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


def word(data, address, base):
    return struct.unpack_from('<I', data, address - base)[0]


def clip_events(clip):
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


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG1_JP_EXE, BAG2_BIN, JP_A1, JP_B1, US_A1)),
                     'extracted discs not present')
class Strike1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import build_frida_model as f
        retail = f.kids(BAG2_BIN.read_bytes())
        dbi = lambda row: next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')
        cls.dbi = {base: dbi(row) for row, base in zip(so.TEX_ROWS, so.BASES)}
        cls.alt = {base: dbi(row) for row, base in zip(so.ALT_TEX_ROWS, so.BASES)}
        cls.links = {base: so.link_side(base) for base in so.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.usa = BAG1_EXE.read_bytes()
        cls.jp = BAG1_JP_EXE.read_bytes()
        cls.resident = so.resident()
        cls.jp_ovl, cls.jp_size, cls.jp_bss = dbi_body(JP_A1)
        cls.jp_ovl_b = dbi_body(JP_B1)[0]
        cls.us_ovl = dbi_body(US_A1)[0]

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + so.BODY_SIZE]

    def jp_word(self, address):
        return word(self.jp_ovl, address, JP_BASE)

    def rodata(self, base, symbol, size):
        names, blocks = self.names(base), self.blocks(base)
        address = names[symbol]
        for off, room, code, text in blocks.values():
            if base + off <= address < base + off + len(code):
                return code[address - base - off:][:size]
        self.fail(symbol)

    # ---- placement -------------------------------------------------------------------------
    def test_routines_in_strike_entry_points_and_rooms(self):
        for base in so.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(so.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    self.assertEqual(text % 4, 0)
                    self.assertTrue(any(a <= off and off + len(code) <= b for a, b in so.DEAD))
                    if name in so.ROUTINES:
                        self.assertEqual((off, room), so.ROUTINES[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), so.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])

    def test_wrappers(self):
        for base in so.BASES:
            names, blocks = self.names(base), self.blocks(base)
            # JP 801D6A2C: `jal 801D5B8C; move a1, a2`, and 801D5B8C reads neither a1 nor a2
            self.assertEqual(blocks['strike1_attack'][2], struct.pack('<II', j(names['shots_both']), 0),
                             'strike1_attack is not `j shots_both; nop`')
            self.assertEqual(blocks['strike1_frame'][2], struct.pack('<II', j(names['strike1_tick']), 0),
                             'strike1_frame is not `j strike1_tick; nop`')
            self.assertEqual(blocks['strike1_handler_a'][2], struct.pack('<II', 0x03E00008, 0),
                             'HandlerA is not an empty return')
            init = set(text_words(blocks['strike1_init'][2], blocks['strike1_init'][3]))
            for callee in ('strike1_hand', 'strike1_palette_reset', 'shot_reset'):
                self.assertTrue({j(names[callee], 3), j(names[callee], 2)} & init, f'init does not call {callee}')
            hand = set(text_words(blocks['strike1_hand'][2], blocks['strike1_hand'][3]))
            for callee in ('strike1_palette', 'strike1_spin', 'shot_one'):
                self.assertTrue({j(names[callee], 3), j(names[callee], 2)} & hand, f'hand does not call {callee}')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in so.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)
        s1, s2 = (self.names(b)['__state_end'] - self.names(b)['__state_start'] for b in so.BASES)
        self.assertEqual(s1, s2)

    def test_state_fits_strikes_own_bss(self):
        """The effect state (BAG1 bss 0x752 B) lies in BAG2 Strike's own bss, past the exe's Capoeira
        reads: the DBI_ header stays."""
        for base in so.BASES:
            names = self.names(base)
            self.assertEqual(names['__state_start'], base + so.STATE_OFFSET)
            self.assertGreater(so.STATE_OFFSET, max(so.CAPOEIRA_READS))
            self.assertGreaterEqual(so.STATE_OFFSET, so.BODY_SIZE)
            self.assertLessEqual(names['__state_end'], base + so.BODY_SIZE + so.RETAIL_BSS)
            self.assertEqual(so.bss_size(base, names), so.RETAIL_BSS)
            self.assertLessEqual(so.BODY_SIZE + so.RETAIL_BSS, so.WINDOW)

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_strike_overlay(self):
        for base in so.BASES:
            counts = so.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)
            self.assertGreater(counts['bss'], 0)

    def test_strike_code_has_no_outside_references(self):
        """Nothing but BAG2 Strike's own code (and its own function-pointer table, read only by that
        code) reaches his code or bss; his code has no `jr` through a register other than ra (the
        pointer table is called through `jalr`, from +0x268 inside the code)."""
        for base in so.BASES:
            body = self.body(base)
            words = struct.unpack_from('<%dI' % (len(body) // 4), body)
            jr = [4 * i for i, w in enumerate(words) if so.CODE[0] <= 4 * i < so.CODE[1]
                  and w >> 26 == 0 and w & 63 == 8 and (w >> 21) & 31 != 31]
            self.assertEqual(jr, [])
            jalr = [4 * i for i, w in enumerate(words) if so.CODE[0] <= 4 * i < so.CODE[1]
                    and w >> 26 == 0 and w & 63 == 9]
            self.assertEqual(jalr, [0x268])
            refs = so.references(body, base)
            self.assertFalse([1 for at, t in refs if so.in_dead(t) and not so.in_dead(at)])
            # data words pointing into the code: only the pointer table +0x30DC..+0x30F8
            self.assertEqual({at for at, t in refs if at >= so.CODE[1] and t < so.CODE[1]},
                             set(range(0x30DC, 0x30F8, 4)))
            # the data in DEAD past the code is read by his code only
            self.assertTrue(all(at < so.CODE[1] for at, t in refs if so.in_dead(t) and t >= so.CODE[1]))
            # the 16 bytes before his code (kept as they are) are read only by his code, which goes away
            self.assertEqual({at for at, t in refs if t < so.CODE[0]}, {0xAF8, 0xB20})
            self.assertTrue(all(so.in_dead(at) for at, t in refs if t < so.CODE[0]))

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in so.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = so.P2
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x3200, j(base + 0x100, 3))      # command data calling dead code
        with self.assertRaises(ValueError):
            so.audit_dead_range(bytes(body), base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x3200, base + so.BODY_SIZE + 0x10)   # a bss pointer in data
        with self.assertRaises(ValueError):
            so.audit_dead_range(bytes(body), base)
        body = bytearray(self.body(base))
        struct.pack_into('<I', body, 0x3200, base + 0x2000)           # a pointer into dead code
        with self.assertRaises(ValueError):
            so.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x100] ^= 1
        with self.assertRaises(ValueError):
            so.audit_dead_range(bytes(changed), base)

    def test_exe_tables_for_strike_are_the_six_entries(self):
        """id 24 copies Strike's rows (native_tables.TEMPLATES); each lands on a replaced entry."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(so.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + STRIKE))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value, base + so.LIVE_ENTRIES[role])
                    self.assertEqual(value, self.names(base)[so.ROLES[role]])
                    lo, hi = so.REPLACED[next(k for k in so.REPLACED if role in k or
                                              (role == 'Init' and 'Init' in k))]
                    self.assertEqual(lo, so.LIVE_ENTRIES[role])

    def test_command_tables_point_outside_the_code(self):
        """CommandTableShort/Long rows for id 1 point at Strike's command data (+0x3A98..), past DEAD."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (STRIKE * row + k))
                if not value:
                    continue
                base = so.P2 if value >= so.P2 else so.P1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertFalse(so.in_dead(value - base))
                    self.assertGreaterEqual(value - base, so.DEAD[0][1])
                    self.assertLess(value - base, so.DEAD[1][0])

    def test_exe_direct_calls_into_overlays_are_id_gated(self):
        n = (len(self.exe) - 0x800) // 4
        found = set()
        for i in range(n):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 in (2, 3):
                target = 0x80000000 | (w & 0x3FFFFFF) << 2
                if any(b <= target < b + so.WINDOW for b in so.BASES):
                    found.add(0x80010000 + 4 * i)
        self.assertEqual(found, set(tp.EXE_DIRECT_CALLS))
        self.assertFalse({STRIKE, STRIKE1} & set(tp.EXE_DIRECT_CALLS.values()))

    def test_exe_reads_into_the_windows_are_capoeira_only(self):
        """Absolute exe accesses into either window's dead range or the state: none. The only exe
        accesses into Strike's window at all past his command data are Capoeira's +0x3EA7/+0x3EA8
        (80028E68..80028F20, gated by id 10 at 80028C84), which the state starts after."""
        words = struct.unpack('<%dI' % ((len(self.exe) - 0x800) // 4), self.exe[0x800:len(self.exe) // 4 * 4])
        hits = tp.lui_addresses(b''.join(struct.pack('<I', w) for w in words), 0x80010000)
        for base in so.BASES:
            lo, hi = self.names(base)['__state_start'], self.names(base)['__state_end']
            self.assertEqual([(hex(a), hex(t)) for a, t in hits if lo <= t < hi], [])
            self.assertEqual([(hex(a), hex(t)) for a, t in hits if base <= t < base + so.WINDOW and so.in_dead(t - base)], [])
            late = [(a, t) for a, t in hits if base + so.DEAD[1][1] <= t < base + so.WINDOW]
            self.assertTrue(all(0x80028E68 <= a < 0x80028F40 and t - base in so.CAPOEIRA_READS for a, t in late),
                            [(hex(a), hex(t)) for a, t in late])
        self.assertEqual(tp.word(self.exe, 0x80028C84) >> 16, 0x9223)          # lbu v1, 4(s1): id
        self.assertEqual(tp.word(self.exe, 0x80028C88), 0x2402000A)             # li v0, 10
        self.assertEqual(tp.word(self.exe, 0x80028C8C) >> 16, 0x1462)          # bne v1, v0

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in so.BASES:
            out = so.install(self.dbi[base], base)
            size, bss = struct.unpack_from('<II', out, 4)
            self.assertEqual((out[:4], size, bss, len(out)), (b'DBI_', so.BODY_SIZE, so.RETAIL_BSS, len(self.dbi[base])))
            body = out[12:12 + size]
            for off, room, code, text in self.blocks(base).values():
                self.assertEqual(body[off:off + len(code)], code)
            changed = [i for i in range(size) if body[i] != self.body(base)[i]]
            self.assertTrue(all(so.in_dead(i) for i in changed))
            blocks = [(o, o + len(c)) for o, r, c, t in self.blocks(base).values()]
            for a, b in so.DEAD:
                for i in range(a, b):
                    if not any(x <= i < y for x, y in blocks):
                        self.assertEqual(body[i], 0, f'+{i:#x}')
            self.assertEqual(body[:so.DEAD[0][0]], self.body(base)[:so.DEAD[0][0]])
            self.assertEqual(body[so.DEAD[0][1]:so.DEAD[1][0]], self.body(base)[so.DEAD[0][1]:so.DEAD[1][0]])
            self.assertEqual(so.install(self.alt[base], base), out)
            with self.assertRaises(ValueError):
                so.install(out, base)                       # never patch twice

    def test_no_bag2_strike_code_in_the_blocks(self):
        """Anti-clone: no 32-byte run of BAG2 Strike's code reappears in what is installed."""
        for base in so.BASES:
            strike = self.body(base)[so.CODE[0]:so.CODE[1]]
            runs = {strike[i:i + 32] for i in range(0, len(strike) - 31, 4)}
            for name, (off, room, code, text) in self.blocks(base).items():
                for i in range(0, text - 31, 4):
                    self.assertNotIn(code[i:i + 32], runs, f'{name} +{i:#x}')

    # ---- R3000 rules -----------------------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in so.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_hazard_check_rejects_a_load_delay(self):
        self.assertTrue(so.hazards(struct.pack('<II', 0x8C820000, 0x00401021), 0x801CC520))

    # ---- resident symbols ------------------------------------------------------------------
    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in so.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in so.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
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
        tools = so.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in so.SOURCES:
            out = subprocess.run([nm, '-u', str(so.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'shot_reset', 'shots_both', 'shot_one', 'strike1_tick', 'strike1_palette',
               'strike1_palette_reset', 'strike1_spin', 'strike1_hand'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in so.BASES:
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
        same = lambda a, b: sum(x == y for x, y in zip(a, b))
        # byte-identical in all three executables
        for name, n in (('ApplyMatrixSV', 23), ('SetRotMatrix', 12), ('SetTransMatrix', 8), ('RotTransPers', 11)):
            bag2, usa, _ = so.FUNCTIONS[name]
            self.assertEqual(body(self.jp, so.JP_FUNCTIONS[name], n), body(self.exe, bag2, n), name)
            self.assertEqual(body(self.usa, usa, n), body(self.exe, bag2, n), name)
        # RotMatrixX: 99 / 97 of 102 words equal (BAG2 / JP vs USA); it rotates rows 1 and 2
        self.assertGreaterEqual(same(body(self.usa, 0x8004BF7C, 102), body(self.exe, 0x80046AEC, 102)), 99)
        self.assertGreaterEqual(same(body(self.jp, 0x80047FDC, 102), body(self.usa, 0x8004BF7C, 102)), 97)
        # VectorNormal: same three loads, the same helper call shape, same stores (scheduling differs)
        for exe, a in ((self.jp, 0x8004662C), (self.exe, 0x8004540C), (self.usa, 0x8004A5BC)):
            w = body(exe, a, 11)
            self.assertEqual(w[:4], (0x8C880000, 0x8C890004, 0x8C8A0008, 0x03E03821))
            self.assertEqual(w[4] >> 26, 3)
            self.assertTrue({0xACA80000, 0xACA90004, 0xACAA0008} <= set(w))
        # BAG2 Strike's own gun spin calls NodeRotMatrix(node, node[+0x28]) and RotMatrixX(-angle, ..)
        strike = self.body(so.P1)
        self.assertEqual(word(strike, 0x801CE1C4, so.P1), j(0x8001EEF8, 3))
        self.assertEqual(word(strike, 0x801CE1D0, so.P1), j(0x80046AEC, 3))
        self.assertEqual(word(strike, 0x801CE1C0, so.P1), 0x8E050028)       # lw a1, 0x28(s0)
        # ... as the JP overlay does (801D64F8)
        self.assertEqual((self.jp_word(0x801D6510), self.jp_word(0x801D6514)), (0x8E05113C, j(0x8001B84C, 3)))
        self.assertEqual((self.jp_word(0x801D6520), self.jp_word(0x801D6524)), (j(0x80047FDC, 3), 0x00112023))
        # the JP billboard 80032BDC is USA 80035A30's centred twin: y0 = cy - h, y2 = cy + h
        self.assertEqual(body(self.jp, 0x80032DB4, 1)[0], 0x00521023)
        self.assertEqual(body(self.jp, 0x80032DC8, 1)[0], 0x00521021)
        self.assertEqual(body(self.jp, 0x80032C14, 2), (0x3C108007, 0x2610F650))   # world matrix 8006F650

    # ---- BAG1 facts and data the C carries -------------------------------------------------
    def test_jp_load_base_and_tables(self):
        """SLPS 80010D28/2C hold the overlay bases 801D5888 / 801D9340 (SCUS 8001209C/A0: 801DA778 /
        801DDF94); the five per-id tables at id 1 point at the routines this port translates, on both
        sides; P_STRIB1 is P_STRIA1 relinked at 801D9340."""
        self.assertEqual((tp.word(self.jp, 0x80010D28), tp.word(self.jp, 0x80010D2C)), so.JP_BASES)
        self.assertEqual((tp.word(self.usa, 0x8001209C), tp.word(self.usa, 0x800120A0)), so.USA_BASES)
        self.assertEqual((self.jp_size, self.jp_bss), (so.JP_BODY, so.JP_BSS))
        for role, (jp_table, us_table) in so.BAG1_TABLES.items():
            jp_entry, us_entry = so.BAG1_ROUTINES[role]
            self.assertEqual(tp.word(self.jp, jp_table + 4 * STRIKE), jp_entry, role)
            self.assertEqual(tp.word(self.jp, jp_table + 4 * (14 + STRIKE)), jp_entry - JP_BASE + so.JP_BASES[1], role)
            self.assertEqual(tp.word(self.usa, us_table + 4 * STRIKE), us_entry, role)
        self.assertEqual(len(self.jp_ovl_b), len(self.jp_ovl))

    def test_jp_globals(self):
        """The JP overlay reads the JP twins of the BAG2 globals (lui pairs / lui at + lw)."""
        hits = {t for a, t in tp.lui_addresses(self.jp_ovl, JP_BASE)}
        for name in ('g_frame_step', 'g_paused', 'g_ot', 'g_prim_next', 'g_screen_mat'):
            self.assertIn(so.JP_GLOBALS[name], hits, name)
        ws = struct.unpack('<%dI' % (len(self.jp_ovl) // 4), self.jp_ovl[:len(self.jp_ovl) // 4 * 4])
        self.assertIn(0x8C22F6C8, ws)                  # lw v0, -0x938(at), at = 0x80070000 + side^1 * 8
        self.assertIn(0x8C333B70, ws)                  # lw s3, 0x3B70(at), at = 0x80050000 + side*56: [side][1]
        self.assertEqual(so.JP_GLOBALS['g_actor'], 0x80070000 - 0x938)
        self.assertEqual(so.JP_GLOBALS['g_tex_slots'] + 4 * STRIKE, 0x80053B70)
        us = {t for a, t in tp.lui_addresses(self.us_ovl, US_BASE)}
        for name in ('g_frame_step', 'g_paused', 'g_ot', 'g_prim_next', 'g_screen_mat', 'g_actor'):
            self.assertIn(so.GLOBALS[name][2], us, name)

    def test_effect_data_is_bag1(self):
        """JP 801D6DA0..801D6DBA (the USA body ends with the same bytes): spark CLUT rows, barrel
        points (0, -4000, 0) / (0, -32000, 0), palette rows {11, 10} / {12, 10}."""
        tail = self.jp_ovl[0x801D6DA0 - JP_BASE:]
        self.assertEqual(len(tail), 26)
        self.assertEqual(self.us_ovl[-26:], tail)
        self.assertEqual(self.rodata(so.P2, 'D', 26), tail)

    def test_node_map_data_is_bag1(self):
        import build_frida_model as f
        maps = json.loads(f.MAPS.read_text())['STRI']['0']
        self.assertEqual(self.rodata(so.P2, 'track_map', 60), bytes(maps['roots12'] + maps['root3']))
        self.assertEqual(maps['extra'], {'0x36f2': 12, '0x36f3': 8})
        # JP 801D6414: replay the immediates it stores
        regs, stores = {0: 0}, {}
        a = 0x801D6414
        while True:
            w = self.jp_word(a)
            if w >> 26 == 9 and (w >> 21) & 31 == 0:
                regs[(w >> 16) & 31] = w & 0xFFFF
            elif w >> 26 == 0x28 and (w >> 21) & 31 == 4:
                stores[w & 0xFFFF] = regs[(w >> 16) & 31]
            if w == 0x03E00008:
                w = self.jp_word(a + 4)
                stores[w & 0xFFFF] = regs[(w >> 16) & 31]
                break
            a += 4
        jp_map = [stores.get(0x36B4 + k, 255) for k in range(30)] + [stores.get(0x36D2 + k, 255) for k in range(30)]
        self.assertEqual(bytes(jp_map), self.rodata(so.P2, 'track_map', 60))
        self.assertEqual((stores[0x36F2], stores[0x36F3]), (12, 8))
        # hand_nodes compiles to immediates: li v0, n; sb v0, 0x80A+k(a0)
        off, room, code, text = self.blocks(so.P2)['strike1_node_map']
        st, v0 = {}, None
        for x in text_words(code, text):
            if x >> 16 == 0x2402:
                v0 = x & 0xFFFF
            elif x >> 16 == 0xA082 and v0 is not None:
                st[x & 0xFFFF] = v0
        self.assertEqual(st, {0x80A: 12, 0x80B: 8, 0x80C: 7, 0x80D: 5})
        # BAG2 Strike's own Init writes 7 / 5 there (s0 = 7, s1 = 5)
        strike = self.body(so.P1)
        self.assertEqual((word(strike, 0x801CE16C, so.P1), word(strike, 0x801CE170, so.P1)), (0xA250080C, 0xA251080D))
        alias = self.rodata(so.P2, 'clip_alias', 2 * (len(f.ALIAS) + 1))
        self.assertEqual(alias, b''.join(bytes(p) for p in f.ALIAS) + bytes([0xFF, 0]))

    def test_hand_codes_are_bag1(self):
        """JP 801D66D0 compares the code with 0..6, 0x44C..0x450, 0x456..0x45D, 0x460, 0x461 (and
        nothing else); cases 1-6 store node 15's / 19's child (+0xFFC / +0x13FC) and root-3 entry
        +0x36DE / +0x36E0; 0x44C/0x44E/0x450 hang node 26/27/28 from hands 16,22,24 / 20,23,25."""
        consts = set()
        for a in range(0x801D66D0, 0x801D6A2C, 4):
            w, n = self.jp_word(a), self.jp_word(a + 4)
            if w >> 16 == 0x2402 and n >> 26 == 4 and (n >> 21) & 31 == 5:        # li v0, c; beq a1, v0
                consts.add(w & 0xFFFF)
            if w >> 16 == 0x2CA2:                                                 # sltiu v0, a1, c
                pass
        consts |= {0}                                                               # beqz a1
        self.assertEqual(consts, HANDLED)
        ws = [self.jp_word(a) for a in range(0x801D66D0, 0x801D6A2C, 4)]
        for off in (0xFFC, 0x13FC, 0x10FC, 0x16FC, 0x18FC, 0x14FC, 0x17FC, 0x19FC):
            self.assertTrue(any(w >> 16 in (0xAE02, 0xAE00) and w & 0xFFFF == off for w in ws), hex(off))
        for node in (0x1014, 0x1614, 0x1814, 0x1414, 0x1714, 0x1914, 0x1A14, 0x1B14, 0x1C14):
            self.assertIn(0x26020000 | node, ws, hex(node))                      # addiu v0, s0, node
        for root3 in (0x36DE, 0x36E0):
            self.assertIn(0xA2020000 | root3, ws)
        copies = struct.unpack('<16B', self.rodata(so.P2, 'node_copies', 16))
        self.assertEqual(copies, (16, 22, 20, 23, 16, 24, 20, 25, 17, 26, 21, 27, 21, 28, 0, 0))
        hands = struct.unpack('<6B', self.rodata(so.P2, 'hands', 6))
        self.assertEqual(hands, (16, 22, 24, 20, 23, 25))
        # JP init 801D6B20: copies node 16 / 20 / 17 / 21 into 22 / 23 / 24 / 25 / 26 / 27 / 28
        init = [self.jp_word(a) for a in range(0x801D6B20, 0x801D6D9C, 4)]
        dest = {w & 0xFFFF for w in init if w >> 16 in (0x24C8, 0x24C4) and (w & 0xFF) == 0}
        self.assertEqual(dest, {0x1700, 0x1800, 0x1900, 0x1A00, 0x1B00, 0x1C00})   # + 0x1614 (node 22)
        self.assertIn(0x26081614, init)

    def test_sound_is_his_renumbered_bank(self):
        self.assertEqual(self.jp_word(0x801D6024), 0x24041208)       # JP: addiu a0, zero, 0x1208
        code = self.blocks(so.P2)['effect']
        self.assertIn(0x24040000 | so.SFX[0x1208], set(text_words(code[2], code[3])))

    def test_bag1_clips(self):
        """BAG1 Strike's clips (identical in both regions): attack clip 63 with five attack events
        (value 1, frames 26/31/36/41/46); every hand code a clip sends is one the C handles; the
        flask code 1104 is sent once, by clip 62 (his intro dance) at frame 44 (dropped at 231)."""
        import bag2anim
        jp = kids((JP / 'PLAYER2/P_STRIA2.DFS').read_bytes())
        us = kids((US / 'PLAYER2/P_STRIA2.DFS').read_bytes())
        self.assertEqual(jp[1], us[1])
        clips = bag2anim.clip_list(jp[1])[0]
        attacks = [(i, e) for i, c in enumerate(clips) for e in clip_events(c) if e[0] == 0x10]
        self.assertEqual(attacks, [(63, (0x10, f, 1)) for f in (26, 31, 36, 41, 46)])
        codes = {e[2] for c in clips for e in clip_events(c) if e[0] == 1}
        self.assertLessEqual(codes, HANDLED)
        self.assertEqual([(i, e[1]) for i, c in enumerate(clips) for e in clip_events(c) if e[:1] == (1,) and e[2] in (1103, 1104)
                          and i == 62], [(62, 44), (62, 231)])

    def test_jp_differs_from_usa_in_model_node_28_and_tim_only(self):
        """JP vs USA: the clips, first model TIM, sound banks and name calls are identical; the
        overlay is a different compile of the same code (same data tail); the main model differs in
        node 28 only (the prop of hand code 1104: JP untextured, 17 vertices; USA textured with
        CLUT rows 8/9 the USA second model TIM adds)."""
        import bag1conv
        import bag2model
        a1j, a1u = kids(JP_A1.read_bytes()), kids(US_A1.read_bytes())
        self.assertEqual([a1j[i] == a1u[i] for i in range(8)], [True, False, False, False, True, False, True, True])
        mj, mu = (bag2model.parse_model(bag1conv.convert(kids((r / 'PLAYER2/P_STRIA2.DFS').read_bytes())[0]))[0]
                  for r in (JP, US))
        # 'off' is the mesh's file position: everything after node 28 sits 176 bytes earlier in JP
        mesh = lambda node: {k: v for k, v in (node.get('mesh') or {}).items() if k != 'off'}
        differ = [i for i in range(len(mj)) if mesh(mj[i]) != mesh(mu[i]) or mj[i]['xform'] != mu[i]['xform']]
        self.assertEqual(differ, [28])
        self.assertEqual(len(mj[28]['mesh']['verts']), 17)
        self.assertEqual(set(mj[28]['mesh']['prims']), {6, 7})           # no UV lists
        self.assertEqual(set(mu[28]['mesh']['prims']), {4, 5, 8, 9})
        clut_rows = lambda tim: struct.unpack_from('<H', tim, 0x12)[0]
        self.assertEqual((clut_rows(a1j[5]), clut_rows(a1u[5])), (8, 10))

    def test_victim_reaction_and_tables_are_bag1s(self):
        """BAG1 picks attacker 1's victim reaction from its table (JP 800512EC[1] = USA
        80054E78[1] = (202, 1)); only attacker 9 has its own branch (JP 80020178, USA 8002256C).
        Retail BAG2 Strike's HitReactionClip row is (202, 1) too. Actor scale 127, winner voice 0x1207."""
        b = lambda exe, a, n: exe[0x800 + a - 0x80010000:][:n]
        self.assertEqual(tuple(b(self.jp, 0x800512EC + 2 * STRIKE, 2)), (202, 1))
        self.assertEqual(tuple(b(self.usa, 0x80054E78 + 2 * STRIKE, 2)), (202, 1))
        self.assertEqual((tp.word(self.jp, 0x80020178), tp.word(self.jp, 0x80020188)), (0x24020009, 0x2411007B))
        self.assertEqual(tuple(b(self.exe, 0x800527D0 + 2 * STRIKE, 2)), (202, 1))
        self.assertEqual((b(self.jp, 0x800516D8 + STRIKE, 1)[0], b(self.usa, 0x800558FC + STRIKE, 1)[0]), (127, 127))
        self.assertEqual(struct.unpack('<H', b(self.jp, 0x800512B0 + 2 * STRIKE, 2))[0], 0x1207)
        self.assertEqual(struct.unpack('<H', b(self.usa, 0x80054E3C + 2 * STRIKE, 2))[0], 0x1207)

    def test_bag2_strikes_attack_is_not_bag1s(self):
        """BAG2 Strike's attack (+0x128) is a different effect: it calls the BAG2 stage-11 hook
        801E3C1C and BAG2 billboards / polygons of its own; BAG1's two-gun tracer is neither in his
        overlay (no ApplyMatrixSV / VectorNormal call) nor anywhere in what is installed."""
        strike = self.body(so.P1)[:so.CODE[1]]
        calls = {0x80000000 | (w & 0x3FFFFFF) << 2 for w in struct.unpack('<%dI' % (len(strike) // 4), strike)
                 if w >> 26 == 3}
        self.assertIn(0x801E3C1C, calls)
        self.assertFalse({0x80045D7C, 0x8004540C} & calls)
        mine = set()
        for o, r, c, t in self.blocks(so.P1).values():
            mine |= {0x80000000 | (w & 0x3FFFFFF) << 2 for w in text_words(c, t) if w >> 26 in (2, 3)}
        self.assertFalse({0x801E3C1C, 0x801E3C78} & mine)
        self.assertTrue({0x80045D7C, 0x8004540C} <= mine)


if __name__ == '__main__':
    unittest.main()
