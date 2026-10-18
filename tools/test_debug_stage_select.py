"""Execute the actual generated MIPS helper with branch and R3000 load delays."""
import struct
import unittest

from build_debug_menu import VIEWER_FLAG
from build_debug_stage_select import generate, STUB, VIEWER_HANDLER, GAMEFLOW_INIT
from build_random_rivals import TABLE


def execute(flag, character, costume):
    _, code = generate()
    memory = {}

    def put(address, value, size=1):
        for i in range(size):
            memory[address + i] = (value >> (8 * i)) & 255

    def get(address, size):
        return sum(memory.get(address + i, 0) << (8 * i) for i in range(size))

    put(VIEWER_FLAG, flag)
    put(0x8005FB90, character, 4); put(0x8005FB58, costume)
    for i in range(68):
        put(TABLE + i, 0x55)
    original = dict(memory)
    registers = [0] * 32
    pc, pending_load, pending_branch = STUB, None, None
    for _ in range(100):
        if pc in (VIEWER_HANDLER, GAMEFLOW_INIT):
            return pc, memory, original
        if not STUB <= pc < STUB + len(code):
            raise AssertionError(f'Unexpected control target {pc:08X}')
        w = struct.unpack_from('<I', code, pc - STUB)[0]
        op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
        imm = w & 0xFFFF; signed = imm - 0x10000 if imm & 0x8000 else imm
        write, load, branch = None, None, None
        address = (registers[rs] + signed) & 0xFFFFFFFF
        if w == 0:
            pass
        elif op == 15:
            write = rt, imm << 16
        elif op == 9:
            write = rt, address
        elif op in (35, 36):
            load = rt, get(address, 4 if op == 35 else 1)
        elif op in (40, 43):
            put(address, registers[rt], 4 if op == 43 else 1)
        elif op in (4, 5):
            taken = (registers[rs] == registers[rt]) == (op == 4)
            branch = (pc + 4 + signed * 4) & 0xFFFFFFFF if taken else pc + 8
        elif op == 2:
            branch = ((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
        else:
            raise AssertionError(f'Unhandled instruction {w:08X}')
        # The immediately following instruction executed with the old register.
        if pending_load and pending_load[0]:
            registers[pending_load[0]] = pending_load[1]
        if write and write[0]:
            registers[write[0]] = write[1]
        pc = pending_branch if pending_branch is not None else pc + 4
        pending_load, pending_branch = load, branch
    raise AssertionError('Helper did not return/dispatch within 100 instructions')


class StageSelectTests(unittest.TestCase):
    def test_regular_and_viewer_modes_are_unchanged(self):
        for flag in (0, 1):
            target, memory, original = execute(flag, 2, 1)
            self.assertEqual(target, VIEWER_HANDLER)
            self.assertEqual(memory, original)

    def test_every_opponent_and_frida_keep_human_heat(self):
        for character, costume in [(c, s) for c in range(18) for s in (0, 1)] + [(0, 2)]:
            with self.subTest(character=character, costume=costume):
                target, memory, original = execute(2, character, costume)
                self.assertEqual(target, GAMEFLOW_INIT)
                expected = 19 if costume == 2 else character
                self.assertEqual(memory[VIEWER_FLAG], 0)
                self.assertEqual([memory[0x8005FB90 + i] for i in range(4)], [0] * 4)
                self.assertEqual(memory[0x8005FB58], 0)
                self.assertEqual(memory[0x8005FBB8], 0)
                self.assertEqual(memory[0x8005FC7C], 0)
                for i in range(68):
                    self.assertEqual(memory[TABLE + i], expected if i in (0, 17, 34, 51) else original[TABLE + i])


if __name__ == '__main__':
    unittest.main()
