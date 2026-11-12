"""Pinky's overlay C (decomp/pinky/overlay/): placement, dead range, MIPS-I hazards, resident references.

Run from tools/:  python -m unittest test_pinky_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA (SCUS_942.63) and the PSn00bSDK GCC
(ce_c_functions.toolchain()). Static only: nothing here shows the cards in the running game.
"""
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import pinky_overlay as po  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
KELLY_ROWS = (97, 98)
KELLY = 4
WINDOW = 0x7654                     # P1 overlay window 801CC510..801D3B64

# Resident BAG2 symbols the C may use: name -> (Studio address, size or None for code, source of truth).
ALLOWLIST = {
    'ApplyMatrixLV': (0x8004588C, None, 'BAG1 8004ACCC, byte-identical (checked below)'),
    'RotMatrix': (0x8004633C, None, 'BAG1 8004BA5C, identical but rcossin table/internal calls (checked below)'),
    'TransMatrix': (0x80045DDC, None, 'BAG1 8004AE8C, byte-identical'),
    'ScaleMatrix': (0x80045E0C, None, 'BAG1 8004AEBC, byte-identical'),
    'CompMatrix': (0x8004572C, None, 'BAG1 8004AB6C, byte-identical; Frida wolf draw'),
    'SetRotMatrix': (0x80045F4C, None, 'BAG1 8004AFFC, byte-identical; Frida wolf draw'),
    'SetTransMatrix': (0x80045FDC, None, 'BAG1 8004B08C, byte-identical; Frida wolf draw'),
    'RotTransPers4': (0x8004619C, None, 'BAG1 8004B56C, byte-identical'),
    'NormalClip': (0x8004616C, None, 'BAG1 8004B53C, byte-identical'),
    'SetPolyFT4': (0x8004AE6C, None, 'BAG1 8004FB0C, byte-identical; annotations.json'),
    'SetSemiTrans': (0x8004AD9C, None, 'BAG1 8004FA0C, identical but internal call; Frida wolf draw'),
    'Rand': (0x8004B5DC, None, 'BAG1 800500FC, BIOS A(0x2F) stub; annotations.json rand'),
    'Sfx_Play': (0x8002D230, None, 'BAG1 800350E4; Frida/Hamm runtime; annotations.json'),
    'Sfx_PlayOnVoice': (0x8002D050, None, 'BAG1 80034F40 (Likely): Sfx_Play starts the id on a free slot through it'),
    'g_frame_step': (0x8006EE8C, 4, 'BAG1 800774E8; docs/PORTING_BAG1.md 4; annotations.json'),
    'g_paused': (0x8005E7C4, 1, 'BAG1 800674A4; docs/PORTING_BAG1.md 4'),
    'g_actor': (0x80060E30, 16, 'BAG1 80069390; docs/PORTING_BAG1.md 4'),
    'g_screen_mat': (0x8005E4D0, 0x20, 'BAG1 800613B8; tools/frida_fx.py WS_MATRIX'),
    'g_ot': (0x8006EE88, 4, 'BAG1 800774E4; tools/frida_fx.py OT_PTR; annotations.json (0x1001 entries)'),
    'g_prim_next': (0x80052E10, 4, 'BAG1 80056D48; tools/frida_fx.py PKT_PTR; annotations.json g_PrimNext'),
    'g_voices': (0x8006EEE8, 0x70, 'BAG1 80077540; Sfx_Play: 14 slots of 8 bytes, +0 0xFFFF free, +6 id'),
    'g_tex_slots': (0x800548CC, 0x100, 'native_tables CharTexSlots [2][19] -> [2][32]; tools/frida_fx.py TEXREC'),
    'g_match_side': (0x8005FC18, 0x64, 'NEW CE parry reflect: MatchSide [2], decomp/ports/port_reflect.h'),
    'g_judge_tick': (0x8005FBC8, 1, 'NEW CE parry reflect: g_JudgeTick, decomp/ports/port_reflect.h'),
}
# Every direct j/jal from the retail executable into the character overlay windows, with the
# exact character id that gates it (read by hand from the branches before each call).
# Only id 4 (Kelly) reaches her code; Pinky is id 21, so none is taken for her.
EXE_DIRECT_CALLS = {
    0x8002C0D4: 12, 0x8002C0E4: 12, 0x8002C164: 4, 0x8002C19C: 4, 0x8002C1EC: 5, 0x8002C1FC: 5,
    0x8002C248: 7, 0x8002C280: 7, 0x8002C4D8: 2, 0x8002C4EC: 2, 0x8002C510: 2, 0x8002C524: 2,
    0x8002C578: 14, 0x8002C58C: 14, 0x8002C5A0: 14, 0x8002C5B4: 14, 0x8002C5D8: 3, 0x8002C5EC: 3,
    0x8002C790: 14, 0x8002C7A0: 14, 0x800308D8: 12, 0x800308E8: 12, 0x80030900: 6, 0x80030910: 6,
}
# Exe tables the loader and match code read per character id (all hold overlay addresses).
# name -> (address, dims, id axis); entries are 4-byte pointers.
EXE_TABLES = {
    'CharOverlay_HandlerA': (0x80052CE0, (2, 19), 1), 'CharOverlay_HandlerB': (0x80052D78, (2, 19), 1),
    'CharOverlay_Init': (0x80054964, (2, 19), 1), 'CharOverlay_Setup': (0x800549FC, (2, 19), 1),
    'CharOverlay_Event': (0x800565DC, (2, 19), 1), 'CharOverlay_HandlerC': (0x80056674, (2, 18), 1),
    'CommandTableShort': (0x8004EDCC, (18, 4, 2), 0), 'CommandTableLong': (0x8004F00C, (18, 4, 2), 0),
}
LOADS = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26}


def word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def reads(w):
    """General registers an R3000 instruction reads."""
    op, rs, rt, funct = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 63
    if op == 0:
        if funct in (0, 2, 3):
            return {rt}
        if funct in (8, 9, 0x11, 0x13):
            return {rs}
        if funct in (0x0C, 0x0D, 0x10, 0x12):
            return set()
        return {rs, rt}
    if op == 1 or op in (6, 7) or 8 <= op <= 14 or op in (0x32, 0x3A):
        return {rs}
    if op in (4, 5) or 0x28 <= op <= 0x2E:
        return {rs, rt}
    if op in (0x22, 0x26):                       # lwl / lwr merge into rt
        return {rs, rt}
    if 0x20 <= op <= 0x26:
        return {rs}
    if op in (0x10, 0x12) and rs in (4, 6):      # mtc / ctc
        return {rt}
    return set()


def writes(w):
    op, rt, rd, funct = w >> 26, (w >> 16) & 31, (w >> 11) & 31, w & 63
    if op == 0:
        if funct == 9:
            return {rd}
        if funct in (8, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):
            return set()
        return {rd}
    if op == 3:
        return {31}
    if 8 <= op <= 15 or op in LOADS:
        return {rt}
    if op in (0x10, 0x12) and ((w >> 21) & 31) in (0, 2):  # mfc / cfc
        return {rt}
    return set()


def load_delay_hazards(code, address):
    """Addresses where a load's target register is read by the next instruction (MIPS I)."""
    n = len(code) // 4
    w = struct.unpack('<%dI' % n, code[:n * 4])
    bad = []
    for i in range(n - 1):
        if w[i] >> 26 not in LOADS:
            continue
        rt = (w[i] >> 16) & 31
        nxt = w[i + 1]
        merge = w[i] >> 26 in (0x22, 0x26) and nxt >> 26 in (0x22, 0x26) and (nxt >> 16) & 31 == rt
        if rt and rt in reads(nxt) and not merge:
            bad.append(f'{address + 4 * i:08X}')
    return bad


def hilo_hazards(code, address):
    """mult/div within two instructions after mfhi/mflo (R3000 HI/LO interlock)."""
    n = len(code) // 4
    w = struct.unpack('<%dI' % n, code[:n * 4])
    bad = []
    for i in range(n):
        if w[i] >> 26 == 0 and w[i] & 63 in (0x10, 0x12):
            for j in (i + 1, i + 2):
                if j < n and w[j] >> 26 == 0 and w[j] & 63 in (0x18, 0x19, 0x1A, 0x1B):
                    bad.append(f'{address + 4 * j:08X}')
    return bad


def lui_addresses(code, address):
    """[(at, address)] built by lui + addiu/ori/load/store on the same register (linear scan)."""
    n = len(code) // 4
    w = struct.unpack('<%dI' % n, code[:n * 4])
    hi, out, call = {}, [], False
    saved = set(range(16, 24)) | {28, 29, 30}
    for i, v in enumerate(w):
        op, rs, rt = v >> 26, (v >> 21) & 31, (v >> 16) & 31
        if rs in hi and (op in (9, 13) or op in LOADS or 0x28 <= op <= 0x2E):
            lo = v & 0xFFFF
            out.append((address + 4 * i, (hi[rs] | lo) if op == 13 else (hi[rs] + (lo ^ 0x8000) - 0x8000) & 0xFFFFFFFF))
        for r in writes(v):
            hi.pop(r, None)
        if op == 15:
            hi[rt] = (v & 0xFFFF) << 16
        if call:                                   # after a call's delay slot: callee clobbers temporaries
            hi = {r: x for r, x in hi.items() if r in saved}
        call = op == 3 or (op == 0 and v & 63 == 9)
    return out


def body_extent(code):
    """Bytes up to and including the delay slot of the last `jr ra`."""
    n = 0
    while struct.unpack_from('<I', code, 4 * n)[0] != 0x03E00008:
        n += 1
    return 4 * (n + 2)


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN)), 'extracted discs not present')
class PinkyOverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import build_frida_model as f
        retail = f.kids(BAG2_BIN.read_bytes())
        cls.dbi = {base: next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')
                   for row, base in zip(KELLY_ROWS, po.BASES)}
        cls.links = {base: po.link_side(base) for base in po.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        cls.resident = po.resident()

    def blocks(self, base):
        return self.links[base][0]

    def test_routines_in_kelly_entry_points_and_rooms(self):
        for base in po.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(po.ROUTINES) | {'tarot'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    self.assertEqual(text % 4, 0)
                    if name in po.ROUTINES:
                        self.assertEqual((off, room), po.ROUTINES[name][:2])
                        self.assertEqual(self.links[base][1][name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['tarot']
            self.assertEqual((off, off + room), po.TAROT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            self.assertLessEqual(spans[-1][1], po.BODY_SIZE)

    def test_wrappers_are_tail_calls(self):
        for base in po.BASES:
            names = self.links[base][1]
            for routine, target in (('pinky_attack', 'tarot_attack'), ('pinky_frame', 'tarot_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', 0x08000000 | (names[target] >> 2) & 0x3FFFFFF, 0),
                                 f'{routine} is not `j {target}; nop`')
            init = self.blocks(base)['pinky_init'][2]
            target = (names['tarot_reset'] >> 2) & 0x3FFFFFF
            text = self.blocks(base)['pinky_init'][3]
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} & set(struct.unpack('<%dI' % (text // 4), init[:text])),
                            'init does not reset the cards')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in po.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    def test_tarot_range_is_dead_in_kelly_overlay(self):
        for base in po.BASES:
            counts = po.audit_dead_range(self.dbi[base][12:], base)
            self.assertGreater(counts['inside'], 0)
            # the only outside callers are the replaced routines (hook, wrapper, hand handler, init)
            self.assertGreater(counts['replaced'], 0)

    def test_audit_rejects_a_live_reference(self):
        base = po.BASES[0]
        body = bytearray(self.dbi[base][12:])
        jal = 0x0C000000 | ((base + po.TAROT[0] + 0x100) >> 2) & 0x3FFFFFF
        struct.pack_into('<I', body, 0x4D1C, jal)          # HandlerA, which the exe still calls
        with self.assertRaises(ValueError):
            po.audit_dead_range(bytes(body), base)
        changed = bytearray(self.dbi[base][12:])
        changed[po.TAROT[0] + 8] ^= 1
        with self.assertRaises(ValueError):
            po.audit_dead_range(bytes(changed), base)

    def test_exe_tables_for_pinky_avoid_the_tarot_range(self):
        """id 21 copies Kelly's rows (native_tables.TEMPLATES); none points into the tarot range."""
        import native_tables
        self.assertEqual(native_tables.TEMPLATES.get(native_tables.PINKY), KELLY)
        entries = {}
        for name, (address, dims, axis) in EXE_TABLES.items():
            if axis == 1:                          # [side][id]
                slots = [address + 4 * (side * dims[1] + KELLY) for side in range(2)]
            else:                                  # [id][config][slot]
                row = dims[1] * dims[2]
                slots = [address + 4 * (KELLY * row + k) for k in range(row)]
            for at in slots:
                value = word(self.exe, at)
                for base in po.BASES:
                    if base <= value < base + po.BODY_SIZE:
                        off = value - base
                        with self.subTest(table=name, value=f'{value:08X}'):
                            self.assertFalse(po.TAROT[0] <= off < po.TAROT[1])
                        entries.setdefault(name, set()).add(off)
        for name, off in po.LIVE_ENTRIES.items():
            self.assertEqual(entries['CharOverlay_' + name], {off}, name)

    def test_exe_direct_calls_into_overlays_are_id_gated(self):
        n = (len(self.exe) - 0x800) // 4
        found = {}
        for i in range(n):
            w = struct.unpack_from('<I', self.exe, 0x800 + 4 * i)[0]
            if w >> 26 in (2, 3):
                target = 0x80000000 | (w & 0x3FFFFFF) << 2
                if any(b <= target < b + WINDOW for b in po.BASES):
                    found[0x80010000 + 4 * i] = target
        self.assertEqual(set(found), set(EXE_DIRECT_CALLS))
        kelly = {site for site, gate in EXE_DIRECT_CALLS.items() if gate == KELLY}
        offset = lambda t: t - (po.BASES[1] if t >= po.BASES[1] else po.BASES[0])
        self.assertEqual({offset(found[s]) for s in kelly}, {0x3AEC})
        self.assertTrue(po.TAROT[0] <= 0x3AEC < po.TAROT[1])     # dead for id 21: the call is id 4 only
        self.assertNotIn(21, EXE_DIRECT_CALLS.values())

    def test_no_load_delay_or_hilo_hazards(self):
        for base in po.BASES:
            for name, (off, room, code, text) in self.blocks(base).items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertEqual(load_delay_hazards(code[:text], base + off), [])
                    self.assertEqual(hilo_hazards(code[:text], base + off), [])

    def test_allowlist_matches_the_tool(self):
        tool = {**{k: (a, None) for k, (a, _, _) in po.FUNCTIONS.items()},
                **{k: (a, s) for k, (a, s, _) in po.GLOBALS.items()}, 'g_tex_slots': (0x800548CC, 0x100)}
        self.assertEqual(tool, {k: (a, s) for k, (a, s, _) in ALLOWLIST.items()})
        self.assertEqual(set(self.resident), set(ALLOWLIST))

    def test_linked_addresses(self):
        """Globals at the relinked executable's addresses: the relink never visits this overlay."""
        import relayout
        import native_tables
        for name, (address, size, _) in ALLOWLIST.items():
            got = self.resident[name][0]
            if size is None:
                self.assertEqual(got, address, name)            # executable code does not move
            elif name == 'g_tex_slots':
                native_tables.layout()
                t = next(t for t in native_tables.TABLES if t.name == 'CharTexSlots')
                self.assertEqual((got, t.new_dims), (t.new, (2, 32)))
            else:
                self.assertEqual(got, relayout.linked(address), name)
        self.assertEqual(self.resident['g_frame_step'][0], 0x8006EE8C + relayout.SHIFT)
        self.assertEqual(self.resident['g_prim_next'][0], 0x80052E10)   # initialised data stays

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = po.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in po.SOURCES:
            out = subprocess.run([nm, '-u', str(po.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        self.assertLessEqual(undefined - {'tarot_attack', 'tarot_frame', 'tarot_reset'}, set(ALLOWLIST))
        for base in po.BASES:
            blocks = self.blocks(base)
            own = [(base + o, base + o + len(c)) for o, r, c, t in blocks.values()]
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
                for site, address in lui_addresses(code[:text], at):
                    if not 0x80000000 <= address < 0x80200000:
                        continue
                    with self.subTest(side=f'{base:08X}', at=f'{site:08X}', address=f'{address:08X}'):
                        self.assertTrue(inside(address) or any(lo <= address < hi for lo, hi in data))
                for i in range(text, len(code) - 3, 4):          # rodata / data words
                    value = struct.unpack_from('<I', code, i)[0]
                    if 0x80000000 <= value < 0x80200000:
                        self.assertTrue(inside(value), f'{name}: data word {value:08X}')

    def test_resident_functions_are_bag1_twins(self):
        rcossin = (0x8005C8A0, 0x80059820)       # BAG1 / BAG2 rcossin table (identical 16 KB)
        for name, (address, twin, evidence) in po.FUNCTIONS.items():
            if name in ('Sfx_Play', 'Sfx_PlayOnVoice'):
                continue                          # rewritten in BAG2 (14 slots, pan reset)
            a = self.bag1[twin - 0x80010000 + 0x800:][:0x400]
            b = self.exe[address - 0x80010000 + 0x800:][:0x400]
            size = 12 if name == 'Rand' else body_extent(a)
            with self.subTest(function=name):
                self.assertEqual(body_extent(b) if name != 'Rand' else 12, size)
                for i in range(0, size, 4):
                    wa, wb = struct.unpack_from('<I', a, i)[0], struct.unpack_from('<I', b, i)[0]
                    if wa == wb:
                        continue
                    if wa >> 26 == wb >> 26 and wa >> 26 in (2, 3):   # internal j/jal: same distance
                        self.assertEqual(((wa & 0x3FFFFFF) << 2) - (twin & 0xFFFFFFF),
                                         ((wb & 0x3FFFFFF) << 2) - (address & 0xFFFFFFF), f'+{i:#x}')
                        continue
                    # RotMatrix reads the rcossin table: same instruction, the offset moves with the table
                    self.assertEqual(name, 'RotMatrix', f'+{i:#x}: {wa:08X} != {wb:08X}')
                    self.assertEqual(wa & 0xFFFF0000, wb & 0xFFFF0000)
                    lo = lambda x: (x & 0xFFFF ^ 0x8000) - 0x8000
                    self.assertEqual(lo(wa) - lo(wb), rcossin[0] - rcossin[1], f'+{i:#x}')

    def test_sfx_play_starts_ids_through_play_on_voice(self):
        """Sfx_PlayOnVoice(slot, id, ...) is what Sfx_Play calls; slot table 8006EEE8, 14 x 8 bytes."""
        body = self.exe[0x8002D230 - 0x80010000 + 0x800:][:0xAC]
        words = struct.unpack('<%dI' % (len(body) // 4), body)
        self.assertIn(0x0C000000 | (0x8002D050 >> 2) & 0x3FFFFFF, words)
        self.assertIn(0x2903000E, words, 'slti v1, t0, 14: the slot bound')
        self.assertIn(0x24A3EEE8, words, 'addiu v1, a1, -0x1118: slot table 8006EEE8')


if __name__ == '__main__':
    unittest.main()
