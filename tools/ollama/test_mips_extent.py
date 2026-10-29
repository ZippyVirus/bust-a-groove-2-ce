"""Regression tests for complete reachable listings, without opening game files."""
import struct
import unittest
from mips_tools import Exe


def executable(words):
    exe = Exe.__new__(Exe)
    exe.base = 0x80010000
    exe.text = struct.pack("<" + "I" * len(words), *words)
    exe.end = exe.base + len(exe.text)
    return exe


class ExtentTests(unittest.TestCase):
    def test_branch_past_early_return(self):
        # beq a0,zero,+3; nop; jr ra; nop; jr ra; nop
        exe = executable([0x10800003, 0, 0x03E00008, 0, 0x03E00008, 0])
        self.assertEqual(exe.function_end(exe.base), exe.base + 16)
        self.assertEqual(exe.function_extent(exe.base), exe.base + 24)

    def test_call_target_not_followed(self):
        exe = executable([0x0C010000, 0, 0x03E00008, 0])
        self.assertEqual(exe.function_extent(exe.base), exe.end)

    def test_saved_return_register_excludes_next_routine(self):
        # jr t3; nop; [next routine] jr ra; nop
        exe = executable([0x01600008, 0, 0x03E00008, 0])
        self.assertEqual(exe.function_end(exe.base), exe.base + 16)
        self.assertEqual(exe.function_extent(exe.base), exe.base + 8)

    def test_loop_and_return(self):
        exe = executable([0x1480FFFF, 0, 0x03E00008, 0])
        self.assertEqual(exe.function_extent(exe.base), exe.end)

    def test_jump_forward(self):
        exe = executable([0x08004004, 0, 0, 0, 0x03E00008, 0])
        self.assertEqual(exe.function_extent(exe.base), exe.end)

    def test_unknown_extent_is_rejected(self):
        exe = executable([0x10800040, 0, 0x03E00008, 0])
        self.assertIsNone(exe.function_extent(exe.base))
        self.assertIsNone(exe.function_extent(exe.base + 1))
        exe = executable([0, 0, 0x03E00008, 0])
        self.assertIsNone(exe.function_extent(exe.base, limit=3))
        self.assertIsNone(executable([0, 0]).function_extent(0x80010000))


if __name__ == "__main__":
    unittest.main()
