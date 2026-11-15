"""Tests for tools/robo1_studio.py (NEW CE, 2026-11-13).

The Robo-Z Gold stage INIT (archive row 241, body 801DB1B8) is executed in unicorn from 801DB290 to its first call
(801DB36C) twice, with the retail bytes and with the edited dispatch, for every game type and identity pair and both
values of g_ActiveSide and g_CE_DebugRoute[0]. Outside a Debug Stage Select match the results must be identical; in
one (game type 1, route 3) the edit must give the VS result.

    python tools/test_robo1_studio.py
"""
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_model_edit as M
import robo1_studio as S

BASE = 0x801DB1B8
INIT, STOP = 0x801DB290, 0x801DB36C
SIDE = 0x801EA08C
GAME_TYPE, ACTIVE, ACTORS, ROUTE = 0x8005E6A4, 0x8005FBB8, 0x80060E30, 0x8002ED48


def stage_body():
    b = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    dbi = M.kids(M.entry(b, 241))[0]
    assert dbi[:4] == b'DBI_'
    return bytearray(dbi[12:])


def run(body, game_type, active, route, p1_id, p2_id, slots=(25, 26)):
    """slots: BRANCH[25], BRANCH[26] (a bound slot's template when its record takes template_branches, else itself);
    BRANCH is the identity for every other id (tools/roster_template_branches.py)."""
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
    from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_A1
    mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
    mu.mem_map(0, 0x200000)                          # kseg0 0x80000000.. is physical 0.. (test_ending_themes.py)
    mu.mem_write((BASE) & 0x1FFFFFFF, bytes(body))
    mu.mem_write((GAME_TYPE) & 0x1FFFFFFF, struct.pack('<h', game_type))
    mu.mem_write((ACTIVE) & 0x1FFFFFFF, bytes([active]))
    mu.mem_write((ROUTE) & 0x1FFFFFFF, bytes([route]))
    mu.mem_write(S.BRANCH & 0x1FFFFFFF, bytes(range(25)) + bytes(slots) + bytes(range(27, 32)))
    p1, p2 = 0x80100000, 0x80100100
    mu.mem_write((ACTORS) & 0x1FFFFFFF, struct.pack('<II', p1, 0) + struct.pack('<I', p2))
    mu.mem_write((p1 + 4) & 0x1FFFFFFF, bytes([p1_id])); mu.mem_write((p2 + 4) & 0x1FFFFFFF, bytes([p2_id]))
    mu.mem_write((SIDE) & 0x1FFFFFFF, b'')
    mu.reg_write(UC_MIPS_REG_SP, 0x801FFF00); mu.reg_write(UC_MIPS_REG_A1, 0)
    from unicorn import UC_HOOK_CODE
    mu.hook_add(UC_HOOK_CODE, lambda uc, a, n, d: uc.emu_stop(), begin=STOP, end=STOP)
    mu.emu_start(INIT, 0, count=200)
    from unicorn.mips_const import UC_MIPS_REG_PC
    assert mu.reg_read(UC_MIPS_REG_PC) == STOP, hex(mu.reg_read(UC_MIPS_REG_PC))
    return mu.mem_read(SIDE & 0x1FFFFFFF, 1)[0]


IDS = ((11, 0), (0, 11), (11, 11), (4, 7), (25, 11), (11, 26), (25, 26), (25, 3), (3, 26))


class Stage11Giants(unittest.TestCase):
    """dispatch2 (2026-11-14): a Robo-Z side (BRANCH[id] == 11) is the giant in game types 1 and 2 (both: side 1); every
    other case keeps the retail result, and a Debug Stage Select match without a Robo-Z keeps the VS rule (2026-11-13)."""
    @classmethod
    def setUpClass(cls):
        cls.retail = stage_body()
        o = S.DISPATCH2 - BASE
        cls.edited = bytearray(cls.retail)
        cls.edited[o:o + S.DISPATCH2_END - S.DISPATCH2] = S.dispatch2_words()
        assert bytes(cls.edited[S.DISPATCH2_END - BASE:S.DONE - BASE]) == S.TAIL_34
        cls.debug = bytearray(cls.retail)
        d = S.DISPATCH - BASE
        cls.debug[d:d + len(S.RETAIL)] = S.dispatch_words()

    def test_guard_accepts_retail_and_the_debug_edit(self):
        self.assertEqual(bytes(self.retail[S.DISPATCH2 - BASE:S.DONE - BASE]), S.retail_dispatch2())
        self.assertEqual(S.retail_dispatch2()[-12:], S.TAIL_34)

    def test_no_load_delay_hazard(self):
        b = S.dispatch2_words()
        w = [struct.unpack_from('<I', b, 4 * k)[0] for k in range(len(b) // 4)]
        for k in range(len(w) - 1):
            op, rt = w[k] >> 26, (w[k] >> 16) & 31
            if op in (32, 33, 35, 36, 37):
                nxt = w[k + 1]
                self.assertNotIn(rt, ((nxt >> 21) & 31, (nxt >> 16) & 31), f'load-use at word {k}')

    def test_without_a_robo_z_the_result_is_retail_or_debug(self):
        for gt in range(-1, 7):
            for active in (0, 1):
                for route in (0, 2, 3):
                    for ids in ((4, 7), (25, 26), (0, 3)):
                        with self.subTest(gt=gt, active=active, route=route, ids=ids):
                            self.assertEqual(run(self.edited, gt, active, route, *ids),
                                             run(self.debug, gt, active, route, *ids))

    def test_robo_z_is_the_giant_on_its_side(self):
        for gt in (1, 2):
            for active in (0, 1):
                for route in (0, 3):
                    for slots, side in (((11, 26), 0), ((25, 11), 1), ((11, 11), 1)):
                        with self.subTest(gt=gt, active=active, route=route, slots=slots):
                            self.assertEqual(run(self.edited, gt, active, route, 25, 26, slots=slots), side)
                    for ids, side in (((11, 3), 0), ((3, 11), 1), ((11, 11), 1), ((11, 26), 0), ((25, 11), 1)):
                        self.assertEqual(run(self.edited, gt, active, route, *ids), side, (gt, ids))

    def test_vs_matches_retail_for_robo_z_gold(self):
        for ids in IDS:
            if 11 in ids and not ({25, 26} & set(ids)):
                self.assertEqual(run(self.edited, 2, 0, 0, *ids), run(self.retail, 2, 0, 0, *ids), ids)

    def test_practice_and_dance_view_unchanged(self):
        for gt in (3, 4):
            for active in (0, 1):
                for ids in IDS:
                    self.assertEqual(run(self.edited, gt, active, 0, *ids), run(self.retail, gt, active, 0, *ids))

    def test_reported_cases(self):
        self.assertEqual(run(self.edited, 1, 0, 0, 11, 0), 0)      # 1P as Robo-Z Gold: P1 is the giant (was the CPU)
        self.assertEqual(run(self.edited, 1, 0, 3, 11, 0), 0)      # Debug Stage Select, P1 Robo-Z Gold
        self.assertEqual(run(self.edited, 2, 0, 0, 0, 26, slots=(25, 11)), 1)   # P2 Robo-Z (1G) in VS
        self.assertEqual(run(self.edited, 2, 0, 0, 25, 0, slots=(11, 26)), 0)   # P1 Robo-Z (1G) in VS (retail: P2)
        self.assertEqual(run(self.retail, 2, 0, 0, 25, 0), 1)
        self.assertEqual(run(self.edited, 1, 1, 0, 11, 0), 0)      # human P2 v a CPU Robo-Z Gold P1: retail too


class RootMotion(unittest.TestCase):
    """Clip_RootOffset 800128CC, retail against the rewrite (robo1_studio.root_words), with the tail call
    800126B8 stubbed (it fills actor +0xC1C.. in the game; here the test writes them)."""

    @classmethod
    def setUpClass(cls):
        import robo1_stage
        cls.tiny = robo1_stage.TINY
        exe = bytearray((ROOT / 'extracted/USA/SLUS_011.59').read_bytes()[0x800:])
        cls.retail = bytes(exe)
        o = S.ROOT_EDIT - 0x80010000
        exe[o:o + S.ROOT_END - S.ROOT_EDIT] = S.root_words(cls.tiny)
        cls.edited = bytes(exe)

    def run_fn(self, exe, stage_id, track, plus7, plus5, flags, offs, frames=10, count=12):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
        from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,             UC_MIPS_REG_A3, UC_MIPS_REG_RA, UC_MIPS_REG_PC, UC_MIPS_REG_V0
        P = lambda a: a & 0x1FFFFFFF
        mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        mu.mem_map(0, 0x200000)
        mu.mem_write(P(0x80010000), exe)
        actor, clip, out, stage = 0x80100000, 0x80110000, 0x80120000, 0x80130000
        mu.mem_write(P(actor + 0x154C), struct.pack('<I', 0)); mu.mem_write(P(actor + 0x824), struct.pack('<I', clip - 0x10))
        mu.mem_write(P(clip - 0x10), struct.pack('<I', clip)); mu.mem_write(P(clip + 6), bytes([frames]))
        mu.mem_write(P(actor + 5), bytes([plus5])); mu.mem_write(P(actor + 7), bytes([plus7]))
        mu.mem_write(P(actor + 0xC1C), struct.pack('<3h', *offs))
        mu.mem_write(P(0x8008A2C8), struct.pack('<I', stage)); mu.mem_write(P(stage), bytes([stage_id]))
        mu.mem_write(P(S.ADDED_TRACK), bytes([track]))
        mu.mem_write(P(self.tiny), bytes(flags))
        mu.mem_write(P(out), bytes(12))
        sp = 0x801FFE00
        mu.mem_write(P(sp + 0x30), struct.pack('<I', count))
        mu.reg_write(UC_MIPS_REG_SP, sp); mu.reg_write(UC_MIPS_REG_A0, actor); mu.reg_write(UC_MIPS_REG_A1, 0x12345)
        mu.reg_write(UC_MIPS_REG_A3, out); mu.reg_write(UC_MIPS_REG_RA, 0x80001000)
        seen = {}
        def hook(uc, a, n, d):
            if a == 0x800126B8:
                seen['a0'] = uc.reg_read(UC_MIPS_REG_A0); seen['a1'] = uc.reg_read(UC_MIPS_REG_A1)
                seen['a2'] = uc.reg_read(UC_MIPS_REG_A2); seen['a3'] = uc.reg_read(UC_MIPS_REG_A3)
                uc.reg_write(UC_MIPS_REG_PC, uc.reg_read(UC_MIPS_REG_RA))
            elif a == 0x80001000:
                uc.emu_stop()
        mu.hook_add(UC_HOOK_CODE, hook)
        mu.emu_start(S.ROOT_FN, 0, count=400)
        return struct.unpack('<3i', mu.mem_read(P(out), 12)), seen

    def test_same_as_retail_except_on_his_stage(self):
        for stage_id in (0, 5, 11):
            for track in (0, 193, 198):
                for plus7 in (0, 1):
                    for plus5 in (0, 1, 2, 3):
                        for frames, count in ((1, 7), (10, 12), (7, 50)):
                            for offs in ((0, 0, 0), (100, -50, 7), (-32768, 32767, -1), (1234, -4321, 8191)):
                                kw = dict(stage_id=stage_id, track=track, plus7=plus7, plus5=plus5, flags=(1, 1, 1, 1),
                                          offs=offs, frames=frames, count=count)
                                got = self.run_fn(self.edited, **kw)
                                want = self.run_fn(self.retail, **kw)
                                if stage_id != 11 and track == 198:
                                    want = (tuple(v >> 3 for v in want[0]), want[1])      # flagged: divided
                                with self.subTest(**kw):
                                    self.assertEqual(got, want)

    def test_flags_choose_the_actor(self):
        offs = (800, -400, 160)
        for plus5 in range(4):
            for flags in ((0, 0, 0, 0), (1, 0, 1, 0), (0, 1, 0, 1), (1, 1, 0, 0)):
                got, _ = self.run_fn(self.edited, 0, 198, 1, plus5, flags, offs)
                full = (400, -200, 80)
                with self.subTest(plus5=plus5, flags=flags):
                    self.assertEqual(got, tuple(v >> 3 for v in full) if flags[plus5] else full)

    def test_mflo_mult_gap(self):
        w = [struct.unpack_from('<I', S.root_words(self.tiny), 4 * k)[0] for k in range(57)]
        for k, x in enumerate(w):
            if x & 0xFC00003F in (0x10, 0x12):           # mfhi / mflo
                for y in w[k + 1:k + 3]:
                    self.assertFalse(y >> 26 == 0 and (y & 0x3F) in (0x18, 0x19, 0x1A, 0x1B), f'HI/LO hazard at {k}')

    def test_no_load_delay_hazard(self):
        w = [struct.unpack_from('<I', S.root_words(self.tiny), 4 * k)[0] for k in range(57)]
        for k in range(56):
            op, rt = w[k] >> 26, (w[k] >> 16) & 31
            if op in (32, 33, 35, 36, 37):
                nxt = w[k + 1]
                uses = {(nxt >> 21) & 31, (nxt >> 16) & 31} if nxt >> 26 not in (32, 33, 35, 36, 37, 15) else {(nxt >> 21) & 31}
                self.assertNotIn(rt, uses - {0}, f'load-use at word {k}')


if __name__ == '__main__':
    unittest.main(verbosity=1)
