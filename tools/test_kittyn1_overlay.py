"""Kitty-N (1G)'s overlay C (decomp/kittyn1/overlay/): placement on both of BAG2 Kitty-N's layouts, dead range,
MIPS-I hazards, resident references, the BAG1 facts it reproduces, and differential runs of BAG1's own code against
the compiled C in unicorn (node map, hand codes and face frames, blink, the boomerang's whole flight).

NEW CE test (2026-11-13). Run from tools/:  python -m unittest test_kittyn1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (and BAG1_JPN for the region checks), the PSn00bSDK
GCC and unicorn (the differential runs skip without it).
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import kittyn1_overlay as ko  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402
from test_hiro1_overlay import block_lui_addresses, calls, fn_words, j  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_US_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_JP_EXE = ROOT / 'extracted/BAG1_JPN/SLPS_012.32'
BAG1_US_P1 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KITYA1.DFS'
BAG1_US_P2 = ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KITYB1.DFS'
BAG1_US_C2 = ROOT / 'extracted/BAG1_USA/PLAYER3E/P_KITYA3.DFS'
BAG1_US_MODEL = ROOT / 'extracted/BAG1_USA/PLAYER2/P_KITYA2.DFS'
BAG1_US_MODEL2 = ROOT / 'extracted/BAG1_USA/PLAYER4/P_KITYA4.DFS'
BAG1_JP_MODEL = ROOT / 'extracted/BAG1_JPN/PLAYER2/P_KITYA2.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
KITTY = 7                                 # BAG1 id and BAG2 template id
ALLOWLIST = {
    'CompMatrix': (0x8004572C, None), 'SetSemiTrans': (0x8004AD9C, None), 'Rand': (0x8004B5DC, None),
    'RotTransPers': (0x800460AC, None), 'MoveImage': (0x800482F4, None), 'VectorNormal': (0x8004540C, None),
    'ratan2': (0x8004765C, None), 'TransposeMatrix': (0x800462FC, None), 'ApplyMatrixSV': (0x80045D7C, None),
    'RotMatrix': (0x800465CC, None), 'SquareRoot0': (0x800452DC, None), 'rcos': (0x8004509C, None),
    'rsin': (0x80044FCC, None), 'SetPolyG3': (0x8004AE0C, None), 'GetTPage': (0x8004ACFC, None),
    'SetDrawTPage': (0x8004AF6C, None), 'PropMatrices': (0x80013430, None), 'PropDraw': (0x80029D84, None),
    'Copy32Bytes': (0x8001F0C8, None), 'SetColorMat': (0x80045FAC, None), 'SetBackColor': (0x8004603C, None),
    'Pose_BlendMatrix': (0x80012140, None), 'LoadAverage12': (0x800479DC, None),
    'g_frame_step': (0x8006EE8C, 4), 'g_paused': (0x8005E7C4, 1), 'g_screen_mat': (0x8005E4D0, 0x20),
    'g_ot': (0x8006EE88, 4), 'g_prim_next': (0x80052E10, 4), 'g_sin': (0x8004F800, 0x2800),
    'g_actor': (0x80060E30, 16), 'g_prop': (0x80060E20, 16), 'g_pose_actor': (0x80060E24, 4),
    'g_light': (0x80060CB8, 4), 'g_tex_slots': (0x800548CC, 0x100),
    'g_match_side': (0x8005FC18, 0x64), 'g_judge_tick': (0x8005FBC8, 1),  # NEW CE reflect
}
BAG1_BASE = ko.USA_BASES[0]


def word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in (struct.unpack_from('<II', b, 8 + 8 * i) for i in range(n))]


def dbi_of(path):
    return next(c for c in kids(path.read_bytes()) if c[:4] == b'DBI_')


def body_of(path):
    d = dbi_of(path)
    return d[12:12 + struct.unpack_from('<I', d, 4)[0]]


def mask(w):
    op = w >> 26
    if op in (2, 3):
        return op << 26
    if op in (15, 9, 13, 35, 43, 33, 37, 41, 32, 36, 40):
        return w & 0xFFFF0000
    return w


# ---- a small R3000 machine (unicorn) with stubbed executable functions -------------------------------------------
class Machine:
    """kseg0 runs on 2 MB of physical memory; `stubs` maps a function address to a Python callable(machine) whose
    return value (if not None) goes to v0; the stub returns to ra."""
    RET = 0x80000100

    def __init__(self, exe):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        from unicorn import mips_const as M
        self.M = M
        self.mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.mu.mem_map(0, 0x200000)
        self.mu.mem_write(0x10000, exe[0x800:])
        self.stubs = {}
        self.log = []
        self.mu.hook_add(UC_HOOK_CODE, self._hook)

    def _hook(self, uc, at, size, data):
        stub = self.stubs.get(at)
        if stub is not None:
            v = stub(self)
            if v is not None:
                uc.reg_write(self.M.UC_MIPS_REG_V0, v & 0xFFFFFFFF)
            uc.reg_write(self.M.UC_MIPS_REG_PC, uc.reg_read(self.M.UC_MIPS_REG_RA))

    def reg(self, n):
        return self.mu.reg_read(getattr(self.M, f'UC_MIPS_REG_{n.upper()}'))

    def write(self, a, b):
        self.mu.mem_write(a & 0x1FFFFFFF, bytes(b))

    def read(self, a, n):
        return bytes(self.mu.mem_read(a & 0x1FFFFFFF, n))

    def w32(self, a, v):
        self.write(a, struct.pack('<I', v & 0xFFFFFFFF))

    def r32(self, a):
        return struct.unpack('<I', self.read(a, 4))[0]

    def s32(self, a):
        return struct.unpack('<i', self.read(a, 4))[0]

    def call(self, entry, *args, count=400000):
        for name, v in zip(('a0', 'a1', 'a2', 'a3'), args):
            self.mu.reg_write(getattr(self.M, f'UC_MIPS_REG_{name.upper()}'), v & 0xFFFFFFFF)
        self.mu.reg_write(self.M.UC_MIPS_REG_SP, 0x801F0000)
        self.mu.reg_write(self.M.UC_MIPS_REG_RA, self.RET)
        self.mu.emu_start(entry, self.RET, count=count)
        if self.mu.reg_read(self.M.UC_MIPS_REG_PC) != self.RET:
            raise AssertionError(f'{entry:08X} did not return')


def rect_stub(log):
    def stub(m):
        x, y, w, h = struct.unpack('<4h', m.read(m.reg('a0'), 8))
        log.append(((x, y, w, h), m.reg('a1') & 0xFFFF, m.reg('a2') & 0xFFFF))
        return 0
    return stub


def isqrt(m):
    v = m.reg('a0')
    v = v - (1 << 32) if v >= 1 << 31 else v
    return int(max(v, 0) ** 0.5)


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_US_EXE, BAG2_BIN, BAG1_US_P1)),
                     'extracted discs not present')
class KittyN1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: ko.retail_dbi(row) for row, base in zip(ko.TEX_ROWS, ko.BASES)}
        cls.alt = {base: ko.retail_dbi(row) for row, base in zip(ko.ALT_TEX_ROWS, ko.BASES)}
        cls.links = {base: ko.link_side(base) for base in ko.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.us = BAG1_US_EXE.read_bytes()
        cls.us_body = body_of(BAG1_US_P1)
        cls.resident = ko.resident()

    def blocks(self, base):
        return self.links[base][0]

    def names(self, base):
        return self.links[base][1]

    def body(self, base):
        return self.dbi[base][12:12 + ko.BODY_SIZES[base]]

    def image(self, base):
        img = bytearray(self.body(base))
        for off, code in ko.compile_side(base).items():
            img[off:off + len(code)] = code
        return bytes(img)

    # ---- placement -------------------------------------------------------------------------
    def test_routines_at_kitty_entry_points_and_rooms(self):
        for base in ko.BASES:
            blocks = self.blocks(base)
            spec = ko.routines(base)
            self.assertEqual(set(blocks), set(spec) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in spec:
                        self.assertEqual((off, room), spec[name][:2])
                        self.assertEqual(self.names(base)[name], base + off, 'entry not at the block start')
            self.assertEqual(blocks['effect'][:2], (ko.effect(base)[0], ko.effect(base)[1] - ko.effect(base)[0]))
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            for a, b in spans:
                self.assertTrue(any(lo <= a and b <= hi for lo, hi in ko.dead(base)))

    def test_entries_are_the_exe_table_entries(self):
        """Her slot copies BAG2 Kitty-N's rows (template 7): the routines sit where the exe tables point, on each
        side's own layout (P1 = P2 + 0x838)."""
        for name, (address, dims, axis) in tp.EXE_TABLES.items():
            if axis != 1:
                continue
            role = name[len('CharOverlay_'):]
            for side, base in enumerate(ko.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims[1] + KITTY))
                with self.subTest(table=name, side=side):
                    self.assertEqual(value - base, ko.entries(base)[role])
                    self.assertEqual(value, self.names(base)[ko.ROLES[role]])
        self.assertEqual(set(ko.TABLE_ROLES) | {'Pose'}, set(ko.ROLES))

    def test_pose_branch_calls_the_pose_entry(self):
        """BAG2 8002C0EC: id 7 -> 8002C20C stores the dancer at 80060E24 and calls the overlay (P1 8002C248, P2
        8002C280) with the pose's arguments; those are the only direct exe calls for id 7."""
        self.assertEqual({s for s, g in tp.EXE_DIRECT_CALLS.items() if g == KITTY}, set(ko.DIRECT_SITES))
        for site, base in ko.DIRECT_SITES.items():
            w = tp.word(self.exe, site)
            self.assertEqual(w >> 26, 3)
            target = 0x80000000 | (w & 0x3FFFFFF) << 2
            self.assertEqual(target - base, ko.entries(base)['Pose'])
            self.assertEqual(target, self.names(base)['kittyn1_pose'])
        self.assertEqual(tp.word(self.exe, 0x8002C114), 0x24020007)          # li v0, 7
        self.assertEqual(tp.word(self.exe, 0x8002C118) >> 16, 0x1062)        # beq v1, v0 -> 8002C20C
        self.assertEqual(tp.word(self.exe, 0x8002C20C), 0xAC520E24)          # sw s2, 0xE24(v0): the dancer
        self.assertEqual(ko.GLOBALS['g_pose_actor'][0], 0x80060E24)

    def test_bag1_calls_her_pose_directly(self):
        """BAG1 80031040: id 7 -> 800311DC stores the dancer at 80069384 and calls 801DB2FC (P2 801DEB18) instead
        of the generic pose; the per-side jal sites."""
        for site, target in ko.BAG1_DIRECT.items():
            self.assertEqual(word(self.us, site), 0x0C000000 | (target >> 2) & 0x3FFFFFF)
        self.assertEqual(word(self.us, 0x800310BC), 0x24020007)
        self.assertEqual(word(self.us, 0x800311DC), 0xAC539384)            # sw s3, 0x9384(v0): the dancer
        p2 = body_of(BAG1_US_P2)
        self.assertEqual(ko.BAG1_DIRECT[0x80031230] - ko.USA_BASES[1], ko.BAG1_ROUTINES['pose'] - ko.USA_BASES[0])
        self.assertEqual(len(p2), ko.USA_BODY)

    def test_wrappers_are_tail_calls(self):
        for base in ko.BASES:
            names = self.names(base)
            for routine, target in (('kittyn1_attack', 'kittyn1_effect_attack'),
                                    ('kittyn1_frame', 'kittyn1_effect_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', j(names[target]), 0), f'{routine} is not `j {target}; nop`')
            self.assertEqual(self.blocks(base)['kittyn1_handler_a'][2], struct.pack('<II', 0x03E00008, 0))
            init, text = self.blocks(base)['kittyn1_init'][2:4]
            target = (names['kittyn1_effect_reset'] >> 2) & 0x3FFFFFF
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} &
                            set(struct.unpack('<%dI' % (text // 4), init[:text])), 'init does not reset the effect')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in ko.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    def test_handler_a_room_is_retail_jr_ra(self):
        """BAG2 Kitty-N's HandlerA is a `jr ra; nop` with 8 bytes up to HandlerB; it stays one."""
        for base in ko.BASES:
            off = ko.entries(base)['HandlerA']
            self.assertEqual(self.body(base)[off:off + 8], struct.pack('<II', 0x03E00008, 0))
            self.assertEqual(ko.entries(base)['HandlerB'] - off, 8)

    # ---- dead range ------------------------------------------------------------------------
    def test_dead_range_in_kitty_overlay(self):
        for base in ko.BASES:
            counts = ko.audit_dead_range(self.body(base), base)
            self.assertGreater(counts['inside'], 0)

    def test_sides_differ_only_by_p1_blocks(self):
        """The two sides are one compile apart from P1's own blocks: the entry shift 0x838 is the same for every
        entry, and the command data starts at P2 +0x32F4 / P1 +0x56F4."""
        e1, e2 = ko.entries(ko.P1), ko.entries(ko.P2)
        self.assertEqual({r: e1[r] - e2[r] for r in e1}, {r: 0x838 for r in e1})
        self.assertEqual(ko.BODY_SIZES[ko.P1] - ko.CODE_END[ko.P1], ko.BODY_SIZES[ko.P2] - ko.CODE_END[ko.P2])

    def test_costume2_rows_hold_the_same_overlay(self):
        for base in ko.BASES:
            self.assertEqual(self.alt[base], self.dbi[base])

    def test_audit_rejects_a_live_reference(self):
        base = ko.P2
        live = ko.CODE_END[base] + 0x10
        for at, value in ((live, j(base + 0x200, 3)), (live, base + ko.BODY_SIZES[base] + 0x10),
                          (live, base + 0x2000), (0x0, base + 0x1000)):
            body = bytearray(self.body(base))
            struct.pack_into('<I', body, at, value)
            with self.subTest(at=hex(at), value=f'{value:08X}'), self.assertRaises(ValueError):
                ko.audit_dead_range(bytes(body), base)
        changed = bytearray(self.body(base))
        changed[0x300] ^= 1
        with self.assertRaises(ValueError):
            ko.audit_dead_range(bytes(changed), base)

    def test_command_tables_point_into_the_kept_lists(self):
        """CommandTableShort/Long rows for id 7 point at her command data, outside DEAD on both sides."""
        for name in ('CommandTableShort', 'CommandTableLong'):
            address, dims, axis = tp.EXE_TABLES[name]
            row = dims[1] * dims[2]
            seen = 0
            for k in range(row):
                value = tp.word(self.exe, address + 4 * (KITTY * row + k))
                if not value:
                    continue
                base = ko.P2 if value >= ko.P2 else ko.P1
                seen += 1
                with self.subTest(table=name, value=f'{value:08X}'):
                    self.assertTrue(ko.CODE_END[base] <= value - base < ko.BODY_SIZES[base])
            self.assertGreater(seen, 0)

    def test_template_command_lists_repack(self):
        """bag1_commands reads and repacks BAG2 Kitty-N's lists in place, outside DEAD, on both layouts."""
        import bag1_commands
        for side, base in enumerate(ko.BASES):
            body = self.body(base)
            lists = bag1_commands.read_lists(body, base, KITTY, side)
            self.assertEqual({k: len(v) for k, v in lists.items()}, {0: 74, 1: 74, 2: 74})
            new, allowed = bag1_commands.repack(body, base, KITTY, side, lists)
            self.assertEqual(bag1_commands.read_lists(new, base, KITTY, side), lists)
            self.assertEqual(ko.dead_bytes(new, base), ko.dead_bytes(body, base))
            self.assertTrue(all(a >= ko.CODE_END[base] for a, b in allowed), allowed)

    def test_exe_reads_into_the_window_are_capoeira_only(self):
        """Absolute exe data accesses into either side's dead range: none (Capoeira's +0x3EA7/+0x3EA8 reads, id 10
        only, land in P1's dead code, which only her own overlay copy holds, and past P2's code)."""
        hits = tp.lui_addresses(self.exe[0x800:], 0x80010000)
        for base in ko.BASES:
            mine = [(a, t - base) for a, t in hits if base <= t < base + ko.WINDOW]
            self.assertTrue(all(0x80028E68 <= a < 0x80028F40 and t in shorty1_reads() for a, t in mine),
                            [(hex(a), hex(t)) for a, t in mine])

    # ---- install ---------------------------------------------------------------------------
    def test_install(self):
        for base in ko.BASES:
            dbi = self.dbi[base]
            new = ko.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:12], dbi[:12], 'header (size, bss) unchanged')
            covered = [(o, o + len(c)) for o, c in ko.compile_side(base).items()]
            self.assertEqual(covered, list(ko.dead(base)))
            for i in range(ko.BODY_SIZES[base]):
                if not any(a <= i < b for a, b in covered) and new[12 + i] != dbi[12 + i]:
                    self.fail(f'+{i:#x} changed outside the dead ranges')
            self.assertEqual(new[12:16], dbi[12:16], 'leading word kept')
        with self.assertRaises(ValueError):
            ko.install(self.dbi[ko.P1], ko.P2)          # the sides are not interchangeable
        changed = bytearray(self.dbi[ko.P1])
        changed[12 + 0x100] ^= 1
        with self.assertRaises(ValueError):
            ko.install(bytes(changed), ko.P1)

    # ---- code and resident references ------------------------------------------------------
    def test_no_load_delay_or_hilo_hazards(self):
        for base in ko.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(tp.load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(tp.hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in ko.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in ko.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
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
        tools = ko.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in ko.SOURCES:
            out = subprocess.run([nm, '-u', str(ko.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'kittyn1_effect_attack', 'kittyn1_effect_frame', 'kittyn1_effect_reset', 'kittyn1_face',
               'kittyn1_hand', 'kittyn1_set_hand'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in ko.BASES:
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
        """Every BAG2 function the C calls that has a BAG1 twin: byte-identical, or masked-identical (internal calls
        and table addresses), or one of the runtime-tested Hamm / Burger Dog / Kelly (1G) mappings."""
        tested = {'PropMatrices', 'PropDraw', 'Copy32Bytes', 'Pose_BlendMatrix', 'LoadAverage12', 'MoveImage',
                  'Rand'}
        for name, (b2, us, _) in ko.FUNCTIONS.items():
            if us is None or name in tested:
                continue
            with self.subTest(function=name):
                a, b = fn_words(self.exe, b2), fn_words(self.us, us)
                self.assertEqual([mask(w) for w in a], [mask(w) for w in b])
        for name in ('SetPolyG3', 'GetTPage', 'SetDrawTPage', 'ApplyMatrixSV', 'RotTransPers', 'CompMatrix',
                     'TransposeMatrix'):
            b2, us, _ = ko.FUNCTIONS[name]
            self.assertEqual(fn_words(self.exe, b2), fn_words(self.us, us), name)

    def test_bag1_overlay_calls_exactly_these_functions(self):
        """The USA overlay's exe calls are the BAG1 twins mapped here (and BAG1's matrix copy 8001E0A8, written as
        a word copy in the C)."""
        code = ko.BAG1_ROUTINES['ortho_y'] - BAG1_BASE        # the code starts after the 1/sqrt and jump tables
        got = set(calls(self.us_body[code:], BAG1_BASE + code))
        twins = {us for name, (b2, us, _) in ko.FUNCTIONS.items() if us}
        self.assertEqual(got, (twins - {0x80045FAC, 0x8004603C}) | {0x8001E0A8})
        self.assertNotIn(0x800350E4, got, 'her overlay plays no sound (Sfx_Play)')

    def test_bag1_globals(self):
        """Every resident data address the USA overlay reaches is a mapped global or inside a mapped table."""
        hits = tp.lui_addresses(self.us_body, BAG1_BASE)
        exe = {a for s, a in hits if 0x80010000 <= a < 0x80100000}
        twins = {g[2] for g in ko.GLOBALS.values() if g[2]} | {0x80069388}   # P2's prop pointer
        spans = [(0x80051B74, 0x80051B74 + 0x2800), (0x80057E54, 0x80057E54 + 0x70), (0x80069390, 0x800693A0)]
        for a in sorted(exe):
            with self.subTest(address=f'{a:08X}'):
                self.assertTrue(a in twins or any(lo <= a < hi for lo, hi in spans))

    # ---- BAG1 facts ------------------------------------------------------------------------
    def test_bag1_tables_reach_the_routines_ported(self):
        for role, table in ko.BAG1_TABLES.items():
            self.assertEqual(word(self.us, table + 4 * KITTY), ko.BAG1_ROUTINES[role], role)
            self.assertEqual(word(self.us, table + 4 * (14 + KITTY)) - ko.USA_BASES[1],
                             ko.BAG1_ROUTINES[role] - ko.USA_BASES[0], role)

    def test_bag1_static_call_table(self):
        for table, targets in ko.BAG1_STATIC_TABLES.items():
            self.assertEqual(struct.unpack_from('<2I', self.us_body, table - BAG1_BASE), targets)
        self.assertEqual(targets, (ko.BAG1_ROUTINES['update'], ko.BAG1_ROUTINES['draw']))
        # the hand handler's jump table: 107 entries, 7..100 to the shared exit 801DBA68
        t = struct.unpack_from('<107I', self.us_body, ko.BAG1_ROUTINES['hand_table'] - BAG1_BASE)
        self.assertEqual(set(t[7:101]), {0x801DBA68})
        self.assertEqual(t[0], 0x801DB994)

    def test_regions_and_costumes_share_the_overlay(self):
        """Costume 2 (P_KITYA3) holds the same DBI_; P2 differs only in its base and the prop pointer it reads."""
        self.assertEqual(dbi_of(BAG1_US_C2), dbi_of(BAG1_US_P1))
        self.assertEqual(len(self.us_body), ko.USA_BODY)
        self.assertEqual(struct.unpack_from('<I', dbi_of(BAG1_US_P1), 8)[0], ko.USA_BSS)
        p2 = body_of(BAG1_US_P2)
        self.assertEqual(word_at(self.us_body, 0x801DC06C) & 0xFFFF, 0x9380)
        self.assertEqual(word_at(p2, 0x801DC06C) & 0xFFFF, 0x9388)

    def test_data_constants_are_bag1s(self):
        b = self.us_body
        at = lambda a, fmt: struct.unpack_from(fmt, b, a - BAG1_BASE)
        self.assertEqual(at(0x801DAAA8, '<4i'), (0x600, 0x600, 0x600, 0))
        self.assertEqual(at(0x801DAAB8, '<10h3i'), (0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0))
        self.assertEqual(at(0x801DC744, '<4h'), (0x400, 0x200, 0, 0))
        src = (ko.SOURCE_DIR / 'kittyn1_attack.c').read_text(encoding='utf-8')
        for text in ('prop_scale = {0x600, 0x600, 0x600, 0}', 'glow_offset = {0x400, 0x200, 0, 0}',
                     'S.glow_size = 30000;', 'S.glow_rgb[0] = 0xFF;', 'S.glow_rgb[1] = 0xA0;', 'b->rot.vx = 0xE80;'):
            self.assertIn(text, src)
        # the immediates of the throw (801DBB60 li 0xE80; 801DBC40 li 30000; 801DBC4C/58 li 0xFF / 0xA0)
        self.assertEqual(word_at(b, 0x801DBB60), 0x24020E80)
        self.assertEqual(word_at(b, 0x801DBC40), 0x24027530)
        self.assertEqual(word_at(b, 0x801DBC4C), 0x240300FF)
        self.assertEqual(word_at(b, 0x801DBC58), 0x240300A0)
        # the 1/sqrt table is Kelly (1G)'s (kelly1_hair.c), and the C's copy is BAG1's
        self.assertEqual(b[4:0x184], body_of(ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KERYA1.DFS')[4:0x184])
        self.assertEqual(b[4:0x184], self.body(ko.P2)[4:0x184], 'BAG2 Kitty-N P2 801D3B68 holds the same table')
        table = struct.unpack_from('<192h', b, 4)
        hair = (ko.SOURCE_DIR / 'kittyn1_hair.c').read_text(encoding='utf-8')
        body = hair[hair.index('rsqrt_table[192] = {'):]
        body = body[body.index('{') + 1:body.index('};')]
        self.assertEqual(tuple(int(x, 16) for x in body.replace('\n', ' ').split(',') if x.strip()), table)

    def test_normalize_uses_unshifted_gte_commands(self):
        """BAG1 801DABE8 squares with SQR(0) and scales with GPF0 (sf = 0); 801DAAD8 uses OP(sf=1) (pitfall (a))."""
        self.assertEqual(word_at(self.us_body, 0x801DABF4), 0x4AA00428)
        self.assertEqual(word_at(self.us_body, 0x801DAC7C), 0x4B90003D)
        self.assertEqual(word_at(self.us_body, 0x801DAB20), 0x4B78000C)          # OP, sf = 1
        src = (ko.SOURCE_DIR / 'kittyn1_hair.c').read_text(encoding='utf-8')
        self.assertIn('sum = x * x + y * y + z * z;', src)
        self.assertIn('v[0] = (x * f) >> shift;', src)

    def test_hair_segment_constants(self):
        """801DADCC: segment k is node 5 + k (0x514 = 0x14 + 5 * 0x100) under 4 + k (0x414); divisor 3k + 4; drift
        shift 17; +32 aim; flat case x2 / x6; visits 5..10 (801DB1E8..801DB264); tip -6281 >> 19, floor 0."""
        w = lambda a: word_at(self.us_body, a)
        self.assertEqual(w(0x801DADE4), 0x24430514)
        self.assertEqual(w(0x801DADF8), 0x24420414)
        self.assertEqual(w(0x801DAFF0), 0x24840004)            # a0 = 3k (+4)
        self.assertEqual(w(0x801DAF3C), 0x00041443)            # sra v0, a0, 17
        self.assertEqual(w(0x801DAF58), 0x24020020)            # li v0, 32
        self.assertEqual([w(0x801DB1E8), w(0x801DB250)], [0x24020005, 0x2402000A])
        self.assertEqual(w(0x801DACFC), 0x000314C3)            # sra v0, v1, 19
        self.assertEqual(w(0x801DADC0), 0xACA00004)            # sw zero, 4(a1): the floor
        self.assertEqual(list(ko.HAIR_VISITS), [5, 6, 7, 8, 9, 10])

    def test_bag2_kitty_keeps_bag1s_spring(self):
        """BAG2 Kitty-N's own pose/segment (P2 +0x9EC / +0x4BC) call the segment on visits 5..10 with the dancer at
        80060E24, divisor 3k + 4, nodes 5 + k / 4 + k at stride 0xB0 (0x370 / 0x2C0), first-frame flag +3."""
        body = self.body(ko.P2)
        at = lambda off: struct.unpack_from('<I', body, off)[0]
        self.assertEqual(at(0x4BC + 0x24), 0x24430370)        # addiu v1, v0, 0x370
        self.assertEqual(at(0x4BC + 0x4C), 0x244202C0)        # addiu v0, v0, 0x2C0
        self.assertEqual(at(0x4BC + 0x60), 0x90820003)        # lbu v0, 3(a0)
        self.assertEqual(at(0x4BC + 0x1F4), 0x26C40004)       # addiu a0, s6, 4 (s6 = 3k)
        sites = [o for o in range(0x7D0, 0x9EC, 4) if at(o) == 0x8C440E24]
        self.assertEqual(len(sites), 6)

    def test_node_map_matches_bag1_by_execution(self):
        """Run BAG1 801DB554 and the compiled kittyn1_node_map: same track map and hand nodes; feet 14, 12 as BAG2
        Kitty-N's own map."""
        try:
            m1, m2 = Machine(self.us), Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        C = 0x80100000
        m1.write(BAG1_BASE, self.us_body)
        m1.write(C + 0x36B4, b'\xff' * 0x40)
        m1.call(ko.BAG1_ROUTINES['node_map'], C)
        bag1 = m1.read(C, 0x3700)
        m2.write(ko.P2, self.image(ko.P2))
        m2.write(C + 0x7CC, b'\xff' * 0x42)
        for k, at in enumerate((0x824, 0x828, 0x82C)):
            m2.w32(C + at, 0x80140000 + k * 0x1000)
        m2.call(self.names(ko.P2)['kittyn1_node_map'], C)
        bag2 = m2.read(C, 0x900)
        self.assertEqual(bag2[0x7CC:0x7CC + 30], bag1[0x36B4:0x36B4 + 30])
        self.assertEqual(bag2[0x7EA:0x7EA + 30], bag1[0x36D2:0x36D2 + 30])
        self.assertEqual(bag1[0x36F2:0x36F4], bytes((19, 15)))
        self.assertEqual(bag2[0x80A:0x80E], bytes((19, 15, 14, 12)))
        maps = json.loads((ROOT / 'notes/frida_port_research/overlays/bag1_maps.json').read_text())['KITY']
        self.assertEqual(list(bag1[0x36B4:0x36B4 + 30]), maps['0']['roots12'])
        self.assertEqual(list(bag1[0x36D2:0x36D2 + 30]), maps['0']['root3'])
        # BAG2 Kitty-N's own map writes the same bytes
        m3 = Machine(self.exe)
        m3.write(ko.P2, self.body(ko.P2))
        m3.write(C + 0x7CC, b'\xff' * 0x42)
        m3.call(ko.P2 + ko.entries(ko.P2)['Init'], C)
        self.assertEqual(m3.read(C + 0x7CC, 0x42), bag2[0x7CC:0x7CC + 0x42])

    # ---- differential runs: BAG1's own code against the C ---------------------------------
    def bag1_machine(self):
        m = Machine(self.us)
        m.write(BAG1_BASE, self.us_body)
        m.w32(0x800774E8, 1)                                   # frame step
        m.write(0x800674A4, bytes(1))                            # not paused
        m.moves = []
        m.stubs[0x8004D044] = rect_stub(m.moves)              # MoveImage
        m.stubs[0x8004A48C] = isqrt                            # SquareRoot0 (GTE): the same stub on both sides
        m.stubs[ko.BAG1_ROUTINES['draw']] = lambda mm: None   # the draws (GTE, packets): not compared here
        m.stubs[ko.BAG1_ROUTINES['glow']] = lambda mm: None
        m.rand = []
        m.stubs[0x800500FC] = lambda mm: mm.rand.pop(0) if mm.rand else 1
        return m

    def bag2_machine(self, base=None):
        base = base or ko.P2
        m = Machine(self.exe)
        m.write(base, self.image(base))
        r = {k: v[0] for k, v in self.resident.items()}
        m.r = r
        m.names = self.names(base)
        m.moves = []
        m.stubs[r['MoveImage']] = rect_stub(m.moves)
        m.stubs[r['SquareRoot0']] = isqrt
        m.stubs[m.names['boomerang_draw']] = lambda mm: None
        m.stubs[m.names['glow']] = lambda mm: None
        m.rand = []
        m.stubs[r['Rand']] = lambda mm: mm.rand.pop(0) if mm.rand else 1
        m.write(r['g_sin'], self.exe[0x8004F800 - 0x80010000 + 0x800:][:0x2800])
        m.w32(r['g_frame_step'], 1)
        m.write(r['g_paused'], b'\0')
        m.write(r['g_judge_tick'], b'\0')
        return m

    # BAG1 dancer: nodes inline at +0x14, stride 0x100 (world t at node +0x40); BAG2: *(+0x28), stride 0xB0.
    C, OPP, NODES, OPP_NODES = 0x80100000, 0x80108000, 0x80110000, 0x80118000
    REC0, REC1 = (0x0140, 0x0100), (0x0380, 0x0040)

    def setup_bag1(self, m, hand_xyz, opp_xyz):
        m.write(self.C, bytes(0x4400))
        m.write(self.OPP, bytes(0x4400))
        m.write(self.C + 3, b'\0')                             # side 0
        m.write(self.OPP + 3, b'\1')
        m.w32(0x80069390, self.C)
        m.w32(0x80069398, self.OPP)
        m.write(self.OPP + 0x36F3, b'\x0f')
        self.bag1_node_t(m, self.OPP, 15, opp_xyz)
        self.bag1_node_t(m, self.C, 25, hand_xyz)
        rec = 0x80180000
        m.w32(0x80057E54 + 0x1C, rec)
        m.write(rec + 0x28, struct.pack('<2h', *self.REC0))
        m.write(rec + 0x58, struct.pack('<2h', *self.REC1))

    def bag1_node_t(self, m, c, n, xyz):
        m.write(c + 0x14 + n * 0x100 + 0x40, struct.pack('<3i', *xyz))

    def setup_bag2(self, m, hand_xyz, opp_xyz):
        r = m.r
        for c, nodes, side in ((self.C, self.NODES, 0), (self.OPP, self.OPP_NODES, 1)):
            m.write(c, bytes(0x1600))
            m.write(nodes, bytes(0x2100))
            m.w32(c + 0x28, nodes)
            m.write(c + 5, bytes((side,)))
            m.write(c + 0x14C4, struct.pack('<10h3i', 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0))
            m.w32(c + 0x1514, 121)
        m.w32(r['g_actor'], self.C)
        m.w32(r['g_actor'] + 8, self.OPP)
        m.write(self.OPP + 0x80B, b'\x0f')
        self.bag2_node_t(m, self.OPP_NODES, 15, opp_xyz)
        self.bag2_node_t(m, self.NODES, 25, hand_xyz)
        rec = 0x80180000
        m.w32(r['g_tex_slots'] + 4 * (self.C_ID & 31), rec)
        m.write(rec + 0x28, struct.pack('<2h', *self.REC0))
        m.write(rec + 0x58, struct.pack('<2h', *self.REC1))
        m.write(self.C + 4, bytes((self.C_ID,)))

    C_ID = 25

    def bag2_node_t(self, m, nodes, n, xyz):
        m.write(nodes + n * 0xB0 + 0x40, struct.pack('<3i', *xyz))

    def test_hand_codes_and_faces_match_bag1_by_execution(self):
        """BAG1 801DB65C and kittyn1_hand, code by code: the arm nodes' children, root-3 tracks 14/16, the
        boomerang's hand node and every MoveImage (source rect and destination)."""
        try:
            m1, m2 = self.bag1_machine(), self.bag2_machine()
        except ImportError:
            self.skipTest('unicorn not installed')
        self.setup_bag1(m1, (0, 0, 0), (0, 0, 0))
        self.setup_bag2(m2, (0, 0, 0), (0, 0, 0))
        codes = [0, 1, 2, 3, 4, 5, 6, 7, 50, 100, 101, 102, 103, 102, 104, 105, 106, 106, 101, 107, 1800, 2, 6, 0]
        for code in codes:
            del m1.moves[:], m2.moves[:]
            m1.call(ko.BAG1_ROUTINES['hand'], self.C, code)
            m2.call(self.names(ko.P2)['kittyn1_hand'], self.C, code)
            with self.subTest(code=code):
                for arm in (21, 24):
                    p1 = m1.r32(self.C + 0x14 + arm * 0x100 + 0xE8)
                    p2 = m2.r32(self.NODES + arm * 0xB0 + 0x98)
                    n1 = (p1 - (self.C + 0x14)) // 0x100 if p1 else None
                    n2 = (p2 - self.NODES) // 0xB0 if p2 else None
                    self.assertEqual(n1, n2, f'arm {arm}')
                self.assertEqual(m1.read(self.C + 0x36D2, 30), m2.read(self.C + 0x7EA, 30))
                self.assertEqual(m1.read(0x801DC8E8, 1)[0], m2.read(self.names(ko.P2)['S'] + self.hand_offset(), 1)[0])
                self.assertEqual(m1.moves, m2.moves)
                self.assertEqual(m1.read(0x801DC7D8, 2), m2.read(self.names(ko.P2)['S'] + self.face_offset(), 2))

    def s_layout(self):
        """Offsets of S's fields (kittyn1_attack.c): Boomerang 0x60, glow_size, glow_rgb[3], active, face[2],
        blink_on, blink_t, blink_f, hand, reflected, PortPair."""
        return {'b': 0, 'glow_size': 0x60, 'glow_rgb': 0x64, 'active': 0x67, 'face': 0x68, 'blink_on': 0x6A,
                'blink_t': 0x6B, 'blink_f': 0x6C, 'hand': 0x6D, 'reflected': 0x6E, 'R': 0x6F}

    def hand_offset(self):
        return self.s_layout()['hand']

    def face_offset(self):
        return self.s_layout()['face']

    def test_state_layout_is_the_one_the_tests_read(self):
        src = (ko.SOURCE_DIR / 'kittyn1_attack.c').read_text(encoding='utf-8')
        block = src[src.index('static struct {\n    Boomerang b;'):]
        block = block[:block.index('} S')]
        order = [l.split()[1].rstrip(';').split('[')[0] for l in block.splitlines()[1:] if l.strip()]
        self.assertEqual(order, ['b', 'glow_size', 'glow_rgb', 'active', 'face', 'blink_on', 'blink_t', 'blink_f',
                                 'hand', 'reflected', 'R'])

    def test_blink_matches_bag1_by_execution(self):
        """The frame hook with Rand stubbed: a blink starts on a 0 roll and sends face frames 1, 2, 1, 0 (6 frames
        each) to both places; the same MoveImage calls, frame by frame."""
        try:
            m1, m2 = self.bag1_machine(), self.bag2_machine()
        except ImportError:
            self.skipTest('unicorn not installed')
        self.setup_bag1(m1, (0, 0, 0), (0, 0, 0))
        self.setup_bag2(m2, (0, 0, 0), (0, 0, 0))
        m1.call(ko.BAG1_ROUTINES['init'], self.C)
        m2.call(self.names(ko.P2)['kittyn1_init'], self.C)
        rolls = [1, 1, 0] + [1] * 30 + [0] + [1] * 30
        for frame in range(len(rolls)):
            del m1.moves[:], m2.moves[:]
            m1.rand[:] = [rolls[frame]]
            m2.rand[:] = [rolls[frame]]
            m1.call(ko.BAG1_ROUTINES['frame'], self.C)
            m2.call(self.names(ko.P2)['kittyn1_frame'], self.C)
            with self.subTest(frame=frame):
                self.assertEqual(m1.moves, m2.moves)
        self.assertEqual(m1.read(0x801DC8E4, 3), m2.read(self.names(ko.P2)['S'] + 0x6A, 3))

    def run_flight(self, frames_left, hand_path, opp_xyz, frames):
        m1, m2 = self.bag1_machine(), self.bag2_machine()
        self.setup_bag1(m1, hand_path(0), opp_xyz)
        self.setup_bag2(m2, hand_path(0), opp_xyz)
        m1.call(ko.BAG1_ROUTINES['init'], self.C)
        m2.call(self.names(ko.P2)['kittyn1_init'], self.C)
        m1.call(ko.BAG1_ROUTINES['hand'], self.C, 4)
        m2.call(self.names(ko.P2)['kittyn1_hand'], self.C, 4)
        m1.call(ko.BAG1_ROUTINES['attack'], self.C, 0, frames_left)
        m2.call(self.names(ko.P2)['kittyn1_attack'], self.C, 0, frames_left)
        s2 = self.names(ko.P2)['S']
        out = []
        for f in range(frames + 1):
            a = m1.read(0x801DC8F4, 0x60) + m1.read(0x801DC954, 1)
            b = m2.read(s2, 0x60) + m2.read(s2 + 0x67, 1)
            out.append((f, a, b))
            self.bag1_node_t(m1, self.C, 25, hand_path(f + 1))
            self.bag2_node_t(m2, self.NODES, 25, hand_path(f + 1))
            m1.call(ko.BAG1_ROUTINES['frame'], self.C)
            m2.call(self.names(ko.P2)['kittyn1_frame'], self.C)
        return out

    def test_boomerang_flight_matches_bag1_by_execution(self):
        """BAG1 801DBA84 + 801DBCB0 against the C, frame by frame (draws stubbed, the same SquareRoot0): the whole
        record 801DC8F4..801DC954 (position, centre, rotation, progress, angles, radius, height, speed, start,
        target) and the active flag, over the outward half circle, the homing return with her hand moving, and the
        end; for targets above, below and level, and two flight lengths."""
        try:
            import unicorn  # noqa: F401
        except ImportError:
            self.skipTest('unicorn not installed')
        cases = [
            (32, lambda f: (-600, 900, 0), (600, 1100, 40)),
            (45, lambda f: (-500 + 3 * f, 1000 - f, 20 + f), (700, 800, -60)),
            (20, lambda f: (300, 950, 100), (-650, 950, -100)),
        ]
        for frames_left, path, opp in cases:
            out = self.run_flight(frames_left, path, opp, 2 * frames_left + 3)
            for f, a, b in out:
                with self.subTest(case=(frames_left, opp), frame=f):
                    self.assertEqual(a.hex(), b.hex())
            self.assertEqual(out[-1][1][-1], 0, 'BAG1: gone after the return')
            self.assertEqual(out[-1][2][-1], 0, 'C: gone after the return')
            self.assertEqual(out[1][1][-1], 1)

    def test_reflect_turns_the_boomerang_at_the_attacker(self):
        """NEW CE (port_reflect.h): a counter on the judgement frame turns it from where it is towards her +0x80B
        node, arriving after the native wait + flight (timer_0x24 / 5 * 4), where it is gone; a hit or a dodge
        leaves BAG1's flight alone."""
        try:
            m = self.bag2_machine()
        except ImportError:
            self.skipTest('unicorn not installed')
        r = m.r
        self.setup_bag2(m, (-600, 900, 0), (600, 1100, 0))
        m.write(self.C + 0x80B, b'\x0f')
        self.bag2_node_t(m, self.NODES, 15, (-620, 1000, 0))
        names = self.names(ko.P2)
        m.call(names['kittyn1_init'], self.C)
        m.call(names['kittyn1_hand'], self.C, 4)
        m.call(names['kittyn1_attack'], self.C, 0, 30)
        s = names['S']
        for _ in range(28):
            m.call(names['kittyn1_frame'], self.C)
        m.write(r['g_match_side'] + 0x24, struct.pack('<h', 100))           # timer_0x24: one bar of 100 frames
        m.write(r['g_match_side'] + 0x2C, b'\x02')                          # her attack_state: countered
        m.write(r['g_judge_tick'], b'\x01')
        before = struct.unpack_from('<3i', m.read(s, 12))
        m.call(names['kittyn1_frame'], self.C)
        m.write(r['g_judge_tick'], b'\0')
        rec = m.read(s, 0x70)
        self.assertEqual(rec[0x6E], 1, 'reflected')
        start = struct.unpack_from('<3i', rec, 0x40)
        target = struct.unpack_from('<3i', rec, 0x50)
        self.assertEqual(start, before)
        self.assertEqual(target, (-620, 1000, 0))
        self.assertEqual(struct.unpack_from('<h', rec, 0x36)[0], 0x800 // 80)
        frames = 1
        while m.read(s + 0x67, 1)[0] and frames < 200:
            m.call(names['kittyn1_frame'], self.C)
            frames += 1
        self.assertIn(frames, range(78, 84), 'arrives at the native time (80 frames)')
        last = struct.unpack_from('<3i', m.read(s, 12))
        self.assertLess(abs(last[0] + 620) + abs(last[2]), 40, last)
        # pair: source = the parrier (side 1), target = her (side 0)
        self.assertEqual(m.read(s + 0x6F, 4)[1:3], bytes((1, 0)))

    def test_hair_segment_matches_bag1_by_execution(self):
        """BAG1 801DADCC against the compiled hair_segment, segment by segment over several frames, with the GTE
        routines stubbed by one Python model on both sides (VectorNormal; the orthonormalisation 801DAAD8 /
        ortho_y left as the identity: its C is Kelly (1G)'s, masked-identical in BAG1 and runtime-tested there):
        the lagging tips, node 0's kept matrix, `turn`, and the segment's world matrix after the aim, the drift,
        the flat case, the 3k + 4 parent term and the column copies. First frame, then running and paused."""
        try:
            m1, m2 = Machine(self.us), Machine(self.exe)
        except ImportError:
            self.skipTest('unicorn not installed')
        import random
        rnd = random.Random(7)
        names = self.names(ko.P2)
        r = {k: v[0] for k, v in self.resident.items()}
        m1.write(BAG1_BASE, self.us_body)
        m2.write(ko.P2, self.image(ko.P2))

        def vnorm(m):
            v = struct.unpack('<3i', m.read(m.reg('a0'), 12))
            n = max(1, int(sum(x * x for x in v) ** 0.5))
            m.write(m.reg('a1'), struct.pack('<3i', *(x * 4096 // n for x in v)))
            return 0
        m1.stubs[0x8004A5BC] = vnorm
        m2.stubs[r['VectorNormal']] = vnorm
        m1.stubs[ko.BAG1_ROUTINES['ortho_y']] = lambda m: None
        m2.stubs[names['ortho_y']] = lambda m: None
        C, NODES = self.C, self.NODES
        m1.write(C, bytes(0x4400))
        m2.write(C, bytes(0x1600))
        m2.write(NODES, bytes(0x2100))
        m2.w32(C + 0x28, NODES)
        m2.w32(C + 0x1528, 0)

        def put(n, mat):
            raw = struct.pack('<10h3i', *mat)
            m1.write(C + 0x14 + n * 0x100 + 0x2C, raw)
            m2.write(NODES + n * 0xB0 + 0x2C, raw)

        def rmat():
            return [rnd.randint(-4096, 4096) for _ in range(9)] + [0] + \
                   [rnd.randint(-900, 900), rnd.randint(-200, 1800), rnd.randint(-900, 900)]
        for frame in range(6):
            started = 0 if frame == 0 else 1
            paused = 1 if frame == 4 else 0
            m1.write(C + 1, bytes((started,)))
            m2.write(C + 3, bytes((started,)))
            m1.write(0x800674A4, bytes((paused,)))
            m2.write(r['g_paused'], bytes((paused,)))
            put(0, rmat())
            for k in range(6):
                put(4 + k, rmat())
                put(5 + k, rmat())
                m1.call(ko.BAG1_ROUTINES['hair_segment'], C, k)
                m2.call(names['hair_segment'], C, k)
                with self.subTest(frame=frame, segment=k):
                    self.assertEqual(m1.read(C + 0x14 + (5 + k) * 0x100 + 0x2C, 0x20),
                                     m2.read(NODES + (5 + k) * 0xB0 + 0x2C, 0x20))
                    self.assertEqual(m1.read(0x801DC754, 0x84), m2.read(names['HK'], 0x84))

    # ---- model and clips -------------------------------------------------------------------
    def test_model_ponytail_hands_and_feet(self):
        """BAG1 model (both costumes): 47 nodes; the pose's visit n is node n for n <= 10 and 4 -> 5 -> .. -> 10
        is a chain (the ponytail segments 5 + k under 4 + k); arms 21 / 24 hold hands 22 / 25; feet 14 and 12
        end the leg chains 2 -> 13 -> 14 and 3 -> 11 -> 12; 19 is under 18 (the head)."""
        import build_frida_model as f
        import bag1conv
        import bag2model
        for path in (BAG1_US_MODEL, BAG1_US_MODEL2):
            nodes, _, _ = bag2model.parse_model(bag1conv.convert(f.kids(path.read_bytes())[0]))
            order = []

            def pose(i):
                if i == -1:
                    return
                order.append(i)
                pose(nodes[i]['b'])
                pose(nodes[i]['c'])
            pose(nodes[0]['b'])
            pose(nodes[0]['c'])
            with self.subTest(model=path.name):
                self.assertEqual(len(nodes), 47)
                self.assertEqual([order[v - 1] for v in ko.HAIR_VISITS], list(range(5, 11)))
                self.assertEqual([nodes[i]['c'] for i in range(4, 10)], list(range(5, 11)))
                self.assertEqual((nodes[21]['c'], nodes[24]['c']), (22, 25))
                self.assertEqual((nodes[2]['c'], nodes[13]['c'], nodes[3]['c'], nodes[11]['c']), (13, 14, 11, 12))
                self.assertEqual(nodes[18]['c'], 19)
            prop = f.kids(path.read_bytes())[2]
            pn, _, _ = bag2model.parse_model(bag1conv.convert(prop))
            self.assertEqual((len(prop), len(pn)), (1900, 1), 'one prop object, one node')

    def test_hand_codes_and_attack_events_are_bag1s(self):
        """Her BAG1 clips (both regions, both costumes) send hand codes 1..6 and one attack event, value 0 at clip 63
        frame 76; her sounds are 0x1900..0x1909 (the winner voice 0x1905 is the exe's)."""
        import build_frida_model as f
        for path in (BAG1_US_MODEL, BAG1_US_MODEL2, BAG1_JP_MODEL):
            if not path.exists():
                continue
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
                self.assertEqual(hand, ko.CLIP_HAND_CODES)
                self.assertLessEqual(hand, ko.HAND_CODES)
                self.assertEqual(attack, {ko.ATTACK_CLIP_FRAME: 0})
                self.assertEqual(set(attack.values()), ko.ATTACK_EVENTS)
                self.assertTrue(all(0x1900 <= s < 0x1910 for s in sounds), sorted(map(hex, sounds)))
                self.assertEqual([i for i, c in enumerate(clips) if len(c) > 8 and f.clip_beats(c) == 32],
                                 list(ko.FEVER_CLIPS))

    def test_bag1_per_id_facts(self):
        u8 = lambda d, a: d[a - 0x80010000 + 0x800]
        self.assertEqual(u8(self.us, 0x800558FC + KITTY), ko.BAG1_SCALE)
        self.assertEqual((u8(self.us, 0x80054E78 + 2 * KITTY), u8(self.us, 0x80054E78 + 2 * KITTY + 1)), ko.VICTIM)
        self.assertEqual(struct.unpack_from('<H', self.us, 0x80054E3C + 2 * KITTY - 0x80010000 + 0x800)[0],
                         ko.WINNER_VOICE)
        if BAG1_JP_EXE.exists():
            jp = BAG1_JP_EXE.read_bytes()
            self.assertEqual(u8(jp, 0x800516D8 + KITTY), ko.BAG1_SCALE)
            self.assertEqual((u8(jp, 0x800512EC + 2 * KITTY), u8(jp, 0x800512EC + 2 * KITTY + 1)), ko.VICTIM)
        # BAG2 Kitty-N's own HitReactionClip row is another one: (203, 0)
        self.assertEqual((u8(self.exe, 0x800527D0 + 2 * KITTY), u8(self.exe, 0x800527D0 + 2 * KITTY + 1)), (203, 0))
        self.assertIn('#define BAG1_SCALE       121', (ko.SOURCE_DIR / 'kittyn1_attack.c').read_text())

    def test_prop_pointers_per_side(self):
        """Both loaders store a side's prop object per side: BAG2 80031324 / 80031330 (80060E20 / 80060E28), BAG1
        80039924 / 80039930 (80069380 / 80069388); id 7's retail class loads two (s1 = 2), id 4's one."""
        self.assertEqual(tp.word(self.exe, 0x80031324), 0xAC560E20)
        self.assertEqual(tp.word(self.exe, 0x80031330), 0xAC560E28)
        self.assertEqual(word(self.us, 0x80039924), 0xAC529380)
        self.assertEqual(word(self.us, 0x80039930), 0xAC529388)
        self.assertEqual(tp.word(self.exe, 0x80031158), 0x24020007)

    def test_bag2_kitty_layout(self):
        for base in ko.BASES:
            dbi = self.dbi[base]
            self.assertEqual(struct.unpack_from('<II', dbi, 4), (ko.BODY_SIZES[base], ko.RETAIL_BSS))
        # P2: the last routine (her Setup) ends 0x14 before the command data, then 12 bytes only her code reads
        # (801D6E4C: a halfword 801D4F1C/4F4C use and the table 801D5FB4 reads); P1 has the same 12 bytes
        p1, p2 = self.body(ko.P1), self.body(ko.P2)
        self.assertEqual(struct.unpack_from('<II', p2, ko.CODE_END[ko.P2] - 0x14), (0x03E00008, 0x27BD0020))
        self.assertEqual(p1[ko.CODE_END[ko.P1] - 12:ko.CODE_END[ko.P1]], p2[ko.CODE_END[ko.P2] - 12:ko.CODE_END[ko.P2]])


def word_at(body, address):
    return struct.unpack_from('<I', body, address - BAG1_BASE)[0]


def shorty1_reads():
    """Capoeira's +0x3EA7/+0x3EA8 (tools/shorty1_overlay.CAPOEIRA_READS), the exe's only reads into the windows."""
    import shorty1_overlay
    return set(shorty1_overlay.CAPOEIRA_READS)


if __name__ == '__main__':
    unittest.main()
