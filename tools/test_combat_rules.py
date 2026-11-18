"""Unit tests of the compiled combat meter (decomp/game_flow/match_judge/combat.c), NEW CE 2026-11-18.

Runs the compiled functions in unicorn (the image and harness of test_match_judge_decomp.py) against a
Python model written from tools/combat/combat_tuning.json and plan section 8.1:
start value and Classic start, clamp, the gain table (Good/Just, two-bar, streak bonus), character
rate, the comeback curve (plan 8.1 table) at several song lengths, the solo factor, Practice and Classic
earning nothing, and spending. Test cases T02 to T06 of plan section 15 (unit parts).

    python -m unittest tools.test_combat_rules -v
"""
import json
import random
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import test_match_judge_decomp as M

TUNING = json.loads((Path(__file__).resolve().parent / 'combat/combat_tuning.json').read_text())
MS, SCORE, GAME_TYPE, TURN, BEATS_N = 0x8005FC18, 0x8005FBE8, 0x8005E6A4, 0x8005FB4A, 0x8005F7D8
CIRCLE = TUNING['meter']['circle'] * 256
CAP = TUNING['meter']['capacity'] * 256


def model_gain(base, deficit, n, rate=128, solo=False):
    """Plan 8.1 in integers, as combat.c computes it."""
    full = TUNING['comeback']['deficit'] * n // 256
    f = 0
    if deficit > 0 and full > 0:
        f = min(256, deficit * 256 // full)
    g = base * 256
    g = g * rate >> 7
    g = g * (256 + (TUNING['comeback']['slope_q8'] * f >> 8)) >> 8
    if solo:
        g = g * TUNING['gain']['solo_q8'] >> 8
    return g


def model_base(cmd, perfect, streak):
    g = TUNING['gain']
    if not (1 <= cmd <= 42 or 50 <= cmd <= 80):
        return None
    base = g['just'] if perfect else g['good']
    if cmd in g['two_bar_ids']:
        base *= g['two_bar_factor']
    return base + g['streak_bonus'].get(str(streak), 0)


class CombatRules(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='combat_rules_'))
        _, cls.gf, cls.main = M.images(cls.work)
        cls.sym = dict(M.SYMBOLS)
        cls.combat = cls.sym['CE_Combat']

    def call(self, fn, args=(), mem=()):
        m = M.Machine(self.gf, self.main, entry=self.sym[fn], stop=M.RET)
        regs = dict(zip((M.R.UC_MIPS_REG_A0, M.R.UC_MIPS_REG_A1, M.R.UC_MIPS_REG_A2), args))
        m.run(dict(mem=list(mem), regs=regs), [])
        return m

    def side_mem(self, side, meter, score=(0, 0), n=256, turn=3, game_type=1, rules=0, perfect=0, streak=1, stock=None):
        mem = [(M.RULES, rules, 1), (GAME_TYPE, game_type, 2), (TURN, turn, 1), (BEATS_N, n, 2),
               (SCORE, score[0] & 0xFFFFFFFF, 4), (SCORE + 4, score[1] & 0xFFFFFFFF, 4),
               (self.combat + 16 * side, meter, 2), (self.combat + 16 * side + 6, 0, 1),
               (MS + side * 0x32 + 0x2B, perfect, 1), (MS + side * 0x32 + 0x16, streak, 2)]
        if stock is not None:
            mem.append((MS + side * 0x32 + 0x1B, stock, 1))
        return mem

    def meter(self, m, side):
        return m.r(self.combat + 16 * side, 2)

    def stock(self, m, side):
        return m.r(MS + side * 0x32 + 0x1B, 1)

    def test_reset_starts_with_one_circle(self):
        """T01 (unit part): Rebalance starts at one circle; Classic at two (vanilla stock)."""
        for rules, meter, stock in ((0, TUNING['meter']['start'] * 256, 1), (1, TUNING['meter']['classic_start'] * 256, 2)):
            m = self.call('Combat_Reset', mem=[(M.RULES, rules, 1)] + [(MS + s * 0x32 + 0x1B, 2, 1) for s in (0, 1)])
            for s in (0, 1):
                self.assertEqual((self.meter(m, s), self.stock(m, s)), (meter, stock), f'rules {rules} side {s}')
                self.assertEqual(m.r(self.combat + 16 * s + 6, 1), 0, 'generic profile row')

    def test_gain_matches_the_model(self):
        """T04, T05, T06: gain table, rate, comeback at song lengths, solo factor."""
        rng = random.Random(5)
        cases = [(b, d, n, solo) for b in (12, 18, 24, 36, 16, 26) for d in (0, 2500, 5000, 7500, 10000, 20000, -3000)
                 for n in (192, 256, 384) for solo in (False, True)]
        cases += [(rng.randrange(0, 60), rng.randrange(-30000, 40000), rng.randrange(1, 500), rng.random() < .3) for _ in range(300)]
        for base, deficit, n, solo in cases:
            side = rng.randrange(2)
            score = [20000, 20000]
            score[side ^ 1] += deficit
            m = self.call('Combat_GainQ8', (side, base), self.side_mem(side, 0, score, n, 1 if solo else 3))
            got = m.uc.reg_read(M.R.UC_MIPS_REG_V0)
            self.assertEqual(got, model_gain(base, deficit, n, solo=solo), (base, deficit, n, solo))

    def test_comeback_table(self):
        """Plan 8.1 table at N = 256: 1.00x, 1.10x, 1.20x, 1.30x, 1.40x within 1 Q8 unit of the multiplier."""
        for deficit, mult in ((0, 1.00), (2500, 1.10), (5000, 1.20), (7500, 1.30), (10000, 1.40), (20000, 1.40)):
            m = self.call('Combat_GainQ8', (0, 1), self.side_mem(0, 0, (0, deficit), 256))
            got = m.uc.reg_read(M.R.UC_MIPS_REG_V0)           # base 1 point: the multiplier in Q8
            self.assertLessEqual(abs(got - mult * 256), 1.5, (deficit, got))

    def test_award(self):
        """T02, T04: completed commands earn, others do not; clamp; stock follows; Practice and Classic earn nothing."""
        rng = random.Random(9)
        cmds = list(range(0, 90)) + [0x6E, 0x7B, 0x7C, 0x81, 0xAA, 0xAC]
        for _ in range(600):
            side, cmd = rng.randrange(2), rng.choice(cmds)
            perfect, streak = rng.randrange(2), rng.choice([0, 1, 5, 6, 7, 8, 9])
            meter = rng.choice([0, 100, 25599, 25600, 40000, 51000, 51200])
            deficit, n = rng.choice([0, 3000, 12000]), rng.choice([200, 256, 300])
            gt, rules, turn = rng.choice([1, 1, 2, 0, 3]), rng.choice([0, 0, 0, 1]), rng.choice([3, 3, 1, 2])
            score = [10000, 10000]
            score[side ^ 1] += deficit
            m = self.call('Combat_OnAward', (side, cmd),
                          self.side_mem(side, meter, score, n, turn, gt, rules, perfect, streak, stock=7))
            base = model_base(cmd, perfect, streak)
            if gt == 3 or rules == 1 or base is None:
                self.assertEqual(self.meter(m, side), meter, ('no gain', cmd, gt, rules))
                self.assertEqual(self.stock(m, side), 7, 'stock untouched when nothing is earned')
                continue
            want = min(CAP, meter + model_gain(base, deficit, n, solo=turn != 3))
            self.assertEqual(self.meter(m, side), want, (cmd, perfect, streak, meter))
            self.assertEqual(self.stock(m, side), want // CIRCLE)

    def test_spend(self):
        """A launch pays one circle under Rebalance; under Classic the stock itself drops by one."""
        for meter in (25600, 30000, 51200):
            m = self.call('Combat_Spend', (1,), [(M.RULES, 0, 1), (self.combat + 16, meter, 2)])
            self.assertEqual(self.meter(m, 1), meter - CIRCLE)
            self.assertEqual(self.stock(m, 1), (meter - CIRCLE) // CIRCLE)
        for stock in (2, 1):
            m = self.call('Combat_Spend', (0,), [(M.RULES, 1, 1), (self.combat, 12345, 2), (MS + 0x1B, stock, 1)])
            self.assertEqual((self.stock(m, 0), self.meter(m, 0)), (stock - 1, (stock - 1) * CIRCLE))

    def test_simulator_reproduces_plan_table_8_2(self):
        """Plan 8.2: light attacks per match per side, Accurate / Good / Accurate at 1.40x, three reward pairs."""
        import combat_sim as S
        plan = {(8, 12): {'Kelly': (4, 3), 'Heat': (5, 4), 'Shorty': (6, 4), 'Robo-Z': (6, 5), 'Pander': (8, 6)},
                (10, 15): {'Kelly': (5, 4), 'Heat': (6, 4), 'Shorty': (7, 5), 'Robo-Z': (7, 5), 'Pander': (9, 7)},
                (12, 18): {'Kelly': (6, 5), 'Heat': (7, 5), 'Shorty': (8, 6), 'Robo-Z': (9, 6), 'Pander': (11, 8)}}
        comeback = {'Kelly': 8, 'Heat': 9, 'Shorty': 11, 'Robo-Z': 11, 'Pander': 14}
        for (good, just), want in plan.items():
            for song, a, g, c in S.table(good, just, solo_factor=False):
                self.assertLessEqual(abs(a - want[song][0]), 1, (good, just, song, 'Accurate', a))
                self.assertLessEqual(abs(g - want[song][1]), 1, (good, just, song, 'Good', g))
                if (good, just) == (12, 18):
                    self.assertLessEqual(abs(c - comeback[song]), 1, (song, 'Accurate at 1.40x', c))

    def test_tuning_header_is_current(self):
        import subprocess
        r = subprocess.run([sys.executable, str(Path(__file__).resolve().parent / 'combat/gen_tuning.py'), '--check'],
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)


if __name__ == '__main__':
    unittest.main(verbosity=2)
