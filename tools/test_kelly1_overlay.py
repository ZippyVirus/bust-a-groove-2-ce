"""Kelly (1G)'s overlay C (decomp/kelly1/overlay/): placement, dead range, MIPS-I hazards, resident references,
and the BAG1 facts it reproduces.

NEW CE test (2026-11-07). Run from tools/:  python -m unittest test_kelly1_overlay
Needs extracted/USA (BUST2.BIN, SLUS_011.59), extracted/BAG1_USA and extracted/BAG1_JPN, and the PSn00bSDK
GCC (ce_c_functions.toolchain()). Static only: nothing here shows the sparkles in the running game.
"""
import json
import struct
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import kelly1_overlay as ko  # noqa: E402
import test_pinky_overlay as tp  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
BAG2_EXE = ROOT / 'extracted/USA/SLUS_011.59'
BAG1_EXE = ROOT / 'extracted/BAG1_USA/SCUS_942.63'
BAG1_JPN = ROOT / 'extracted/BAG1_JPN/PLAYER1/P_KERYA1.DFS'
BAG2_BIN = ROOT / 'extracted/USA/BUST2.BIN'
BAG1_KELLY = 4
BAG1_BASE = 0x801DA778                  # BAG1 P1 character overlay body
# BAG1 per-id exe tables (SCUS_942.63, [side * 14 + id]) and Kelly's entries (P1, P2): Confirmed bytes
BAG1_TABLES = {
    'map': (0x80057EC4, 0x801DB7F8), 'hand': (0x800593B4, 0x801DB8EC), 'attack': (0x80059424, 0x801DBD28),
    'frame': (0x80055924, 0x801DCDEC), 'init': (0x80057F34, 0x801DCEC8),
}
# Six routines reached only through her pose 801DB5A0, which BAG1's executable calls directly for id 4 (80031100,
# P2 801DEDBC at 80031128) instead of the generic pose: ported as kelly1_pose (kelly1_hair.c, OVERLAY.md s9; an
# earlier reading, 2026-11-07, missed that call and judged the window unreached).
BAG1_POSE_WINDOW = (0x801DAAA8, 0x801DB7F8)
ALLOWLIST = {
    'CompMatrix': (0x8004572C, None), 'SetRotMatrix': (0x80045F4C, None), 'SetTransMatrix': (0x80045FDC, None),
    'SetPolyFT4': (0x8004AE6C, None), 'SetSemiTrans': (0x8004AD9C, None), 'Rand': (0x8004B5DC, None),
    'RotTransPers': (0x800460AC, None), 'MoveImage': (0x800482F4, None), 'SquareRoot0': (0x800452DC, None),
    'g_frame_step': (0x8006EE8C, 4), 'g_paused': (0x8005E7C4, 1), 'g_actor': (0x80060E30, 16),
    'g_screen_mat': (0x8005E4D0, 0x20), 'g_ot': (0x8006EE88, 4), 'g_prim_next': (0x80052E10, 4),
    'g_sin': (0x8004F800, 0x2800), 'g_common_sprites': (0x80055FCC, 0x120),
    'g_tex_slots': (0x800548CC, 0x100),
    'Pose_BlendMatrix': (0x80012140, None), 'LoadAverage12': (0x800479DC, None), 'VectorNormal': (0x8004540C, None),
    'Dot3': (0x80035C48, None), 'TransposeMatrix': (0x800462FC, None), 'OuterProduct0': (0x80047B4C, None),
    'g_pose_actor': (0x80060E1C, 4),
    'g_match_side': (0x8005FC18, 0x64), 'g_judge_tick': (0x8005FBC8, 1),     # NEW CE parry reflect
}


def bag1_word(data, address):
    return struct.unpack_from('<I', data, address - 0x80010000 + 0x800)[0]


def bag1_body(path):
    import build_frida_model as f
    return next(c for c in f.kids(path.read_bytes()) if c[:4] == b'DBI_')[12:]


@unittest.skipUnless(all(p.exists() for p in (BAG2_EXE, BAG1_EXE, BAG2_BIN, BAG1_JPN)), 'extracted discs not present')
class Kelly1OverlayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dbi = {base: ko.retail_dbi(row) for row, base in zip(ko.TEX_ROWS, ko.BASES)}
        cls.links = {base: ko.link_side(base) for base in ko.BASES}
        cls.exe = BAG2_EXE.read_bytes()
        cls.bag1 = BAG1_EXE.read_bytes()
        cls.body1 = bag1_body(ROOT / 'extracted/BAG1_USA/PLAYER1E/P_KERYA1.DFS')
        cls.resident = ko.resident()

    def blocks(self, base):
        return self.links[base][0]

    def test_routines_in_kelly_entry_points_and_rooms(self):
        for base in ko.BASES:
            blocks = self.blocks(base)
            self.assertEqual(set(blocks), set(ko.ROUTINES) | {'effect'})
            for name, (off, room, code, text) in blocks.items():
                with self.subTest(side=f'{base:08X}', routine=name):
                    self.assertLessEqual(len(code), room)
                    if name in ko.ROUTINES:
                        self.assertEqual((off, room), ko.ROUTINES[name][:2])
                        self.assertEqual(self.links[base][1][name], base + off, 'entry not at the block start')
            off, room, code, text = blocks['effect']
            self.assertEqual((off, off + room), ko.EFFECT)
            spans = sorted((o, o + len(c)) for o, r, c, t in blocks.values())
            for a, b in zip(spans, spans[1:]):
                self.assertLessEqual(a[1], b[0])
            self.assertLessEqual(spans[-1][1], ko.BODY_SIZE)

    def test_entries_are_the_exe_table_entries(self):
        """Her slot copies BAG2 Kelly's rows (template 4): the five routines sit where the exe tables point."""
        tables = {'Init': 0x80054964, 'Setup': 0x800549FC, 'Event': 0x800565DC, 'HandlerB': 0x80052D78,
                  'HandlerC': 0x80056674, 'HandlerA': 0x80052CE0}
        dims = {'HandlerC': 18}
        for role, address in tables.items():
            for side, base in enumerate(ko.BASES):
                value = tp.word(self.exe, address + 4 * (side * dims.get(role, 19) + 4))
                self.assertEqual(value - base, ko.LIVE_ENTRIES[role], role)
                if role in ko.ROLES:
                    self.assertEqual(ko.ROUTINES[ko.ROLES[role]][0], ko.LIVE_ENTRIES[role])

    def test_wrappers_are_tail_calls(self):
        for base in ko.BASES:
            names = self.links[base][1]
            for routine, target in (('kelly1_attack', 'kelly1_effect_attack'), ('kelly1_frame', 'kelly1_effect_frame')):
                code = self.blocks(base)[routine][2]
                self.assertEqual(code, struct.pack('<II', 0x08000000 | (names[target] >> 2) & 0x3FFFFFF, 0),
                                 f'{routine} is not `j {target}; nop`')
            init, text = self.blocks(base)['kelly1_init'][2:4]
            target = (names['kelly1_effect_reset'] >> 2) & 0x3FFFFFF
            self.assertTrue({0x0C000000 | target, 0x08000000 | target} & set(struct.unpack('<%dI' % (text // 4), init[:text])),
                            'init does not reset the effect')

    def test_both_sides_are_the_same_code(self):
        p1, p2 = (self.blocks(b) for b in ko.BASES)
        for name in p1:
            self.assertEqual(len(p1[name][2]), len(p2[name][2]), name)

    def test_effect_range_is_dead_in_kelly_overlay(self):
        for base in ko.BASES:
            counts = ko.audit_dead_range(self.dbi[base][12:12 + ko.BODY_SIZE], base)
            self.assertGreater(counts['inside'], 0)
            self.assertGreater(counts['replaced'], 0)

    def test_install(self):
        for base in ko.BASES:
            dbi = self.dbi[base]
            new = ko.install(dbi, base)
            self.assertEqual(len(new), len(dbi))
            self.assertEqual(new[:12], dbi[:12], 'header (size, bss) unchanged')
            # placed blocks plus the zero-filled rest of every replaced extent (compile_side)
            covered = [(o, o + len(c)) for o, c in ko.compile_side(base).items()]
            for i in range(ko.BODY_SIZE):
                if not any(a <= i < b for a, b in covered):
                    if new[12 + i] != dbi[12 + i]:
                        self.fail(f'+{i:#x} changed outside the placed blocks')
            for o, c in ko.compile_side(base).items():
                self.assertEqual(new[12 + o:12 + o + len(c)], c, hex(o))
        changed = bytearray(self.dbi[ko.P1])
        changed[12 + ko.EFFECT[0] + 8] ^= 1
        with self.assertRaises(ValueError):
            ko.install(bytes(changed), ko.P1)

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
        for name in ('g_sin', 'g_common_sprites', 'g_prim_next'):
            self.assertEqual(self.resident[name][0], ALLOWLIST[name][0], f'{name}: initialised data stays')

    def test_references_stay_in_the_overlay_or_the_allowlist(self):
        tools = ko.toolchain()
        nm = str(tools['gcc']).replace('gcc.exe', 'nm.exe')
        undefined = set()
        for name in ko.SOURCES:
            out = subprocess.run([nm, '-u', str(ko.WORK / f'{name}.o')], check=True, capture_output=True,
                                 text=True).stdout
            undefined |= {line.split()[-1] for line in out.splitlines() if line.strip()}
        own = {'kelly1_effect_attack', 'kelly1_effect_frame', 'kelly1_effect_reset', 'kelly1_face', 'kelly1_hand'}
        self.assertLessEqual(undefined - own, set(ALLOWLIST))
        for base in ko.BASES:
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
        """RotTransPers byte-identical; SquareRoot0 apart from its table address; MoveImage apart from its
        internal call and string address; the sine table byte-identical."""
        def body(data, address, size):
            return struct.unpack_from(f'<{size // 4}I', data, address - 0x80010000 + 0x800)
        a, b = body(self.bag1, 0x8004B47C, 0x30), body(self.exe, 0x800460AC, 0x30)
        self.assertEqual(a, b)
        a, b = body(self.bag1, 0x8004A48C, 132), body(self.exe, 0x800452DC, 132)
        diff = [i for i in range(len(a)) if a[i] != b[i]]
        self.assertEqual(diff, [25])                      # lh from the table: 8005C580 -> 80059500
        self.assertEqual(a[25] & 0xFFFF0000, b[25] & 0xFFFF0000)
        a, b = body(self.bag1, 0x8004D044, 184), body(self.exe, 0x800482F4, 184)
        self.assertLessEqual(sum(x != y for x, y in zip(a, b)), 5)
        sin1 = self.bag1[0x80051B74 - 0x80010000 + 0x800:][:0x2800]
        sin2 = self.exe[0x8004F800 - 0x80010000 + 0x800:][:0x2800]
        self.assertEqual(sin1, sin2)

    def test_bag1_tables_reach_the_routines_ported(self):
        for name, (table, entry) in BAG1_TABLES.items():
            self.assertEqual(bag1_word(self.bag1, table + 4 * BAG1_KELLY), entry, name)
            self.assertEqual(bag1_word(self.bag1, table + 4 * (14 + BAG1_KELLY)) - 0x801DDF94, entry - BAG1_BASE, name)

    def test_bag1_pose_window_is_entered_by_the_pose_branch_only(self):
        """BAG1 801DAAA8..801DB7F4 is entered only through 801DB5A0, which the executable's id-4 pose branch calls
        directly (80031100 P1 / 80031128 P2 801DEDBC) with the generic pose's arguments; no overlay word outside
        the window and none of Kelly's five table rows reaches it."""
        lo, hi = BAG1_POSE_WINDOW
        self.assertEqual(bag1_word(self.bag1, 0x80031100), 0x0C000000 | (0x801DB5A0 >> 2) & 0x3FFFFFF)
        self.assertEqual(bag1_word(self.bag1, 0x80031128), 0x0C000000 | (0x801DEDBC >> 2) & 0x3FFFFFF)
        self.assertEqual(0x801DEDBC - 0x801DDF94, 0x801DB5A0 - BAG1_BASE)
        self.assertEqual(bag1_word(self.bag1, 0x80031090), 0x24020004, 'the branch is taken for id 4')
        body = self.body1
        words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
        for i, w in enumerate(words):
            at = BAG1_BASE + 4 * i
            if lo <= at < hi:
                continue
            target = 0x80000000 | (w & 0x3FFFFFF) << 2 if w >> 26 in (2, 3) else w
            self.assertFalse(lo <= target < hi, f'{at:08X} reaches {target:08X}')
        for table, _ in BAG1_TABLES.values():
            for side, base in enumerate((BAG1_BASE, 0x801DDF94)):
                entry = bag1_word(self.bag1, table + 4 * (side * 14 + BAG1_KELLY)) - base + BAG1_BASE
                self.assertFalse(lo <= entry < hi, f'{table:08X}[{side}]')

    def test_pose_stands_at_bag2_kellys_id4_entry(self):
        """BAG2's pose selector calls +0x3AEC for id 4 (8002C128..8002C1A4: 801CFFFC P1 / 801D7650 P2)."""
        for side, (site, base) in enumerate(((0x8002C164, ko.P1), (0x8002C19C, ko.P2))):
            target = 0x80000000 | (tp.word(self.exe, site) & 0x3FFFFFF) << 2
            self.assertEqual(target - base, ko.POSE_ENTRY, side)
            self.assertEqual(self.links[base][1]['kelly1_pose'], base + ko.POSE_ENTRY)
        self.assertEqual(ko.DIRECT_ENTRIES, {'pose (id 4, 8002C128)': ko.POSE_ENTRY})
        self.assertEqual(ko.EFFECT[1], ko.POSE_ENTRY)
        self.assertEqual(ko.ROUTINES['kelly1_pose'][0] + ko.ROUTINES['kelly1_pose'][1], ko.ROUTINES['kelly1_node_map'][0])

    def test_hair_visits_are_her_hair_nodes(self):
        """In her converted BAG1 models (both costumes) the pose's visit n is node n, and 12 -> 13 -> 14..17 is a chain:
        BAG1's visits 14..17 (801DB4BC..) name hair segments 14 + k under 13 + k."""
        import kelly1_assets as ka
        import bag2model
        a = ka.build_assets()
        for key in ('model', 'alt_model'):
            nodes, _, _ = bag2model.parse_model(a[key])
            order = []

            def pose(i):
                if i == -1:
                    return
                order.append(i)
                pose(nodes[i]['b'])
                pose(nodes[i]['c'])
            pose(nodes[0]['b'])
            pose(nodes[0]['c'])
            self.assertEqual([order[v - 1] for v in range(14, 18)], [14, 15, 16, 17], key)
            self.assertEqual([nodes[i]['a'] for i in range(14, 18)], [13, 14, 15, 16], key)
            self.assertEqual(nodes[13]['a'], 12, key)

    def test_normalize_uses_unshifted_gte_commands(self):
        """BAG1 801DABB8 squares with SQR(0) and scales with GPF0 (sf = 0): no >> 12 on either product (the first C
        shifted both: hair axes 64 times too short, seen at runtime 2026-11-10)."""
        at = lambda a: struct.unpack_from('<I', self.body1, a - BAG1_BASE)[0]
        self.assertEqual(at(0x801DABB8 + 0xC), 0x4AA00428)
        self.assertEqual(at(0x801DAC4C), 0x4B90003D)
        src = (ko.SOURCE_DIR / 'kelly1_hair.c').read_text(encoding='utf-8')
        self.assertIn('sum = x * x + y * y + z * z;', src)
        self.assertIn('v[0] = (x * f) >> shift;', src)

    def test_node_map_data_is_bag1(self):
        maps = json.loads((ROOT / 'notes/frida_port_research/overlays/bag1_maps.json').read_text())['KERY']
        src = (ko.SOURCE_DIR / 'kelly1_overlay.c').read_text()
        for costume in ('0', '1'):
            m = maps[costume]
            self.assertEqual(m['extra'], {'0x36f2': 13, '0x36f3': 9})
        nm = str(ko.toolchain()['gcc']).replace('gcc.exe', 'nm.exe')
        names = self.links[ko.P1][1]
        code = self.blocks(ko.P1)['kelly1_node_map'][2]
        at = names['track_map'] - ko.P1 - ko.ROUTINES['kelly1_node_map'][0]
        self.assertEqual(list(code[at:at + 30]), maps['0']['roots12'])
        self.assertEqual(list(code[at + 30:at + 60]), maps['0']['root3'])
        self.assertIn('{13, 9, 8, 6}', src)
        del nm

    def test_bag1_per_id_facts(self):
        """Victim reaction (201, 2), actor scale 131, winner voice 0x1403, name calls 0x2040/0x2041."""
        u8 = lambda a: self.bag1[a - 0x80010000 + 0x800]
        self.assertEqual((u8(0x80054E78 + 8), u8(0x80054E78 + 9)), (201, 2))
        self.assertEqual(u8(0x800558FC + 4), 131)
        self.assertEqual(struct.unpack_from('<H', self.bag1, 0x80054E3C + 8 - 0x80010000 + 0x800)[0], 0x1403)
        self.assertEqual(struct.unpack_from('<2H', self.bag1, 0x80059B78 + 16 - 0x80010000 + 0x800), (0x2040, 0x2041))
        self.assertIn('#define BAG1_KELLY_SCALE 131', (ko.SOURCE_DIR / 'kelly1_attack.c').read_text())

    def test_bag1_overlay_plays_no_sound(self):
        """No call to BAG1 Sfx_Play (800350E4) or Sfx_PlayOnVoice (80034F40) in her overlay."""
        words = struct.unpack('<%dI' % (len(self.body1) // 4), self.body1[:len(self.body1) // 4 * 4])
        calls = {0x80000000 | (w & 0x3FFFFFF) << 2 for w in words if w >> 26 == 3}
        self.assertFalse(calls & {0x800350E4, 0x80034F40})
        self.assertIn(0x80035A30, calls)                 # the billboard
        self.assertEqual(ko.SFX, {})

    def test_star_is_on_the_shared_common_page(self):
        """BAG1 G_COMM_E children 1/4 (kyotu00, kyotu12) and BAG2 row 8 children 1/4: same VRAM places, the
        star's CLUT row (6) byte-identical."""
        import build_frida_model as f
        g = f.kids((f.BAG1 / 'DFS1/G_COMM_E.DFS').read_bytes())
        b2 = f.kids(f.kids(f.BAG2_BIN.read_bytes())[8])

        def parts(t):
            o, clut = 8, None
            if struct.unpack_from('<I', t, 4)[0] & 8:
                n = struct.unpack_from('<I', t, o)[0]
                clut, o = t[o:o + n], o + n
            return clut, t[o:o + struct.unpack_from('<I', t, o)[0]]
        for i in (1, 4):
            c1, p1 = parts(g[i])
            c2, p2 = parts(b2[i])
            self.assertEqual(p1[4:8], p2[4:8], f'child {i} pixel position')
            self.assertEqual(c1[4:8], c2[4:8], f'child {i} CLUT position')
        self.assertEqual(parts(g[4])[0][12 + 32 * 6:12 + 32 * 7], parts(b2[4])[0][12 + 32 * 6:12 + 32 * 7])

    def test_jp_overlay_has_the_same_routines(self):
        """The JP overlay (base 801D5888) has the same 17 routines with BAG1 Kelly's constants; USA is ported."""
        body = bag1_body(BAG1_JPN)
        self.assertEqual(len(body), 11788)
        words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
        imm = [w & 0xFFFF for w in words if w >> 26 == 9]           # addiu immediates
        for c in (0xB3, 0x180, 0x58, 0x60, 0x30):
            self.assertIn(c, imm)


if __name__ == '__main__':
    unittest.main()
