"""Tests for tools/stage11_view.py (NEW CE, 2026-11-15): BAG2's stage-11 rider rules on Robo-Z (1G)'s stage.

    python -m unittest test_stage11_view
"""
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import stage11_view as V


class Selection(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import hamm_studio as hs
        cls.plan = hs.Plan()
        cls.picks, cls.report = V.select(cls.plan)

    def test_every_patch_is_an_offset_change_of_a_kind_or_scale_read(self):
        for name, a, old, new, why in self.picks:
            self.assertEqual(old & ~0xFFFF, new & ~0xFFFF, (name, hex(a)))           # same op, base, target
            if old >> 26 == 0x24:                                                  # lbu rK, 0(rP) -> 3
                self.assertEqual((old & 0xFFFF, new & 0xFFFF), (0, V.KIND_VIEW), (name, hex(a)))
            else:                                                                  # lh rS, 4(rP) -> 6
                self.assertEqual(old >> 26, 0x21, (name, hex(a)))
                self.assertEqual((old & 0xFFFF, new & 0xFFFF), (4, V.SCALE_VIEW), (name, hex(a)))

    def test_no_group_c_kind_read_is_patched(self):
        import json
        doc = json.loads(V.SITES.read_text())
        rows = V.components(self.plan)
        patched = {(n, a) for n, a, *_ in self.picks}
        for mod in doc:
            if mod['code'].startswith('row4 '):
                continue
            name = V.MAIN if mod['code'] == 'EXE' else rows[int(mod['code'].split()[0][3:])]
            base = int(next(c['base'] for c in self.plan.m['components'] if c['name'] == name), 16)
            size = next(c['size'] for c in self.plan.m['components'] if c['name'] == name)
            code = V.Code(base, self.plan.get(name, base, size))
            for t in mod['tests']:
                if t['group'] != 'c':
                    continue
                e = V.eleven_successor(code, int(t['cmp'], 16))
                if not e or e[2] is None:
                    continue
                d = V.def_of(code, int(t['cmp'], 16), e[2])
                if d:
                    self.assertNotIn((name, d[0]), patched, (name, t['cmp']))

    def test_costume_2_overlays_get_the_same_words(self):
        rows = V.components(self.plan)
        by = {}
        for name, a, old, new, _ in self.picks:
            by.setdefault(name, set()).add((a, old, new))
        for row in range(87, 123):
            if row + V.COSTUME2 in rows:
                self.assertEqual(by.get(rows[row]), by.get(rows[row + V.COSTUME2]), row)

    def test_coverage(self):
        names = {n for n, *_ in self.picks}
        self.assertIn(V.MAIN, names)
        self.assertEqual(len([n for n in names if n != V.MAIN]), 70)       # 72 overlays - Capoeira costume 2 (no component)
        self.assertEqual(self.report.get('no_component'), [161, 162])
        exe = [a for n, a, *_ in self.picks if n == V.MAIN]
        self.assertEqual(len(exe), 15)
        heat = sorted(a for n, a, *_ in self.picks if n == 'Heat - Costume 1 - P1')
        for a in (0x801CD628, 0x801CD6AC, 0x801CD730, 0x801CD708):           # Heat's rider sizes (STAGE11_SITES.md)
            self.assertIn(a, heat)

    def test_unsafe_side_index_tests_are_left_alone(self):
        for code, cmp_at, why in self.report['skipped']:
            if 'actor[side]' in why:
                self.assertTrue(code.split()[1] in ('Comet', 'Sushi'), code)

    def test_loader_edits(self):
        exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
        for a, (old, new) in V.LOADER_EDITS.items():
            self.assertEqual(struct.unpack_from('<I', exe, a - 0x80010000 + 0x800)[0], old)
            self.assertEqual(old & ~0xFC000000, new & ~0xFC000000)               # same registers and offset
            self.assertEqual(new >> 26, 0x2B)                                    # sw


class CapoeiraCostume2(unittest.TestCase):
    def test_costume_2_loads_the_patched_costume_1_rows(self):
        """The only dancer rows without a Studio component are BAG2 Capoeira's costume 2 (161/162). They hold Strike
        (1G)'s packages since his port; every reader of 161/162 is redirected to 89/90 (the costume-1 overlays, whose
        Studio components take the view words), so costume 2 runs the patched code (2026-11-15)."""
        import hamm_studio as hs
        import port_registry
        import stage11_view as V
        _, report = V.select(hs.Plan())
        self.assertEqual(sorted(report.get('no_component', [])), [161, 162])
        aliases = port_registry.row_table()
        self.assertEqual((aliases.get(161), aliases.get(162)), (89, 90))


class Stage11Init(unittest.TestCase):
    """BAG2 Robo-Z Gold's INIT sets the view (+3 = 11, +6 = +4) and keeps the retail clear (robo1_studio 1c)."""
    def test_init_view_words(self):
        import robo1_studio as S
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
        text = [f'{i.mnemonic} {i.op_str}' for i in md.disasm(S.view_words(), S.CLEAR)]
        self.assertEqual(len(text), (S.CLEAR_END - S.CLEAR) // 4)
        for off in S.CLEAR_OFFSETS:
            self.assertIn(f'sb $zero, {off - 0x10000:#x}($v1)'.replace('0x-', '-0x'), text)
        self.assertEqual(text[0], 'lui $v1, 0x801f')                          # v1 kept for the retail delay slot 801DB488
        self.assertIn('sb $t5, 3($t4)', text)
        self.assertIn('sh $t6, 6($t4)', text)

    def test_init_runs_the_same_clear(self):
        """unicorn: retail and edited 801DB3FC..801DB47B leave the same bytes, a0 and v1; the edit adds the view."""
        import robo1_studio as S
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_V1, UC_MIPS_REG_S2, UC_MIPS_REG_S6
        P = lambda a: a & 0x1FFFFFFF
        stage = 0x80130000

        def run(words):
            mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
            mu.mem_map(0, 0x200000)
            mu.mem_write(P(S.CLEAR), words)
            mu.mem_write(P(0x801EA050), b'\xAA' * 0x20)
            mu.mem_write(P(0x8005E6A4), struct.pack('<H', 2))
            mu.mem_write(P(0x8008A2C8), struct.pack('<I', stage))
            mu.mem_write(P(stage), bytes([11, 1, 2, 0x55]) + struct.pack('<hh', 820, 0x1234))
            mu.reg_write(UC_MIPS_REG_S2, 0x80090000); mu.reg_write(UC_MIPS_REG_S6, 0x80060000)
            mu.emu_start(S.CLEAR, S.CLEAR_END)
            return (mu.mem_read(P(0x801EA050), 0x20), mu.reg_read(UC_MIPS_REG_A0), mu.reg_read(UC_MIPS_REG_V1),
                    bytes(mu.mem_read(P(stage), 8)))
        retail, edited = run(S.CLEAR_RETAIL), run(S.view_words())
        self.assertEqual(retail[:3], edited[:3])
        self.assertEqual(retail[3], bytes([11, 1, 2, 0x55]) + struct.pack('<hh', 820, 0x1234))
        self.assertEqual(edited[3], bytes([11, 1, 2, 11]) + struct.pack('<hh', 820, 820))


if __name__ == '__main__':
    unittest.main()
