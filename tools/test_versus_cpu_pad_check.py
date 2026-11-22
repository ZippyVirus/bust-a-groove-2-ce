"""Tests for tools/versus_cpu_pad_check.py (VERSUS against the CPU: the pause check needs controller 1 only).

Runs the retail routine (from the Studio baseline) and the new code on unicorn at both sites with every mode / CPU lock
/ controller combination: the new code agrees with retail everywhere except VERSUS with P2 locked as the CPU, where it
reads controller 1 alone (connected and pressed buttons).
"""
import itertools
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools' / 'combat'))
import versus_cpu_pad_check as v

BASES = {'Game Flow': 0x8008F6C0, 'Main Executable': 0x80010000}
GAME_TYPE, ACTIVE_SIDE, PADS, PAD_STATUS, VERSUS_CPU = 0x8005E6A4, 0x8005FBB8, 0x8005FD60, 0x800606FC, 0x8001F7DE
OUT, RETURN = 0x80100000, 0x80001000
STATUSES = (0x4100, 0x7300, 0x00FF, 0x2300, 0x4101)     # digital, analog, missing, mouse, digital with an error


def baseline(name):
    return (ROOT / f'BAG2_build/generated/ghidra/baseline/{name}.bin').read_bytes()


def run(code, site, game_type, side, cpu, s0, s1):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
    from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_A0, UC_MIPS_REG_V0
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
    u.mem_map(0, 0x200000)
    put = lambda a, d: u.mem_write(a & 0x1FFFFF, d)
    put(site, code)
    put(GAME_TYPE, struct.pack('<h', game_type))
    put(ACTIVE_SIDE, struct.pack('<b', side))
    put(PADS, struct.pack('<8H', 0, 0x0040, 0, 0, 0, 0x0800, 0, 0))      # pressed: Cross on 1, Start on 2
    put(PAD_STATUS, struct.pack('<2H', s0, s1))
    put(VERSUS_CPU, bytes((cpu,)))
    put(OUT, b'\xAA' * 4)
    u.reg_write(UC_MIPS_REG_RA, RETURN)
    u.reg_write(UC_MIPS_REG_SP, 0x801FF000)
    u.reg_write(UC_MIPS_REG_A0, OUT)
    u.emu_start(site, RETURN, count=1000)
    return u.reg_read(UC_MIPS_REG_V0), struct.unpack('<I', bytes(u.mem_read(OUT & 0x1FFFFF, 4)))[0]


class PadCheck(unittest.TestCase):
    def cases(self):
        return itertools.product((1, 2, 3), (0, 1), (0, 1, 2), STATUSES, STATUSES)

    def test_new_code_matches_retail_except_versus_against_the_cpu(self):
        for name, site in v.SITES.items():
            retail = baseline(name)[site - BASES[name]:][:v.WORDS * 4]
            new = v.code(site)
            for game_type, side, cpu, s0, s1 in self.cases():
                got = run(new, site, game_type, side, cpu, s0, s1)
                if game_type == 2 and cpu == 2:
                    ok = int(s0 & 0xFF == 0 and s0 >> 12 in (4, 7))
                    self.assertEqual(got, (ok, 0x0040), (name, side, hex(s0), hex(s1)))
                else:
                    self.assertEqual(got, run(retail, site, game_type, side, cpu, s0, s1),
                                     (name, game_type, side, cpu, hex(s0), hex(s1)))

    def test_versus_cpu_without_controller_2_is_connected(self):
        for name, site in v.SITES.items():
            self.assertEqual(run(v.code(site), site, 2, 0, 2, 0x4100, 0x00FF), (1, 0x0040))
            # before the lock (or VERSUS with two players) controller 2 is still required, as retail
            self.assertEqual(run(v.code(site), site, 2, 0, 1, 0x4100, 0x00FF)[0], 0)

    def test_fits_the_retail_routine_and_keeps_one_lui_per_global(self):
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 + capstone.CS_MODE_LITTLE_ENDIAN)
        for name, site in v.SITES.items():
            code = v.code(site)
            self.assertEqual(len(code), v.WORDS * 4)
            ins = list(md.disasm(code, site))
            luis = [i for i in ins if i.mnemonic == 'lui']
            self.assertEqual(len(luis), 5, name)       # g_GameType, g_ActiveSide, VERSUS_CPU, g_Pad, g_PadStatus


class CompiledGameFlowCopy(unittest.TestCase):
    """Game Flow's copy is compiled C on the combat rebalance branch (decomp/game_flow/match_judge/retry_menu.c
    Pad_PressedConnected, 2026-11-22 merge): it gives the executable copy's new results in every case."""
    @classmethod
    def setUpClass(cls):
        import tempfile
        import test_match_judge_decomp as M
        cls.M = M
        _, cls.gf, cls.main = M.images(Path(tempfile.mkdtemp(prefix='padcheck_')))

    def test_same_as_the_executable_copy(self):
        M, site = self.M, v.SITES['Main Executable']
        new = v.code(site)
        for game_type, side, cpu, s0, s1 in PadCheck.cases(None):
            want = run(new, site, game_type, side, cpu, s0, s1)
            m = M.Machine(self.gf, self.main, entry=M.SYMBOLS['Pad_PressedConnected'], stop=M.RET)
            m.run(dict(mem=[(GAME_TYPE, game_type, 2), (ACTIVE_SIDE, side, 1), (PADS + 2, 0x0040, 2),
                            (PADS + 10, 0x0800, 2), (PAD_STATUS, s0, 2), (PAD_STATUS + 2, s1, 2), (VERSUS_CPU, cpu, 1),
                            (OUT, 0xAAAAAAAA, 4)],
                       regs={M.R.UC_MIPS_REG_A0: OUT}), [])
            got = (m.uc.reg_read(M.R.UC_MIPS_REG_V0), m.r(OUT, 4))
            self.assertEqual(got, want, (game_type, side, cpu, hex(s0), hex(s1)))


if __name__ == '__main__':
    unittest.main()
