"""Tests for VERSUS without a second controller (decomp/character_select/readable/character_select/versus_cpu.c).

Runs the compiled routine from the C plan (BAG2_build/generated/c_source/plan.json, region CE_DebugSelect_Update at
800A8C00, Studio addresses) in unicorn: P2 becomes the CPU without controller 2, controller 1 steers P2 once P1 has
decided, P2's choice locks the CPU and sets the P2 CPU LEVEL override, the next select restores it, and a controller
plugged in before the lock gives P2 back.
"""
import json
import struct
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ENTRY, PORTRAIT_UPLOAD = 0x800A8C00, 0x80092100
SCREEN, CURSORS, PADS, PAD_STATUS2 = 0x80096CBC, 0x80096EFC, 0x8005FD60, 0x800606FE
GAME_TYPE, MARKER, OVERRIDE, STATE = 0x8005E6A4, 0x8002ED48, 0x800527FC, 0x8001F7DE
RETURN = 0x80001000
SETUP, CHOOSING, STAGE = 0, 1, 3
C_CHOOSING, C_COMMAND, C_DECIDED = 1, 2, 3
RIGHT, TRIANGLE, CROSS = 0x2000, 0x10, 0x40
NO_PAD, ANALOG = 0x00FF, 0x7300


class VersusCpu(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        plan = json.loads((ROOT / 'BAG2_build/generated/c_source/plan.json').read_text())
        region = plan['functions']['regions']['CE_DebugSelect_Update']
        assert region['address'] == '800A8C00'
        cls.code = bytes.fromhex(region['bytes'])

    def machine(self, game_type=2, marker=0, state=CHOOSING, p1=C_DECIDED, p2=C_CHOOSING, pad2=NO_PAD,
                held=0, pressed=0, cpu=0, saved=0, override=0xFF):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, 0x200000)
        put = lambda a, d: u.mem_write(a & 0x1FFFFF, d)
        put(ENTRY, self.code)
        put(PORTRAIT_UPLOAD, struct.pack('<2I', 0x03E00008, 0))
        self.uploads = []
        u.hook_add(UC_HOOK_CODE, lambda uc, a, s, d: self.uploads.append(a), begin=PORTRAIT_UPLOAD, end=PORTRAIT_UPLOAD)
        put(GAME_TYPE, struct.pack('<h', game_type))
        put(MARKER, bytes((marker,)))
        put(SCREEN, struct.pack('<i', state))
        put(CURSORS + 0x1E, bytes((p1,)))
        put(CURSORS + 0x20 + 0x1E, bytes((p2,)))
        put(PADS, struct.pack('<8H', held, pressed, 0, 0, 0x1111, 0x2222, 0, 0))   # controller 2 noise
        put(PAD_STATUS2, struct.pack('<H', pad2))
        put(STATE, bytes((cpu, saved)))
        put(OVERRIDE, bytes((0xFF, override)))
        self.u = u
        return self

    def go(self):
        from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP
        self.u.reg_write(UC_MIPS_REG_RA, RETURN)
        self.u.reg_write(UC_MIPS_REG_SP, 0x801FF000)
        self.u.emu_start(ENTRY, RETURN, count=20000)
        return self

    def get(self, a, n):
        return bytes(self.u.mem_read(a & 0x1FFFFF, n))

    def pads(self):
        return struct.unpack('<8H', self.get(PADS, 16))

    def test_without_controller_2_controller_1_steers_p2_after_p1(self):
        self.machine(held=RIGHT, pressed=RIGHT).go()
        self.assertEqual(self.get(STATE, 1)[0], 1)
        self.assertEqual(self.pads()[:2] + self.pads()[4:6], (0, 0, RIGHT, RIGHT))

    def test_before_p1_decides_controller_1_is_p1_and_controller_2_is_ignored(self):
        for p1 in (C_CHOOSING, C_COMMAND):
            self.machine(p1=p1, held=RIGHT, pressed=CROSS).go()
            self.assertEqual(self.pads()[:2] + self.pads()[4:6], (RIGHT, CROSS, 0, 0), p1)

    def test_p2_chosen_locks_the_cpu_and_sets_its_level(self):
        self.machine(p2=C_DECIDED).go()
        self.assertEqual(self.get(STATE, 2), bytes((2, 0xFF)))
        self.assertEqual(self.get(OVERRIDE + 1, 1)[0], 50)
        # a DEBUG level the user set is kept, and restored as it was
        self.machine(p2=C_DECIDED, override=30).go()
        self.assertEqual((self.get(STATE, 2), self.get(OVERRIDE + 1, 1)[0]), (bytes((2, 30)), 30))

    def test_locked_cpu_ignores_a_controller_plugged_in_later(self):
        self.machine(state=STAGE, p2=C_DECIDED, pad2=ANALOG, cpu=2, saved=0xFF, override=50, held=RIGHT).go()
        self.assertEqual(self.get(STATE, 1)[0], 2)
        self.assertEqual(self.pads()[:2] + self.pads()[4:6], (RIGHT, 0, 0, 0))
        self.assertEqual(self.get(OVERRIDE + 1, 1)[0], 50)

    def test_a_new_select_restores_the_override(self):
        for game_type in (1, 2):
            self.machine(game_type=game_type, state=SETUP, p1=C_CHOOSING, p2=C_CHOOSING, pad2=ANALOG, cpu=2,
                         saved=0xFF, override=50).go()
            self.assertEqual((self.get(OVERRIDE + 1, 1)[0], self.get(STATE, 1)[0]), (0xFF, 0), game_type)

    def test_controller_2_before_the_lock_gives_p2_back(self):
        self.machine(pad2=ANALOG, cpu=1, held=RIGHT, pressed=RIGHT).go()
        self.assertEqual(self.get(STATE, 1)[0], 0)
        self.assertEqual(self.pads()[:2] + self.pads()[4:6], (RIGHT, RIGHT, 0x1111, 0x2222))

    def test_other_selects_are_untouched(self):
        for game_type, marker in ((1, 0), (3, 0), (4, 0), (2, 5), (2, 4)):
            self.machine(game_type=game_type, marker=marker, held=RIGHT, pressed=RIGHT, cpu=1).go()
            self.assertEqual(self.get(STATE, 1)[0], 0, (game_type, marker))
            self.assertEqual(self.pads()[:2] + self.pads()[4:6], (RIGHT, RIGHT, 0x1111, 0x2222))

    def test_back_on_the_stage_select_goes_to_the_cpus_choice(self):
        # 2026-11-20 (user: unable to change the CPU after backing out): controller 1's Triangle is P2's there, so the
        # native stage select returns P2's cursor alone; Left/Right/Cross stay controller 1's
        for state in (STAGE, 4):
            self.machine(state=state, p2=C_DECIDED, cpu=2, saved=0xFF, override=50, held=TRIANGLE | RIGHT,
                         pressed=TRIANGLE | CROSS).go()
            p = self.pads()
            self.assertEqual((p[0], p[1], p[4], p[5]), (TRIANGLE | RIGHT, CROSS, 0, TRIANGLE), state)
            self.assertEqual((self.get(STATE, 1)[0], self.get(OVERRIDE + 1, 1)[0]), (2, 50), state)

    def test_the_cpus_dancer_open_again_unlocks_and_controller_1_steers_it(self):
        for saved in (0xFF, 30):
            self.machine(p2=C_CHOOSING, cpu=2, saved=saved, override=50 if saved == 0xFF else saved,
                         held=RIGHT, pressed=RIGHT).go()
            self.assertEqual((self.get(STATE, 1)[0], self.get(OVERRIDE + 1, 1)[0]), (1, saved))
            self.assertEqual(self.pads()[:2] + self.pads()[4:6], (0, 0, RIGHT, RIGHT))
            # and P2's next choice locks it again
            self.machine(p2=C_DECIDED, cpu=1, saved=0, override=saved).go()
            self.assertEqual(self.get(STATE, 2), bytes((2, saved)))

    def test_triangle_on_p2s_grid_steps_p1_back(self):
        self.machine(pressed=TRIANGLE).go()
        self.assertEqual(self.get(CURSORS + 0x1E, 1)[0], C_CHOOSING)
        self.assertEqual(len(self.uploads), 1)
        self.assertEqual(self.pads()[1] & TRIANGLE, 0)
        self.assertEqual(self.pads()[4:6], (0, 0))


if __name__ == '__main__':
    unittest.main()
