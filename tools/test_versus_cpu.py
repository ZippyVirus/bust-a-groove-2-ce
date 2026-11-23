"""Tests for who plays each VERSUS side (decomp/character_select/readable/character_select/versus_cpu.c and
decomp/character_select/readable/select_soundtrack/versus_players.c Versus_Update).

Runs in unicorn the compiled slot routine from the C plan (BAG2_build/generated/c_source/plan.json, region
CE_DebugSelect_Update at 800A8C00, Studio addresses) with the SOUNDTRACK package's resident gap s (tools/
select_soundtrack.py, linked addresses; Versus_Update first at 800C40A0): every VERSUS select starts with P2 waiting;
P1's choice makes P2 the CPU, which controller 1 then steers; the CPU's choice locks it and sets its CPU LEVEL override
to the level its CPU LEVEL box chose; the next select restores the DEBUG value; the CPU side's own controller pressing a
button before the lock takes it back (a controller merely plugged in does not); Square on a choosing player's own pad,
both sides being players, hands that side to the CPU (P1's too, 2026-11-22), which the other player then steers.
"""
import json
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
ENTRY, PORTRAIT_UPLOAD = 0x800A8C00, 0x80092100
SCREEN, CURSORS = 0x80096CBC, 0x80096EFC
MARKER, OVERRIDE, STATE = 0x8002ED48, 0x800527FC, 0x8001F7DE
RETURN = 0x80001000
SETUP, CHOOSING, STAGE = 0, 1, 3
C_CHOOSING, C_COMMAND, C_DECIDED = 1, 2, 3
RIGHT, TRIANGLE, CROSS, SQUARE = 0x2000, 0x10, 0x40, 0x80
NO_PAD, ANALOG = 0x00FF, 0x7300
P1CPU = 0x10


class VersusCpu(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import relayout
        import select_soundtrack as ss
        plan = json.loads((ROOT / 'BAG2_build/generated/c_source/plan.json').read_text())
        region = plan['functions']['regions']['CE_DebugSelect_Update']
        assert region['address'] == '800A8C00'
        cls.code = bytes.fromhex(region['bytes'])
        parts = ss.compile_package()
        cls.resident = [(ss.GAPS[n][0], ss.RESIDENT[n]) for n in ss.RESIDENT_GAPS]
        cls.resident += parts                                       # row 212's parts: vs_open / vs_keep (2026-11-23)
        cls.L = staticmethod(relayout.linked)
        import soundtrack_pick
        import soundtrack_songs
        cls.saved_level = soundtrack_pick.song_ram() + 4 + soundtrack_songs.CPU_LEVEL_AT   # the save tail's byte

    def machine(self, game_type=2, marker=0, state=CHOOSING, p1=C_DECIDED, p2=C_CHOOSING, pad1=ANALOG, pad2=NO_PAD,
                held=0, pressed=0, held2=0x1111, pressed2=0x2222, cpu=1, saved=0, override=(0xFF, 0xFF), level=(0, 70),
                kept=0):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        put = lambda a, d: u.mem_write(a & 0x1FFFFF, d)
        put(ENTRY, self.code)
        for a, d in self.resident:
            put(a, d)
        put(PORTRAIT_UPLOAD, struct.pack('<2I', 0x03E00008, 0))
        self.uploads = []
        from unicorn.mips_const import UC_MIPS_REG_A0
        u.hook_add(UC_HOOK_CODE, lambda uc, a, s, d: self.uploads.append(uc.reg_read(UC_MIPS_REG_A0)), begin=PORTRAIT_UPLOAD,
                   end=PORTRAIT_UPLOAD)
        for a in {0x8005E6A4, self.L(0x8005E6A4)}:                 # the slot reads the Studio address
            put(a, struct.pack('<h', game_type))
        put(MARKER, bytes((marker,)))
        put(SCREEN, struct.pack('<i', state))
        for side, (st, lv) in enumerate(((p1, level[0]), (p2, level[1]))):
            put(CURSORS + side * 0x20 + 0x1D, bytes((lv, st)))
        self.pads_at = self.L(0x8005FD60)                          # the resident code reads the relinked pads
        put(self.pads_at, struct.pack('<8H', held, pressed, 0, 0, held2, pressed2, 0, 0))
        put(self.L(0x800606FC), struct.pack('<2H', pad1, pad2))
        put(STATE, bytes((cpu, saved)))
        put(OVERRIDE, bytes(override))
        put(self.saved_level, bytes((kept,)))
        self.u = u
        return self

    def go(self):
        from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP
        self.u.reg_write(UC_MIPS_REG_RA, RETURN)
        self.u.reg_write(UC_MIPS_REG_SP, 0x801FF000)
        self.u.emu_start(ENTRY, RETURN, count=40000)
        return self

    def get(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFF, n))

    def pads(self):
        p = struct.unpack('<8H', self.get(self.pads_at, 16))
        return p[:2] + p[4:6]

    def cpu(self):
        return self.get(STATE, 1)[0]

    def test_every_versus_select_starts_with_p2_waiting(self):
        for pad2 in (NO_PAD, ANALOG):
            self.machine(state=SETUP, p1=C_CHOOSING, p2=C_CHOOSING, pad2=pad2, pressed2=0, cpu=0).go()
            self.assertEqual(self.cpu(), 3, pad2)
        # and it keeps waiting while P1 chooses, controller 1 being P1's, controller 2's samples not reaching P2
        self.machine(p1=C_CHOOSING, cpu=3, pad2=ANALOG, pressed2=0, held=RIGHT, pressed=CROSS).go()
        self.assertEqual(self.cpu(), 3)
        self.assertEqual(self.pads(), (RIGHT, CROSS, 0, 0))

    def test_p1s_choice_gives_p2_to_the_cpu_and_controller_1_steers_it(self):
        for pad2, pressed2 in ((NO_PAD, 0x2222), (ANALOG, 0)):     # no controller 2, or one that pressed nothing
            self.machine(cpu=3, pad2=pad2, pressed2=pressed2, held=RIGHT, pressed=RIGHT).go()
            self.assertEqual(self.cpu(), 1, pad2)
            self.assertEqual(self.pads(), (0, 0, RIGHT, RIGHT))

    def test_the_last_cpu_level_is_kept_in_the_save_tail(self):
        # every select opens both CPU LEVEL boxes on the kept level (30 on a card that never had one)
        for kept, want in ((0, 30), (60, 60), (95, 30), (5, 30)):
            self.machine(state=SETUP, p1=C_CHOOSING, p2=C_CHOOSING, pad2=NO_PAD, cpu=0, level=(0, 0), kept=kept).go()
            self.assertEqual((self.get(CURSORS + 0x1D, 1)[0], self.get(CURSORS + 0x3D, 1)[0]), (want, want), kept)
        # a CPU locked at a level keeps it there for the card
        self.machine(p2=C_DECIDED, level=(0, 80), kept=30).go()
        self.assertEqual(self.get(self.saved_level, 1)[0], 80)

    def test_the_last_versus_dancers_are_kept_and_reopened(self):
        # 2026-11-23 (user: "the previous selected character in versus mode should persist when going back into the
        # versus screen"): the stage select keeps both cursors' cells (+ 1) in the save tail, RANDOM's (23) too
        import soundtrack_pick
        import soundtrack_songs
        last = soundtrack_pick.song_ram() + 4 + soundtrack_songs.VS_LAST_AT
        chars = self.L(0x8005FB90)
        m = self.machine(state=STAGE, p2=C_DECIDED, cpu=2)
        m.u.mem_write(CURSORS + 0x1A & 0x1FFFFF, bytes((21,)))
        m.u.mem_write(CURSORS + 0x3A & 0x1FFFFF, bytes((23,)))
        m.u.mem_write(last & 0x1FFFFF, bytes((0, 0, 0x5A)))
        m.go()
        self.assertEqual(self.get(last, 3), bytes((22, 24, 0x5A)))     # the command difficulties (byte 3) untouched
        # the next select's setup puts them where SelectCursors_Setup opens the cursors; none kept: g_PlayerCharacter as is
        for kept, want in ((bytes((22, 24)), (21, 23)), (bytes((0, 0)), (5, 7))):
            m = self.machine(state=SETUP, p1=C_CHOOSING, p2=C_CHOOSING, pad2=NO_PAD, cpu=0)
            m.u.mem_write(last & 0x1FFFFF, kept)
            m.u.mem_write(chars & 0x1FFFFF, struct.pack('<2i', 5, 7))
            m.go()
            self.assertEqual(struct.unpack('<2i', self.get(chars, 8)), want, kept)

    def test_the_cpus_choice_locks_it_at_its_cpu_level(self):
        self.machine(p2=C_DECIDED, level=(0, 70)).go()
        self.assertEqual(self.get(STATE, 2), bytes((2, 0xFF)))
        self.assertEqual(self.get(OVERRIDE, 2), bytes((0xFF, 70)))
        # the CPU LEVEL box's level overrides a DEBUG level, which is kept and put back afterwards
        self.machine(p2=C_DECIDED, override=(0xFF, 30), level=(0, 90)).go()
        self.assertEqual((self.get(STATE, 2), self.get(OVERRIDE + 1, 1)[0]), (bytes((2, 30)), 90))

    def test_a_locked_cpu_ignores_its_controller(self):
        self.machine(state=STAGE, p2=C_DECIDED, pad2=ANALOG, cpu=2, saved=0xFF, override=(0xFF, 50), held=RIGHT).go()
        self.assertEqual(self.cpu(), 2)
        self.assertEqual(self.pads(), (RIGHT, 0, 0, 0))
        self.assertEqual(self.get(OVERRIDE + 1, 1)[0], 50)

    def test_a_new_select_restores_the_override(self):
        for game_type in (1, 2):
            for cpu, side in ((2, 1), (P1CPU | 2, 0)):
                ov = [0xFF, 0xFF]
                ov[side] = 50
                self.machine(game_type=game_type, state=SETUP, p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, pressed2=0,
                             cpu=cpu, saved=0xFF, override=tuple(ov)).go()
                self.assertEqual(self.get(OVERRIDE, 2), b'\xff\xff', (game_type, cpu))
                self.assertEqual(self.cpu(), 3 if game_type == 2 else 0, (game_type, cpu))

    def test_the_cpu_sides_controller_takes_it_back_before_the_lock(self):
        for cpu in (3, 1):                                          # waiting, or the CPU not yet locked
            self.machine(pad2=ANALOG, cpu=cpu, held=RIGHT, pressed=RIGHT).go()
            self.assertEqual(self.cpu(), 0, cpu)
            self.assertEqual(self.pads(), (RIGHT, RIGHT, 0, 0), cpu)    # that press only joins
        # a player's samples stay its own
        self.machine(pad2=ANALOG, cpu=0, p1=C_CHOOSING, held=RIGHT, pressed=RIGHT).go()
        self.assertEqual((self.cpu(), self.pads()), (0, (RIGHT, RIGHT, 0x1111, 0x2222)))
        # P1 as the CPU: controller 1's press takes it back
        self.machine(p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, cpu=P1CPU | 1, held=0, pressed=CROSS, pressed2=0).go()
        self.assertEqual((self.cpu(), self.pads()[:2]), (0, (0, 0)))

    def test_square_hands_a_choosing_players_side_to_the_cpu(self):
        # P2's player
        self.machine(p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, cpu=0, pressed=0, held2=0, pressed2=SQUARE).go()
        self.assertEqual(self.cpu(), 1)
        self.assertEqual(self.pads()[3], 0)
        # P1's player, P2 a player too
        self.machine(p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, cpu=0, held=0, pressed=SQUARE, held2=RIGHT,
                     pressed2=RIGHT).go()
        self.assertEqual(self.cpu(), P1CPU | 1)
        self.assertEqual(self.pads(), (0, 0, RIGHT, RIGHT))         # P2 still steers itself
        # not once the cursor is confirmed, and not while the other side is the CPU or waiting
        for p1, cpu in ((C_COMMAND, 0), (C_DECIDED, 0), (C_CHOOSING, 3), (C_CHOOSING, 1)):
            self.machine(p1=p1, p2=C_CHOOSING, pad2=NO_PAD, cpu=cpu, pressed=SQUARE, pressed2=0).go()
            self.assertNotEqual(self.cpu() & P1CPU, P1CPU, (p1, cpu))

    def test_p1_as_the_cpu_is_steered_and_locked_by_controller_2(self):
        # P2 decided: controller 2 steers P1's cursor
        self.machine(p1=C_CHOOSING, p2=C_DECIDED, pad2=ANALOG, cpu=P1CPU | 1, held=0, pressed=0, held2=RIGHT,
                     pressed2=RIGHT).go()
        self.assertEqual(self.cpu(), P1CPU | 1)
        self.assertEqual(self.pads(), (RIGHT, RIGHT, 0, 0))
        # before P2 decides, nobody steers P1
        self.machine(p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, cpu=P1CPU | 1, pressed=0, held2=RIGHT,
                     pressed2=RIGHT).go()
        self.assertEqual(self.pads(), (0, 0, RIGHT, RIGHT))
        # P1's choice locks it at its level, into P1's override
        self.machine(p1=C_DECIDED, p2=C_DECIDED, pad2=ANALOG, cpu=P1CPU | 1, pressed=0, pressed2=0, level=(60, 0),
                     override=(30, 0xFF)).go()
        self.assertEqual((self.get(STATE, 2), self.get(OVERRIDE, 2)), (bytes((P1CPU | 2, 30)), bytes((60, 0xFF))))
        # Triangle on P1's grid steps P2 back
        self.machine(p1=C_CHOOSING, p2=C_DECIDED, pad2=ANALOG, cpu=P1CPU | 1, pressed=0, held2=0, pressed2=TRIANGLE).go()
        self.assertEqual(self.get(CURSORS + 0x20 + 0x1E, 1)[0], C_CHOOSING)
        self.assertEqual(self.uploads, [CURSORS + 0x20])

    def test_other_selects_are_untouched(self):
        for game_type, marker in ((1, 0), (3, 0), (4, 0), (2, 5), (2, 4)):
            self.machine(game_type=game_type, marker=marker, held=RIGHT, pressed=RIGHT, cpu=1).go()
            self.assertEqual(self.cpu(), 0, (game_type, marker))
            self.assertEqual(self.pads(), (RIGHT, RIGHT, 0x1111, 0x2222))

    def test_back_on_the_stage_select_goes_to_the_cpus_choice(self):
        for state in (STAGE, 4):
            self.machine(state=state, p2=C_DECIDED, cpu=2, saved=0xFF, override=(0xFF, 50), held=TRIANGLE | RIGHT,
                         pressed=TRIANGLE | CROSS).go()
            self.assertEqual(self.pads(), (TRIANGLE | RIGHT, CROSS, 0, TRIANGLE), state)
            self.assertEqual((self.cpu(), self.get(OVERRIDE + 1, 1)[0]), (2, 50), state)
        # P1 as the CPU: controller 2's back button is P1's
        self.machine(state=STAGE, p1=C_DECIDED, p2=C_DECIDED, pad2=ANALOG, cpu=P1CPU | 2, saved=0xFF,
                     override=(50, 0xFF), held=0, pressed=0, held2=RIGHT, pressed2=TRIANGLE | CROSS).go()
        self.assertEqual(self.pads(), (0, TRIANGLE, RIGHT, CROSS))

    def test_the_cpus_dancer_open_again_unlocks_and_its_player_steers_it(self):
        for saved in (0xFF, 30):
            self.machine(p2=C_CHOOSING, cpu=2, saved=saved, override=(0xFF, 50), held=RIGHT, pressed=RIGHT).go()
            self.assertEqual((self.cpu(), self.get(OVERRIDE + 1, 1)[0]), (1, saved))
            self.assertEqual(self.pads(), (0, 0, RIGHT, RIGHT))
            self.machine(p2=C_DECIDED, cpu=1, saved=0, override=(0xFF, saved), level=(0, 40)).go()
            self.assertEqual((self.get(STATE, 2), self.get(OVERRIDE + 1, 1)[0]), (bytes((2, saved)), 40))

    def test_triangle_on_the_cpus_grid_steps_its_player_back(self):
        self.machine(pressed=TRIANGLE).go()
        self.assertEqual(self.get(CURSORS + 0x1E, 1)[0], C_CHOOSING)
        self.assertEqual(self.uploads, [CURSORS])
        self.assertEqual(self.pads()[1] & TRIANGLE, 0)
        self.assertEqual(self.pads()[2:], (0, 0))


if __name__ == '__main__':
    unittest.main()
