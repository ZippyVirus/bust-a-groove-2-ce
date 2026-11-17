"""Robo-Z (1G)'s overlay C (decomp/robo1/overlay/): placement on BAG2 Robo-Z Gold's layout, dead range, MIPS-I
hazards, resident references, the BAG1 facts it reproduces, the parry reflect, and differential runs of BAG1's own
code against the compiled C in unicorn (node map, hand codes, node copies, the whole attack: rings, cylinder,
sparks, sounds and the result states).

NEW CE test (2026-11-14). Run from tools/:  python -m unittest test_robo1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (and BAG1_JPN for the region checks), the PSn00bSDK
GCC (BAG2_MIPS_BIN) and unicorn (the differential runs skip without it).
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import robo1_overlay as ro  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402
from test_hiro1_overlay import block_lui_addresses, calls, fn_words, j  # noqa: E402
from test_kittyn1_overlay import Machine, body_of, dbi_of, isqrt, kids, mask, shorty1_reads, word  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_US_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_JP_EXE = ROOT / 'extracted/BAG1_JPN/SLPS_012.32'
BAG1_US_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_ROBOA1.DFS'
BAG1_US_P2 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_ROBOB1.DFS'
BAG1_US_C2 = ROOT / 'extracted/BAG1_USA/PLAYER3E/P_ROBOA3.DFS'
BAG1_US_MODEL = ROOT / 'extracted/BAG1_USA/PLAYER2/P_ROBOA2.DFS'
BAG1_US_MODEL2 = ROOT / 'extracted/BAG1_USA/PLAYER4/P_ROBOA4.DFS'
BAG1_JP_MODEL = ROOT / 'extracted/BAG1_JPN/PLAYER2/P_ROBOA2.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
ROBO = 11                                 # BAG1 id and BAG2 template id
ALLOWLIST = {
    'ApplyMatrixLV': (0x8004588C, None), 'TransMatrix': (0x80045DDC, None), 'ScaleMatrix': (0x80045E0C, None),
    'CompMatrix': (0x8004572C, None), 'SetRotMatrix': (0x80045F4C, None), 'SetTransMatrix': (0x80045FDC, None),
    'RotTransPers4': (0x8004619C, None), 'SetPolyFT4': (0x8004AE6C, None), 'SetSemiTrans': (0x8004AD9C, None),
    'Sfx_Play': (0x8002D230, None), 'ratan2': (0x8004765C, None), 'SquareRoot0': (0x800452DC, None),
    'rcos': (0x8004509C, None), 'rsin': (0x80044FCC, None), 'RotMatrix': (0x800465CC, None),
    'RotTransPers': (0x800460AC, None), 'SetPolyGT4': (0x8004AEAC, None), 'Sfx_StopSlot': (0x8002D2DC, None),
    'Sfx_SetSlotVolume': (0x8002D3C0, None),
    'g_frame_step': (0x8006EE8C, 4), 'g_paused': (0x8005E7C4, 1), 'g_screen_mat': (0x8005E4D0, 0x20),
    'g_ot': (0x8006EE88, 4), 'g_prim_next': (0x80052E10, 4), 'g_actor': (0x80060E30, 16),
    'g_voices': (0x8006EEE8, 14 * 8), 'g_sin': (0x8004F800, 0x2800), 'g_camera_shake': (0x8005E4C8, 4),
    'g_stage_id': (0x8005FB56, 2), 'g_tex_slots': (0x800548CC, 0x100),
    'g_match_side': (0x8005FC18, 0x64), 'g_judge_tick': (0x8005FBC8, 1),  # NEW CE reflect
}
BAG1_BASE = ro.USA_BASES[0]
STATE = ro.BAG1_STATE[1] - ro.BAG1_STATE[0]      # 0x688: BAG1's bss records, mirrored by RoboState
NEW = {'hit': STATE, 'reflected': STATE + 1, 'R': STATE + 2}
SFX = ro.SFX


def word_at(body, address):
    return struct.unpack_from('<I', body, address - BAG1_BASE)[0]


def args(m, n):
    """The first n o32 arguments of the call being stubbed."""
    regs = [m.reg(r) for r in ('a0', 'a1', 'a2', 'a3')]
    return (regs + [m.r32(m.reg('sp') + 0x10 + 4 * k) for k in range(max(0, n - 4))])[:n]


def matrix_apply(m):
    """ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *out): (R v) >> 12 per component (one model on both sides)."""
    r = struct.unpack('<9h', m.read(m.reg('a0'), 18))
    v = struct.unpack('<3i', m.read(m.reg('a1'), 12))
    out = [(r[3 * i] * v[0] + r[3 * i + 1] * v[1] + r[3 * i + 2] * v[2]) >> 12 for i in range(3)]
    m.write(m.reg('a2'), struct.pack('<3i', *out))
    return m.reg('a2')


class Sound:
    """A slot table and its three calls, the same on both machines; ids are logged in the port's bank."""

    def __init__(self, m, table, slots, remap):
        self.m, self.table, self.slots, self.remap, self.log = m, table, slots, remap, []
        m.write(table, struct.pack('<4H', 0xFFFF, 0, 0, 0) * slots)

    def play(self, m):
        sid, a, b, c = (x & 0xFFFF for x in args(m, 4))
        for slot in range(self.slots):
            if struct.unpack('<H', m.read(self.table + 8 * slot, 2))[0] == 0xFFFF:
                m.write(self.table + 8 * slot, struct.pack('<4H', 0, 0, 0, sid))
                break
        else:
            slot = 0xFFFFFFFF
        self.log.append(('play', self.remap.get(sid, sid), a, b, c, slot))
        return slot

    def stop(self, m):
        slot = m.reg('a0') & 0xFFFF
        self.log.append(('stop', slot))
        m.write(self.table + 8 * slot, struct.pack('<H', 0xFFFF))

    def volume(self, m):
        self.log.append(('volume', m.reg('a0') & 0xFFFF, m.reg('a1') & 0xFFFF, m.reg('a2') & 0xFFFF))


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_US_EXE, BAG2_BIN, BAG1_US_P1)),
                     'extracted discs not present')
class Robo1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: ro.retail_dbi(row) for row, base in zip(ro.TEX_ROWS, ro.BASES)}
        cls.alt = {base: ro.retail_dbi(row) for row, base in zip(ro.ALT_TEX_ROWS, ro.BASES)}
        cls.links = {base: ro.link_side(base) for base in ro.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.us = BAG1_US_EXE.read_bytes()
        cls.us_body = body_of(BAG1_US_P1)
        cls.resident = ro.resident()

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + ro.BODY_SIZES[base]]

    def image(self, base):
        img = bytearray(self.body(base))
        for off, code in ro.compile_side(base).items():
            img[off:off + len(code)] = code
        return bytes(img)

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_robo_entry_points_and_rooms(self):
        for base in ro.BASES:
            blocks = self.blocks(base)
            spec = ro.routines(base)
            self.assertEqual(set(blocks), set(spec) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in spec:
                        self.assertEqual((off, room), spec[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            self.assertEqual(blocks['effect'][:2], (ro.effect(base)[0], ro.effect(base)[1] - ro.effect(base)[0]))
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            for a, b in spans:
                self.assertTrue(any(lo <= a and b <= hi for lo, hi in ro.dead(base)))

    def test_entries_are_the_exe_table_entries(self):
        """His slot copies BAG2 Robo-Z Gold's rows (template 11): the routines sit where the exe tables point, at
        the same offsets on both sides."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(ro.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + ROBO))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, ro.entries(base)[role])
                    self.assertEqual(value, self.names(base)[ro.ROLES[role]])
        self.assertEqual(set(ro.TABLE_ROLES), set(ro.ROLES))

    def test_no_direct_exe_calls_for_robo(self):
        """No exe-direct call reaches id 11's overlay: BAG2's jal sites into the windows are the known ones of other
        ids (tp.EXE_DIRECT_CALLS has no id 11), none lands on his entries; BAG1's exe calls none of his routines."""
        self.assertNotIn(ROBO, tp.EXE_DIRECT_CALLS.values())
        body = self.exe[0x800:]
        sites = {}
        for o in range(0, len(body) - 3, 4):
            w = struct.unpack_from('<I', body, o)[0]
            if w >> 26 == 3:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if ro.P1 <= t < ro.P2 + ro.WINDOW:
                    sites[0x80010000 + o] = t
        self.assertEqual(set(sites), set(tp.EXE_DIRECT_CALLS))
        live = {base + off for base in ro.BASES for off in ro.entries(base).values()}
        self.assertFalse(set(sites.values()) & live)
        mine = {a + d for a in ro.BAG1_ROUTINES.values() for d in (0, ro.USA_BASES[1] - ro.USA_BASES[0])}
        self.assertFalse(set(calls(self.us[0x800:], 0x80010000)) & mine)

    def test_wrappers_are_tail_calls(self):
        for base in ro.BASES:
            names = self.names(base)
            for routine, target in (('robo1_attack', 'robo1_effect_attack'), ('robo1_frame', 'robo1_effect_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', j(names[target]), 0), f'{routine} is not `j {target}; nop`')
            self.assertEqual(self.blocks(base)['robo1_handler_a'][2], struct.pack('<II', 0x03E00008, 0))
            init, text = self.blocks(base)['robo1_init'][2:4]
            target = (names['robo1_effect_reset'] >> 2) & 0x3FFFFFF
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} &
                            set(struct.unpack('<%dI' % (text // 4), init[:text])), 'init does not reset the effect')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in ro.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    def test_retail_sides_are_one_compile(self):
        """BAG2 Robo-Z Gold's P1 / P2 bodies: same size, masked-identical word for word (relocations only)."""
        p1, p2 = self.body(ro.P1), self.body(ro.P2)
        self.assertEqual(len(p1), len(p2))
        n = len(p1) // 4
        a = struct.unpack('<%dI' % n, p1[:4 * n])
        b = struct.unpack('<%dI' % n, p2[:4 * n])
        shift = ro.P2 - ro.P1
        odd = [i for i in range(1, n) if a[i] != b[i] and mask(a[i]) != mask(b[i]) and b[i] - a[i] != shift]
        self.assertEqual(odd, [])

    def test_handler_a_is_bag2_code_replaced_by_a_return(self):
        """BAG2 Robo-Z Gold's HandlerA (+0x4A70) calls his own code (+0x2A34); the port's is a `jr ra`."""
        for base in ro.BASES:
            off = ro.entries(base)['HandlerA']
            self.assertNotEqual(self.body(base)[off:off + 8], struct.pack('<II', 0x03E00008, 0))

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_robo_overlay(self):
        for base in ro.BASES:
            counts = ro.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in ro.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = ro.P2
        live = ro.CODE_END[base] + 0x10
        for at, value in ((live, j(base + 0x200, 3)), (live, base + ro.BODY_SIZES[base] + 0x10),
                          (live, base + 0x2000), (0x0, base + 0x1000)):
            body = bytearray(self.body(base))
            struct.pack_into('<I', body, at, value)
            with self.subTest(at=hex(at), value=f'{value:08X}'), self.assertRaises(ValueError):
                ro.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x300] ^= 1
        with self.assertRaises(ValueError):
            ro.audit_dead_range(bytes(changed), base)

    def test_command_tables_point_into_the_kept_lists(self):
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            seen = 0
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (ROBO * row + k))
                if not value:
                    continue
                base = ro.P2 if value >= ro.P2 else ro.P1
                seen += 1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertTrue(ro.CODE_END[base] <= value - base < ro.BODY_SIZES[base])
            self.assertGreater(seen, 0)

    def test_template_command_lists_repack(self):
        import bag1_commands
        for side, base in enumerate(ro.BASES):
            body = self.body(base)
            lists = bag1_commands.read_lists(body, base, ROBO, side)
            new, allowed = bag1_commands.repack(body, base, ROBO, side, lists)
            self.assertEqual(bag1_commands.read_lists(new, base, ROBO, side), lists)
            self.assertEqual(ro.dead_bytes(new, base), ro.dead_bytes(body, base))
            self.assertTrue(all(a >= ro.CODE_END[base] for a, b in allowed), allowed)
            self.assertEqual(min(a for a, b in allowed), ro.CODE_END[base])

    def test_exe_reads_into_the_window_are_capoeira_only(self):
        hits = tp.lui_addresses(self.exe[0x800:], 0x80010000)
        for base in ro.BASES:
            mine = [(a, t - base) for a, t in hits if base <= t < base + ro.WINDOW]
            self.assertTrue(all(0x80028E68 <= a < 0x80028F40 and t in shorty1_reads() for a, t in mine),
                            [(hex(a), hex(t)) for a, t in mine])

    def test_bag2_stage11_does_not_reach_into_the_window(self):
        """BAG2 Robo-Z Gold's stage (row 241, loaded at 801DB1B8) has no j/jal, pointer or lui pair into the
        character windows: the stage-11 giant code never reads his overlay."""
        import bag2_model_edit as M
        d = M.kids(M.entry((ROOT / 'extracted/USA/BUST2.BIN').read_bytes(), 241))[0]     # the retail DBI_ (12-byte header)
        body = d[12:12 + struct.unpack_from('<I', d, 4)[0]]
        self.assertEqual([t for a, t in tp.lui_addresses(body, 0x801DB1B8) if ro.P1 <= t < 0x801DB1B8], [])
        for o in range(0, len(body) - 3, 4):
            w = struct.unpack_from('<I', body, o)[0]
            t = 0x80000000 | (w & 0x3FFFFFF) << 2 if w >> 26 in (2, 3) else w
            self.assertFalse(ro.P1 <= t < 0x801DB1B8, f'+{o:#x}')

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in ro.BASES:
            dbi = self.dbi[base]
            new = ro.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:12], dbi[:12], 'header (size, bss) unchanged')
            covered = [(o, o + len(c)) for o, c in ro.compile_side(base).items()]
            self.assertEqual(covered, list(ro.dead(base)))
            for i in range(ro.BODY_SIZES[base]):
                if not any(a <= i < b for a, b in covered) and new[12 + i] != dbi[12 + i]:
                    self.fail(f'+{i:#x} changed outside the dead ranges')
        with self.assertRaises(ValueError):
            ro.install(self.dbi[ro.P1], ro.P2)          # the audited bytes are per side
        changed = bytearray(self.dbi[ro.P1])
        changed[12 + 0x100] ^= 1
        with self.assertRaises(ValueError):
            ro.install(bytes(changed), ro.P1)

    # ---- code and resident references ------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in ro.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in ro.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in ro.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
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
        tools = ro.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in ro.SOURCES:
            out = subprocess.run([nm, '-u', str(ro.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'robo1_effect_attack', 'robo1_effect_frame', 'robo1_effect_reset', 'robo1_camera_shake'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in ro.BASES:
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
        """Every BAG2 function the C calls that has a BAG1 twin: masked-identical (internal calls and table
        addresses), except the sound slot calls (Likely: the same slot table and logic, other internals)."""
        likely = {'Sfx_Play', 'Sfx_StopSlot', 'Sfx_SetSlotVolume', 'RotMatrix'}
        for name, (b2, us, _) in ro.FUNCTIONS.items():
            if us is None or name in likely:
                continue
            with self.subTest(function=name):
                a, b = fn_words(self.exe, b2), fn_words(self.us, us)
                self.assertEqual([mask(w) for w in a], [mask(w) for w in b])
        # the sound calls index the same 8-byte slots (lui/addiu of 8006EEE8 / 80077540) and stop / set volume
        for name, b1 in (('Sfx_StopSlot', 0x80077540), ('Sfx_SetSlotVolume', 0x80077540)):
            b2, us, _ = ro.FUNCTIONS[name]
            self.assertIn(b1, {t for s, t in tp.lui_addresses(self.us[0x800:], 0x80010000) if us <= s < us + 0x40})
            self.assertIn(0x8006EEE8, {t for s, t in tp.lui_addresses(self.exe[0x800:], 0x80010000)
                                       if b2 <= s < b2 + 0x40})

    def test_bag1_overlay_calls_exactly_these_functions(self):
        """The USA overlay's exe calls are the BAG1 twins mapped here and the billboard 80035A30 (written in C)."""
        got = set(calls(self.us_body, BAG1_BASE))
        twins = {us for name, (b2, us, _) in ro.FUNCTIONS.items() if us}
        self.assertEqual(got, (twins - {0x8004B47C}) | {0x80035A30})
        self.assertIn(0x8004B47C, set(calls(self.us[0x80035A30 - 0x80010000 + 0x800:][:0x274], 0x80035A30)))

    def test_bag1_globals(self):
        """Every resident data address the USA overlay reaches is a mapped global, inside a mapped table, or BAG1's
        result records / stage pointer (mapped to the port_reflect reads and robo1_bag1_stage11)."""
        hits = tp.lui_addresses(self.us_body, BAG1_BASE)
        # the hand handler's `lui v1, 0x8006` sits in a delay slot (801DA90C) and only feeds the 2100 store
        # 801DA984; the linear scan pairs it with the node stores 801DA91C.. (actor + 0x14 based: not globals)
        hand = (ro.BAG1_ROUTINES['hand'], ro.BAG1_ROUTINES['attack'])
        exe = {a for s, a in hits if 0x80010000 <= a < 0x80100000 and not (hand[0] <= s < hand[1] and s != 0x801DA984)}
        twins = {g[2] for g in ro.GLOBALS.values() if g[2]} | {0x80068704, 0x80068758, 0x800979D4}
        spans = [(0x80051B74, 0x80051B74 + 0x2800), (0x80057E54, 0x80057E54 + 0x70), (0x80069390, 0x800693A0)]
        for a in sorted(exe):
            with self.subTest(address=f'{a:08X}'):
                self.assertTrue(a in twins or any(lo <= a < hi for lo, hi in spans))

    def test_camera_shake_is_bag2_robo_zs_too(self):
        """Hand code 0x834: BAG1 801DA97C stores 0x18 at 800613AC; BAG2 Robo-Z Gold 801D0ED0 at 8005E4C8; the exe
        shakes the camera from it (BAG1 80017CBC, BAG2 8001510C: the same sin * t * 0x2AAAAAAB arithmetic)."""
        self.assertEqual(word_at(self.us_body, 0x801DA97C), 0x24020018)
        self.assertEqual(word_at(self.us_body, 0x801DA980), 0x03E00008)
        self.assertEqual(word_at(self.us_body, 0x801DA984), 0xAC6213AC)
        p1 = self.body(ro.P1)
        self.assertEqual(struct.unpack_from('<2I', p1, 0x801D0ED0 - ro.P1), (0x24020018, 0x080743D2))
        self.assertEqual(struct.unpack_from('<I', p1, 0x801D0ED8 - ro.P1)[0], 0xAC62E4C8)
        self.assertEqual(word(self.us, 0x80017CBC), 0x8D4913AC)
        self.assertEqual(word(self.exe, 0x80015114), 0x8D64E4C8)
        self.assertEqual(ro.GLOBALS['g_camera_shake'][:1] + ro.GLOBALS['g_camera_shake'][2:], (0x8005E4C8, 0x800613AC))

    # ---- BAG1 facts ------------------------------------------------------------------------
    def test_bag1_tables_reach_the_routines_ported(self):
        for role, table in ro.BAG1_TABLES.items():
            self.assertEqual(word(self.us, table + 4 * ROBO), ro.BAG1_ROUTINES[role], role)
            self.assertEqual(word(self.us, table + 4 * (14 + ROBO)) - ro.USA_BASES[1],
                             ro.BAG1_ROUTINES[role] - ro.USA_BASES[0], role)

    def test_bag1_static_jump_table(self):
        for table, targets in ro.BAG1_STATIC_TABLES.items():
            self.assertEqual(struct.unpack_from('<5I', self.us_body, table - BAG1_BASE), targets)
        # 801DC4EC: sltiu v0, v1, 5; beqz -> 801DC7A4 (entry 0's code for steps >= 5)
        self.assertEqual(word_at(self.us_body, 0x801DC4EC), 0x2C620005)
        self.assertEqual(word_at(self.us_body, 0x801DC4F0), 0x104000AC)

    def test_regions_and_costumes_share_the_overlay(self):
        """Costume 2 (P_ROBOA3) and every USA language folder hold the same DBI_; P2 differs only in its base."""
        self.assertEqual(dbi_of(BAG1_US_C2), dbi_of(BAG1_US_P1))
        for folder in ('PLAYER1F', 'PLAYER1G', 'PLAYER1I', 'PLAYER1S'):
            self.assertEqual(dbi_of(ROOT / f'extracted/BAG1_USA/{folder}/P_ROBOA1.DFS'), dbi_of(BAG1_US_P1), folder)
        self.assertEqual(len(self.us_body), ro.USA_BODY)
        self.assertEqual(struct.unpack_from('<I', dbi_of(BAG1_US_P1), 8)[0], ro.USA_BSS)
        p2 = body_of(BAG1_US_P2)
        n = len(p2) // 4
        a = struct.unpack('<%dI' % n, self.us_body[:4 * n])
        b = struct.unpack('<%dI' % n, p2[:4 * n])
        shift = ro.USA_BASES[1] - ro.USA_BASES[0]
        self.assertEqual([i for i in range(1, n) if a[i] != b[i] and mask(a[i]) != mask(b[i])
                          and b[i] - a[i] != shift], [])

    def test_data_constants_are_bag1s(self):
        b = self.us_body
        at = lambda a, fmt: struct.unpack_from(fmt, b + bytes(8), a - BAG1_BASE)
        self.assertEqual(at(0x801DA77C, '<16h'), (-64, 64, 0, 0, 64, 64, 0, 0, -64, -64, 0, 0, 64, -64, 0, 0))
        self.assertEqual(at(0x801DA79C, '<12B'), (0x20, 0, 0x18, 0, 0x60, 0, 0x18, 0, 0xA0, 0, 0x18, 0))
        self.assertEqual(at(0x801DC934, '<3i'), (0, 200, 320), 'the body ends inside z: 0x40 0x01, then bss zeros')
        self.assertEqual(len(b), 0x801DC93E - BAG1_BASE)
        src = (ro.SOURCE_DIR / 'robo1_attack.c').read_text(encoding='utf-8')
        for text in ('{-64, 64, 0, 0}, {64, 64, 0, 0}, {-64, -64, 0, 0}, {64, -64, 0, 0}',
                     '{0x20, 0, 0x18, 0}, {0x60, 0, 0x18, 0}, {0xA0, 0, 0x18, 0}', 'head_offset = {0, 200, 320, 0}',
                     '= 0x960;', 'S.volume = 0x6E;', 'fs * 400', '? 0x80 : 0xC0', 'bag1_len(c, 200)',
                     '#define BAG1_SCALE       128', '#define LAUNCH_GAP       4'):
            self.assertIn(text, src)
        w = lambda a: word_at(b, a)
        self.assertEqual(w(0x801DAA50), 0x24070960)          # li a3, 0x960 (ring scale)
        self.assertEqual(w(0x801DAA90), 0x2402006E)          # li v0, 0x6E (volume)
        self.assertEqual(w(0x801DAB70), 0x240200C0)          # spark size 0xC0 (0x80 on stage 11: a2)
        self.assertEqual(w(0x801DBE10), 0x245400C8)          # radius + 200
        self.assertEqual(w(0x801DB664), 0x28420004)          # launch gap 4
        self.assertEqual(w(0x801DB4BC) & 0xFFFF, 0xCFC2)     # volume fade
        self.assertEqual(w(0x801DB49C), 0x28420300)          # fade from angle 0x300

    def test_sounds_are_renumbered(self):
        """BAG1's three Sfx_Play immediates 0x1B02 / 0x1B03 / 0x1B0A; the C plays 0x2D02 / 0x2D03 / 0x2D0A
        (li a0 in the compiled code) and nothing in 0x1Bxx."""
        lis = lambda code: {w & 0xFFFF for w in struct.unpack('<%dI' % (len(code) // 4), code[:len(code) // 4 * 4])
                            if w >> 26 in (9, 13) and (w >> 21) & 31 == 0}
        bag1 = {v for v in lis(self.us_body) if v >> 8 == 0x1B}
        self.assertEqual(bag1, set(ro.SFX))
        off, room, code, text = self.blocks(ro.P1)['effect']
        got = lis(code[:text])
        self.assertLessEqual(set(ro.SFX.values()), got)
        self.assertFalse({v for v in got if v >> 8 == 0x1B})
        self.assertEqual({k >> 8 for k in ro.SFX}, {0x1B})
        self.assertEqual({v >> 8 for v in ro.SFX.values()}, {0x2D})

    def test_hand_codes_and_events_are_bag1s(self):
        """His BAG1 clips (both regions, both costumes) send hand codes 1, 3, 4, 6 and 2100 (clip 84 frame 44), one
        attack event, value 0 at clip 63 frame 43; his sounds are 0x1B00..0x1B08 (0x1B01, the winner voice, is the
        exe's) plus low ids (steps) and 0x4B05 (another bank)."""
        import build_frida_model as f
        for path in (BAG1_US_MODEL, BAG1_US_MODEL2, BAG1_JP_MODEL):
            if not path.exists():
                continue
            clips, _ = f.anim.clip_list(f.kids(path.read_bytes())[1])
            hand, attack, sounds = {}, {}, set()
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
                        hand.setdefault(v, []).append((i, frame))
                    elif t == 0x10:
                        attack[(i, frame)] = v
                    elif t == 2 and v >= 0x100:
                        sounds.add(v)
            with self.subTest(path=path.name):
                self.assertEqual(set(hand), ro.CLIP_HAND_CODES)
                self.assertLessEqual(set(hand), ro.HAND_CODES)
                self.assertEqual(hand[0x834], [ro.SHAKE_CLIP_FRAME])
                self.assertEqual(attack, {ro.ATTACK_CLIP_FRAME: 0})
                self.assertEqual(set(attack.values()), ro.ATTACK_EVENTS)
                self.assertEqual({s for s in sounds if s >> 8 == 0x1B}, {0x1B00, 0x1B04, 0x1B05, 0x1B06, 0x1B07,
                                                                         0x1B08})
                self.assertEqual(sounds - {s for s in sounds if s >> 8 == 0x1B}, {0x4B05})
                self.assertEqual([i for i, c in enumerate(clips) if len(c) > 8 and f.clip_beats(c) == 32],
                                 list(ro.FEVER_CLIPS))

    def test_bag1_per_id_facts(self):
        u8 = lambda d, a: d[a - 0x80010000 + 0x800]
        self.assertEqual(u8(self.us, 0x800558FC + ROBO), ro.BAG1_SCALE)
        self.assertEqual((u8(self.us, 0x80054E78 + 2 * ROBO), u8(self.us, 0x80054E78 + 2 * ROBO + 1)), ro.VICTIM)
        self.assertEqual(struct.unpack_from('<H', self.us, 0x80054E3C + 2 * ROBO - 0x80010000 + 0x800)[0],
                         ro.WINNER_VOICE)
        if BAG1_JP_EXE.exists():
            jp = BAG1_JP_EXE.read_bytes()
            self.assertEqual(u8(jp, 0x800516D8 + ROBO), ro.BAG1_SCALE)
            self.assertEqual((u8(jp, 0x800512EC + 2 * ROBO), u8(jp, 0x800512EC + 2 * ROBO + 1)), ro.VICTIM)
        # BAG2 Robo-Z Gold's own HitReactionClip row is another one: (202, 1); BAG2 Capoeira's is (200, 0)
        self.assertEqual((u8(self.exe, 0x800527D0 + 2 * ROBO), u8(self.exe, 0x800527D0 + 2 * ROBO + 1)), (202, 1))
        self.assertEqual((u8(self.exe, 0x800527D0 + 20), u8(self.exe, 0x800527D0 + 21)), (200, 0))

    def test_model_head_hands_and_feet(self):
        """BAG1 model (both costumes): 37 nodes; head 11 -> 12, chest 1 -> 8; arms 10 -> 13 -> 14 -> 15 and
        9 -> 16 -> 17 -> 18 (hands 15 / 18 under 14 / 17); feet 7 and 5 end the legs 2 -> 6 -> 7, 3 -> 4 -> 5;
        19..22 are outside the tree (the hand codes hang them under 14 / 17)."""
        import build_frida_model as f
        import bag1conv
        import bag2model
        for path in (BAG1_US_MODEL, BAG1_US_MODEL2):
            nodes, _, _ = bag2model.parse_model(bag1conv.convert(f.kids(path.read_bytes())[0]))
            with self.subTest(model=path.name):
                self.assertEqual(len(nodes), 37)
                self.assertEqual((nodes[1]['c'], nodes[11]['c']), (8, 12))
                self.assertEqual((nodes[10]['c'], nodes[13]['c'], nodes[14]['c']), (13, 14, 15))
                self.assertEqual((nodes[9]['c'], nodes[16]['c'], nodes[17]['c']), (16, 17, 18))
                self.assertEqual((nodes[2]['c'], nodes[6]['c'], nodes[3]['c'], nodes[4]['c']), (6, 7, 4, 5))
                reached = set()

                def walk(i):
                    while i != -1:
                        reached.add(i)
                        walk(nodes[i]['c'])
                        i = nodes[i]['b']
                walk(0)
                self.assertFalse(reached & {19, 20, 21, 22})

    def test_bag2_robo_gold_map_and_layout(self):
        """BAG2 Robo-Z Gold's node map (+0x4698) writes +0x80A..+0x80D = 13, 8, 7, 5 (the feet the port keeps);
        his DBI_ header; the code ends before the command lists (+0x4D0C)."""
        for base in ro.BASES:
            dbi = self.dbi[base]
            self.assertEqual(struct.unpack_from('<II', dbi, 4), (ro.BODY_SIZES[base], ro.RETAIL_BSS))
        try:
            m = Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        C = 0x80100000
        m.write(ro.P2, self.body(ro.P2))
        m.call(ro.P2 + ro.entries(ro.P2)['Init'], C)
        self.assertEqual(m.read(C + 0x80A, 4), bytes((13, 8, 7, 5)))

    # ---- differential runs: BAG1's own code against the C ---------------------------------
    C, OPP, OPP2, NODES, OPP_NODES, REC = 0x80100000, 0x80108000, 0x80180000, 0x80110000, 0x80118000, 0x801F8000
    C_ID = 25

    def machines(self, base=None):
        base = base or ro.P2
        m1, m2 = Machine(self.us), Machine(self.exe)
        m1.write(BAG1_BASE, self.us_body)
        m2.write(base, self.image(base))
        r = {k: v[0] for k, v in self.resident.items()}
        m2.r, m2.names = r, self.names(base)
        m1.w32(0x800774E8, 1)
        m1.write(0x800674A4, b'\0')
        m2.w32(r['g_frame_step'], 1)
        m2.write(r['g_paused'], b'\0')
        m2.write(r['g_judge_tick'], b'\0')
        m2.write(r['g_sin'], self.exe[0x8004F800 - 0x80010000 + 0x800:][:0x2800])
        for m, at in ((m1, 0x8004ACCC), (m2, r['ApplyMatrixLV'])):
            m.stubs[at] = matrix_apply
        m1.stubs[0x8004A48C] = isqrt
        m2.stubs[r['SquareRoot0']] = isqrt
        m1.snd = Sound(m1, 0x80077540, 14, SFX)
        m2.snd = Sound(m2, r['g_voices'], 14, {})
        for m, (play, stop, vol) in ((m1, (0x800350E4, 0x80035198, 0x80035290)),
                                     (m2, (r['Sfx_Play'], r['Sfx_StopSlot'], r['Sfx_SetSlotVolume']))):
            m.stubs[play] = m.snd.play
            m.stubs[stop] = m.snd.stop
            m.stubs[vol] = m.snd.volume
        # draws: logged with the contents of their arguments
        for m, (ring, quad, bill) in ((m1, (ro.BAG1_ROUTINES['ring_draw'], ro.BAG1_ROUTINES['quad_draw'],
                                            0x80035A30)),
                                      (m2, (m2.names['ring_draw'], m2.names['quad_draw'], m2.names['billboard']))):
            m.draws = []
            m.stubs[ring] = self.ring_stub
            m.stubs[quad] = self.quad_stub
            m.stubs[bill] = self.billboard_stub
        return m1, m2

    @staticmethod
    def ring_stub(m):
        a = args(m, 9)
        m.draws.append(('ring', a[8], *(m.read(p, 8) for p in a[1:5]), m.read(a[5], 12), m.read(a[6], 6),
                        m.read(a[7], 12)))

    @staticmethod
    def quad_stub(m):
        a = args(m, 6)
        m.draws.append(('quad', a[5], *(m.read(p, 6) for p in a[1:5])))

    @staticmethod
    def billboard_stub(m):
        a = args(m, 12)
        m.draws.append(('spark', a[0] & 0xFF, a[1] & 0xFF, a[2] & 0xFF, m.read(a[3], 6), *(x & 0xFFFF for x in a[4:12])))

    def setup(self, m1, m2, opp_xyz, spawn_y=0, scale_y=128, pair=False, stage=3, head=None):
        """Robo-Z on side 0 (BAG1 id 11 / BAG2 slot 25), the opponent on side 1 (BAG1 id 5 with an active second
        object for a pair, else 3), both frames the identity, base scale 128 (bag1_len = 1)."""
        head = head or [4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0, -50, 1500, 30]
        r = m2.r
        # BAG1
        for a in (self.C, self.OPP, self.OPP2):
            m1.write(a, bytes(0x4400))
        m1.write(self.C + 2, bytes((ROBO, 0)))
        m1.write(self.OPP + 2, bytes((5 if pair else 3, 1)))
        m1.write(self.C + 0x36F2, bytes((12, 8)))
        m1.write(self.C + 0x14 + 12 * 0x100 + 0x2C, struct.pack('<10h3i', *head))
        for o in (self.OPP, self.OPP2):
            m1.write(o + 0x36F4, struct.pack('<3i', *opp_xyz))
            m1.w32(o + 0x43CC, spawn_y)
            m1.w32(o + 0x43BC, scale_y)
        m1.write(self.OPP2, bytes((1 if pair else 0,)))
        m1.w32(0x80069390, self.C)
        m1.w32(0x80069398, self.OPP)
        m1.w32(0x8006939C, self.OPP2)
        m1.w32(0x800979D4, 0x801F0100)
        m1.write(0x801F0100, bytes((11 if stage == 11 else 3,)))
        m1.w32(0x80057E54 + 4 * ROBO, self.REC)
        # BAG2
        for c, nodes in ((self.C, self.NODES), (self.OPP, self.OPP_NODES), (self.OPP2, 0)):
            m2.write(c, bytes(0x1800))
            m2.w32(c + 0x28, nodes)
            m2.write(c + 0x14C4, struct.pack('<10h3i', 4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0, 0, 0, 0))
            m2.w32(c + 0x1514, 128)
        m2.write(self.NODES, bytes(37 * 0xB0))
        m2.write(self.C + 4, bytes((self.C_ID, 0)))
        m2.write(self.C + 0x80A, bytes((12, 8)))
        m2.write(self.NODES + 12 * 0xB0 + 0x2C, struct.pack('<10h3i', *head))
        for o in (self.OPP, self.OPP2):
            m2.write(o + 5, b'\1')
            m2.write(o + 0x810, struct.pack('<3i', *opp_xyz))
            m2.w32(o + 0x1528, spawn_y)
            m2.w32(o + 0x1518, scale_y)
        m2.write(self.OPP2, bytes((1,)))
        m2.w32(r['g_actor'], self.C)
        m2.w32(r['g_actor'] + 8, self.OPP)
        m2.w32(r['g_actor'] + 12, self.OPP2 if pair else 0)
        m2.write(r['g_stage_id'], struct.pack('<h', ro.STAGE if stage == 11 else 3))
        m2.w32(r['g_tex_slots'] + 4 * self.C_ID, self.REC)
        for m in (m1, m2):
            m.write(self.REC, bytes(0x90))
            m.write(self.REC + 0x44, struct.pack('<HH', 0x7BD0, 0x001C))   # record 1 CLUT (976, 495) / tpage

    def state(self, m, which):
        return m.read(0x801DC944, STATE) if which == 1 else m.read(m.names['S'], STATE)

    def run_attack(self, frames_left, frames, opp_xyz, judge=None, hit=True, recover=3, step=1, paused=(),
                   **kw):
        m1, m2 = self.machines()
        self.setup(m1, m2, opp_xyz, **kw)
        r = m2.r
        m1.call(ro.BAG1_ROUTINES['init'], self.C)
        m2.call(m2.names['robo1_init'], self.C)
        m1.call(ro.BAG1_ROUTINES['attack'], self.C, 0, frames_left)
        m2.call(m2.names['robo1_attack'], self.C, 0, frames_left)
        out = [(-1, self.state(m1, 1), self.state(m2, 2), list(m1.draws), list(m2.draws), list(m1.snd.log),
                list(m2.snd.log))]
        rec1, rec2 = 0x80068758 + 0x14, r['g_match_side'] + 0x32
        for f in range(frames):
            del m1.draws[:], m2.draws[:], m1.snd.log[:], m2.snd.log[:]
            m1.w32(0x800774E8, step)
            m2.w32(r['g_frame_step'], step)
            p = 1 if f in paused else 0
            m1.write(0x800674A4, bytes((p,)))
            m2.write(r['g_paused'], bytes((p,)))
            if judge is not None and f == judge:
                m1.w32(0x80068704, 2)
                m1.write(rec1 + 6, struct.pack('<H', 0x80 if hit else 0))
                m1.write(rec1 + 0xA, struct.pack('<h', recover))
                m2.write(r['g_judge_tick'], b'\1')
                m2.write(r['g_match_side'] + 0x2C, b'\1')
                m2.write(rec2 + 0x2D, bytes((1 if hit else 0,)))
                m2.write(rec2 + 0x22, struct.pack('<h', recover))
            elif judge is not None and f > judge:
                m2.write(r['g_judge_tick'], b'\0')
                if f % 10 == 0 and recover > 0:
                    recover -= 1
                    m1.write(rec1 + 0xA, struct.pack('<h', recover))
                    m2.write(rec2 + 0x22, struct.pack('<h', recover))
            m1.call(ro.BAG1_ROUTINES['frame'], self.C)
            m2.call(m2.names['robo1_frame'], self.C)
            out.append((f, self.state(m1, 1), self.state(m2, 2), list(m1.draws), list(m2.draws),
                        list(m1.snd.log), list(m2.snd.log)))
        return out

    def compare(self, out, label):
        phases = set()
        for f, s1, s2, d1, d2, l1, l2 in out:
            d1 = [d for d in d1 if d[0] != 'spark' or (d[7] - 0x7BD0) >> 6 < 12]   # C: CLUT rows >= 12 not drawn
            with self.subTest(case=label, frame=f):
                self.assertEqual(s1.hex(), s2.hex())
                self.assertEqual(d1, d2)
                self.assertEqual(l1, l2)
            phases.add(s1[0x667])
        return phases

    def test_attack_matches_bag1_by_execution(self):
        """BAG1 801DA9A4 + 801DACB8 against the C, frame by frame (the draws, SquareRoot0, ApplyMatrixLV and the
        sound calls stubbed by one model on both sides): BAG1's whole state block 801DC944..801DCFCB, every ring /
        wall / spark draw with its arguments' contents, every sound call (ids in the port's bank). Cases: a hit
        (rings, cylinder, sparks, the sound fade, the end at the victim's recovery), a pair of victims, stage 11,
        frame step 2 with pauses, a dodge (the effect ends at once), targets level / below / behind."""
        try:
            import unicorn  # noqa: F401
        except ImportError:
            self.skipTest('unicorn not installed')
        cases = [
            ('hit', dict(frames_left=30, frames=170, opp_xyz=(700, 0, 40), judge=40, recover=12)),
            ('pair', dict(frames_left=24, frames=150, opp_xyz=(-650, 0, 300), judge=30, pair=True, recover=11,
                          spawn_y=-20, scale_y=110)),
            ('stage 11', dict(frames_left=36, frames=160, opp_xyz=(400, 60, -500), judge=45, stage=11, recover=11,
                              spawn_y=60, scale_y=16)),
            ('step 2, paused', dict(frames_left=40, frames=150, opp_xyz=(800, 0, 0), judge=25, step=2,
                                    paused={3, 4, 30, 31, 60}, recover=12)),
            ('dodge', dict(frames_left=30, frames=60, opp_xyz=(700, 0, 0), judge=34, hit=False)),
        ]
        for label, kw in cases:
            out = self.run_attack(**kw)
            phases = self.compare(out, label)
            with self.subTest(case=label):
                if label in ('hit', 'pair', 'stage 11', 'step 2, paused'):
                    self.assertTrue({1, 2, 3, 4} <= phases, phases)
                    self.assertEqual(out[-1][1][0x660], 0, 'BAG1: over after the recovery')
                    sparks = [d for f in out for d in f[4] if d[0] == 'spark']
                    self.assertTrue(sparks)
                    if label == 'stage 11':
                        self.assertEqual({d[11] for d in sparks}, {0x80})
                    else:
                        self.assertEqual({d[11] for d in sparks}, {0xC0})
                if label == 'hit':
                    kinds = [d[0] for f in out for d in f[4]]
                    self.assertGreater(kinds.count('ring'), 8 * 20)
                    self.assertEqual(kinds.count('quad') % 8, 0)
                    log = [e for f in out for e in f[6]]
                    self.assertEqual([e[1] for e in log if e[0] == 'play'], [0x2D02, 0x2D03, 0x2D0A])
                    self.assertIn(('play', 0x2D03, 0x6E, 0x6E, 0xFFFF, 0), log)   # the rings' slot, freed
                    self.assertTrue(any(e[0] == 'volume' for e in log))
                    self.assertTrue(any(e[0] == 'stop' for e in log))
                if label == 'pair':
                    self.assertEqual({d[1] for f in out for d in f[4] if d[0] == 'quad'}, {0, 1})
                if label == 'dodge':
                    self.assertEqual(out[-1][1][0x660], 0)
                    self.assertEqual(phases, {1})

    def test_hand_codes_match_bag1_by_execution(self):
        """BAG1 801DA8B8 and robo1_hand, code by code: the arm nodes' children, root-3 tracks 11/13 and the camera
        shake (BAG1 800613AC, BAG2 g_camera_shake)."""
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        self.setup(m1, m2, (0, 0, 0))
        r = m2.r
        for code in [0, 1, 2, 3, 4, 5, 6, 7, 100, 2099, 2100, 2101, 3, 6, 0, 0x10000 + 1]:
            m1.w32(0x800613AC, 0)
            m2.w32(r['g_camera_shake'], 0)
            m1.call(ro.BAG1_ROUTINES['hand'], self.C, code)
            m2.call(m2.names['robo1_hand'], self.C, code)
            with self.subTest(code=code):
                for arm in (14, 17):
                    p1 = m1.r32(self.C + 0x14 + arm * 0x100 + 0xE8)
                    p2 = m2.r32(self.NODES + arm * 0xB0 + 0x98)
                    n1 = (p1 - (self.C + 0x14)) // 0x100 if p1 else None
                    n2 = (p2 - self.NODES) // 0xB0 if p2 else None
                    self.assertEqual(n1, n2, f'arm {arm}')
                self.assertEqual(m1.read(self.C + 0x36D2, 30), m2.read(self.C + 0x7EA, 30))
                self.assertEqual(m1.r32(0x800613AC), m2.r32(r['g_camera_shake']))
        self.assertEqual(m2.r32(r['g_camera_shake']), 0)

    def test_node_map_matches_bag1_by_execution(self):
        try:
            m1, m2 = Machine(self.us), Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        C = 0x80100000
        m1.write(BAG1_BASE, self.us_body)
        m1.write(C + 0x36B4, b'\xff' * 0x40)
        m1.call(ro.BAG1_ROUTINES['node_map'], C)
        bag1 = m1.read(C, 0x3700)
        m2.write(ro.P2, self.image(ro.P2))
        m2.write(C + 0x7CC, b'\xff' * 0x42)
        for k, at in enumerate((0x824, 0x828, 0x82C)):
            m2.w32(C + at, 0x80140000 + k * 0x1000)
        m2.call(self.names(ro.P2)['robo1_node_map'], C)
        bag2 = m2.read(C, 0x900)
        self.assertEqual(bag2[0x7CC:0x7CC + 30], bag1[0x36B4:0x36B4 + 30])
        self.assertEqual(bag2[0x7EA:0x7EA + 30], bag1[0x36D2:0x36D2 + 30])
        self.assertEqual(bag1[0x36F2:0x36F4], bytes((12, 8)))
        self.assertEqual(bag2[0x80A:0x80E], bytes((12, 8, 7, 5)))
        maps = json.loads((ROOT / 'notes/frida_port_research/overlays/bag1_maps.json').read_text())['ROBO']
        self.assertEqual(list(bag1[0x36B4:0x36B4 + 30]), maps['0']['roots12'])
        self.assertEqual(list(bag1[0x36D2:0x36D2 + 30]), maps['0']['root3'])
        # the shared clip aliasing (kittyn1_overlay's table)
        self.assertEqual(m2.r32(0x80140000 + 4), m2.r32(0x80140000))

    def test_init_matches_bag1_by_execution(self):
        """BAG1 801DAD24 and robo1_init: the node copies 15 -> 19, 18 -> 20, 15 -> 21, 18 -> 22 (0x2C bytes), hand
        code 0, the state reset."""
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        self.setup(m1, m2, (0, 0, 0))
        import random
        rnd = random.Random(11)
        for n in (15, 18):
            data = bytes(rnd.randrange(256) for _ in range(0x2C))
            m1.write(self.C + 0x14 + n * 0x100, data)
            m2.write(self.NODES + n * 0xB0, data)
        m1.write(0x801DC944 + 0x660, b'\1')
        m2.write(m2.names['S'] + 0x660, b'\1')
        m1.call(ro.BAG1_ROUTINES['init'], self.C)
        m2.call(m2.names['robo1_init'], self.C)
        for n in (19, 20, 21, 22):
            self.assertEqual(m1.read(self.C + 0x14 + n * 0x100, 0x2C), m2.read(self.NODES + n * 0xB0, 0x2C), n)
        for arm in (14, 17):
            self.assertEqual((m1.r32(self.C + 0x14 + arm * 0x100 + 0xE8) - self.C - 0x14) // 0x100,
                             (m2.r32(self.NODES + arm * 0xB0 + 0x98) - self.NODES) // 0xB0)
        self.assertEqual(self.state(m1, 1), self.state(m2, 2))

    # ---- parry reflect (NEW CE) -------------------------------------------------------------
    def test_reflect_sends_the_volley_back_at_robo(self):
        """port_reflect.h: a counter on the judgement frame restarts the volley from the parrier's +0x80B node at
        his root position, the last ring arriving after the native wait + flight (timer_0x24 / 5 * 4: 80 frames ->
        the rings fly 80 - 28 frames); then the cylinder rises round him and, on a reflected hit, stays until his
        side recovers. The pair is swapped (source = the parrier)."""
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, n = m2.r, m2.names
        self.setup(m1, m2, (700, 0, 0), spawn_y=0)
        m2.write(self.C + 0x810, struct.pack('<3i', -600, 0, 20))
        m2.w32(self.C + 0x1528, 5)
        m2.w32(self.C + 0x1518, 120)
        m2.write(self.OPP + 0x80B, b'\x08')
        m2.write(self.OPP_NODES + 8 * 0xB0 + 0x40, struct.pack('<3i', 690, 900, 10))
        m2.call(n['robo1_init'], self.C)
        m2.call(n['robo1_attack'], self.C, 0, 30)
        s = n['S']
        for _ in range(20):
            m2.call(n['robo1_frame'], self.C)
        m2.write(r['g_match_side'] + 0x24, struct.pack('<h', 100))            # his timer_0x24: one bar of 100
        m2.write(r['g_match_side'] + 0x2C, b'\x02')                            # his attack_state: countered
        m2.write(r['g_judge_tick'], b'\x01')
        m2.call(n['robo1_frame'], self.C)
        m2.write(r['g_judge_tick'], b'\0')
        st = m2.read(s, STATE + 6)
        self.assertEqual(st[NEW['reflected']], 1)
        self.assertEqual(st[NEW['R']:NEW['R'] + 3], bytes((1, 1, 0)), 'armed, source = the parrier, target = him')
        self.assertEqual(struct.unpack_from('<i', st, 0x670)[0], 80 - 28)
        self.assertEqual(st[0x667], 1)
        self.assertEqual(struct.unpack_from('<i', st, 0x680)[0], -1)
        ring0 = 0x200
        vel = struct.unpack_from('<3i', st, ring0 + 0x10)
        self.assertEqual(struct.unpack_from('<3i', st, ring0), (690 + vel[0], 900 + vel[1], 10 + vel[2]),
                         'leaves the parrier\'s chest (and has flown one frame)')
        self.assertEqual(struct.unpack_from('<3i', st, ring0 + 0x40), (-600 - 690, -900, 20 - 10), 'at his root')
        frames = 1
        while m2.read(s + 0x667, 1)[0] == 1 and frames < 200:
            m2.call(n['robo1_frame'], self.C)
            frames += 1
        self.assertIn(frames, range(80, 90), 'the last ring arrives at the native time, then fades (4 frames)')
        last = struct.unpack_from('<3i', m2.read(s + ring0 + 7 * 0x4C, 12))
        self.assertLess(abs(last[0] + 600) + abs(last[1]) + abs(last[2] - 20), 3 * 52, last)   # BAG1's truncated speed
        # the cylinder rises round him: his spawn y, his base scale y (radius 120 * 4 + 200)
        m2.write(r['g_judge_tick'], b'\x01')
        m2.write(r['g_match_side'] + 0x2D, b'\x01')                            # the reflected attack hits him
        m2.write(r['g_match_side'] + 0x22, struct.pack('<h', 2))
        m2.call(n['robo1_frame'], self.C)
        m2.write(r['g_judge_tick'], b'\0')
        for _ in range(3):
            m2.call(n['robo1_frame'], self.C)
        st = m2.read(s, STATE + 6)
        self.assertEqual(struct.unpack_from('<i', st, 0x680)[0], 2, 'a reflected hit keeps the effect')
        x0, y0, z0 = struct.unpack_from('<3i', st, 0x460)
        self.assertEqual(z0, 20 + ((self.rsin(0x200) * (120 * 4 + 200)) >> 12))
        self.assertGreater(y0, 5)
        m2.write(r['g_match_side'] + 0x22, struct.pack('<h', 0))
        m2.call(n['robo1_frame'], self.C)
        self.assertEqual(m2.read(s + 0x660, 1)[0], 0, 'over when his side recovers')

    def test_dodged_reflection_stops_the_looping_sounds(self):
        """2026-11-16 (user: after a parry Robo-Z's attack sound repeats forever): the cylinder hum and the sparks
        crackle loop until stopped. A reflected volley is judged a bar after the parry, in phase 2 or 3; when he
        dodges it there, the effect ends and every one of its sounds stops (BAG1's dodge stopped only the rings)."""
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, n = m2.r, m2.names
        ids = {0x2D02, 0x2D03, 0x2D0A}
        for phase in (2, 3):
            with self.subTest(phase=phase):
                self.setup(m1, m2, (700, 0, 0), spawn_y=0)          # sound slots: Sound on g_voices
                m2.write(self.C + 0x810, struct.pack('<3i', -600, 0, 20))
                m2.w32(self.C + 0x1528, 5)
                m2.w32(self.C + 0x1518, 120)
                m2.write(self.OPP + 0x80B, b'\x08')
                m2.write(self.OPP_NODES + 8 * 0xB0 + 0x40, struct.pack('<3i', 690, 900, 10))
                m2.call(n['robo1_init'], self.C)
                m2.call(n['robo1_attack'], self.C, 0, 30)
                s = n['S']
                for _ in range(20):
                    m2.call(n['robo1_frame'], self.C)
                m2.write(r['g_match_side'] + 0x24, struct.pack('<h', 100))
                m2.write(r['g_match_side'] + 0x2C, b'\x02')                    # countered: the volley comes back
                m2.write(r['g_judge_tick'], b'\x01')
                m2.call(n['robo1_frame'], self.C)
                m2.write(r['g_judge_tick'], b'\0')
                frames = 0
                while m2.read(s + 0x667, 1)[0] < phase and frames < 400:
                    m2.call(n['robo1_frame'], self.C)
                    frames += 1
                self.assertEqual(m2.read(s + 0x667, 1)[0], phase)
                for _ in range(3):
                    m2.call(n['robo1_frame'], self.C)
                held = lambda: {struct.unpack_from('<H', m2.read(r['g_voices'] + 8 * k + 6, 2))[0]
                                for k in range(14)
                                if struct.unpack_from('<H', m2.read(r['g_voices'] + 8 * k, 2))[0] != 0xFFFF} & ids
                self.assertTrue(held(), 'a looping attack sound plays before the judgement')
                m2.write(r['g_match_side'] + 0x2C, b'\x00')                    # he dodges his own volley
                m2.write(r['g_match_side'] + 0x2D, b'\x00')
                m2.write(r['g_judge_tick'], b'\x01')
                m2.call(n['robo1_frame'], self.C)
                m2.write(r['g_judge_tick'], b'\0')
                for _ in range(3):
                    m2.call(n['robo1_frame'], self.C)
                self.assertEqual(m2.read(s + 0x660, 1)[0], 0, 'the effect ended')
                self.assertEqual(held(), set(), 'no attack sound left playing')

    def rsin(self, a):
        return struct.unpack_from('<h', self.exe, 0x8004F800 - 0x80010000 + 0x800 + 2 * (a & 0xFFF))[0]

    def test_hit_or_dodge_leaves_the_volley_alone(self):
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, n = m2.r, m2.names
        self.setup(m1, m2, (700, 0, 0))
        m2.call(n['robo1_init'], self.C)
        m2.call(n['robo1_attack'], self.C, 0, 30)
        for _ in range(10):
            m2.call(n['robo1_frame'], self.C)
        before = m2.read(n['S'] + 0x200, 0x4C * 8)
        m2.write(r['g_match_side'] + 0x2C, b'\x01')
        m2.write(r['g_judge_tick'], b'\x01')
        m2.call(n['robo1_frame'], self.C)
        st = m2.read(n['S'], STATE + 6)
        self.assertEqual(st[NEW['reflected']], 0)
        self.assertEqual(struct.unpack_from('<i', st, 0x680)[0], 1)
        self.assertEqual(st[NEW['R']], 0, 'resolved: disarmed')
        self.assertNotEqual(before, st[0x200:0x200 + 0x4C * 8], 'the flight went on')

    def test_reflect_scan_finds_one_attack_state_test(self):
        """tools/port_reflect_check.scan on the compiled body (as test_port_reflect does for every port): exactly
        one attack_state load, compared with 2, and judge-tick reads."""
        import port_reflect_check as P
        for base in ro.BASES:
            body = bytearray(0x8000)
            for off, code in ro.compile_side(base).items():
                body[off:off + len(code)] = code
            compared, loads, tick = P.scan(bytes(body))
            self.assertEqual((len(compared), len(loads)), (1, 1))
            self.assertGreater(tick, 0)
            self.assertTrue(P.reflects(bytes(body)))

    def test_state_layout_is_bag1s(self):
        src = (ro.SOURCE_DIR / 'robo1_attack.c').read_text(encoding='utf-8')
        for field, address in (('ring', 0x801DCB44), ('cyl', 0x801DCDA4), ('spark', 0x801DCF64),
                               ('active', 0x801DCFA4), ('phase', 0x801DCFAB), ('voice', 0x801DCFBC),
                               ('result', 0x801DCFC4), ('pad_cb', 0x801DCFCB)):
            self.assertIn(f'__builtin_offsetof(RoboState, {field}) == 0x{address:08X} - 0x801DC944', src)
        self.assertEqual(ro.BAG1_STATE, (0x801DC944, 0x801DCFCC))
        self.assertEqual(ro.USA_BODY + ro.USA_BSS, 0x801DCFCB - BAG1_BASE, 'the pair byte 801DCFCA is the last')

    def test_stage11_hook_reads_his_stage(self):
        """robo1_bag1_stage11: nonzero exactly when g_stage_id is his stage (25); BAG1 compares *(800979D4) with 11
        at its five stage-11 sites (spark size, cylinder and spark targets, spark heights)."""
        try:
            m1, m2 = self.machines()
        except ImportError:
            self.skipTest('unicorn not installed')
        r, n = m2.r, m2.names
        for sid, want in ((25, 1), (11, 0), (24, 0), (0, 0)):
            m2.write(r['g_stage_id'], struct.pack('<h', sid))
            m2.call(n['robo1_bag1_stage11'])
            self.assertEqual(m2.reg('v0'), want, sid)
        sites = [a for a in range(0x801DA9A4, ro.BAG1_STATE[0] - 8, 4)
                 if word_at(self.us_body, a) == 0x8C4279D4 or word_at(self.us_body, a) == 0x8C6379D4
                 or word_at(self.us_body, a) == 0x8C4879D4]
        self.assertEqual(len(sites), 8)                   # attack, phase 2, phase 3 and the five spark cases


if __name__ == '__main__':
    unittest.main()
