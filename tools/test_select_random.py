"""Tests for the RANDOM cell and the wrapping grid (NEW CE, 2026-11-21).

    python tools/test_select_random.py

Runs compiled code in unicorn:
- IconGrid_Initialize and CharacterSelect_LoadUnlocks from the C plan (BAG2_build/generated/c_source/plan.json, Studio
  addresses, decomp/character_select/readable/character_select/select_grid.c): the cursor links wrap at the grid's edges,
  a ring of locked cells leaves no move, and object 23 (RANDOM) is unlocked only in the ONE PLAYER and VERSUS selects.
- the select variant package (tools/select_variants.py build, its main part and sections ext1..ext3, linked addresses):
  on the RANDOM cell the portrait shows a selectable dancer on one panel colour (since 2026-11-22); ONE PLAYER rolls a dancer and
  variant once the cursor is decided (before the native commit); VERSUS rolls at the exit fade and stores the dancer's
  character id and costume, with the mirror rule for equal dancers.
"""
import json
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
RETURN = 0x80001000
SCREEN, CURSORS, PANELS, FRAME = 0x80096CBC, 0x80096EFC, 0x80096F5C, 0x80096F80
GRID, PORTRAITS, COLORS, LABELS = 0x800A2800, 0x800A2900, 0x800A2E80, 0x800A2F00
CE_MARKER, GAME_TYPE, SAVE_UNLOCKS = 0x8002ED48, 0x8005E6A4, 0x8004F667
RANDOM = 23
CHOOSING, COMMAND, DECIDED = 1, 2, 3
S_CHOOSING, S_STAGE, S_EXIT = 1, 3, 5
# exe / overlay routines the package calls (tools/select_variants.py ROUTINES): stubbed, the calls recorded
STUBS = dict(LoadImage=0x80048234, LoadImage2=0x8004A6A4, Font_DrawText=0x8001F970, Font_TextWidth=0x8001FD40,
             Sfx_Play=0x8002D230, VSync=0x8004010C, PolyFT4_DrawRect=0x80095830, rand=0x8004B5DC,
             Profile_FormatText=0x80093D90)


def plan():
    return json.loads((ROOT / 'BAG2_build/generated/c_source/plan.json').read_text())


def load_plan(m, p):
    """Every compiled region (helpers such as link_for are linked into other routines' slots)."""
    for r in p['functions']['regions'].values():
        m.put(int(r['address'], 16), bytes.fromhex(r['bytes']))


def grid_table(p):
    return bytes.fromhex(p['tables']['Select_Grid_ObjectIDs'][:7 * 4 * 4])


class Machine:
    def __init__(self):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x200000)
        self.calls = []
        self.seed = 12345
        for name, a in STUBS.items():
            self.put(a, struct.pack('<2I', 0x03E00008, 0))
        self.u.hook_add(UC_HOOK_CODE, self.stub, begin=0x80000000, end=0x80100000)
        self.put(RETURN, struct.pack('<2I', 0x03E00008, 0))

    def stub(self, uc, address, size, data):
        from unicorn.mips_const import UC_MIPS_REG_V0, UC_MIPS_REG_A0, UC_MIPS_REG_A1
        for name, a in STUBS.items():
            if address == a:
                a0, a1 = uc.reg_read(UC_MIPS_REG_A0), uc.reg_read(UC_MIPS_REG_A1)
                v0 = 0
                if name == 'rand':                      # BIOS rand: LCG, bits 16..30
                    self.seed = (self.seed * 1103515245 + 12345) & 0xFFFFFFFF
                    v0 = self.seed >> 16 & 0x7FFF
                elif name == 'LoadImage':
                    a0 = struct.unpack('<4h', self.get(a0, 8))
                self.calls.append((name, a0, a1))
                uc.reg_write(UC_MIPS_REG_V0, v0)
                return

    def put(self, a, d):
        self.u.mem_write(a & 0x1FFFFF, bytes(d))

    def get(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFF, n))

    def call(self, entry, *args, count=200000):
        from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3
        for r, v in zip((UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3), args):
            self.u.reg_write(r, v & 0xFFFFFFFF)
        self.u.reg_write(UC_MIPS_REG_RA, RETURN)
        self.u.reg_write(UC_MIPS_REG_SP, 0x801FF000)
        self.u.emu_start(entry, RETURN, count=count)
        return self


class Grid(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.plan = plan()
        cls.regions = cls.plan['functions']['regions']
        cls.grid = grid_table(cls.plan)

    def build(self, unlocked):
        m = Machine()
        r = self.regions['IconGrid_Initialize']
        load_plan(m, self.plan)
        m.put(GRID, self.grid)
        m.put(SCREEN + 0x10, struct.pack('<I', unlocked))
        m.put(CE_MARKER, b'\0')
        uv = 0x80100000
        m.put(uv, bytes(4 * 24))
        icons = 0x80097000 + 0xC
        m.put(icons, bytes(0x1C * 24))
        m.call(int(r['address'], 16), icons, 0, uv, 0, 0)    # the 3 stack arguments are only stored
        links = {}
        for n in range(24):
            ic = m.get(icons + 0x1C * n, 0x1C)
            links[n] = tuple(struct.unpack_from('<4b', ic, 0x14))
        return links

    def cell(self, row, col):
        return struct.unpack_from('<h', self.grid, (row * 4 + col) * 2)[0] - 1

    def link_offset(self):
        # SelectIcon: links up, down, left, right as s8 at +0x14 (bag2_select_types.h); checked against an inner cell
        return 0x14

    def test_links_wrap_at_every_edge(self):
        links = self.build(0xFFFFFF)
        for col in range(4):
            top, bottom = self.cell(0, col), self.cell(5, col)
            self.assertEqual(links[top][0], bottom + 1, col)       # Up on the top row: the bottom cell
            self.assertEqual(links[bottom][1], top + 1, col)       # Down on the bottom row: the top cell
        for row in range(6):
            first, last = self.cell(row, 0), self.cell(row, 3)
            self.assertEqual(links[first][2], last + 1, row)        # Left on the first column: the last cell
            self.assertEqual(links[last][3], first + 1, row)        # Right on the last column: the first cell
        inner = self.cell(2, 1)
        self.assertEqual(links[inner], (self.cell(1, 1) + 1, self.cell(3, 1) + 1, self.cell(2, 0) + 1, self.cell(2, 2) + 1))

    def test_locked_cells_are_skipped_and_a_locked_ring_is_no_move(self):
        secrets = [self.cell(3, c) for c in range(4)]               # row 3: the secret dancers on a new card
        unlocked = 0xFFFFFF & ~sum(1 << o for o in secrets) & ~(1 << RANDOM)
        links = self.build(unlocked)
        self.assertEqual(links[self.cell(2, 0)][1], self.cell(4, 0) + 1)   # Down skips the locked row
        self.assertEqual(links[self.cell(4, 0)][0], self.cell(2, 0) + 1)
        for o in secrets:                                                   # their left/right walk a locked ring
            self.assertEqual(links[o][2:], (0, 0), o)
        # Up from the top of column 3 skips the locked RANDOM cell to the one above it
        self.assertEqual(links[self.cell(0, 3)][0], self.cell(4, 3) + 1)
        # Right on the bottom row's last open cell wraps past the locked RANDOM cell to the first
        self.assertEqual(links[self.cell(5, 2)][3], self.cell(5, 0) + 1)

    def test_a_cell_alone_in_its_row_has_no_left_right_move(self):
        alone = self.cell(3, 1)
        unlocked = 0xFFFFFF & ~sum(1 << self.cell(3, c) for c in (0, 2, 3))
        links = self.build(unlocked)
        self.assertEqual(links[alone][2:], (0, 0))


class Unlocks(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.plan = plan()
        cls.region = cls.plan['functions']['regions']['CharacterSelect_LoadUnlocks']

    def masks(self, game_type, marker):
        m = Machine()
        a = int(self.region['address'], 16)
        load_plan(m, self.plan)
        m.put(SCREEN, bytes(0x28))
        m.put(GAME_TYPE, struct.pack('<h', game_type))
        m.put(CE_MARKER, bytes((marker,)))
        m.put(SAVE_UNLOCKS, b'\1' * 8 + b'\1' * 18)
        m.call(a)
        return struct.unpack('<2I', m.get(SCREEN + 0x10, 8))

    def test_random_only_in_the_one_player_and_versus_selects(self):
        for game_type, marker, on in ((1, 0, True), (2, 0, True), (3, 0, False), (4, 0, False), (1, 1, False),
                                      (1, 4, False), (1, 5, False), (2, 5, False)):
            unlocked, selectable = self.masks(game_type, marker)
            self.assertEqual(bool(unlocked >> RANDOM & 1), on, (game_type, marker))
            if game_type != 4:
                self.assertEqual(bool(selectable >> RANDOM & 1), on, (game_type, marker))
        unlocked, _ = self.masks(1, 0)
        self.assertEqual(unlocked & 0x7FFFFF, 0x7FFFFF)               # the dancers as before


class Package(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import relayout
        import select_variants as sv
        cls.sv, cls.L = sv, staticmethod(relayout.linked)
        cls.blob, report = sv.build(write=False)
        cls.parts = list(sv.EXT_PARTS)
        path, doc = sv.load_registry()
        cls.families, cls.variants, _ = sv.resolve(doc, sv.build_facts())

    def machine(self, game_type, state, p1, p2, p1_index, p2_index=0, challenger=0, unlocked=0xFFFFFF, fade=16):
        sv, L = self.sv, self.L
        m = Machine()
        m.put(sv.PACKAGE_ADDR, self.blob)
        for a, d in self.parts:
            m.put(a, d)
        m.put(L(0x8002ED48), b'\0')
        m.put(L(0x8005E6A4), struct.pack('<h', game_type))
        m.put(L(0x8005FB71), bytes((challenger,)))
        m.put(L(0x8005FBB8), b'\0')
        m.put(L(0x8005FB90), struct.pack('<2i', 0, p2_index if p2_index != RANDOM else 0))   # as the native commit stored
        m.put(L(0x8005FB58), b'\0\0')
        m.put(L(0x8006EE88), struct.pack('<I', 0x80180000))           # the ordering table
        font = 0x80181000
        m.put(font, bytes((0, 0, 14, 0)) + bytes((0, 0, 8)) * 96)
        m.put(L(0x8005F7A8), struct.pack('<4I', font, font, font, font))
        m.put(L(0x8006EE74), struct.pack('<I', 0x80180000))
        # +08 fade_timer: the exit fade's black frame (16) by default; VERSUS rolls there since 2026-11-25
        m.put(SCREEN, struct.pack('<iiiIII', state, 0, fade, 0, unlocked, unlocked) + bytes(0x10))
        for side, (st, index) in enumerate(((p1, p1_index), (p2, p2_index))):
            c = struct.pack('<II', 0x80097000, PANELS + side * 0xC) + bytes(16) + struct.pack('<bbbbBbbb', 99, side, index, index, 0, 0, st, 0)
            m.put(CURSORS + side * 0x20, c)
        m.put(CURSORS + 0x40, struct.pack('<II', 0x80097000, PANELS + 0x18) + bytes(16) + struct.pack('<bbbbBbbb', 0, 2, 0, 0, 0, 0, 0, 0))
        m.put(PANELS, struct.pack('<6h', 0, 0, 0, 0, 0, 0) + struct.pack('<6h', 360, 0, 0, 0, 0, 0))
        m.put(FRAME, struct.pack('<i', 3))
        for k in range(24):                                          # portrait records: pixels at a recognisable address
            rec = bytearray(0x30)
            struct.pack_into('<II', rec, 0x18, 0x80140000 + k * 0x100, 0x80150000 + k * 0x100)
            struct.pack_into('<4h4h', rec, 0x20, 0, 480 + k, 256, 1, 512 + 128 * (k == 1), 0, 76, 240)
            m.put(PORTRAITS + k * 0x30, rec)
            m.put(COLORS + k * 4, bytes((k, 2 * k, 3 * k, 0)))
        return m

    def frame(self, m):
        entry = struct.unpack_from('<I', self.blob, 4)[0]            # VariantPackage.frame
        return m.call(entry)

    def state(self, m):
        return m.get(struct.unpack_from('<I', self.blob, 20)[0], 0x18)

    def portrait_dancer(self, m, side):
        """The object whose image the last pixel upload to the side's slot sent (Heat: its supplied TIM)."""
        loads = [c for c in m.calls if c[0] == 'LoadImage' and c[1][0] == 512 + 128 * side and c[1][3] > 1]
        if not loads:
            return None
        pixels = loads[-1][2]
        if 0x800D0000 <= pixels < 0x800DA000:
            return 0
        if pixels >= 0x800DD000:
            return 21
        return (pixels - 0x80150000) // 0x100

    def test_random_cell_cycles_a_selectable_dancers_portrait_and_colour(self):
        m = self.frame(self.machine(2, S_CHOOSING, CHOOSING, CHOOSING, RANDOM, 0))
        shown = self.portrait_dancer(m, 0)
        self.assertIsNotNone(shown)
        self.assertNotEqual(shown, RANDOM)
        o = self.state(m)[0x15]                                       # random_shown[0]
        self.assertNotIn(o, (RANDOM, 19, 20))                         # Hamm and Pinky have no portrait
        # one panel colour (user 2026-11-22: "Pick a single color for the background of random to avoid potential
        # seizures"): the select's blue, not the shown dancer's, and the same on every later frame
        self.assertEqual(m.get(COLORS + RANDOM * 4, 4), bytes((0x60, 0xB8, 0xE8, 0)))
        self.assertEqual(m.get(CURSORS + 0x1A, 1)[0], RANDOM)         # still the RANDOM cell
        # the next frames: a new dancer only every 4th frame
        before = len(m.calls)
        m.put(FRAME, struct.pack('<i', 4))
        self.frame(m)
        self.assertFalse([c for c in m.calls[before:] if c[0] == 'LoadImage' and c[1][3] > 1])
        m.put(FRAME, struct.pack('<i', 7))
        self.frame(m)
        self.assertNotEqual(self.state(m)[0x15], o)
        self.assertEqual(m.get(COLORS + RANDOM * 4, 4), bytes((0x60, 0xB8, 0xE8, 0)))

    def test_random_cell_shows_and_rolls_only_unlocked_dancers(self):
        # a new card (user 2026-11-22: "ensure the portraits correctly reflect what characters are actually unlocked"):
        # Pander (6), Robo-Z (11) and the six secret dancers (12..17) locked; many cycle frames and rolls never show them
        locked = (1 << 6) | (0x7F << 11)
        mask = 0xFFFFFF & ~locked
        seen = set()
        m = self.machine(2, S_CHOOSING, CHOOSING, CHOOSING, RANDOM, 0, unlocked=mask)
        for k in range(200):
            m.put(FRAME, struct.pack('<i', 4 * k + 3))
            self.frame(m)
            seen.add(self.state(m)[0x15])
        self.assertFalse(seen & {6, 11, 12, 13, 14, 15, 16, 17}, sorted(seen))
        self.assertGreater(len(seen), 8)
        for k in range(40):
            m = self.machine(1, S_CHOOSING, DECIDED, 0, RANDOM, unlocked=mask)
            m.put(FRAME, struct.pack('<i', k))
            self.frame(m)
            self.assertTrue(mask >> m.get(CURSORS + 0x1A, 1)[0] & 1)

    def test_the_command_box_opens_on_the_last_difficulty(self):
        # 2026-11-23 (user: "have the command difficulty persist like the cpu difficulty does"): save tail byte VS_LAST + 2,
        # 2 bits per side; the box opens on it, and the difficulty shown is kept while the box is open
        import soundtrack_pick
        import soundtrack_songs
        kept = soundtrack_pick.song_ram() + 4 + soundtrack_songs.VS_LAST_AT + 2
        for game_type in (1, 2):
            m = self.machine(game_type, S_CHOOSING, CHOOSING, CHOOSING if game_type == 2 else 0, 5, 2)
            m.put(kept, bytes((2 | 1 << 2,)))
            self.frame(m)
            m.put(CURSORS + 0x1E, bytes((COMMAND,)))                     # P1 confirmed: its command box opens
            self.frame(m)
            self.assertEqual(m.get(CURSORS + 0x1F, 1)[0], 2, game_type)
            m.put(CURSORS + 0x1F, bytes((0,)))                           # Up / Down in the box (CommandMode_Input)
            self.frame(m)
            self.assertEqual(m.get(kept, 1)[0], 0 | 1 << 2, game_type)  # P2's kept difficulty untouched

    def test_one_player_rolls_when_decided(self):
        m = self.machine(1, S_CHOOSING, DECIDED, 0, RANDOM)
        self.frame(m)
        index = m.get(CURSORS + 0x1A, 1)[0]
        self.assertNotEqual(index, RANDOM)
        self.assertLess(index, 23)
        st = self.state(m)
        family = self.families[index]
        self.assertEqual(st[2], index)                                # family[0]
        self.assertLess(st[4], family['count'])                       # variant[0]
        self.assertEqual(st[0xA], 1)                                  # confirmed[0]
        v = self.variants[family['first'] + st[4]]
        self.assertEqual(m.get(CURSORS + 0x1C, 1)[0], v['costume'])
        self.assertTrue([c for c in m.calls if c[0] == 'Profile_FormatText'])
        self.assertEqual(struct.unpack('<2i', m.get(self.L(0x8005FB90), 8)), (0, 0))   # the native commit stores it

    def test_versus_rolls_at_the_exit_and_stores_the_dancer(self):
        ids = set()
        for seed in range(1, 40):
            m = self.machine(2, S_EXIT, DECIDED, DECIDED, RANDOM, 5)
            m.seed = seed
            self.frame(m)
            index = m.get(CURSORS + 0x1A, 1)[0]
            st = self.state(m)
            v = self.variants[self.families[index]['first'] + st[4]]
            ident = v['identity'] if v['identity'] >= 0 else {22: 20, 19: 20, 21: 22, 20: 21, 18: 19}.get(index, index)
            char = struct.unpack('<2i', m.get(self.L(0x8005FB90), 8))
            costume = m.get(self.L(0x8005FB58), 2)
            self.assertEqual(char[0], ident, (seed, index))
            if not (index == 5 and v['identity'] < 0):
                self.assertEqual(costume[0], v['costume'], (seed, index))
            ids.add(index)
            self.assertEqual(st[0x17], 1)                             # rolled: P1
        self.assertGreater(len(ids), 8)                               # spread over the dancers

    def test_versus_waits_for_the_black_frame(self):
        """2026-11-25 (user: picking a random stage "spoils the selected characters portrait"): until the exit fade is
        black (fade_timer 16) the RANDOM cell keeps cycling and nothing is stored."""
        for fade in (0, 8, 15):
            m = self.machine(2, S_EXIT, DECIDED, DECIDED, RANDOM, 5, fade=fade)
            m.seed = 7
            self.frame(m)
            self.assertEqual(m.get(CURSORS + 0x1A, 1)[0], RANDOM, fade)
            self.assertEqual(struct.unpack('<2i', m.get(self.L(0x8005FB90), 8))[0], 0, fade)
            self.assertEqual(self.state(m)[0x17], 0, fade)

    def test_versus_mirror_rule_for_two_equal_rolls(self):
        for seed in range(1, 200):
            m = self.machine(2, S_EXIT, DECIDED, DECIDED, RANDOM, RANDOM)
            m.seed = seed
            self.frame(m)
            char = struct.unpack('<2i', m.get(self.L(0x8005FB90), 8))
            costume = m.get(self.L(0x8005FB58), 2)
            if char[0] == char[1]:
                self.assertNotEqual(costume[0], costume[1], seed)
                return
        self.skipTest('no equal roll in 200 seeds')

    def test_not_on_the_random_cell_nothing_changes(self):
        m = self.frame(self.machine(2, S_EXIT, DECIDED, DECIDED, 3, 5))
        self.assertEqual((m.get(CURSORS + 0x1A, 1)[0], m.get(CURSORS + 0x3A, 1)[0]), (3, 5))
        self.assertEqual(self.state(m)[0x17], 0)

    def test_sections_fit_and_heat_keeps_its_rows(self):
        sv = self.sv
        for a, d in self.parts:
            lo, hi = next(v for v in sv.EXT_SECTIONS.values() if v[0] == a)
            self.assertLessEqual(a + len(d), hi)
        heat = sv.heat_portrait()
        self.assertFalse(any(heat[0x220:0x220 + sv.HEAT_BLANK * 152]))


if __name__ == '__main__':
    unittest.main()
