"""Columbo (1G)'s overlay (tools/columbo1_overlay.py): placement, dead range, MIPS-I hazards, resident references, the
BAG1 facts it reproduces, and that compiling the shared candy C for him leaves Shorty (1G)'s bytes unchanged.

NEW CE test (2026-11-25). Run from tools/:  python -m unittest test_columbo1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA, git (for the Shorty (1G) baseline) and the
PSn00bSDK GCC (ce_c_functions.toolchain()). Static only: nothing here shows the candies in the running game.
"""
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import columbo1_overlay as co  # noqa: E402
import shorty1_overlay as so  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402
import test_shorty1_overlay as ts  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_PET_A1.DFS'
BAG1_B1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_PET_B1.DFS'
BAG1_MODEL = ROOT / 'extracted/BAG1_USA/PLAYER2/P_PET_A2.DFS'
SHORTY_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_SYOWA1.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
COLUMBO = 12                              # BAG1 id and BAG2 template id
B1 = co.USA_BASES[0]
SHORTY_DELTA = 0x801DB00C - 0x801DAA1C    # her attack and helpers sit 0x5F0 later in her overlay
# Shorty (1G)'s sources before the PORT_COLUMBO1 variant (candidate-20261110 2b33eb3): her bytes must not change.
SHORTY_BASELINE = '2b33eb3'
SHORTY_FILES = ('decomp/shorty1/overlay/shorty1_overlay.c', 'decomp/shorty1/overlay/shorty1_attack.c',
                'decomp/shorty1/overlay/shorty1_attack.h', 'decomp/shorty1/overlay/shorty1_hair.c',
                'decomp/ports/port_reflect.h')
# Shorty (1G)'s allowlist without her hair and Columbo-jump symbols.
ALLOWLIST = {k: v for k, v in ts.ALLOWLIST.items()
             if k not in ('VectorNormal', 'ratan2', 'Dot3', 'TransposeMatrix', 'OrthoFromZ', 'g_sfx_pan',
                          'g_game_type')}
OWN = {'columbo1_effect_attack', 'columbo1_effect_frame', 'columbo1_effect_reset', 'columbo1_face', 'columbo1_hand'}


def word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def bag1_body(path):
    d = ts.bag1_dbi(path)
    return d[12:12 + struct.unpack_from('<I', d, 4)[0]], struct.unpack_from('<II', d, 4)


def j(target, op=2):
    return op << 26 | (target >> 2) & 0x3FFFFFF


def at(body, address, base=B1):
    return struct.unpack_from('<I', body, address - base)[0]


def addiu_zero(code):
    """Immediates of `addiu rt, zero, imm` (li) in code."""
    words = struct.unpack('<%dI' % (len(code) // 4), code[:len(code) // 4 * 4])
    return [w & 0xFFFF for w in words if w >> 26 == 9 and (w >> 21) & 31 == 0]


def macros(*defines):
    """{name: value} of shorty1_attack.c's object-like macros for a build (gcc -dM -E)."""
    gcc = str(co.toolchain()['gcc'])
    out = subprocess.run([gcc, '-dM', '-E', *defines, '-I', str(co.SHARED_DIR), str(co.SHARED_DIR / 'shorty1_attack.c')],
                         check=True, capture_output=True, text=True).stdout
    found = {}
    for line in out.splitlines():
        parts = line.split(None, 2)
        if len(parts) == 3 and parts[0] == '#define' and '(' not in parts[1]:
            found[parts[1]] = parts[2]
    return found


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN, BAG1_P1, SHORTY_P1)),
                     'extracted discs not present')
class Columbo1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: co.retail_dbi(row) for row, base in zip(co.TEX_ROWS, co.BASES)}
        cls.alt = {base: co.retail_dbi(row) for row, base in zip(co.ALT_TEX_ROWS, co.BASES)}
        cls.links = {base: co.link_side(base) for base in co.BASES}
        cls.sizes = {name: size for obj in ('columbo1_overlay', 'columbo1_attack')
                     for name, size, _ in co.sections(co.WORK / f'{obj}.o')}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        cls.body1, cls.layout1 = bag1_body(BAG1_P1)
        cls.shorty1, _ = bag1_body(SHORTY_P1)
        cls.resident = co.resident()

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + co.BODY_SIZE]

    def function(self, base, symbol):
        """Linked bytes of a function (its .text section's size from the object)."""
        address = self.names(base)[symbol]
        size = self.sizes['.text.' + symbol]
        for off, room, code, text in self.blocks(base).values():
            if base + off <= address < base + off + text:
                return code[address - base - off:address - base - off + size], address
        self.fail(f'{symbol} not in a block')

    def calls(self, base, symbol, target):
        code, address = self.function(base, symbol)
        return struct.unpack('<%dI' % (len(code) // 4), code).count(j(self.names(base)[target], 3))

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_columbo_entry_points_and_rooms(self):
        for base in co.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(co.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in co.ROUTINES:
                        self.assertEqual((off, room), co.ROUTINES[name])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), co.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            for a, b in spans:
                self.assertTrue(any(lo <= a and b <= hi for lo, hi in co.DEAD))
            # every room ends at the next entry, HandlerA or the command lists
            ends = sorted([o for o, _ in co.ROUTINES.values()] + [co.HANDLER_A[0], co.COMMANDS[0]])
            for name, (off, room) in co.ROUTINES.items():
                self.assertEqual(off + room, min(e for e in ends if e > off), name)

    def test_effect_fills_the_dead_range_once(self):
        """Every code and constant section of both objects is placed exactly once; the state is in the bss."""
        placed, state = co.plan({o: co.WORK / f'{o}.o' for o in co.SOURCES})
        items = [i for off, room, text, data in placed.values() for i in text + data]
        self.assertEqual(len(items), len(set(items)))
        wanted = {(o, n) for o in co.SOURCES for n, s, a in co.sections(co.WORK / f'{o}.o')
                  if n.startswith(('.text', '.rodata'))}
        self.assertEqual(set(items), wanted)
        self.assertEqual(state, [('columbo1_attack', '.data.S')])
        used = sum(len(c) for o, r, c, t in self.blocks(co.P1).values())
        self.assertLessEqual(used, sum(b - a for a, b in co.DEAD))

    def test_entries_are_the_exe_table_entries(self):
        """His slot copies BAG2 Columbo's rows (template 12): the routines sit where the exe tables point."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(co.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + COLUMBO))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, co.LIVE_ENTRIES[role])
                    if role in co.ROLES:
                        self.assertEqual(value, self.names(base)[co.ROLES[role]])

    def test_no_exe_call_reaches_his_body(self):
        """Every executable j/jal into the two windows is a direct call gated on a BAG2 id below 19 (his slot is
        25/26); the id-12 ones land past BAG2 Columbo's body (Shorty's file's companion entries)."""
        n = (len(self.exe) - 0x800) // 4
        found = {}
        for i in range(n):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 in (2, 3):
                target = 0x80000000 | (w & 0x3FFFFFF) << 2
                if any(b <= target < b + co.WINDOW for b in co.BASES):
                    found[0x80010000 + 4 * i] = target
        self.assertEqual(set(found), set(tp.EXE_DIRECT_CALLS))
        self.assertTrue(all(gate < 19 for gate in tp.EXE_DIRECT_CALLS.values()))
        offset = lambda t: t - (co.P2 if t >= co.P2 else co.P1)
        id12 = {s: offset(found[s]) for s, gate in tp.EXE_DIRECT_CALLS.items() if gate == COLUMBO}
        self.assertEqual(id12, co.DIRECT_ID12)
        self.assertTrue(all(o >= co.BODY_SIZE for o in id12.values()))

    def test_wrappers_are_tail_calls(self):
        for base in co.BASES:
            names = self.names(base)
            for routine, target in (('columbo1_attack', 'columbo1_effect_attack'),
                                    ('columbo1_frame', 'columbo1_effect_frame'),
                                    ('columbo1_init', 'columbo1_effect_reset')):
                code, text = self.blocks(base)[routine][2:4]
                self.assertEqual(code[:8], struct.pack('<II', j(names[target]), 0), f'{routine} is not `j {target}`')
            code, text = self.blocks(base)['columbo1_node_map'][2:4]
            self.assertIn(j(names['clip_aliases'], 3), struct.unpack('<%dI' % (text // 4), code[:text]))
            self.assertTrue({12, 8, 7, 5, 16, 14, 13} <= set(addiu_zero(code[:text])))

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in co.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    # ---- dead range, state and the kept regions -------------------------------------------
    def test_dead_range_in_columbo_overlay(self):
        for base in co.BASES:
            counts = co.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)

    def test_retail_layout(self):
        for base in co.BASES:
            dbi, body = self.dbi[base], self.body(base)
            self.assertEqual(struct.unpack_from('<II', dbi, 4), (co.BODY_SIZE, co.RETAIL_BSS))
            words = struct.unpack('<%dI' % (co.CODE[1] // 4), body[:co.CODE[1]])
            self.assertEqual(words[co.CODE[1] // 4 - 2], 0x03E00008, 'his Setup ends the code')
            self.assertNotIn(0x03E00008, words[co.CODE[1] // 4:], 'code past +0x1784')
            self.assertEqual(body[co.HANDLER_A[0]:co.HANDLER_A[1]], struct.pack('<II', 0x03E00008, 0))

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in co.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = co.P2
        for at_, value in ((0x2000, j(base + 0x200, 3)), (0x2000, base + co.BODY_SIZE + 0x10),
                           (0x2000, base + 0x1000), (0x0, base + 0x800)):
            body = bytearray(self.body(base))
            struct.pack_into('<I', body, at_, value)
            with self.subTest(at=hex(at_), value=f'{value:08X}'), self.assertRaises(ValueError):
                co.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x300] ^= 1
        with self.assertRaises(ValueError):
            co.audit_dead_range(bytes(changed), base)

    def test_command_tables_point_past_the_code(self):
        """CommandTableShort/Long rows for id 12 point at his pointer tables +0x20D0..+0x2448, outside DEAD."""
        tables = set()
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (COLUMBO * row + k))
                if not value:
                    continue
                base = co.P2 if value >= co.P2 else co.P1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertFalse(co.in_dead(value - base))
                    self.assertTrue(co.COMMAND_TABLES[0] <= value - base < co.COMMAND_TABLES[1])
                tables.add(value - base)
        self.assertEqual(tables, {0x20D0, 0x217C, 0x21F8, 0x22A4, 0x2320, 0x23CC})

    def test_template_command_lists_repack(self):
        """bag1_commands reads and repacks BAG2 Columbo's lists in place (+0x1784..+0x2448), outside DEAD, also
        after install() (the order tools/columbo1_assets.py uses)."""
        import bag1_commands
        for side, base in enumerate(co.BASES):
            for body in (self.body(base), co.install(self.dbi[base], base)[12:12 + co.BODY_SIZE]):
                lists = bag1_commands.read_lists(body, base, COLUMBO, side)
                self.assertEqual({k: len(v) for k, v in lists.items()}, {0: 74, 1: 74, 2: 74})
                new, allowed = bag1_commands.repack(body, base, COLUMBO, side, lists)
                self.assertEqual(bag1_commands.read_lists(new, base, COLUMBO, side), lists)
                self.assertEqual(co.dead_bytes(new), co.dead_bytes(body))
                self.assertTrue(all(co.COMMANDS[0] <= a and b <= co.COMMANDS[1] for a, b in allowed), allowed)
                self.assertEqual(min(a for a, b in allowed), co.COMMANDS[0])

    def test_exe_reads_into_the_window_miss_his_overlay(self):
        """Absolute exe data accesses into the windows: only Capoeira's +0x3EA7/+0x3EA8 (id 10), past his body and
        the effect state."""
        hits = tp.lui_addresses(self.exe[0x800:], 0x80010000)
        for base in co.BASES:
            mine = [(a, t - base) for a, t in hits if base <= t < base + co.WINDOW]
            self.assertTrue(all(t in co.CAPOEIRA_READS for a, t in mine), [(hex(a), hex(t)) for a, t in mine])
            self.assertGreater(min(co.CAPOEIRA_READS), self.names(base)['__state_end'] - base)

    def test_state_is_zeroed_bss(self):
        for base in co.BASES:
            names = self.names(base)
            self.assertEqual(names['__state_start'], base + co.BODY_SIZE)
            self.assertEqual(names['__state_end'] - names['__state_start'], 0x420)      # BAG1 bss 0x41A
            self.assertEqual(co.bss_size(base, names), 0x420)
            self.assertLessEqual(co.BODY_SIZE + co.bss_size(base, names), co.WINDOW)

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in co.BASES:
            dbi = self.dbi[base]
            new = co.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:8], dbi[:8], 'magic and body size unchanged')
            self.assertEqual(struct.unpack_from('<I', new, 8)[0], 0x420, 'bss raised to the effect state')
            covered = [(o, o + len(c)) for o, c in co.compile_side(base).items()]
            self.assertEqual(covered, list(co.DEAD))
            for i in range(co.BODY_SIZE):
                if not any(a <= i < b for a, b in covered) and new[12 + i] != dbi[12 + i]:
                    self.fail(f'+{i:#x} changed outside the dead ranges')
            for o, c in co.compile_side(base).items():
                self.assertEqual(new[12 + o:12 + o + len(c)], c, hex(o))
            self.assertEqual(new[12 + co.HANDLER_A[0]:12 + co.HANDLER_A[1]], struct.pack('<II', 0x03E00008, 0))
            self.assertEqual(new[12:16], dbi[12:16], 'leading word kept')
            self.assertEqual(new[12 + co.COMMANDS[0]:12 + co.COMMANDS[1]], dbi[12 + co.COMMANDS[0]:12 + co.COMMANDS[1]])
        changed = bytearray(self.dbi[co.P1])
        changed[12 + co.EFFECT[0] + 8] ^= 1
        with self.assertRaises(ValueError):
            co.install(bytes(changed), co.P1)

    # ---- code and resident references ------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in co.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in co.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in co.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
        self.assertEqual(tool, ALLOWLIST)
        self.assertEqual(set(self.resident), set(ALLOWLIST))
        for name in ALLOWLIST:
            self.assertEqual(self.resident[name], so.resident()[name], name)

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        nm = str(co.toolchain()['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in co.SOURCES:
            out = subprocess.run([nm, '-u', str(co.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        self.assertLessEqual(undefined - OWN, set(ALLOWLIST))
        for base in co.BASES:
            blocks = self.blocks(base)
            mine = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
            mine.append((self.names(base)['__state_start'], self.names(base)['__state_end']))
            calls = {self.resident[k][0] for k, v in ALLOWLIST.items() if v[1] is None}
            data = [(a, a + s) for k, (a, s) in self.resident.items() if s]
            inside = lambda a: any(lo <= a < hi for lo, hi in mine)
            for name, (off, room, code, text) in blocks.items():
                start = base + off
                for i in range(text // 4):
                    w = struct.unpack_from('<I', code, 4 * i)[0]
                    if w >> 26 in (2, 3):
                        target = 0x80000000 | (w & 0x3FFFFFF) << 2
                        with self.subTest(side=f'{base:08X}', at=f'{start + 4 * i:08X}', target=f'{target:08X}'):
                            self.assertTrue(inside(target) or target in calls)
                for site, address in tp.lui_addresses(code[:text], start):
                    if not 0x80000000 <= address < 0x80200000:
                        continue
                    with self.subTest(side=f'{base:08X}', at=f'{site:08X}', address=f'{address:08X}'):
                        self.assertTrue(inside(address) or any(lo <= address < hi for lo, hi in data))
                for i in range(text, len(code) - 3, 4):
                    value = struct.unpack_from('<I', code, i)[0]
                    if 0x80000000 <= value < 0x80200000:
                        self.assertTrue(inside(value), f'{name}: data word {value:08X}')

    # ---- one implementation: Shorty (1G) unchanged, his variant as BAG1 ----------------------
    def test_shorty1_bytes_unchanged(self):
        """Compiling shorty1_attack.c for him (PORT_COLUMBO1) and moving her Columbo map into columbo_map.h left
        every block of Shorty (1G)'s overlay byte-identical, both sides: her sources at SHORTY_BASELINE are built
        with the same tool and compared with the current ones. A deliberate later change to her C moves
        SHORTY_BASELINE to the commit that makes it."""
        now = {base: so.link_side(base)[0] for base in so.BASES}
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            for rel in SHORTY_FILES:
                try:
                    text = subprocess.run(['git', 'show', f'{SHORTY_BASELINE}:{rel}'], cwd=ROOT, check=True,
                                          capture_output=True).stdout
                except (OSError, subprocess.CalledProcessError) as e:
                    self.skipTest(f'git baseline unavailable: {e}')
                (tmp / rel).parent.mkdir(parents=True, exist_ok=True)
                (tmp / rel).write_bytes(text)
            saved = so.SOURCE_DIR, so.WORK
            so.SOURCE_DIR, so.WORK = tmp / 'decomp/shorty1/overlay', tmp / 'work'
            try:
                before = {base: so.link_side(base)[0] for base in so.BASES}
            finally:
                so.SOURCE_DIR, so.WORK = saved
        for base in so.BASES:
            self.assertEqual(set(before[base]), set(now[base]))
            for name in now[base]:
                with self.subTest(side=f'{base:08X}', block=name):
                    self.assertEqual(before[base][name], now[base][name])

    def test_variant_macros_are_bag1s(self):
        """The PORT_COLUMBO1 build's values are his BAG1 values; the default build's are Shorty's."""
        his, hers = macros('-DPORT_COLUMBO1'), macros()
        self.assertEqual({k: int(his[k].split()[0], 0) for k in
                          ('BAG1_SHORTY_SCALE', 'SFX_LAND', 'CANDY_SCALE', 'FACE_B_FORCE_X', 'BLINKS')},
                         {'BAG1_SHORTY_SCALE': co.BAG1_SCALE, 'SFX_LAND': co.SFX[0x1C06],
                          'CANDY_SCALE': co.CANDY_SCALE, 'FACE_B_FORCE_X': 0x31, 'BLINKS': 1})
        self.assertNotIn('SFX_JUMP', his)
        self.assertEqual({k: int(hers[k].split()[0], 0) for k in
                          ('BAG1_SHORTY_SCALE', 'SFX_LAND', 'SFX_JUMP', 'CANDY_SCALE', 'FACE_B_FORCE_X', 'BLINKS')},
                         {'BAG1_SHORTY_SCALE': so.BAG1_SCALE, 'SFX_LAND': 0x2907, 'SFX_JUMP': 0x2904,
                          'CANDY_SCALE': 0x100, 'FACE_B_FORCE_X': 0x32, 'BLINKS': 2})
        u8 = lambda a: self.bag1[a - 0x80010000 + 0x800]
        self.assertEqual(u8(0x800558FC + COLUMBO), co.BAG1_SCALE)

    def test_compiled_sounds_and_blink(self):
        """His build plays only 0x0F06 (no 0x29xx, no BAG1 number), runs one blink per frame step and no Columbo
        jump; Shorty's runs two."""
        for base in co.BASES:
            code = b''.join(c[:t] for o, r, c, t in self.blocks(base).values())
            imms = set(addiu_zero(code))
            self.assertIn(0x0F06, imms)
            self.assertFalse(imms & {0x2904, 0x2907, 0x1C06, 0x1507})
            blink = next(n for n in self.names(base) if n.startswith('shorty1_blink'))
            self.assertEqual(self.calls(base, 'columbo1_effect_frame', blink), 1)
            self.assertEqual(self.calls(base, 'columbo1_effect_reset', blink), 1)
            self.assertNotIn('columbo_jump', self.names(base))
            self.assertNotIn('shorty1_columbo_release', self.names(base))
            face, _ = self.function(base, 'columbo1_face')
            imm = {w & 0xFFFF for w in struct.unpack('<%dI' % (len(face) // 4), face) if w >> 26 == 9}
            self.assertTrue({0x2A, 0x31, 0x80} <= imm, sorted(map(hex, imm)))
            self.assertFalse(imm & {0x32, 0x18, 0x38}, 'place B only, drawn at +0x31')
        blocks, names = so.link_side(so.P1)
        size = {n: s for n, s, a in co.sections(so.WORK / 'shorty1_attack.o')}['.text.shorty1_effect_frame']
        address = names['shorty1_effect_frame']
        off, room, code, text = next(b for b in blocks.values() if so.P1 + b[0] <= address < so.P1 + b[0] + b[3])
        frame = code[address - so.P1 - off:address - so.P1 - off + size]
        self.assertEqual(struct.unpack('<%dI' % (size // 4), frame).count(j(names['shorty1_blink'], 3)), 2)

    # ---- BAG1 facts ------------------------------------------------------------------------
    def test_bag1_layout_and_p2_base(self):
        self.assertEqual(self.layout1, co.BAG1_LAYOUT)
        b2, layout2 = bag1_body(BAG1_B1)
        self.assertEqual(layout2, co.BAG1_LAYOUT)
        votes = {}
        for i in range(0, len(self.body1) - 3, 4):
            x, y = struct.unpack_from('<I', self.body1, i)[0], struct.unpack_from('<I', b2, i)[0]
            if x >> 26 == 3 and y >> 26 == 3:
                tx, ty = 0x80000000 | (x & 0x3FFFFFF) << 2, 0x80000000 | (y & 0x3FFFFFF) << 2
                if B1 <= tx < B1 + len(self.body1):
                    votes[ty - (tx - B1)] = votes.get(ty - (tx - B1), 0) + 1
        self.assertEqual(votes, {co.USA_BASES[1]: 10})

    def test_bag1_tables_reach_the_routines_ported(self):
        for name, table in co.BAG1_TABLES.items():
            entry = co.BAG1_ROUTINES[name]
            self.assertEqual(word(self.bag1, table + 4 * COLUMBO), entry, name)
            self.assertEqual(word(self.bag1, table + 4 * (14 + COLUMBO)) - co.USA_BASES[1], entry - B1, name)

    def test_bag1_static_call_tables(self):
        for table, targets in co.BAG1_STATIC_TABLES.items():
            self.assertEqual(struct.unpack_from('<2I', self.body1, table - B1), targets, f'{table:08X}')
        her = {0x801DBDC8: 0x801DD4E0, 0x801DBDD4: 0x801DD4EC, 0x801DBDDC: 0x801DD4F4, 0x801DBDE4: 0x801DD4FC}
        for his, hers in her.items():
            self.assertEqual(tuple(t + SHORTY_DELTA for t in co.BAG1_STATIC_TABLES[his]),
                             so.BAG1_STATIC_TABLES[hers])
        self.assertEqual(self.body1[co.BAG1_COLORS - B1:co.BAG1_COLORS - B1 + 3], bytes((2, 6, 7)))

    def test_bag1_node_map_is_shortys_columbo_map(self):
        (lo, hi), hers = co.BAG1_MAP
        self.assertEqual(self.body1[lo - B1:hi - B1], self.shorty1[hers - B1:hers - B1 + hi - lo])
        self.assertEqual(at(self.body1, hi - 8), 0x03E00008)

    def test_bag1_attack_is_shortys(self):
        """His 801DAA1C..801DBB00 against her 801DB00C..801DC0F0, word for word: equal, or a relocated overlay
        reference (j/jal moved by 0x5F0; a lui-based address whose his -> hers mapping is one-to-one), or one of the
        three known differences: the texture record of id 12 (lw +0x30, hers +0x14; 12 sites), the landing sound
        0x1C06 (hers 0x1507; 7 sites) and the sprite size 0xA0 (hers 0x100; 3 sites)."""
        (lo, hi), (slo, shi) = co.BAG1_EFFECT
        self.assertEqual(hi - lo, shi - slo)
        mine, hers = self.body1[lo - B1:hi - B1], self.shorty1[slo - B1:shi - B1]
        his_lui = dict(tp.lui_addresses(mine, lo))
        her_lui = dict(tp.lui_addresses(hers, slo))
        overlay = lambda a: 0x801D0000 <= a < 0x801E0000 or 0x801E0000 <= a < 0x801E8000
        mapping, kinds = {}, {'tex': 0, 'sfx': 0, 'size': 0, 'reloc': 0}
        for i in range(0, hi - lo, 4):
            x, y = struct.unpack_from('<I', mine, i)[0], struct.unpack_from('<I', hers, i)[0]
            if x == y:
                continue
            with self.subTest(at=f'{lo + i:08X}', his=f'{x:08x}', hers=f'{y:08x}'):
                if x >> 26 in (2, 3):
                    self.assertEqual(x >> 26, y >> 26)
                    tx, ty = (0x80000000 | (x & 0x3FFFFFF) << 2), (0x80000000 | (y & 0x3FFFFFF) << 2)
                    self.assertEqual(ty - tx, SHORTY_DELTA)
                    kinds['reloc'] += 1
                elif x >> 26 == 0x0F:
                    self.assertEqual(x & 0xFFFF0000, y & 0xFFFF0000)
                    self.assertIn(x & 0xFFFF, (0x801D, 0x801E))
                    self.assertIn(y & 0xFFFF, (0x801D, 0x801E))
                    kinds['reloc'] += 1
                elif (x, y) == (0x8C420030, 0x8C420014):
                    kinds['tex'] += 1
                elif x & 0xFFFF == 0x1C06 and y & 0xFFFF == 0x1507 and x >> 16 == y >> 16:
                    kinds['sfx'] += 1
                elif (x, y) == (0x240200A0, 0x24020100):
                    self.assertIn(lo + i, co.BAG1_SPRITE_SIZE)
                    kinds['size'] += 1
                else:
                    # the low half of an overlay address (bss or table): same instruction, base register not zero
                    self.assertEqual(x & 0xFFFF0000, y & 0xFFFF0000)
                    self.assertTrue(x >> 26 == 9 or x >> 26 in tp.LOADS or 0x28 <= x >> 26 <= 0x2B)
                    self.assertNotEqual((x >> 21) & 31, 0)
                    a, b = his_lui.get(lo + i), her_lui.get(slo + i)
                    if a is not None and b is not None:          # resolved: both inside an overlay
                        self.assertTrue(overlay(a) and overlay(b), (hex(a), hex(b)))
                    self.assertEqual(mapping.setdefault(x & 0xFFFF, y & 0xFFFF), y & 0xFFFF)
                    kinds['reloc'] += 1
        self.assertEqual(len(set(mapping.values())), len(mapping), 'his -> her address halves one-to-one')
        self.assertEqual({k: v for k, v in kinds.items() if k != 'reloc'}, {'tex': 12, 'sfx': 7, 'size': 3})
        for address, size in co.BAG1_SPRITE_SIZE.items():
            self.assertEqual(at(self.body1, address), 0x24020000 | size)
            self.assertEqual(at(self.shorty1, address + SHORTY_DELTA), 0x24020100)

    def test_hand_is_shortys_place_b(self):
        """801DA828: cases 0, 0x65, 0x66, 0x67; each copies 6 x 32 VRAM units from record 1 x +0x2A / +0x30 / +0x36
        (code 0: +0x2A) to record 0 (+0x31, +0x80) with MoveImage 8004D044; 101..103 only when that frame is not
        shown (the byte 801DBDEC)."""
        lo, hi = co.BAG1_ROUTINES['hand'], co.BAG1_ROUTINES['attack']
        words = [at(self.body1, a) for a in range(lo, hi, 4)]
        cmp_ = {w & 0xFFFF for w in words if w >> 26 in (9, 11) and (w >> 21) & 31 == 0} | \
               {w & 0xFFFF for w in words if w >> 26 == 11 and (w >> 21) & 31 == 5}
        self.assertTrue({0x65, 0x66, 0x67} <= cmp_, sorted(map(hex, cmp_)))
        self.assertEqual(at(self.body1, 0x801DA84C), 0x10A00054)                 # beqz a1 -> code 0
        self.assertEqual(words.count(j(0x8004D044, 3)), 3)                       # 0, 101, 102/103 (shared tail)
        self.assertEqual(words.count(0x24A50031), 3)                             # addiu a1, a1, 0x31
        self.assertEqual(words.count(0x24C60080), 3)                             # addiu a2, a2, 0x80
        self.assertEqual({w & 0xFFFF for w in words if w >> 26 == 9 and (w >> 16) & 31 == 2 and (w >> 21) & 31 == 2},
                         {0x2A, 0x30, 0x36})
        self.assertEqual(co.HAND_CODES, {0, 101, 102, 103})

    def test_blink_frame_init_are_his(self):
        """801DBB00 (one blink: hand code 0x65 + phase), 801DBC04 (one blink call per frame step, then the waves),
        801DBD64 (hand 0, blink -1, waves off)."""
        self.assertEqual(at(self.body1, 0x801DBBC4), j(co.BAG1_ROUTINES['hand'], 3))
        self.assertEqual(at(self.body1, 0x801DBBC8), 0x24A50065)
        frame = [at(self.body1, a) for a in range(co.BAG1_ROUTINES['frame'], co.BAG1_ROUTINES['init'], 4)]
        self.assertEqual(frame.count(j(co.BAG1_ROUTINES['blink'], 3)), 1)
        self.assertEqual(sum(w >> 26 == 3 for w in frame), 2)                   # rand + blink; waves via jalr
        init = [at(self.body1, a) for a in range(co.BAG1_ROUTINES['init'], 0x801DBDC8, 4)]
        self.assertEqual(init[4:6], [j(co.BAG1_ROUTINES['hand'], 3), 0x00002821])     # hand(c, 0)
        self.assertEqual(init[7:9], [j(co.BAG1_ROUTINES['blink'], 3), 0x2405FFFF])    # blink(c, -1)

    def test_sounds_are_his_renumbered_bank(self):
        """His overlay plays only 0x1C06 (Sfx_Play 800350E4 x4 and Sfx_PlayOnVoice 80034F40 x2: hers less her
        Columbo jump's 0x1504)."""
        words = struct.unpack('<%dI' % (len(self.body1) // 4), self.body1[:len(self.body1) // 4 * 4])
        calls = [0x80000000 | (w & 0x3FFFFFF) << 2 for w in words if w >> 26 == 3]
        self.assertEqual((calls.count(0x800350E4), calls.count(0x80034F40)), (4, 2))
        ids = [w & 0xFFFF for w in words if w >> 26 == 9 and (w >> 21) & 31 == 0 and 0x1C00 <= w & 0xFFFF < 0x1D00]
        self.assertEqual((set(ids), len(ids)), (set(co.SFX), 7))
        self.assertEqual(co.SFX, {k: k - 0x1C00 + 0x0F00 for k in co.SFX})

    def test_bag1_clips_send_attack_1_only(self):
        import build_frida_model as f
        clips, _ = f.anim.clip_list(f.kids(BAG1_MODEL.read_bytes())[1])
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
        self.assertEqual(seen, {(0x10, 1): [63]})

    def test_bag1_per_id_facts(self):
        """Actor scale 34, victim reaction (202, 1), winner voice 0x1C03."""
        u8 = lambda a: self.bag1[a - 0x80010000 + 0x800]
        self.assertEqual(u8(0x800558FC + COLUMBO), co.BAG1_SCALE)
        self.assertEqual((u8(0x80054E78 + 2 * COLUMBO), u8(0x80054E78 + 2 * COLUMBO + 1)), co.VICTIM)
        self.assertEqual(struct.unpack_from('<H', self.bag1, 0x80054E3C + 2 * COLUMBO - 0x80010000 + 0x800)[0],
                         co.WINNER_VOICE)


if __name__ == '__main__':
    unittest.main()
