"""Unit tests of the compiled combat meter (decomp/game_flow/match_judge/combat.c), NEW CE 2026-11-18.

Runs the compiled functions in unicorn (the image and harness of test_match_judge_decomp.py) against a
Python model written from tools/combat/combat_tuning.json and plan section 8.1:
start value and Classic start, clamp, the gain table (Good/Just, two-bar, streak bonus), character
rate, the comeback curve (plan 8.1 table) at several song lengths, the solo factor, Practice and Classic
earning nothing, and spending. Test cases T02 to T06 of plan section 15 (unit parts).

    python -m unittest tools.test_combat_rules -v
"""
import functools
import json
import random
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / 'combat'))
import test_match_judge_decomp as M
import fx_modules as FX

TUNING = json.loads((Path(__file__).resolve().parent / 'combat/combat_tuning.json').read_text())
# Phase D (2026-11-21): effect profiles live in effect modules (decomp/combat_fx), the rest in the pool's table
POOL_ROWS = [p['name'] for p in TUNING['profiles'] if p['effect'] == 'none']
FX_PROFILES = {p['name']: (p['ids'][0], FX.EFFECTS[p['effect']]) for p in TUNING['profiles'] if p['effect'] != 'none'}
FX_AT = 0x80110000                      # test addresses of the compiled modules, 0x1000 apart (2 KB+ since group B)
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
        cls.fxmod = cls.sym['CE_FxMod']
        # every effect module, compiled for each side against this pool's symbols (tools/combat/fx_modules.py)
        FX.WORK = cls.work / 'fx'
        cls.fx, cls.extra = {}, {}
        pool = {n: cls.sym[n] for n in FX.POOL_SYMBOLS}
        for k, (name, (cid, effect)) in enumerate(FX_PROFILES.items()):
            for side in (0, 1):
                at = FX_AT + 0x2000 * k + 0x1000 * side     # 4 KB each since the transformations (2026-11-22)
                cls.extra[at] = FX.compile_module(name, cid, effect, side, at, pool)
                cls.fx[name, side] = at

    def profile_mem(self, side, name):
        """Memory that gives `side` the named profile: a pool row, or an effect module registered for the side."""
        if name in POOL_ROWS:
            return [(self.combat + 16 * side + 6, POOL_ROWS.index(name), 1), (self.fxmod + 4 * side, 0, 4)]
        return [(self.combat + 16 * side + 6, 0, 1), (self.fxmod + 4 * side, self.fx[name, side], 4)]

    def call(self, fn, args=(), mem=()):
        m = M.Machine(self.gf, self.main, entry=self.sym[fn], stop=M.RET, extra=self.extra)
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
            m = self.call('Combat_Spend', (1, 1), [(M.RULES, 0, 1), (self.combat + 16, meter, 2)])
            self.assertEqual(self.meter(m, 1), meter - CIRCLE)
            self.assertEqual(self.stock(m, 1), (meter - CIRCLE) // CIRCLE)
        for stock in (2, 1):
            m = self.call('Combat_Spend', (0, 1), [(M.RULES, 1, 1), (self.combat, 12345, 2), (MS + 0x1B, stock, 1)])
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

# ---- Phase 2 (plan 7.1, 7.2, 9.1, 9.2, 9.5): strengths, the defence matrix, knockdown ----------------
SA = 0x8005E2E8
ACTORS = 0x80060E30
FLASH, SHAKE, BONUS, SOUND, BEATS_LEFT = 0x8005FBC6, 0x8005FC12, 0x8005FBDC, 0x8005F7C2, 0x8005FB48
ARGS = 0x80176000                       # result[2], bars[2] (ints) for Combat_Resolve
BAR_FRAMES, FRAME_STEP = 0x8005FC04, 0x8006EE8C
D = TUNING['defence']
PROFILES = TUNING['profiles']


def lead_q8(side, score, n):
    lead, full = score[side] - score[side ^ 1], TUNING['comeback']['deficit'] * n // 256
    if lead <= 0 or full <= 0:
        return 0
    return min(256, lead * 256 // full)


def model_resolve(side, res, perfect, big_move, kd, heavy, power, prof, score, meter, n, reaction, just=0):
    """Expected outcome of Combat_Resolve (plan 7.2 / 9.1 / 9.2 / 9.5) as a dict of changes."""
    P = next(p for p in PROFILES if p['name'] == prof)
    score, meter = list(score), list(meter)
    clamp = lambda m: max(0, min(CAP, m))
    if kd:
        out = 'whiff'
    # the user's defence table (2026-11-23): a Just launch pierces a Good Guard or Counter as a full hit; a finisher
    # counts as a Good Guard
    elif big_move:
        out = 'hit' if just else 'block'
    elif res == 0xAA:
        out = 'dodge' if perfect else 'hit' if just else 'block'
    elif res == 0x6E:
        out = 'reflect' if perfect else 'hit' if just else 'counter'
    else:
        out = 'hit'
    e = dict(out=out, ret=0 if out == 'reflect' else 1)
    if out == 'reflect':
        return e
    x = P['transfer'][heavy] + (power - 1) * D['reflect_transfer_step']
    reward = lambda pts: pts * (256 + (D['leader_bonus_q8'] * lead_q8(side, score, n) >> 8))
    if out == 'block':
        if not big_move:                            # a finisher keeps dancing its move
            e['clip'] = 0xAB
        meter[side ^ 1] = clamp(meter[side ^ 1] + D['block_refund'] * 256)
        x = D['block_heavy_transfer'] if heavy else D['block_light_transfer']     # chip points (2026-11-23)
        if heavy:
            meter[side] = clamp(meter[side] - D['block_heavy_meter_loss'] * 256)
        score[side] -= x; score[side ^ 1] += x
    elif out == 'dodge':
        meter[side] = clamp(meter[side] + reward(D['dodge_reward']))
    elif out == 'counter':                          # absorbs a heavy too since 2026-11-23, at a higher cost
        meter[side] = clamp(meter[side] + reward(D['counter_heavy_reward' if heavy else 'counter_reward']))
        score[side] = max(0, score[side] - D['counter_heavy_defender_loss' if heavy else 'counter_defender_loss'])
        score[side ^ 1] = max(0, score[side ^ 1] - D['counter_attacker_loss'])
        e['clip'] = 0xAB                            # 2026-11-22: the block animation in a Rebel's Guard aura
    elif out == 'hit':
        t = P['kd'][heavy]
        e.update(flash=True, hit_a=1, hit_b=P['steal'][heavy], bars=t + 1, kd=t + 1)   # the clip spans the knockdown (2026-11-25; capped at 3 until then)
        burn = P.get('burn', [0, 0])[heavy]     # Phase D: Heat's hit burns the victim's meter (its effect module)
        meter[side] = clamp(meter[side] - burn * TUNING['meter']['burn_step'] * 256)
        if t == 0:
            e['clip'] = 0x7C
        else:
            e['clip'], e['effect'] = reaction
        score[side] -= x; score[side ^ 1] += x
    e.update(score=score, meter=meter)
    return e


class Phase2Rules(CombatRules):
    """Combat_Resolve, Combat_Spend (light/heavy), Combat_Intent and Combat_EndBar against the model.
    Test cases T03, T07, T08, T16 (unit parts) and the knockdown rules of 9.1."""

    def resolve(self, side, res, perfect, big_move, kd, heavy, power, prof, score, meter, n, owner_char, just=0,
                extra=()):
        owner = side ^ 1
        mem = [(M.RULES, 0, 1), (GAME_TYPE, 1, 2), (BEATS_N, n, 2), (BEATS_LEFT, 8, 2), (BAR_FRAMES, 96, 2),
               (0x8005FB74, 0, 2)] + [(M.BEATS + 2 * i, 100 + 24 * i, 2) for i in range(12)] + [
               (M.ACTOR[side] + 0x1726, 0, 2),
               (self.combat + 16 * side + 15, 0, 1),
               (SCORE, score[0], 4), (SCORE + 4, score[1], 4), (ARGS + 4 * side, res, 4), (ARGS + 8 + 4 * side, 1, 4),
               (MS + side * 0x32 + 0x2B, perfect, 1), (MS + side * 0x32 + 0x28, big_move, 1),
               (MS + owner * 0x32 + 0x26, power, 2), (MS + owner * 0x32 + 0x2C, 1, 1),
               (MS + side * 0x32 + 0x2D, 0, 1), (MS + side * 0x32 + 0x2E, 0, 1),
               (self.combat + 16 * side, meter[side], 2), (self.combat + 16 * owner, meter[owner], 2),
               (self.combat + 16 * side + 9, kd, 1), *self.profile_mem(owner, prof), (self.fxmod + 4 * side, 0, 4),
               (self.combat + 16 * owner + 7, (2 if heavy else 1) | just << 2, 1),
               (SA + 0x24 * side + 0x18, 0xFFFF, 2), (FLASH + owner, 0, 1), (SHAKE + side, 0, 1)]
        for k, a in enumerate(M.ACTOR):
            mem += [(ACTORS + 8 * k, a, 4), (a + 4, owner_char if k == owner else 3, 1), (a + 7, 0, 1)]
        m = self.call('Combat_Resolve', (side, owner, ARGS), mem + list(extra))
        return m

    def call(self, fn, args=(), mem=()):
        if fn == 'Combat_Resolve':           # four arguments: result[] and bars[] pointers
            m = M.Machine(self.gf, self.main, entry=self.sym[fn], stop=M.RET, extra=self.extra)
            regs = {M.R.UC_MIPS_REG_A0: args[0], M.R.UC_MIPS_REG_A1: args[1],
                    M.R.UC_MIPS_REG_A2: ARGS, M.R.UC_MIPS_REG_A3: ARGS + 8}
            m.run(dict(mem=list(mem), regs=regs), [1, 0, 1, 0])
            return m
        return super().call(fn, args, mem)

    def test_defence_matrix(self):
        main_base, main = self.main
        reaction = lambda ch: (main[0x800527D0 - main_base + 2 * ch], main[0x800527D1 - main_base + 2 * ch])
        rng = random.Random(72)
        seen = set()
        for res in (0, 5, 0xAA, 0x6E):
            for perfect in (0, 1):
                for big_move, kd in ((0, 0), (0, 2), (1, 0)):
                    for heavy, just in ((0, 0), (0, 1), (1, 0), (1, 1)):     # launch strength and timing
                        for prof in [p['name'] for p in PROFILES]:
                            side, power, ch = rng.randrange(2), rng.choice([1, 1, 2, 3]), rng.choice([0, 6, 8, 2, 12])
                            n = rng.choice([200, 256, 300])
                            score = [rng.choice([0, 100, 5000, 20000]) for _ in range(2)]
                            meter = [rng.choice([0, 25600, 40000, 51200]) for _ in range(2)]
                            e = model_resolve(side, res, perfect, big_move, kd, heavy, power, prof, score, meter, n, reaction(ch),
                                              just)
                            seen.add(e['out'])
                            m = self.resolve(side, res, perfect, big_move, kd, heavy, power, prof, score, meter, n, ch, just)
                            case = (e['out'], res, perfect, big_move, kd, heavy, just, prof, side)
                            self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), e['ret'], case)
                            if e['ret'] == 0:
                                continue
                            owner = side ^ 1
                            self.assertEqual(m.r(MS + owner * 0x32 + 0x2C, 1), 0, ('attack state cleared',) + case)
                            self.assertEqual(m.r(MS + owner * 0x32 + 0x26, 2), 0, ('power cleared',) + case)
                            self.assertEqual(m.r(self.combat + 16 * owner + 7, 1), 0, ('flight cleared',) + case)
                            self.assertEqual([m.r(SCORE, 4, True), m.r(SCORE + 4, 4, True)], e['score'], ('score',) + case)
                            self.assertEqual([self.meter(m, 0), self.meter(m, 1)], e['meter'], ('meter',) + case)
                            clip = m.r(SA + 0x24 * side + 0x18, 2)
                            self.assertEqual(clip, e.get('clip', 0xFFFF), ('clip',) + case)
                            self.assertEqual(m.r(MS + side * 0x32 + 0x2D, 1), e.get('hit_a', 0), ('hit_flag_a',) + case)
                            self.assertEqual(m.r(MS + side * 0x32 + 0x2E, 1), e.get('hit_b', 0), ('hit_flag_b (steal)',) + case)
                            self.assertEqual(m.r(self.combat + 16 * side + 9, 1), e.get('kd', kd), ('kd_bars',) + case)
                            tint = {'counter': 0x80 | 96, 'block': 96, 'dodge': 96}.get(e['out'], 0)
                            self.assertEqual(m.r(self.combat + 16 * side + 15, 1), tint,
                                             ("a defence's bar without the blue aura; the Rebel's Guard swirl (bit 7) "
                                              "only on a Counter",) + case)
                            if 'bars' in e:
                                self.assertEqual(m.r(ARGS + 8 + 4 * side, 4), e['bars'], ('bars',) + case)
                                for f in (0x20, 0x22):
                                    self.assertEqual(m.r(MS + side * 0x32 + f, 2), e['kd'], ('sitout/recover',) + case)
                            self.assertEqual(bool(m.r(FLASH + owner, 1)), e.get('flash', False), ('flash',) + case)
                            # 2026-11-23: every score loss shakes the score; a hit fully (1), a Guard chip or a Counter's
                            # sacrifice slightly (2)
                            self.assertEqual(m.r(SHAKE + side, 1), {'hit': 1, 'block': 2, 'counter': 2}.get(e['out'], 0),
                                             ('shake',) + case)
                            if e.get('effect') == 0x15:      # the clash spark divides by this duration
                                self.assertGreater(m.r(M.ACTOR[side] + 0x1726, 2), 0, ('effect 0x15 duration',) + case)
                            effects = [c[2] for c in m.calls if c[0] == 'Actor_StartEffect']
                            self.assertEqual(effects, [e['effect']] if e.get('effect') else [], ('effect',) + case)
                            vib = [c for c in m.calls if c[0] == 'Dancer_StartVibration']
                            self.assertEqual(bool(vib), e['out'] == 'hit' and e.get('clip') == 0x7C, ('vibration',) + case)
        self.assertEqual(seen, {'hit', 'block', 'dodge', 'counter', 'reflect', 'whiff'})

    def test_pierced_flag(self):
        """2026-11-25 (user: "When an attacker pierces a defense, have a text display PIERCED"): CE_Pierced[side] is set
        exactly when the attack resolves as a hit through a Guard (0xAA), a Counter (0x6E) or a finisher (big_move), and
        cleared by every other outcome (HudPopup_DrawMissText shows it; runtime display checked on disc ag 2026-11-26,
        notes/combat_rebalance_20261117/runtime/pierced_display.png)."""
        main_base, main = self.main
        reaction = lambda ch: (main[0x800527D0 - main_base + 2 * ch], main[0x800527D1 - main_base + 2 * ch])
        flag = self.sym['CE_Pierced']
        rng = random.Random(25)
        seen = set()
        for res in (0, 5, 0xAA, 0x6E):
            for perfect in (0, 1):
                for big_move, kd in ((0, 0), (0, 2), (1, 0)):
                    for heavy, just in ((0, 0), (0, 1), (1, 0), (1, 1)):
                        side, ch = rng.randrange(2), rng.choice([0, 6, 8, 2, 12])
                        prof = rng.choice([p['name'] for p in PROFILES])
                        e = model_resolve(side, res, perfect, big_move, kd, heavy, 1, prof, [5000, 5000],
                                          [51200, 51200], 256, reaction(ch), just)
                        m = self.resolve(side, res, perfect, big_move, kd, heavy, 1, prof, [5000, 5000], [51200, 51200],
                                         256, ch, just, extra=[(flag + side, 1, 1)])   # stale 1: must be rewritten
                        if e['ret'] == 0:                        # a Reflect: the vanilla path, not resolved here
                            continue
                        want = int(e['out'] == 'hit' and (big_move or res in (0xAA, 0x6E)))
                        seen.add((e['out'], want))
                        self.assertEqual(m.r(flag + side, 1), want, (e['out'], res, perfect, big_move, kd, heavy, just))
        self.assertIn(('hit', 1), seen)
        self.assertIn(('hit', 0), seen)

    def test_launch_costs(self):
        """T03: light pays one circle, heavy two; a heavy with one circle is a light; Just refunds 15;
        a heavy plays the finisher flash."""
        for meter in (25600, 30000, 51200):
            for intent in (1, 2):
                for perfect in (0, 1):
                    m = self.call('Combat_Spend', (0, intent),
                                  [(M.RULES, 0, 1), (self.combat, meter, 2), (MS + 0x2B, perfect, 1)])
                    heavy = intent == 2 and meter >= 2 * CIRCLE
                    want = max(0, min(CAP, meter - (2 if heavy else 1) * CIRCLE + (TUNING['launch']['just_refund'] * 256 if perfect else 0)))
                    case = (meter, intent, perfect)
                    self.assertEqual(self.meter(m, 0), want, case)
                    self.assertEqual(self.stock(m, 0), want // CIRCLE, case)
                    self.assertEqual(m.r(self.combat + 7, 1), (2 if heavy else 1) | perfect << 2, ('flight, launch timing',) + case)
                    # 2026-11-23 (user): no finisher-flash sound (0x0F) on a heavy launch any more
                    self.assertFalse(any(c[0] == 'Sfx_Play' for c in m.calls), ('no launch sound',) + case)

    def test_intent(self):
        """Plan 7.1 B: heavy needs two circles and every preliminary step (commands of 3+ buttons);
        CPU sides choose heavy with probability level / 128."""
        for meter in (25600, 51200):
            for length in (2, 3, 5, 7):
                for steps in (0, length - 2, length - 1, length):
                    m = self.call('Combat_Intent', (1, 1), [(self.combat + 16, meter, 2), (MS + 0x32 + 8, length, 1),
                                                             (SA + 0x24 + 0x10, steps & 0xFF, 1)])
                    want = 2 if meter >= 2 * CIRCLE and length >= 3 and steps >= length - 1 else 1
                    self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), want, (meter, length, steps))
        for level, roll in ((40, 39), (40, 40), (90, 89), (0, 0)):
            mach = M.Machine(self.gf, self.main, entry=self.sym['Combat_Intent'], stop=M.RET)
            mach.run(dict(mem=[(self.combat, 51200, 2), (MS + 0x30, level, 1)],
                          regs={M.R.UC_MIPS_REG_A0: 0, M.R.UC_MIPS_REG_A1: 0}), [roll])
            self.assertEqual(mach.uc.reg_read(M.R.UC_MIPS_REG_V0), 2 if roll < level else 1, (level, roll))
        # 2026-11-19..25 a CPU side behind on the groove bar (lamps as last drawn, G.cnt) doubled its heavy chance;
        # removed with the near-even draw (2026-11-25): lamps no longer change the chance
        cnt = self.sym['G'] + 21
        for side, p1, p2, level, roll in ((0, 2, 5, 40, 60), (0, 5, 2, 40, 60), (1, 5, 2, 40, 60), (1, 3, 3, 40, 60),
                                          (0, 0, 9, 60, 119), (0, 0, 9, 60, 120)):
            mach = M.Machine(self.gf, self.main, entry=self.sym['Combat_Intent'], stop=M.RET)
            mach.run(dict(mem=[(self.combat + 16 * side, 51200, 2), (MS + 0x32 * side + 0x30, level, 1),
                               (cnt + 1, p1, 1), (cnt + 2, p2, 1)],
                          regs={M.R.UC_MIPS_REG_A0: side, M.R.UC_MIPS_REG_A1: 0}), [roll])
            self.assertEqual(mach.uc.reg_read(M.R.UC_MIPS_REG_V0), 2 if roll < level else 1,
                             (side, p1, p2, level, roll))

    # test_block_tint went with Combat_Tint (2026-11-22: a Good Block no longer turns blue); the Counter's Rebel's
    # Guard aura is drawn by meter_hud.c Meter_DrawEffects and checked at runtime (runtime/defence_gif.py).

    def test_end_bar(self):
        m = self.call('Combat_EndBar', (), [(self.combat + 9, 3, 1), (self.combat + 25, 0, 1)])
        self.assertEqual((m.r(self.combat + 9, 1), m.r(self.combat + 25, 1)), (2, 0))

    # the Phase 1 cases are inherited and need not run twice
    test_reset_starts_with_one_circle = test_gain_matches_the_model = test_comeback_table = None
    test_award = test_spend = test_simulator_reproduces_plan_table_8_2 = test_tuning_header_is_current = None


# ---- Phase 2 step 19 and Phase D: identity, statuses (plan 4.4, 6, 8.4; spec Part X) ----------------------
# Since 2026-11-21 the status rules run in the effect modules (decomp/combat_fx/combat_fx_module.c), reached
# through CE_FxMod and CombatSide.fx; these tests run the pool and the compiled modules together.
ST = TUNING['status']
COSTUME = 0x8005FB58
PROFILE = {p['name']: p for p in PROFILES}
EFFECT = {'none': 0, 'siphon': 1, 'curse': 2, 'gravity': 3, 'drain': 4, 'copy': 5, 'trap': 6, 'transform': 7,
          'interfere': 8}
BY_EFFECT = {e: name for name, (_, e) in FX_PROFILES.items()}     # one module per family for the dispatch tests


def arg256(p, heavy):
    return round(p.get('effect_arg', [0, 0])[heavy] * 256 / 100)


def model_status(prof, heavy, cur=None):
    """A hit's status: (status, level, count, budget, purify), or the current one if kept."""
    p = PROFILE[prof]
    effect = EFFECT[p['effect']]
    count = {1: ST['siphon']['awards'], 2: ST['curse']['bars'], 3: ST['gravity']['commands'],
             4: ST['drain']['bars'], 5: ST['copy']['awards'], 6: p.get('commands', [0, 0]),
             7: p.get('commands', [0, 0]), 8: p.get('commands', [0, 0])}[effect][heavy]
    # same family: equal or stronger refreshes; another family: only strictly stronger replaces (2026-11-21)
    if not count or (cur and cur[0] and cur[1] > heavy + 1 - (cur[0] != effect)):
        return cur
    # a trap's budget is the victim's window clock (SideAnim +0, zero in these cases): the judged command is skipped
    budget = {1: ST['siphon']['cap'][heavy], 2: ST['curse']['cap'][heavy], 3: 0, 6: 0, 7: 0, 8: 0,
              4: p.get('just_exempt', [0, 0])[heavy], 5: ST['copy']['cap'][heavy]}[effect]
    purify = {2: ST['curse']['purify'][heavy], 4: arg256(p, heavy), 5: arg256(p, heavy)}.get(effect, 0)
    return (effect, heavy + 1, count, budget, purify)


class Phase2Statuses(Phase2Rules):
    """Identity (4.4) and the module registration check, statuses applied by hits, Combat_Points (8.4), the drain
    on meter gain, Combat_Gravity and the bar countdowns."""

    def status(self, m, side):
        b = self.combat + 16 * side
        return (m.r(b + 10, 1), m.r(b + 11, 1), m.r(b + 12, 1), m.r(b + 4, 2), m.r(b + 13, 1))

    def test_identity(self):
        """Pool rows by id; a registered module is kept only when its tag names the side's character."""
        cases = [(8, 'hiro', 'hiro'), (6, 'pander', 'pander'), (21, 'pinky', 'pinky'), (22, 'gaso', 'gaso'),
                 (0, 'heat', 'heat'), (12, 'columbo', 'columbo'),
                 (3, 'tsutomu', 'tsutomu'), (21, 'pinky', 'pinky'), (1, 'strike', 'strike'), (5, 'shorty', 'shorty'),
                 (19, 'frida', 'frida'), (2, 'comet', 'comet'), (10, 'capoeira', 'capoeira'), (37, None, 'generic'),
                 (20, None, 'hamm'), (11, None, 'robo'), (38, None, 'robo1'), (25, None, 'generic'), (35, None, 'generic'),
                 (23, None, 'generic'), (32, None, 'generic'), (2, None, 'generic'),
                 (7, 'kitty', 'kitty'), (4, 'kelly', 'kelly'), (9, 'bio', 'bio'), (16, None, 'generic'),
                 (23, 'heat1', 'heat1'), (36, 'kitty1', 'kitty1'), (37, 'capoeira1', 'capoeira1'), (23, 'heat', 'generic'),
                 (2, 'heat', 'generic'), (8, 'pander', 'generic'), (23, 'heat', 'generic'), (0, 'columbo', 'generic')]
        for k in range(0, len(cases), 2):
            pair = cases[k:k + 2]
            mem = [(M.RULES, 0, 1)]
            for side, (ch, module, _) in enumerate(pair):
                mem += [(ACTORS + 8 * side, M.ACTOR[side], 4), (M.ACTOR[side] + 4, ch, 1),
                        (self.fxmod + 4 * side, self.fx[module, side] if module else 0, 4)]
            m = self.call('Combat_Reset', mem=mem)
            for side, (ch, module, want) in enumerate(pair):
                kept = m.r(self.fxmod + 4 * side, 4)
                case = (ch, module, want)
                if want in FX_PROFILES:
                    self.assertEqual(kept, self.fx[want, side], ('module kept',) + case)
                    self.assertEqual(m.r(self.combat + 16 * side + 6, 1), 0, case)
                else:
                    self.assertEqual(kept, 0, ('no module, or one left by another character: dropped',) + case)
                    self.assertEqual(m.r(self.combat + 16 * side + 6, 1), POOL_ROWS.index(want), case)

    def test_roster_slot_identity(self):
        """A roster character dances as slot 25 (P1) or 26 (P2); its module is kept only while g_Roster[side] binds
        that character (Burger Dog 32), and dropped for another bound roster character or another character's
        module (2026-11-22: Burger Dog's trap was dropped at runtime, the slot id is not his)."""
        import timing_display
        state = timing_display.roster_state()
        for (m0, r0, w0), (m1, r1, w1) in ((('bdog', 32, 1), ('bdog', 32, 1)), (('bdog', 34, 0), ('bdog', 33, 0)),
                                           ((None, 32, 0), ('shorty', 32, 0)), (('shorty', 35, 0), ('bdog', 32, 1))):
            mem = [(M.RULES, 0, 1), (state, r0, 1), (state + 1, r1, 1)]
            for side, module in enumerate((m0, m1)):
                mem += [(ACTORS + 8 * side, M.ACTOR[side], 4), (M.ACTOR[side] + 4, 25 + side, 1),
                        (self.fxmod + 4 * side, self.fx[module, side] if module else 0, 4)]
            m = self.call('Combat_Reset', mem=mem)
            for side, (module, roster, keep) in enumerate(((m0, r0, w0), (m1, r1, w1))):
                self.assertEqual(m.r(self.fxmod + 4 * side, 4), self.fx[module, side] if keep else 0,
                                 (side, module, roster))

    def test_hit_applies_status(self):
        rng = random.Random(19)
        for prof in [p['name'] for p in PROFILES]:
            for heavy in (0, 1):
                for cur in (None, (2, 1, 5, 300, 1), (2, 2, 9, 900, 3), (3, 2, 2, 0, 2), (3, 1, 1, 0, 0),
                            (1, 1, 2, 100, 0), (4, 1, 3, 0, 64), (5, 2, 2, 600, 77)):
                    side = rng.randrange(2)
                    owner = side ^ 1
                    mem_extra = [(self.combat + 16 * side, 40000, 2), (SA + 0x24 * side, 0, 4)]
                    if cur:
                        b = self.combat + 16 * side
                        mem_extra += [(b + 10, cur[0], 1), (b + 11, cur[1], 1), (b + 12, cur[2], 1), (b + 4, cur[3], 2),
                                      (b + 13, cur[4], 1), (b + 8, 1, 1)]
                    m = self.resolve_with(side, prof, heavy, mem_extra)
                    self.assertTrue(m.r(MS + side * 0x32 + 0x2D, 1), 'it was a hit')
                    eff = EFFECT[PROFILE[prof]['effect']]
                    want = model_status(prof, heavy, cur) if eff else cur
                    got = self.status(m, side)
                    case = (prof, heavy, cur)
                    burn = PROFILE[prof].get('burn', [0, 0])[heavy] * TUNING['meter']['burn_step'] * 256
                    self.assertEqual(self.meter(m, side), 40000 - burn, ('burn',) + case)
                    if want is None:
                        self.assertEqual(got[0], 0, case)
                        continue
                    self.assertEqual(got[:4], want[:4], case)
                    if want[0] in (2, 4, 5):
                        self.assertEqual(got[4], want[4], ('purify / cut',) + case)
                    if eff and want is not cur:
                        self.assertEqual(m.r(self.combat + 16 * side + 14, 1), owner, 'status owner = the sender')
                        self.assertEqual(m.r(self.combat + 16 * side + 8, 1), owner + 1, 'the sender\'s module owns it')

    def resolve_with(self, side, prof, heavy, extra):
        owner = side ^ 1
        mem = [(M.RULES, 0, 1), (GAME_TYPE, 1, 2), (BEATS_N, 256, 2), (BEATS_LEFT, 8, 2), (BAR_FRAMES, 96, 2),
               (SCORE, 5000, 4), (SCORE + 4, 5000, 4), (ARGS + 4 * side, 5, 4), (ARGS + 8 + 4 * side, 1, 4),
               (MS + side * 0x32 + 0x2B, 0, 1), (MS + side * 0x32 + 0x28, 0, 1), (MS + owner * 0x32 + 0x26, 1, 2),
               (MS + owner * 0x32 + 0x2C, 1, 1), (self.combat + 16 * side + 9, 0, 1), (self.combat + 16 * side + 10, 0, 1),
               *self.profile_mem(owner, prof), (self.fxmod + 4 * side, 0, 4),
               (self.combat + 16 * owner + 7, 2 if heavy else 1, 1)]
        for k, a in enumerate(M.ACTOR):
            mem += [(ACTORS + 8 * k, a, 4), (a + 4, 3, 1), (a + 7, 0, 1)]
        return self.call('Combat_Resolve', (side, owner), mem + extra)

    def status_mem(self, side, st, lvl, bars, budget, purify, kd=0):
        """A status on `side` owned by the other side's module for that family (st 0: none)."""
        b, other = self.combat + 16 * side, side ^ 1
        mem = [(b + 10, st, 1), (b + 11, lvl, 1), (b + 12, bars, 1), (b + 4, budget, 2), (b + 13, purify, 1),
               (b + 14, other, 1), (b + 9, kd, 1), (b + 8, other + 1 if st else 0, 1),
               (self.fxmod + 4 * other, self.fx[BY_EFFECT[st], other] if st else 0, 4)]
        return mem

    def test_points(self):
        """8.4: curse share removed (capped, cleansed by Justs, judged bars incl. misses), siphon share moved to
        its owner on successful awards (capped); Phase D copy: its share given to its owner, the victim keeps it;
        all end at their count or cap (the module's ownership with them). Gravity and drain leave points alone."""
        rng = random.Random(84)
        for _ in range(500):
            side = rng.randrange(2)
            st = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8])
            lvl = rng.choice([1, 2])
            bars, budget, purify = rng.choice([1, 2, 6]), rng.choice([0, 10, 300, 1500]), rng.choice([1, 2, 4, 51, 77])
            cmd = rng.choice([0, 5, 0x2A, 60, 0x6E, 0x7C, 0x80, 0x81, 0xAA])
            perfect, points = rng.randrange(2), rng.choice([0, 1, 100, 460, 920])
            score = [rng.randrange(0, 20000), rng.randrange(0, 20000)]
            mem = self.status_mem(side, st, lvl, bars, budget, purify) + [
                (MS + side * 0x32 + 0x2B, perfect, 1), (SCORE, score[0], 4), (SCORE + 4, score[1], 4)]
            m = self.call('Combat_Points', (side, points, cmd), mem)
            got = m.uc.reg_read(M.R.UC_MIPS_REG_V0)
            completed = 1 <= cmd <= 42 or 50 <= cmd <= 80
            case = (st, lvl, cmd, points, budget, purify)
            if st not in (1, 2, 5) or not (completed or (st == 2 and 0x7C <= cmd <= 0x81)):
                self.assertEqual(got, points, case)
                self.assertEqual(self.status(m, side)[0], st, case)
                continue
            if st == 5:
                cut = min(points * purify >> 8, budget)
            else:
                cut = min(points * ST['siphon' if st == 1 else 'curse']['share_pct'][lvl - 1] // 100, budget)
            self.assertEqual(got, points if st == 5 else points - cut, case)
            owner_gain = m.r(SCORE + 4 * (side ^ 1), 4) - score[side ^ 1]
            self.assertEqual(owner_gain, 0 if st == 2 else cut, ('a curse gives nothing away',) + case)
            left, p = bars - 1, purify
            if st == 2 and completed and perfect:
                p -= 1
                if p == 0:
                    left = 0
            ends = left == 0 or budget - cut == 0
            self.assertEqual(self.status(m, side)[0], 0 if ends else st, case)
            # 2026-11-23: an ended score status keeps its module (fx) for its end cue; the module's row hook lets go once
            # the cue is drawn, and every hook checks `status` first (points() below returns the award unchanged)
            self.assertEqual(m.r(self.combat + 16 * side + 8, 1), (side ^ 1) + 1, ('owner kept for the end cue',) + case)

    def test_ended_score_status_only_draws_its_cue(self):
        """2026-11-23: an ended Siphon, Curse or Copy (status 0) whose module still holds the victim (fx) for its end
        cue takes, moves and copies nothing; its row hook lets go of the victim once no cue is left to draw."""
        for st in (1, 2, 5):
            for side in (0, 1):
                mem = self.status_mem(side, st, 1, 3, 400, 51) + [(self.combat + 16 * side + 10, 0, 1),
                                                                 (SCORE, 5000, 4), (SCORE + 4, 5000, 4)]
                m = self.call('Combat_Points', (side, 920, 5), mem)
                self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), 920, ('award unchanged', st, side))
                self.assertEqual([m.r(SCORE, 4), m.r(SCORE + 4, 4)], [5000, 5000], ('nothing moved', st, side))
                m = M.Machine(self.gf, self.main, entry=self.sym['Combat_Row'], stop=M.RET, extra=self.extra)
                m.run(dict(mem=[(m_, v, n) for m_, v, n in mem] + [(PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4)] +
                           [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(4)],
                           regs={M.R.UC_MIPS_REG_A0: side, M.R.UC_MIPS_REG_A1: SEQ_AT, M.R.UC_MIPS_REG_A2: 0}), [])
                self.assertEqual(m.r(self.combat + 16 * side + 8, 1), 0, ('let go: no cue left', st, side))

    def test_drain_cuts_meter_gain(self):
        """Phase D (Heat, Gas-O): a completed command's meter gain loses the drain's cut (1/256), except a Just
        while the strength is Just-exempt; a gravity or copy status leaves the gain alone."""
        rng = random.Random(43)
        for _ in range(200):
            side, st = rng.randrange(2), rng.choice([0, 3, 4, 4, 5])
            cut, exempt, perfect = rng.choice([64, 90, 102, 154]), rng.randrange(2), rng.randrange(2)
            cmd = rng.choice([5, 0x2A, 60])
            mem = self.side_mem(side, 10000, (10000, 10000), 256, 3, 1, 0, perfect, 1) + \
                self.status_mem(side, st, 1, 6, exempt, cut)
            m = self.call('Combat_OnAward', (side, cmd), mem)
            g = model_gain(model_base(cmd, perfect, 1), 0, 256)
            if st == 4 and not (perfect and exempt):
                g -= g * cut >> 8
            self.assertEqual(self.meter(m, side), min(CAP, 10000 + g), (st, cut, exempt, perfect, cmd))

    def test_gravity(self):
        """Gravity shows only while its owner's victim is up; one command per bar; ends after its count."""
        for kd in (0, 2):
            for lvl in (1, 2):
                for bars in (1, 3):
                    mem = self.status_mem(0, 3, lvl, bars, 0, 0, kd)
                    m = self.call('Combat_Gravity', (0,), mem)
                    self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), 0 if kd else lvl)
                    m = self.call('Combat_EndBar', (), mem)
                    left = bars - (0 if kd else 1)
                    self.assertEqual(m.r(self.combat + 10, 1), 3 if left else 0, (kd, lvl, bars))
                    self.assertEqual(m.r(self.combat + 8, 1), 2 if left else 0, ('owner', kd, lvl, bars))
                    self.assertEqual(m.r(self.combat + 9, 1), max(0, kd - 1))

    def test_bar_countdowns(self):
        """Phase D drain: its bars count only once the victim is up; siphon, curse and copy count awards, not bars."""
        for st in (1, 2, 4, 5, 6, 7):
            for kd in (0, 2):
                for bars in (1, 3):
                    m = self.call('Combat_EndBar', (), self.status_mem(1, st, 1, bars, 100, 64, kd))
                    left = bars - 1 if st == 4 and not kd else bars
                    self.assertEqual((m.r(self.combat + 16 + 10, 1), m.r(self.combat + 16 + 12, 1)),
                                     (st if left else 0, left), (st, kd, bars))
                    self.assertEqual(m.r(self.combat + 16 + 9, 1), max(0, kd - 1))

    def test_gravity_row(self):
        """6.4 on the real frame since the P4 space round (2026-11-22): the drawer always gets the offered command
        (Pander's module rewrites the drawn packets, test_gravity_module) and the frame leaves the progress counter
        alone, so a status module's CPU slip (steps_entered = -1 in Combat_Row) is no longer undone."""
        mach = M.Machine(self.gf, self.main, entry=0x8009A058, stop=M.RET, stubs=M.frame_stubs(self.sym))
        TAB, SEQ = 0x80177000, 0x80177100
        stored = [0x20, 0x1000, 0x2000, 0x8000]          # final-first: drawn Left, Right, Up, O
        want = {0: stored, 1: stored, 2: stored}
        rng = random.Random(64)
        for level, row in want.items():
            for _ in range(80):
                st, rv = M.frame_state(rng)
                st['mem'] += [(0x8005FC02, 0, 1), (0x8005FC06, 0, 1), (0x8005FC07, 0, 1), (0x8005F7C8, 1, 1),
                              (0x8005E7BC, 3, 4), (M.ACTOR[1] + 4, 2, 1), (0x8005FBBD, 0, 1), (MS + 0x32 + 2, 12, 2),
                              (SA + 0x24 + 0x10, 2, 1), (0x8004EDCC + 4 * 17, TAB, 4), (TAB + 48, SEQ, 4), (M.RULES, 0, 1),
                              (self.combat + 26, 3 if level else 0, 1), (self.combat + 27, level, 1), (self.combat + 25, 0, 1)]
                st['mem'] += [(SEQ + 2 * i, v, 2) for i, v in enumerate(stored + [0])]
                ram, calls, *_ = mach.run(st, rv)
                drawn = [c for c in calls if c[0] == 'Hud_DrawCommandRow' and c[4] == 1]
                if drawn:
                    o = drawn[0][3] & 0x1FFFFF
                    got = [int(ram[o + 2 * i]) | int(ram[o + 2 * i + 1]) << 8 for i in range(5)]
                    self.assertEqual(got, row + [0], level)
                    self.assertEqual(int(ram[(SA + 0x34) & 0x1FFFFF]), 2, 'steps untouched')
                    break
            else:
                self.fail(f'no row drawn for level {level}')

    def test_gravity_module(self):
        """Pander's module on the drawn row: level 1 mirrors the icons' x, level 2 also gives each arrow its
        opposite's texture (u, v, CLUT of Hud_DrawCommandRow's icon for that button); entered-step shading is
        dropped (a failed row's black stays); a CPU victim slips."""
        seq = [0x20, 0x1000, 0x2000, 0x8000]
        opposite = {0x1000: 0x4000, 0x2000: 0x8000, 0x4000: 0x1000, 0x8000: 0x2000}
        icon_word = {}
        for bit in (0x1000, 0x2000, 0x4000, 0x8000):     # the native row's texture word per arrow
            nat = M.Machine(self.gf, self.main, entry=0x800981D4, stop=M.RET, stubs={})
            mem = [(PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4), (GAME_TYPE, 1, 2), (SEQ_AT, bit, 2), (SEQ_AT + 2, 0, 2),
                   (SA + 0x10, 0, 1)] + [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)]
            nat.run(dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: 0x1E, M.R.UC_MIPS_REG_A1: 0x71, M.R.UC_MIPS_REG_A2: SEQ_AT,
                                        M.R.UC_MIPS_REG_A3: 0}), [])
            icon_word[bit] = nat.r(PRIM_BUF + 4 * 5, 4)
        xs = [200, 170, 142, 114]
        for lvl in (1, 2):
            for shade, want_shade in ((0x808080, 0x808080), (0x404040, 0x808080), (0, 0)):
                at = 0x8017B000
                mem = [(SEQ_AT + 2 * i, v, 2) for i, v in enumerate(seq + [0])] + [
                    (PRIM, PRIM_BUF, 4), (FRAME_STEP, 1, 4), (GAME_TYPE, 1, 2), (ACTIVE, 0, 1), (OVERRIDE, 0xFF, 1)]
                for i, b in enumerate(seq):
                    p = at + 28 * i
                    nxt = (p + 28) & 0xFFFFFF if i < 3 else 0xABCDEF
                    words = [0x01000000 | (p + 8) & 0xFFFFFF, 0xE100061F, 0x04000000 | nxt, 0x64000000 | shade,
                             xs[i] | 115 << 16, icon_word.get(b, 0x0E4DB6), 21 | 13 << 16]
                    mem += [(p + 4 * k, w, 4) for k, w in enumerate(words)]
                mem += self.status_mem(0, 3, lvl, 2, 0, 0) + [(OT, OT_BUF, 4)] + \
                    [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)]
                m = self.call('Combat_Row', (0, SEQ_AT, at), mem)
                for i, b in enumerate(seq):
                    p = at + 28 * i
                    case = (lvl, hex(shade), i)
                    self.assertEqual(m.r(p + 16, 4), xs[3 - i] | 115 << 16, ('mirrored',) + case)
                    self.assertEqual(m.r(p + 12, 4) & 0xFFFFFF, want_shade, ('shading',) + case)
                    tex = icon_word[opposite[b]] if lvl == 2 and b in opposite else icon_word.get(b, 0x0E4DB6)
                    self.assertEqual(m.r(p + 20, 4), tex, ('rotated arrows',) + case)
        for kd in (0, 1):                               # the green band: steady while up, pulsing while down
            for clock in (0, 5, 11):
                mem = self.status_mem(0, 3, 2, 2, 0, 0, kd) + [(SEQ_AT, 0x1000, 2), (SEQ_AT + 2, 0, 2),
                    (PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4), (XA, clock, 4), (FRAME_STEP, 1, 4), (GAME_TYPE, 1, 2),
                    (ACTIVE, 0, 1), (OVERRIDE, 0xFF, 1)] + [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)] + \
                    [(0x8017B000 + 4 * k, w, 4) for k, w in enumerate([0x01ABCDEF, 0xE100061F, 0x04ABCDEF,
                                                                       0x64404040, 200 | 115 << 16, 0, 0])]
                m = self.call('Combat_Row', (0, SEQ_AT, 0x8017B000), mem)
                b = (clock * 3) & 63
                g = 0x78 + 2 * (b if b < 32 else 63 - b) if kd else 0xB0
                head = m.r(OT_BUF + 12, 4) | 0x80000000
                self.assertEqual(m.r(head + 4, 4) >> 24, 0xE1, ('mode first', kd, clock))
                tile = m.r(head, 4) & 0xFFFFFF | 0x80000000
                self.assertEqual(m.r(tile + 4, 4), 0x62000000 | g << 8 | g >> 2, (kd, clock))
                self.assertEqual(m.r(tile + 8, 4), 0x1E | 0x70 << 16)
                self.assertEqual(m.r(0x8017B000 + 12, 4), 0x64404040 if kd else 0x64808080,
                                 ('the rewrite only while up', kd))
        for r, slips in ((0, True), (999, False)):
            mem = self.status_mem(0, 3, 2, 2, 0, 0) + [(SEQ_AT, 0, 2), (FRAME_STEP, 1, 4), (GAME_TYPE, 1, 2),
                                                        (ACTIVE, 0, 1), (OVERRIDE, 40, 1), (SA + 0x10, 1, 1),
                                                        (PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4)] + \
                [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)]
            m = M.Machine(self.gf, self.main, entry=self.sym['Combat_Row'], stop=M.RET, extra=self.extra)
            m.run(dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: 0, M.R.UC_MIPS_REG_A1: SEQ_AT, M.R.UC_MIPS_REG_A2: 0x8017B000}),
                  [r])
            self.assertEqual(m.r(SA + 0x10, 1, True), -1 if slips else 1, ('CPU slip', r))

    test_defence_matrix = test_launch_costs = test_intent = test_end_bar = None



# ---- Phase 3 (plan 10.2): groove points and the level from them ----------------------------------------
PR = TUNING['progress']


def model_progress(cmd, perfect, progress):
    if 0x7C <= cmd <= 0x81:
        return max(0, progress + PR['miss'])
    if not (1 <= cmd <= 42 or 50 <= cmd <= 80):
        return progress
    return progress + (PR['just'] if perfect else PR['good']) + (PR['finisher_bonus'] if cmd in TUNING['gain']['two_bar_ids'] else 0)


def model_level(progress, n, level):
    i = sum(progress >= t * n // 256 for t in PR['thresholds'])
    return max(i, level)


class Phase3Progress(CombatRules):
    """T-Phase 3 rows 1 (unit part): groove points per command, the level from them, never falling;
    Classic and Practice keep the score-derived level."""

    def test_groove_points(self):
        rng = random.Random(31)
        cmds = list(range(0, 90)) + [0x6E, 0x7B, 0x7C, 0x7F, 0x81, 0xAA, 0xAC]
        for _ in range(500):
            side, cmd, perfect = rng.randrange(2), rng.choice(cmds), rng.randrange(2)
            gt, rules = rng.choice([1, 1, 2, 0, 3]), rng.choice([0, 0, 0, 1])
            prog = rng.choice([0, 1, 2, 18, 75, 300])
            mem = self.side_mem(side, 25600, game_type=gt, rules=rules, perfect=perfect) + [(self.combat + 16 * side + 2, prog, 2)]
            m = self.call('Combat_OnAward', (side, cmd), mem)
            want = prog if gt == 3 or rules == 1 else model_progress(cmd, perfect, prog)
            self.assertEqual(m.r(self.combat + 16 * side + 2, 2), want, (cmd, perfect, gt, rules, prog))

    def test_level(self):
        """Tier_Update at the native Score_UpdateTier entry: groove level under Rebalance (never falls),
        the native score table under Classic and in Practice."""
        rng = random.Random(32)
        main_base, main = self.main
        table = [int.from_bytes(main[0x80052794 - main_base + 2 * i:][:2], 'little', signed=True) for i in range(4)]
        for _ in range(400):
            side, n = rng.randrange(2), rng.choice([200, 224, 248, 256, 384])
            gt, rules = rng.choice([1, 2, 0, 3]), rng.choice([0, 0, 1])
            prog, level = rng.choice([0, 18, 19, 40, 57, 75, 76, 200, rng.randrange(120)]), rng.randrange(5)
            score = rng.choice([0, 4000, 9300, 20000, rng.randrange(25000)])
            mem = self.side_mem(side, 25600, n=n, game_type=gt, rules=rules) + [
                (self.combat + 16 * side + 2, prog, 2), (MS + side * 0x32 + 0x1C, level, 2), (SCORE + 4 * side, score, 4)]
            m = self.call('Tier_Update', (side,), mem)
            if gt == 3 or rules == 1:
                want = sum(score >= t * n // 256 for t in table)
            else:
                want = model_level(prog, n, level)
            self.assertEqual(m.r(MS + side * 0x32 + 0x1C, 2), want, (gt, rules, prog, level, score, n))



# ---- Groove bar under REBALANCE (user decisions 2026-11-19; lamp_meter.c NEW CE) ---------------------------
LM = 0x8009EE80                       # g_LampMeter (Game Flow BSS): event +E4, matched +E8, finale +E9, finale_state +EA


class Phase4Groove(CombatRules):
    """Words light 2/3/4 lamps (1/2/3 until 2026-11-21) owned by their player (their column first, then the lowest
    empty lamp); a full bar repaints the opponent's oldest lamps; the draw opens on a settled bar of open_lamps or more
    (CE_GrooveOpenLamps; no late shortcut since 2026-11-21) past earliest_q8 / 256 of the song with left_beats left;
    since 2026-11-25 the winner is drawn first at near-even odds (Groove_OddsP1) and the roulette stops on its lamp
    (until then a lamp was one ticket, and a heavy knocked the victim's newest lamp);
    COMBAT RULES = CLASSIC never touches the groove state."""
    GR = TUNING['groove']

    def frame(self, fn, st, args=(), rand=()):
        g = self.sym['G']
        m = M.Machine(self.gf, self.main, entry=self.sym[fn], stop=M.RET)
        mem = [(M.RULES, st.get('rules', 0), 1), (GAME_TYPE, st.get('gt', 1), 2), (0x8006EE8C, st.get('step', 1), 4),
               (0x8005F7C0, st.get('beat', 0), 2), (0x8005FCA2, st.get('total', 300), 2),
               (0x80052E10, 0x80190000, 4), (0x8006EE74, 0x80191000, 4),
               (0x8005FBC5, st.get('players', 0) & 0xFF, 1), (0x8005FBF4, 0, 1),
               (0x8005FBE8, st.get('score', (0, 0))[0], 4), (0x8005FBEC, st.get('score', (0, 0))[1], 4)]
        mem += [(LM + i, b, 1) for i, b in enumerate(st.get('lm', bytes(0xEE)))]
        mem += [(g + i, b, 1) for i, b in enumerate(st.get('g', bytes(24)))]
        if 'open' in st:                                   # 2026-11-21: the lamps that open the draw (a data byte)
            mem.append((self.sym['CE_GrooveOpenLamps'], st['open'], 1))
        m.run(dict(mem=mem, regs=dict(zip((M.R.UC_MIPS_REG_A0,), args))), list(rand))
        read = lambda a, n: bytes(m.uc.mem_read(a & 0x1FFFFFFF, n))
        return dict(st, lm=read(LM, 0xEE), g=read(g, 24), players=read(0x8005FBC5, 1)[0], latched=read(0x8005FBF4, 1)[0],
                    calls=m.calls)

    @staticmethod
    def with_events(st, e0, e1):
        lm = bytearray(st.get('lm', bytes(0xEE)))
        lm[0xE4], lm[0xE5] = e0, e1
        return dict(st, lm=bytes(lm))

    @staticmethod
    def bar(own, ages=None, pop=16):
        ages = ages or [i + 1 if o else 0 for i, o in enumerate(own)]
        return bytes(own) + bytes(ages) + bytes([max(ages), 0, pop, 0, 0, 0])

    def test_words_light_lamps(self):
        """Words light their own column first (COOL 0, CHILLIN' 1, FREEZE 2; lamp n = column n % 3, row n / 3),
        then the lowest empty lamp; draw_bar keeps each column's lamps in col[c].count, which the retail letter
        flight aims with, and each owner's lamps in G.cnt."""
        self.assertEqual(self.GR['values'], [2, 3, 4], 'the layouts below are for COOL 2, CHILLIN\' 3, FREEZE 4')
        st = self.frame('LampMeter_Update', self.with_events({}, 6, 0))                  # P1 COOL: column 0
        self.assertEqual(list(st['g'][:9]), [1, 0, 0, 1, 0, 0, 0, 0, 0])
        st = self.frame('LampMeter_Update', self.with_events(st, 0, 8))                  # P2 FREEZE: column 2, lamp 1
        self.assertEqual(list(st['g'][:9]), [1, 2, 2, 1, 0, 2, 0, 0, 2])
        st = self.frame('LampMeter_Update', self.with_events(st, 7, 6))                  # P1 CHILLIN', then P2 COOL
        self.assertEqual(list(st['g'][:9]), [2, 2, 2, 2, 1, 2, 1, 1, 2], 'the full bar: P2 repaints P1\'s two oldest')
        self.assertEqual(list(st['g'][9:18]), [10, 6, 3, 11, 7, 4, 9, 8, 5], 'ages in the order lit')
        self.assertEqual(st['lm'][0xE4:0xE6], bytes(2), 'events consumed')
        self.assertEqual([st['lm'][c * 0x4C + 0x48] for c in range(3)], [3, 3, 3], 'col[c].count = column c lamps')
        self.assertEqual(list(st['g'][22:24]), [3, 6], 'G.cnt: P1 3 lamps, P2 6')
        st = self.frame('LampMeter_Update', self.with_events(dict(g=self.bar([0, 0, 2, 0, 0, 2, 0, 0, 2])), 0, 8))
        self.assertEqual(list(st['g'][:9]), [2, 2, 2, 2, 2, 2, 0, 0, 2], 'a full column spills to the lowest empty')

    def test_full_bar_repaints_the_oldest_opponent_lamps(self):
        own, ages = [1] * 9, [5, 3, 9, 1, 7, 2, 8, 4, 6]
        st = self.frame('LampMeter_Update', self.with_events(dict(g=self.bar(own, ages)), 0, 7))    # P2 CHILLIN' (3)
        self.assertEqual(list(st['g'][:9]), [1, 2, 1, 2, 1, 2, 1, 1, 1], 'ages 1, 2 and 3 become P2')
        st = self.frame('LampMeter_Update', self.with_events(dict(g=self.bar([2] * 9)), 0, 6))      # all P2 already
        self.assertEqual(list(st['g'][:9]), [2] * 9)

    def test_draw_opens_only_full_settled_and_not_early(self):
        """2026-11-21 (amendment s4): the draw opens on a settled bar of open_lamps (CE_GrooveOpenLamps; 5 from the
        measured runs, LOTTERY.md) or more past earliest_q8 / 256 of the song; with deadline_lamps 0 there is no late
        shortcut, so a shorter bar never opens it, however late (a song may end without a draw). The byte is the knob:
        7 opens a 7-lamp bar, 10 never. And only while left_beats or more beats are left, so the whole 8-bar prize can
        follow."""
        full = self.bar([1, 2, 1, 2, 1, 2, 1, 2, 1])
        cut = (self.GR['earliest_q8'] * 300 + 255) // 256                               # first beat allowed
        last = 300 - self.GR['left_beats']                                               # last beat allowed (2026-11-21)
        open_ = self.GR['open_lamps']
        seven = self.bar([1, 2, 1, 2, 1, 2, 1, 0, 0])
        at = self.bar(([1, 2] * 5)[:open_] + [0] * (9 - open_))                         # exactly open_lamps
        short = self.bar(([1, 2] * 5)[:open_ - 1] + [0] * (10 - open_))                 # one below open_lamps
        self.assertEqual(self.GR['deadline_lamps'], 0, 'the late shortcut is off')
        cases = [(full, cut - 1, {}, 0), (full, cut, {}, 1), (full, last, {}, 1),
                 (full, last + 1, {}, 0), (full, 299, {}, 0),                            # too late for the whole prize
                 (at, cut, {}, 1), (at, last, {}, 1), (at, cut - 1, {}, 0), (at, last + 1, {}, 0),
                 (short, last, {}, 0), (short, cut, {}, 0),
                 (seven, last, dict(open=9), 0), (seven, cut, dict(open=7), 1), (seven, cut - 1, dict(open=7), 0),
                 (full, last, dict(open=10), 0), (bytes(24), last, {}, 0),
                 (full[:20] + bytes([3]) + full[21:], last, {}, 0)]                      # pop not settled
        for g, beat, extra, opens in cases:
            st = self.frame('LampMeter_Update', dict(g=g, beat=beat, **extra))
            self.assertEqual((st['lm'][0xE8], st['lm'][0xE9]), (opens, opens), (beat, list(g[:9]), g[20], extra))

    def spin(self, own, r, scores=(0, 0)):
        """Run the draw from finale state 1 with rand() = r first; G.cnt as draw_bar last left it."""
        lm = bytearray(0xEE)
        lm[0xE8], lm[0xE9], lm[0xEA] = 1, 1, 1
        g = bytearray(self.bar(own)); g[22], g[23] = own.count(1), own.count(2)
        st = dict(lm=bytes(lm), g=bytes(g), step=64, score=scores)
        for k in range(60):
            st = self.frame('LampMeter_UpdateMatchFinale', st, rand=[r] if k == 0 else [])
            if st['players']:
                break
        return st

    def test_draw_odds_are_near_even(self):
        """2026-11-25 (user: "way more even in terms of odds ... the rich shouldnt get richer"): the winner is drawn first,
        P1 when rand() & 255 < 128 + lamp_q8 x (lamps1 - lamps2) + catchup_q8 x (P2's lead >> 5, clamped +-256) / 256,
        clamped to [min_q8, 256 - min_q8]; the roulette stops on one of the winner's lamps."""
        G = self.GR
        self.assertEqual((G['lamp_q8'], G['catchup_q8'], G['min_q8']), (4, 64, 77), 'the cases below')
        own = [1, 1, 2, 1, 1, 2, 1, 1, 2]                     # P1 6 lamps, P2 3: P1's chance 140 / 256
        for r, want in ((0, 1), (139, 1), (140, 2), (255, 2), (256 + 139, 1)):
            st = self.spin(own, r)
            self.assertEqual((st['players'], st['latched']), (want, want), r)
            self.assertIn(st['players'], [own[n] for n in range(9)], 'stops on a lamp of the winner')
        # P2 leads by 9000 (>= 8192: the full tilt), so the trailing P1 gains: 140 + 64 = 204, clamped to 179 (70 %)
        self.assertEqual(self.spin(own, 178, scores=(0, 9000))['players'], 1)
        self.assertEqual(self.spin(own, 179, scores=(0, 9000))['players'], 2)
        # P1 leads by 9000: 140 - 64 = 76, clamped to 77 (the leader with twice the lamps keeps 30 %)
        self.assertEqual(self.spin(own, 76, scores=(9000, 0))['players'], 1)
        self.assertEqual(self.spin(own, 77, scores=(9000, 0))['players'], 2)
        allp1 = [1] * 9
        # P1 owns every lamp and leads by 20000: 128 + 36 - 64 = 100, so the leader with the full bar has 39 %
        self.assertEqual(self.spin(allp1, 99, scores=(20000, 0))['players'], 1)
        st = self.spin(allp1, 100, scores=(20000, 0))
        self.assertEqual(st['players'], 2, 'the trailing side with no lamp wins 61 %')
        self.assertEqual(list(st['g'][:9]).count(2), 1, 'and one lamp lights in its colour')
        # P1 owns every lamp and trails by 20000: 128 + 36 + 64 = 228, clamped to 179 (each side keeps 30 %)
        self.assertEqual(self.spin(allp1, 178, scores=(0, 20000))['players'], 1)
        self.assertEqual(self.spin(allp1, 179, scores=(0, 20000))['players'], 2)

    def test_prize_is_a_level(self):
        """2026-11-25 (user decision): under REBALANCE the draw's winner gets prize_bars double bars, one command level
        (at most L4) and a chain restart (CE_LevelUp); CLASSIC keeps retail's 8 bars for every matched side."""
        BONUS, lvl_at = 0x8005FBDC, lambda side: MS + side * 0x32 + 0x1C          # MatchSide.level, u16
        up = self.sym['CE_LevelUp']
        for rules, matched, levels, want_bars, want_levels, want_up in (
                (0, 2, (1, 2), [0, self.GR['prize_bars']], [1, 3], [0, 1]),
                (0, 1, (4, 0), [self.GR['prize_bars'], 0], [4, 0], [1, 0]),   # L4 stays L4
                (1, 3, (1, 2), [8, 8], [1, 2], [0, 0])):
            m = M.Machine(self.gf, self.main, entry=self.sym['Groove_Latch'], stop=M.RET)
            mem = [(M.RULES, rules, 1), (BONUS, 0, 2), (up, 0, 2), (lvl_at(0), levels[0], 2), (lvl_at(1), levels[1], 2)]
            m.run(dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: matched}), [])
            got = ([m.r(BONUS + i, 1) for i in (0, 1)], [m.r(lvl_at(i), 2) for i in (0, 1)], [m.r(up + i, 1) for i in (0, 1)])
            self.assertEqual(got, (want_bars, want_levels, want_up), (rules, matched, levels))

    def test_winner_without_lamps_lights_one(self):
        own = [2, 2, 0, 0, 0, 0, 0, 0, 0]                     # P1 owns none: an empty lamp of column 0 lights for it
        st = self.spin(own, 0)
        self.assertEqual(st['players'], 1)
        self.assertEqual(list(st['g'][:9]), [2, 2, 0, 1, 0, 0, 0, 0, 0])

    def test_roulette_sound_and_steps(self):
        """Every step plays the menu cursor click softly and moves to the next lit lamp, slowing down; the stop
        plays the decide sound once and hands the winner over; the winner then pulses (scale 0x1400..0x1C00)."""
        sfx = self.GR['sfx']
        own = [1, 0, 2, 0, 1, 0, 0, 2, 0]
        lm = bytearray(0xEE)
        lm[0xE8], lm[0xE9], lm[0xEA] = 1, 1, 1
        st, seen, sounds, frames = dict(lm=bytes(lm), g=self.bar(own), step=1), [], [], 0
        for k in range(400):
            st = self.frame('LampMeter_UpdateMatchFinale', st, rand=[3, 5, 7] if k == 0 else [])   # tickets 3 and 5 are empty: drawn again
            calls = [c for c in st['calls'] if c[0] == 'Sfx_Play']
            sounds += [c[1:4] for c in calls]
            if calls:
                seen.append((frames, st['lm'][0xEB] % 9))
            frames += 1
            if st['players']:
                break
        positions = [p for _, p in seen]
        self.assertTrue(all(own[p] for p in positions), ('only lit lamps', positions))
        self.assertEqual(sounds[:-1], [(sfx['step'], sfx['step_volume'], sfx['step_volume'])] * (len(sounds) - 1))
        self.assertEqual(sounds[-1], (sfx['stop'], sfx['stop_volume'], sfx['stop_volume']), 'one decide at the stop')
        self.assertEqual(st['players'], own[positions[-1]])
        gaps = [b[0] - a[0] for a, b in zip(seen, seen[1:])]
        self.assertEqual(gaps, sorted(gaps), ('steps slow down', gaps))
        self.assertGreaterEqual(min(gaps), self.GR['step_frames'])

    def test_bar_shrinks_away_after_the_prize(self):
        """Once the stage takes the prize (g_LampMatchPlayers -1) the bar shrinks away in its own colours for 16
        frames, then the finale ends (state 0); the retail fly-off, which draws all nine lamps in the column colours,
        never runs under REBALANCE."""
        own = [1, 2, 0, 1, 0, 0, 0, 0, 0]
        lm = bytearray(0xEE)
        lm[0xE8], lm[0xE9], lm[0xEA], lm[0xEB], lm[0xEC] = 1, 1, 2, 21, 21      # landed on lamp 3
        st = dict(lm=bytes(lm), g=self.bar(own), step=1, players=0xFF)
        states = []
        for k in range(20):
            st = self.frame('LampMeter_UpdateMatchFinale', st)
            states.append(st['lm'][0xEA])
        self.assertEqual(states[0], 3, 'the prize taken: shrink')
        self.assertIn(0, states, 'the finale ends')
        self.assertEqual(states.index(0), 16, 'after 16 frames')
        self.assertNotIn(4, states, 'no retail fly-off')
        self.assertEqual([st['lm'][c * 0x4C + 0x48] for c in range(3)], [2, 1, 0], 'column counts: the lamps of the bar')

    def test_classic_and_init(self):
        st = self.frame('LampMeter_Update', self.with_events(dict(rules=1), 6, 8))
        self.assertEqual(st['g'], bytes(24), 'CLASSIC never touches the groove bar')
        self.assertNotEqual(st['lm'][0x48], 0, 'the retail column count moved')
        g = self.sym['G'] & 0x1FFFFFFF
        for rules in (0, 1):                     # memset is the exe routine (a stub here): its call is the check
            st = self.frame('LampMeter_Init', dict(rules=rules, g=self.bar([1] * 9)), rand=[0, 1, 2, 0, 1])
            cleared = [c for c in st['calls'] if c[0] == 'memset' and c[1] & 0x1FFFFFFF == g and c[2:4] == (0, 24)]
            self.assertEqual(len(cleared), 1 - rules,       # CLASSIC keeps the retail call log exactly
                             ('empty bar at every REBALANCE match', rules, st['calls'][:4]))



class CpuDefence(CombatRules):
    """User spec 2026-11-20 s65: a CPU's answer to a heavy is chosen without looking at its own timing roll. Through
    the compiled bar judge (Match_JudgeBar, side 1 CPU at level 100, P1's heavy in flight, REVISED): every rand()
    returns one value, so the order of the draws does not matter. 30: Good roll, switch -> R2 (a Block downstream);
    72: Just roll, switch -> R2 (a Dodge; until 2026-11-20 the switch was skipped after a Just roll, R1 = Reflect);
    110: Just roll, no switch (110 >= level) -> R1 (Jammer, a Reflect)."""
    def judge(self, value):
        import random
        st, _ = M.random_state(random.Random(4))
        mem = [m for m in st['mem'] if m[0] != M.RULES]
        beats = sorted((m for m in mem if M.BEATS <= m[0] < M.BEATS + 160), key=lambda m: m[0])
        bar = 8
        raw3 = struct.unpack('<h', struct.pack('<H', beats[bar + 3][1] & 0xFFFF))[0]
        good = 5
        sets = {M.G['XaClock'][0]: (raw3 + good, 4), M.G['FlowStep'][0]: (3, 4), M.G['BarJudged'][0]: (0, 1),
                M.G['BarBeat'][0]: (bar, 2), M.G['Good'][0]: (good, 1), M.G['Perfect'][0]: (1, 1),
                M.G['SectionTurn'][0]: (3, 1), M.G['Started'][0]: (1, 1), M.G['GameType'][0]: (2, 2),
                M.G['BeatsLeft'][0]: (12, 2), M.RULES: (0, 1),
                M.MS + 0x08: (1, 1), M.MS + 0x2C: (1, 1), M.MS + 0x26: (1, 2), M.MS + 0x28: (0, 1),      # P1: heavy out
                M.MS + 0x32 + 0x08: (4, 1), M.MS + 0x32 + 0x30: (100, 1), M.MS + 0x32 + 0x2C: (0, 1),
                M.MS + 0x32 + 0x20: (0, 2), M.MS + 0x32 + 0x22: (0, 2), M.MS + 0x32 + 0x28: (0, 1),
                M.SA + 0x24 + 0x10: (3, 1), M.ACTOR[1] + 0: (1, 1), M.ACTOR[1] + 4: (0, 1),
                self.combat + 7: (2, 1), self.combat + 16 + 0x0C: (0, 1)}
        mem = [m for m in mem if m[0] not in sets] + [(a, v, n) for a, (v, n) in sets.items()]
        m = M.Machine(self.gf, self.main, entry=self.sym['Match_JudgeBar'], stop=M.RET)
        m.run(dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: 1, M.R.UC_MIPS_REG_A1: 0}), [value] * 64)
        return m.r(M.SA + 0x24 + 0x14, 2), m.r(M.MS + 0x32 + 0x2B, 1)

    def test_answer_does_not_depend_on_the_timing_roll(self):
        self.assertEqual(self.judge(30), (0xAA, 0), 'Good roll, switch: R2 (Block)')
        self.assertEqual(self.judge(72), (0xAA, 1), 'Just roll, switch: R2 (Dodge), not R1')
        self.assertEqual(self.judge(110), (0x6E, 1), 'Just roll, no switch: R1 (Reflect)')


# ---- P4 group A (2026-11-22): forbidden-input traps (decomp/combat_fx/combat_fx_module.c) ------------------------
TRAP_KIND = {'arrow': 0, 'face': 1, 'mirror': 2, 'any': 3}
ENTRY = (0xF06A, 0xF0FA, 0xF060)
HIST, HIST_I, XA, MODE, ACTIVE, OVERRIDE = 0x8005FDB8, 0x800606F8, 0x8008A354, 0x8005FBBC, 0x8005FBB8, 0x800527FC
BAR_BEAT, GOOD_W, BEAT_POS, PRIM, OT = 0x8005FB74, 0x8005FBF1, 0x8005FBB4, 0x80052E10, 0x8006EE74
PRIM_BUF, OT_BUF, SEQ_AT = 0x80178000, 0x8017A000, 0x80177100


def model_trap(kind, mode, seq, key):
    """trap_button: the bit number of the marked button for a command, or None."""
    used = 0
    for b in seq:
        used |= b
    cand = ENTRY[mode % 3] & (0xF000, 0x00F0, 0xF000, 0xF0F0)[kind] & ~used
    if kind == 2 and used & 0xF000:
        m = ((used & 0x3000) << 2 | (used & 0xC000) >> 2) & cand
        if m:
            cand = m
    k = key & 15
    while cand:
        if cand >> k & 1:
            return k
        k = (k + 1) & 15
    return None


class Phase4Traps(Phase2Statuses):
    """The trap family on the compiled pool and modules: which button is marked (never one of the command's, never
    R1/R2, always one the mode reads; Grease Trap prefers the mirror of a used arrow); a press inside the window
    costs the penalty once per command; presses outside the window or of other buttons cost nothing; commands count
    only when trapped; a CPU victim springs by chance at mid-bar; the hit skips the judged command; the drawn icon is
    the row's own icon for that button (Hud_DrawCommandRow, run natively)."""
    TRAPS = [p['name'] for p in PROFILES if p['effect'] == 'trap']
    test_identity = test_hit_applies_status = test_points = test_drain_cuts_meter_gain = test_gravity = None
    test_bar_countdowns = test_gravity_row = test_heavy_incoming = test_roster_slot_identity = test_gravity_module = None

    def row_mem(self, victim, prof, *, st=6, lvl=1, bars=2, budget=0, purify=0, kd=0, key=400, mode=0, seq=(),
                presses=(), clock=420, step=2, beat3=450, good=5, score=3000, meter=15000, human=True, cpu=40, pos=0):
        other = victim ^ 1
        b = self.combat + 16 * victim
        mem = [(b + 10, st, 1), (b + 11, lvl, 1), (b + 12, bars, 1), (b + 4, budget, 2), (b + 13, purify, 1),
               (b + 14, other, 1), (b + 9, kd, 1), (b + 8, other + 1, 1), (b, meter, 2),
               (self.fxmod + 4 * other, self.fx[prof, other], 4), (M.RULES, 0, 1),
               (SA + 0x24 * victim, key, 4), (MODE + victim, mode, 1), (GAME_TYPE, 1, 2), (ACTIVE, victim, 1),
               (OVERRIDE + victim, 0xFF if human else cpu, 1), (MS + 0x32 * victim + 0x30, cpu, 1),
               (XA, clock, 4), (FRAME_STEP, step, 4), (HIST_I, 20, 4), (BAR_BEAT, 0, 2), (M.BEATS + 6, beat3, 2),
               (M.BEATS + 14, beat3 + 96, 2), (GOOD_W, good, 1), (SCORE + 4 * victim, score, 4), (SHAKE + victim, 0, 1),
               (BEAT_POS, pos, 4), (PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4)]
        mem += [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)]
        mem += [(SEQ_AT + 2 * i, v, 2) for i, v in enumerate(list(seq) + [0])]
        mem += [(HIST + victim * 0x4A0 + i * 8 + 2, 0, 2) for i in range(148)]
        for age, bits in presses:                   # age 0 = the newest sample (index 20, at `clock`)
            mem.append((HIST + victim * 0x4A0 + ((20 - age) % 148) * 8 + 2, bits, 2))
        return mem

    ICONS = 0x8017B000

    def bar_icons(self, victim, n):
        """The row's icon packets as Hud_DrawCommandRow leaves them (2026-11-22: the marked button is spliced into
        this list): per icon a DR_TPAGE and a SPRT, final button first at frame x + 0xAD, then 30 and 28 px apart."""
        mem, END, x = [], 0x00ABCDEF, (0x11D if victim else 0x1E) + 0xAD
        for i in range(n):
            a = self.ICONS + 28 * i
            nxt = (a + 28) & 0xFFFFFF if i + 1 < n else END
            mem += [(a + 4 * k, w, 4) for k, w in enumerate(
                [0x01000000 | (a + 8) & 0xFFFFFF, 0xE100063F, 0x04000000 | nxt, 0x64808080, x | 0x73 << 16,
                 0x0E4DB6, 21 | 13 << 16])]
            x -= 30 if i == 0 else 28
        return mem

    def row(self, victim, prof, rand=(), **kw):
        m = M.Machine(self.gf, self.main, entry=self.sym['Combat_Row'], stop=M.RET, extra=self.extra)
        seq = kw.get('seq', ())
        m.run(dict(mem=self.row_mem(victim, prof, **kw) + self.bar_icons(victim, len(seq)),
                   regs={M.R.UC_MIPS_REG_A0: victim, M.R.UC_MIPS_REG_A1: SEQ_AT, M.R.UC_MIPS_REG_A2: self.ICONS}),
              list(rand))
        b = self.combat + 16 * victim
        return m, dict(st=m.r(b + 10, 1), bars=m.r(b + 12, 1), budget=m.r(b + 4, 2), purify=m.r(b + 13, 1),
                       fx=m.r(b + 8, 1), score=m.r(SCORE + 4 * victim, 4), meter=m.r(b, 2),
                       shake=m.r(SHAKE + victim, 1), prim=m.r(PRIM, 4))

    def test_marked_button_and_penalty(self):
        rng = random.Random(52)
        steps = [0x1000, 0x2000, 0x4000, 0x8000, 0x20, 0x40, 0x10, 0x80]
        for _ in range(400):
            prof = rng.choice(self.TRAPS)
            p = PROFILE[prof]
            kind = TRAP_KIND[p['trap_kind']]
            victim, mode, lvl = rng.randrange(2), rng.randrange(3), rng.choice([1, 2])
            seq = [rng.choice([0x20, 0x40] if mode != 2 else steps[:4])] + \
                [rng.choice(steps[:4]) for _ in range(rng.randrange(1, 6))]
            key = rng.randrange(5, 0x8000)
            want = model_trap(kind, mode, seq, key >> 2)
            press = rng.choice(steps + [0x08, 0x02] + ([1 << want] if want is not None else []) * 4)
            age = rng.choice([0, 1, 1, 3])          # 3: older than this frame's two samples
            clock = rng.choice([key + 30, key + 1, key, key - 1 + age, 460, 456])
            case = (prof, mode, [hex(b) for b in seq], key, want, hex(press), age, clock)
            _, got = self.row(victim, prof, lvl=lvl, key=key, budget=key, purify=2, mode=mode, seq=seq,
                              presses=[(age, press)], clock=clock, beat3=450)
            if want is None:
                self.assertEqual(got['purify'], 2, ('no button to mark: unchanged',) + case)
                continue
            mark = 1 << want
            used = functools.reduce(lambda a, b: a | b, seq)
            self.assertFalse(mark & used or mark & 0x0A, ('never a command button or R1/R2',) + case)
            self.assertTrue(mark & ENTRY[mode], ('a button the mode reads',) + case)
            if kind == 2 and any(b & 0xF000 for b in seq):
                used &= 0xF000
                mirror = ((used & 0x3000) << 2 | (used & 0xC000) >> 2) & ~used & 0xF000
                if mirror:
                    self.assertTrue(mark & mirror, ('Grease Trap: a mirror of a used arrow',) + case)
            sample_clock = clock - age
            jt = (450 if 450 >= key else 450 + 96) + 5     # match_frame.c D5: a window opened after beat 4 -> next bar
            sprung = press == mark and age < 2 and key <= sample_clock <= jt
            pen = ST['trap']['penalty'][lvl - 1]
            self.assertEqual(got['score'], 3000 - pen if sprung else 3000, case)
            self.assertEqual(got['purify'], 3 if sprung else 2, case)
            self.assertEqual(got['shake'], 2 if sprung else 0, ('a slight shake for a penalty',) + case)
            mp = p.get('meter_penalty', 0) * TUNING['meter']['burn_step'] * 256
            self.assertEqual(got['meter'], 15000 - mp if sprung else 15000, ('meter penalty',) + case)

    def test_once_per_command_and_score_floor(self):
        seq = [0x20, 0x1000]
        mark = 1 << model_trap(0, 0, seq, 400 >> 2)
        _, got = self.row(0, 'strike', key=400, budget=400, purify=3, seq=seq, presses=[(0, mark)])
        self.assertEqual((got['score'], got['purify']), (3000, 3), 'a sprung trap costs nothing more')
        _, got = self.row(0, 'strike', key=400, budget=400, purify=2, seq=seq, presses=[(0, mark)], score=50)
        self.assertEqual(got['score'], 0, 'not below 0')

    def test_countdown(self):
        seq = [0x20, 0x1000]
        full = [0x40, 0x1000, 0x2000, 0x4000, 0x8000]          # every arrow used: an arrow trap has nothing to mark
        for purify, bars, s, want_bars, want_st in ((2, 2, seq, 1, 6), (2, 1, seq, 0, 0), (3, 1, seq, 0, 0),
                                                    (0, 1, seq, 1, 6), (2, 2, full, 1, 6), (0, 2, full, 2, 6)):
            _, got = self.row(1, 'strike', key=900, budget=400, purify=purify, bars=bars, seq=s, clock=905)
            case = (purify, bars, s)
            self.assertEqual((got['st'], got['bars']), (want_st, want_bars), case)
            if want_st:
                armed = model_trap(0, 0, s, 900 >> 2) is not None
                self.assertEqual((got['budget'], got['purify']), (900, 2 if armed else 0), case)
                self.assertEqual(got['prim'] != PRIM_BUF, armed, ('drawn only when armed',) + case)
            else:
                self.assertEqual(got['fx'], 0, ('the module lets go',) + case)
        _, got = self.row(1, 'strike', key=900, budget=900, purify=2, bars=1, seq=seq, clock=905)
        self.assertEqual((got['st'], got['bars']), (6, 1), 'the same command: no count')
        _, got = self.row(1, 'strike', key=900, budget=400, purify=2, bars=1, seq=seq, kd=1)
        self.assertEqual((got['st'], got['bars'], got['prim']), (6, 1, PRIM_BUF), 'a downed victim: no hook')

    def test_spring_breaks_the_combo(self):
        """2026-11-23 (user brief s4): a sprung trap resets the victim's streak (COOL / CHILLIN' / FREEZE must be
        rebuilt); a press of any other button leaves it. The sprung command's own award (the module's points hook,
        called after the judge counted the command) puts it back to 0; an unsprung one keeps it."""
        seq = [0x20, 0x1000]
        mark = 1 << model_trap(0, 0, seq, 400 >> 2)
        streak = MS + 0x16
        for press, want in ((mark, 0), (0x20, 5)):
            m = M.Machine(self.gf, self.main, entry=self.sym['Combat_Row'], stop=M.RET, extra=self.extra)
            m.run(dict(mem=self.row_mem(0, 'strike', key=400, budget=400, purify=2, seq=seq, presses=[(0, press)]) +
                       self.bar_icons(0, len(seq)) + [(streak, 5, 2)],
                       regs={M.R.UC_MIPS_REG_A0: 0, M.R.UC_MIPS_REG_A1: SEQ_AT, M.R.UC_MIPS_REG_A2: self.ICONS}), [])
            self.assertEqual(m.r(streak, 2), want, ('a press', hex(press)))
        for purify, want in ((3, 0), (2, 4)):
            m = M.Machine(self.gf, self.main, entry=self.sym['Combat_Points'], stop=M.RET, extra=self.extra)
            m.run(dict(mem=self.row_mem(0, 'strike', key=400, budget=400, purify=purify, seq=seq) + [(streak, 4, 2)],
                       regs={M.R.UC_MIPS_REG_A0: 0, M.R.UC_MIPS_REG_A1: 300, M.R.UC_MIPS_REG_A2: 5}), [])
            self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), 300, 'the award itself is unchanged')
            self.assertEqual(m.r(streak, 2), want, ('the award of a command', purify))

    def test_cpu_slip(self):
        seq = [0x20, 0x1000]
        for cpu, r, slip in ((40, 55, 1), (40, 56, 0), (100, 7, 1), (100, 8, 0)):
            _, got = self.row(0, 'tsutomu', key=900, budget=400, purify=0, seq=seq, human=False, cpu=cpu,
                              rand=[r], pos=0x100, clock=905)
            self.assertEqual(got['purify'], 2 | 8 | slip << 2, (cpu, r))
            self.assertEqual(got['score'], 3000, 'decided now, sprung at mid-bar')
            _, got = self.row(0, 'tsutomu', key=900, budget=900, purify=2 | 8 | slip << 2, seq=seq, human=False,
                              cpu=cpu, pos=0x280 + 0x400, clock=905, presses=[(0, 0xF0F0)])
            self.assertEqual(got['score'], 3000 - ST['trap']['penalty'][0] * slip, ('mid-bar', cpu, r))
            if not slip:                            # a CPU side's pad is never read
                _, got = self.row(0, 'tsutomu', key=900, budget=900, purify=10, seq=seq, human=False, cpu=cpu,
                                  clock=905, presses=[(0, 0xF0F0)])
                self.assertEqual((got['score'], got['purify']), (3000, 10), ('CPU pad ignored', cpu))

    def test_hit_skips_the_judged_command(self):
        for prof in self.TRAPS:
            for heavy in (0, 1):
                m = self.resolve_with(0, prof, heavy, [(SA, 777, 4)])
                count = PROFILE[prof]['commands'][heavy]
                got = self.status(m, 0)
                self.assertEqual(got[:4], (6, heavy + 1, count, 777) if count else (0, 0, 0, 0), (prof, heavy))

    def test_icon_is_the_rows_own(self):
        """The marked icon's texture word (u, v, CLUT) equals the native row's for the same button."""
        for bit in (4, 5, 6, 7, 12, 13, 14, 15):
            nat = M.Machine(self.gf, self.main, entry=0x800981D4, stop=M.RET, stubs={})
            mem = [(PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4), (GAME_TYPE, 1, 2), (SEQ_AT, 1 << bit, 2), (SEQ_AT + 2, 0, 2),
                   (SA + 0x10, 0, 1)] + [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)]
            nat.run(dict(mem=mem, regs={M.R.UC_MIPS_REG_A0: 0x1E, M.R.UC_MIPS_REG_A1: 0x71, M.R.UC_MIPS_REG_A2: SEQ_AT,
                                        M.R.UC_MIPS_REG_A3: 0}), [])
            native_word = nat.r(PRIM_BUF + 4 * 5, 4)               # SPRT at mode + 2 words; its u/v/clut is word 3
            # a command whose only free face/arrow is this button, for the 'any' kind (Tsutomu), Mix mode
            seq = [b for b in (0x1000, 0x2000, 0x4000, 0x8000, 0x10, 0x20, 0x40, 0x80) if b != 1 << bit]
            m, got = self.row(0, 'tsutomu', key=900, budget=900, purify=2, mode=1, seq=seq, clock=905)
            # allocated first (2026-11-23): the slash's 4 lines (4 words each) and the scope line (4), then the shine
            # slice while it sweeps (5), then the icon
            shine = 20 + (5 if 905 & 31 < 18 else 0)
            self.assertGreater(got['prim'], PRIM_BUF + 4 * (7 + shine), 'slash, line, (shine,) icon, page, the rims')
            self.assertEqual(m.r(PRIM_BUF + 4 * shine + 12, 4), native_word, hex(1 << bit))

    MASKS = json.loads((Path(__file__).resolve().parents[1] /
                        'notes/combat_rebalance_20261117/runtime/icon_masks.json').read_text())['icons']

    @classmethod
    def rims(cls, button, w, x, y):
        """The outline glow's rows as drawn (inner rim first, each layer bottom row first): the icon's silhouette
        (icon_masks.json spans) grown by a diamond of radius r, one 1-pixel additive red row per line."""
        sh = cls.MASKS[button]['spans']
        out = []
        for b in (1, 0):
            r = 1 if b else 2 + (w >> 3)
            for ry in range(12 + r, -r - 1, -1):
                lo, hi = 99, -99
                for dy in range(-r, r + 1):
                    yy, g = ry + dy, r - abs(dy)
                    if 0 <= yy < 13 and sh[yy][0] != 255:
                        lo, hi = min(lo, sh[yy][0] - g), max(hi, sh[yy][1] + g)
                if lo <= hi:
                    out.append([0x62000000 | (0x30 + 2 * w if b else 0x18 + w), (x + lo) & 0xFFFF | (y + ry) << 16,
                                (hi - lo + 1) | 1 << 16])
        return out

    def test_marker_glows_inside_the_bar(self):
        """2026-11-23 (user): an inline anti-note just before the command, slashed, over a scope line (asserted at the
        end). 2026-11-22 (user): the marked button sits inside the command bar (left of the command; just left of the bar
        when the command fills it), bright red, with a red glow that outlines the icon itself ("not a giant square"):
        its silhouette grown by a diamond, one additive row per line, an inner rim (r 1) and a breathing outer rim
        (r 2..5). Spliced into the row's list after its first page: additive page, the rims, the row's page again,
        the icon, the shine (while it sweeps), then the row's first SPRT. The shine (a 4-pixel bright slice of the
        icon) crosses the icon in the first 18 of every 32 ticks. Sprung: dark grey, no glow, no shine."""
        for n, sprung, clock in ((2, 0, 0), (6, 0, 24), (7, 0, 8), (2, 1, 0), (3, 0, 15), (3, 0, 40)):
            seq = [0x20] + [0x1000] * (n - 1)
            m, got = self.row(0, 'strike', key=900, budget=900, purify=2 | sprung, seq=seq, clock=clock)
            chain = []
            a = self.ICONS
            while a & 0xFFFFFF != 0xABCDEF and len(chain) < 120:
                a |= 0x80000000
                tag = m.r(a, 4)
                chain.append([m.r(a + 4 * (k + 1), 4) for k in range(tag >> 24)])
                a = tag & 0xFFFFFF
            case = (n, sprung, clock)
            w = (clock * 2) & 63
            w = w if w < 32 else 63 - w
            s, shine = clock & 31, not sprung and (clock & 31) < 18
            if sprung:
                self.assertEqual([len(c) for c in chain[:9]], [1, 1, 4, 3, 3, 3, 3, 3, 4],
                                 ('page, page again, icon, scope line, slash, row SPRT',) + case)
                icon = chain[2]
                self.assertEqual(icon[0], 0x64303030, ('grey',) + case)
                k, shine = 1, False
            else:
                self.assertEqual(chain[1], [0xE100063F & ~0x60 | 0x20], ('additive page',) + case)
                k = 2
                while len(chain[k]) == 3:
                    k += 1
                icon = chain[k + 1]
                x, y = icon[1] & 0xFFFF, icon[1] >> 16
                bit = model_trap(0, 0, seq, 900 >> 2)
                button = {12: 'Up', 13: 'Right', 14: 'Down', 15: 'Left'}[bit]
                self.assertEqual(chain[2:k], self.rims(button, w, x, y), ('the outline rims',) + case)
                self.assertEqual(chain[k], [0xE100063F], ("the row's page again",) + case)
                self.assertEqual(icon[0], 0x64000000 | (0x30 + w) << 16 | (0x30 + w) << 8 | 0xFF,
                                 ('bright red, breathing',) + case)
                if shine:
                    self.assertEqual(chain[k + 2], [0x64C0C0FF, (x + s) & 0xFFFF | y << 16, icon[2] + s, 4 | 13 << 16],
                                     ('the shine slice',) + case)
            # 2026-11-23: an inline anti-note, a small gap before the command's first button (at the bar's left edge
            # when the command fills it), crossed by a slash (dark, red, red, dark lines) over a scope line under
            # the whole command
            left = 0x1E + 0xAD - 30 - 28 * (n - 2)
            want = max(left - 29, 0x1E + 2)
            self.assertEqual(icon[1] & 0xFFFF, want, ('just before the command',) + case)
            self.assertEqual(icon[1] >> 16, 0x73, case)
            red = 0x404040 if sprung else 0x1818FF
            j = k + 2 + shine
            self.assertEqual(chain[j], [0x60000000 | red, want | (0x73 + 15) << 16, (0x1E + 0xAD + 20 - want) | 1 << 16],
                             ('the scope line under the command',) + case)
            for i, l in zip((2, 1, 0, -1), chain[j + 1:j + 5]):
                self.assertEqual(l, [0x40000000 | (red if 0 <= i < 2 else 0), (want + 1 + i) | 0x73 << 16,
                                     (want + 18 + i) | (0x73 + 12) << 16], ('the slash', i) + case)
            self.assertEqual(chain[j + 5][1], (0x1E + 0xAD) | 0x73 << 16, ('the row SPRT',) + case)

    def test_outline_shapes_are_the_measured_icons(self):
        """The module's Shape table is the icon_masks.json spans (read from VRAM through each icon's CLUT)."""
        import re
        src = (Path(__file__).resolve().parents[1] / 'decomp/combat_fx/combat_fx_module.c').read_text()
        body = src[src.index('static const u8 Shape[8][13][2]'):]
        body = body[:body.index('};')]
        rows = re.findall(r'\{((?:\{\d+, \d+\}, ){12}\{\d+, \d+\})\}', body)
        got = [[list(map(int, p)) for p in re.findall(r'\{(\d+), (\d+)\}', r)] for r in rows]
        names = ['Triangle', 'Circle', 'Cross', 'Square', 'Up', 'Right', 'Down', 'Left']
        self.assertEqual(got, [self.MASKS[n]['spans'] for n in names])


# ---- P4 group B (2026-11-22): command transformations (decomp/combat_fx/combat_fx_module.c) --------------------
TRANSFORM_KIND = {'swap': 0, 'paint': 1, 'wobble': 2, 'shrink': 3}
TWO_BAR_IDS = (4, 10, 16, 22, 30, 36, 40, 42)
TABLE_PTR, TABLE, SEQS = 0x8004EDCC, 0x80178800, 0x80179000


def distance(a, b):
    if len(a) != len(b):
        return 99
    return (a[0] != b[0]) * 8 + sum(x != y for x, y in zip(a[1:], b[1:]))


def model_pick(seqs, id_, kind, level, r):
    """The transformed command for offered id (None: unchanged) with rand() returning r. Swap: any other normal
    one-bar move of the same length; paint: those at the nearest distance (+1 for the heavy)."""
    if not 1 <= id_ <= 42 or id_ in TWO_BAR_IDS:
        return None
    ok = [k for k in range(1, 43) if k != id_ and k not in TWO_BAR_IDS and 0 < distance(seqs[id_], seqs[k]) < 99]
    if kind == 1 and ok:
        limit = min(distance(seqs[id_], seqs[k]) for k in ok) + level - 1
        ok = [k for k in ok if distance(seqs[id_], seqs[k]) <= limit]
    return ok[r % len(ok)] if ok else None


class Phase4Transforms(Phase2Statuses):
    """The transformation family: Combat_Pick offers another real command of the victim's own list (same length;
    Frida's the nearest such command, +1 step for the heavy), only for normal one-bar moves, counted
    per transformed command, ending at the next pick after the count; presentation kinds count every command and
    rewrite the drawn row (wobble y, 3/4-size quads); the changed icons get frames spliced behind them; a CPU victim
    slips; a downed or effect-less side is never changed."""
    TRANSFORMS = [p['name'] for p in PROFILES if p['effect'] == 'transform']
    test_identity = test_hit_applies_status = test_points = test_drain_cuts_meter_gain = test_gravity = None
    test_bar_countdowns = test_gravity_row = test_heavy_incoming = test_roster_slot_identity = test_gravity_module = None

    def table_mem(self, side, ch, mode, seqs):
        row = side + mode * 2 + ch * 8
        mem = [(TABLE_PTR + 4 * row, TABLE, 4), (MODE + side, mode, 1),
               (ACTORS + 8 * side, M.ACTOR[side], 4), (M.ACTOR[side] + 4, ch, 1)]
        at = SEQS
        for k in range(43):
            mem.append((TABLE + 4 * k, at, 4))
            for i, b in enumerate(list(seqs[k]) + [0]):
                mem.append((at + 2 * i, b, 2))
            at += 2 * (len(seqs[k]) + 1)
        return mem

    def status7(self, victim, prof, lvl, bars, budget=0, purify=0, kd=0):
        other, b = victim ^ 1, self.combat + 16 * victim
        return [(b + 10, 7, 1), (b + 11, lvl, 1), (b + 12, bars, 1), (b + 4, budget, 2), (b + 13, purify, 1),
                (b + 14, other, 1), (b + 9, kd, 1), (b + 8, other + 1, 1), (M.RULES, 0, 1),
                (self.fxmod + 4 * other, self.fx[prof, other], 4)]

    def state(self, m, victim):
        b = self.combat + 16 * victim
        return dict(st=m.r(b + 10, 1), bars=m.r(b + 12, 1), budget=m.r(b + 4, 2), purify=m.r(b + 13, 1),
                    fx=m.r(b + 8, 1))

    @staticmethod
    def random_seqs(rng):
        arrows = [0x1000, 0x2000, 0x4000, 0x8000]
        seqs = [[]]
        for k in range(1, 43):
            n = rng.choice([2, 3, 3, 4, 4, 5])
            seqs.append([rng.choice([0x20, 0x40])] + [rng.choice(arrows) for _ in range(n - 1)])
        return seqs

    def test_pick(self):
        rng = random.Random(49)
        for _ in range(300):
            prof = rng.choice(self.TRANSFORMS)
            lvl = rng.choice([1, 2])
            kind = TRANSFORM_KIND[PROFILE[prof]['transform'][lvl - 1]]
            victim, mode, ch = rng.randrange(2), rng.randrange(3), rng.choice([0, 3, 7])
            seqs = self.random_seqs(rng)
            id_ = rng.choice([rng.randrange(1, 43), 4, 22, 50, 0x33, 12, 7])
            bars, r = rng.choice([0, 1, 2]), rng.randrange(0, 1000)
            mem = self.table_mem(victim, ch, mode, seqs) + self.status7(victim, prof, lvl, bars, 0, 1)
            m = self.call_rand('Combat_Pick', (victim, id_), mem, [r])
            got, st = m.uc.reg_read(M.R.UC_MIPS_REG_V0), self.state(m, victim)
            case = (prof, lvl, kind, id_, bars, r)
            if not bars:
                self.assertEqual((got, st['st'], st['fx']), (id_, 0, 0), ('the count ended: unchanged, status ends',) + case)
                continue
            if kind >= 2:
                self.assertEqual((got, st['bars'], st['purify']), (id_, bars - 1, 1), ('presentation counts',) + case)
                continue
            want = model_pick(seqs, id_, kind, lvl, r)
            if want is None:
                self.assertEqual((got, st['bars'], st['purify']), (id_, bars, 0), ('unchanged, not counted',) + case)
                continue
            self.assertEqual(got, want, case)
            self.assertEqual((st['bars'], st['purify'], st['budget']), (bars - 1, 1, id_), case)
            self.assertNotIn(got, TWO_BAR_IDS)
            self.assertEqual(len(seqs[got]), len(seqs[id_]), ('same length',) + case)

    def call_rand(self, fn, args, mem, rand):
        m = M.Machine(self.gf, self.main, entry=self.sym[fn], stop=M.RET, extra=self.extra)
        m.run(dict(mem=list(mem), regs=dict(zip((M.R.UC_MIPS_REG_A0, M.R.UC_MIPS_REG_A1, M.R.UC_MIPS_REG_A2),
                                                args))), list(rand))
        return m

    def test_pick_needs_an_effect_and_an_up_victim(self):
        seqs = self.random_seqs(random.Random(3))
        for kd, st in ((1, 7), (0, 0)):
            mem = self.table_mem(0, 3, 0, seqs) + self.status7(0, 'comet', 1, 2, kd=kd)
            if not st:
                mem += [(self.combat + 10, 0, 1), (self.combat + 8, 0, 1)]
            m = self.call_rand('Combat_Pick', (0, 7), mem, [5])
            self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), 7, (kd, st))

    def icons_mem(self, n, at=0x8017B000, x0=200, y=115, rgb=0x808080, uv=0x0E4DB6, tpage=0x1F):
        """A row as Hud_DrawCommandRow leaves it: per icon a DR_TPAGE (tag -> its SPRT) and a SPRT (tag -> the next
        icon's DR_TPAGE, the last one -> END)."""
        mem, END = [], 0x00ABCDEF
        for i in range(n):
            p = at + 28 * i
            nxt = (at + 28 * (i + 1)) & 0xFFFFFF if i + 1 < n else END
            words = [0x01000000 | (p + 8) & 0xFFFFFF, 0xE1000600 | tpage, 0x04000000 | nxt, 0x64000000 | rgb,
                     (x0 - 28 * i) & 0xFFFF | y << 16, uv, 21 | 13 << 16]
            mem += [(p + 4 * k, w, 4) for k, w in enumerate(words)]
        return mem, at

    def walk(self, m, start, limit=40):
        """The GPU's walk of the list from `start`: (address, length, words)."""
        out, a = [], start
        while a & 0xFFFFFF != 0xABCDEF and len(out) < limit:
            tag = m.r(a, 4)
            out.append((a, tag >> 24, [m.r(a + 4 * (k + 1), 4) for k in range(tag >> 24)]))
            a = 0x80000000 | (tag & 0xFFFFFF)
        return out

    def test_presentation_and_marks(self):
        seq = [0x20, 0x1000, 0x8000, 0x4000]
        for prof, lvl in (('capoeira', 1), ('capoeira', 2), ('comet', 1), ('frida', 2)):
            kind = TRANSFORM_KIND[PROFILE[prof]['transform'][lvl - 1]]
            was = [0x20, 0x1000, 0x2000, 0x4000]                  # Frida: step 2 changed (Right -> Left)
            seqs = [[0x20, 0x1000]] * 43
            seqs = list(seqs)
            seqs[9] = was
            icons, at = self.icons_mem(len(seq))
            mem = (self.table_mem(1, 3, 0, seqs) + self.status7(1, prof, lvl, 1, budget=9, purify=1) + icons +
                   [(SEQ_AT + 2 * i, v, 2) for i, v in enumerate(seq + [0])] + [(PRIM, PRIM_BUF, 4), (XA, 8, 4),
                   (FRAME_STEP, 2, 4), (GAME_TYPE, 1, 2), (ACTIVE, 1, 1), (OVERRIDE + 1, 0xFF, 1)])
            m = self.call_rand('Combat_Row', (1, SEQ_AT, at), mem, [])
            chain = self.walk(m, at)
            case = (prof, lvl, kind)
            sprites = [(a, w) for a, n, w in chain if n == 4 and w[0] >> 24 == 0x64]
            if kind == 2:                                          # wobble: x kept, y within 3 px, not all equal
                ys = [w[1] >> 16 for _, w in sprites]
                self.assertEqual(len(sprites), 4, case)
                self.assertTrue(all(abs(y - 115) <= 3 for y in ys) and len(set(ys)) > 1, (ys,) + case)
                self.assertEqual([w[1] & 0xFFFF for _, w in sprites], [200 - 28 * i for i in range(4)], case)
            elif kind == 3:                                        # shrink: empty SPRTs, a 10 x 6 FT4 each (2026-11-23)
                quads = [w for a, n, w in chain if n == 9 and w[0] >> 24 == 0x2C]
                self.assertEqual(len(sprites), 0, ('the SPRTs are empty packets',) + case)
                self.assertEqual(len(quads), 4, case)
                for i, q in enumerate(quads):
                    x, y = 200 - 28 * i, 115
                    self.assertEqual([q[1] & 0xFFFF, q[1] >> 16, q[7] & 0xFFFF, q[7] >> 16], [x + 5, y + 4, x + 15, y + 10])
                    self.assertEqual(q[2], 0x0E4DB6, 'same u/v and CLUT')
                    self.assertEqual(q[4] >> 16, 0x1F, 'the icon texture page')
            elif kind == 0:   # 2026-11-23: no frame; the command circles 4 px, each icon over a counter-circling haze
                base, main = self.main
                sin = lambda a: int.from_bytes(main[0x8004F800 - base + 2 * (a & 0xFFF):][:2], 'little', signed=True)
                c, s = sin(8 * 64 + 1024), sin(8 * 64)                # XA clock 8
                self.assertEqual(len(sprites), 4, case)
                for i, (_, w) in enumerate(sprites):              # moved, never rotated: the same SPRT, new x / y
                    self.assertEqual([w[1] & 0xFFFF, w[1] >> 16], [200 - 28 * i + (c * 4 >> 12), 115 + (s * 4 >> 12)], case)
                tris = [w for a, n, w in chain if n == 6 and w[0] >> 24 == 0x32]
                self.assertEqual(len(tris), 24, ('six haze wedges per icon',) + case)
                for i in range(4):
                    cx, cy = 200 - 28 * i + 10 + (c * 6 >> 12), 115 + 6 - (s * 6 >> 12)
                    self.assertIn([0x32A070B0, cx | cy << 16, 0, (cx + 14) | cy << 16, 0, (cx + 7) | (cy + 7) << 16],
                                  tris, ('the haze circles the other way', i) + case)
                self.assertFalse([w for a, n, w in chain if n == 3 and w[0] >> 24 == 0x60], 'no frame behind the icons')
            else:                                                  # Frida: frames behind the changed icons
                tiles = [(a, w) for a, n, w in chain if n == 3 and w[0] >> 24 == 0x60]
                want = sum(a != b for a, b in zip(seq, was))
                self.assertEqual(len(tiles), want, case)
                self.assertEqual(len(sprites), 4, 'the icons are still drawn')
                for (a, w) in tiles:
                    nxt = [c for c in chain if c[0] > 0 and chain.index(c) == chain.index((a, 3, w)) + 1][0]
                    self.assertEqual(nxt[1], 4, ('a frame is drawn just before its icon',) + case)
            self.assertEqual(chain[-1][0] & 0xFFFFFF != 0xABCDEF, True)

    def test_cpu_slip(self):
        seq = [0x20, 0x1000]
        for r, slips in ((0, True), (999, False)):
            icons, at = self.icons_mem(2)
            mem = (self.status7(0, 'comet', 2, 1, budget=9, purify=1) + icons + self.table_mem(0, 3, 0, [seq] * 43) +
                   [(SEQ_AT + 2 * i, v, 2) for i, v in enumerate(seq + [0])] + [(PRIM, PRIM_BUF, 4), (FRAME_STEP, 1, 4),
                   (GAME_TYPE, 1, 2), (ACTIVE, 1, 1), (SA + 0x10, 1, 1)])
            m = self.call_rand('Combat_Row', (0, SEQ_AT, at), mem, [r])
            self.assertEqual(m.r(SA + 0x10, 1, True), -1 if slips else 1, r)


# ---- P4 group C (2026-11-22): visual and timing interference (decomp/combat_fx/combat_fx_module.c) ---------------
INTERFERE_KIND = {'dazzle': 0, 'false_cue': 1, 'blood': 2}
BEAT_T = (100, 124, 148, 172)            # the bar's beats 1..4 (g_BeatTimes[g_BarBeat..+3]); false pulses at 160, 136


class Phase4Interference(Phase4Transforms):
    """The interference family: commands counted as they are shown once the victim is up (the judged command at the
    hit skipped), the status ending at the change after its count; Dazzle splices a dim pink afterimage before
    (under) every icon, the icons unchanged; the false 4th-beat pulse (Kelly; Tsutomu's light trap) draws a hollow
    ring of four tiles only during the 8 ticks after a point halfway between two beats, never on a beat, and the
    heavy shakes the row only then; Bi-O's blood covers one (heavy: two) earlier icons, never the final one, with
    its own blend mode and the icon's page restored; every Just takes a command off Bi-O's count; a CPU slips."""
    INTERFERES = [p['name'] for p in PROFILES if p['effect'] == 'interfere']
    test_pick = test_pick_needs_an_effect_and_an_up_victim = test_presentation_and_marks = test_cpu_slip = None

    def status8(self, victim, prof, lvl, bars, budget=0, purify=2, kd=0):
        return [(a, v, n) for a, v, n in self.status7(victim, prof, lvl, bars, budget, purify, kd)
                if a != self.combat + 16 * victim + 10] + [(self.combat + 16 * victim + 10, 8, 1)]

    def run_row(self, victim, prof, lvl, seq, *, bars=2, key=900, budget=900, purify=2, kd=0, clock=40, human=True,
                rand=(), step=1, effect=8):
        icons, at = self.icons_mem(len(seq), x0=200 if not victim else 455, tpage=0x3F)
        st = self.status8 if effect == 8 else self.status7
        mem = (st(victim, prof, lvl, bars, budget, purify, kd) + icons +
               [(SEQ_AT + 2 * i, v, 2) for i, v in enumerate(list(seq) + [0])] +
               [(PRIM, PRIM_BUF, 4), (OT, OT_BUF, 4), (XA, clock, 4), (FRAME_STEP, step, 4), (GAME_TYPE, 1, 2),
                (ACTIVE, victim, 1), (OVERRIDE + victim, 0xFF if human else 40, 1), (SA + 0x24 * victim, key, 4),
                (SA + 0x24 * victim + 0x10, 1, 1), (BAR_BEAT, 0, 2), (MODE + victim, 0, 1), (GOOD_W, 5, 1),
                (HIST_I, 20, 4)] +
               [(M.BEATS + 2 * i, t, 2) for i, t in enumerate(BEAT_T)] +
               [(OT_BUF + 4 * i, 0x00FFFFFF, 4) for i in range(8)])
        if effect == 6:
            mem = [x for x in mem if x[0] != self.combat + 16 * victim + 10] + [(self.combat + 16 * victim + 10, 6, 1)]
        m = self.call_rand('Combat_Row', (victim, SEQ_AT, at), mem, list(rand))
        return m, self.state(m, victim), at

    def tiles(self, m):
        """The packets linked into the row's OT slot 3: [(code, words)]."""
        out, a = [], m.r(OT_BUF + 12, 4)
        while a & 0xFFFFFF != 0xFFFFFF and len(out) < 40:
            a |= 0x80000000
            tag = m.r(a, 4)
            out.append([m.r(a + 4 * (k + 1), 4) for k in range(tag >> 24)])
            a = tag & 0xFFFFFF
        return out

    def test_countdown(self):
        seq = [0x20, 0x1000, 0x2000]
        for prof in self.INTERFERES:
            for purify, bars, key, budget, want_st, want_bars, want_purify in (
                    (0, 2, 900, 400, 8, 2, 2),        # the first command after the hit: counting starts, no count
                    (2, 2, 900, 400, 8, 1, 2),        # a later new command: counted
                    (2, 1, 900, 400, 0, 0, None),     # the count ends at the change
                    (2, 2, 900, 900, 8, 2, 2),        # the same command: nothing
                    (0, 2, 900, 900, 8, 2, 0)):       # the judged command at the hit: skipped, not drawn
                m, got, _ = self.run_row(0, prof, 1, seq, bars=bars, key=key, budget=budget, purify=purify)
                case = (prof, purify, bars, key, budget)
                self.assertEqual((got['st'], got['bars']), (want_st, want_bars), case)
                if want_st:
                    self.assertEqual((got['budget'], got['purify']), (key, want_purify), case)
                else:
                    self.assertEqual(got['fx'], 0, ('the module lets go',) + case)
                if not want_purify:
                    self.assertEqual(m.r(PRIM, 4), PRIM_BUF, ('nothing drawn',) + case)
            m, got, _ = self.run_row(0, prof, 1, seq, bars=1, key=900, budget=400, kd=1)
            self.assertEqual((got['st'], got['bars'], m.r(PRIM, 4)), (8, 1, PRIM_BUF), ('downed: no hook', prof))

    def test_dazzle(self):
        seq = [0x20, 0x1000, 0x2000, 0x4000]
        for clock in (0, 7, 13, 40):
            m, _, at = self.run_row(1, 'kitty', 1, seq, clock=clock)
            chain = self.walk(m, at)
            real = [w for a, n, w in chain if n == 4 and w[0] >> 24 == 0x64 and w[0] & 0xFFFFFF == 0x808080]
            ghost = [(k, w) for k, (a, n, w) in enumerate(chain) if n == 4 and w[0] == 0x64704078]
            self.assertEqual([w[1] for w in real], [(455 - 28 * i) | 115 << 16 for i in range(4)], 'icons unchanged')
            self.assertEqual(len(ghost), 4, clock)
            for i, (k, w) in enumerate(ghost):
                dx = (w[1] & 0xFFFF) - (455 - 28 * i)
                self.assertTrue(2 <= abs(dx) <= 9 and (dx < 0) == bool(i & 1), (clock, i, dx))
                self.assertEqual(w[1] >> 16, 113, 'two pixels up')
                self.assertEqual((w[2], w[3]), (0x0E4DB6, 21 | 13 << 16), 'the icon\'s own texture and size')
                self.assertEqual(chain[k + 1][2][0], 0x64808080, ('drawn just before its real icon', clock, i))
            self.assertEqual(self.tiles(m), [], 'no false cue')

    def test_false_cue(self):
        seq = [0x20, 0x1000, 0x2000]
        for lvl in (1, 2):
            for clock in (100, 124, 136, 140, 143, 144, 148, 159, 160, 167, 168, 172):
                m, _, at = self.run_row(0, 'kelly', lvl, seq, clock=clock)
                rings = [w for w in self.tiles(m) if len(w) == 3 and w[0] == 0x601818D0]
                pulse = 0 <= clock - 160 < 8 or (lvl == 2 and 0 <= clock - 136 < 8)
                case = (lvl, clock)
                self.assertEqual(len(rings), 4 if pulse else 0, case)
                if pulse:
                    age = clock - (160 if 0 <= clock - 160 < 8 else 136)
                    w, h = 17 + age, 11 + age // 2
                    xs = sorted(r[1] & 0xFFFF for r in rings)
                    self.assertEqual((xs[0], xs[-1]), (214 - w, 214 + w - 2), ('a ring around the box',) + case)
                    self.assertEqual(sorted(r[1] >> 16 for r in rings)[0], 0x71 + 8 - h, case)
                xs = [w[1] & 0xFFFF for a, n, w in self.walk(m, at) if n == 4 and w[0] >> 24 == 0x64]
                shaken = lvl == 2 and pulse
                self.assertEqual(xs == [200 - 28 * i for i in range(3)], not shaken, ('shake only in a pulse',) + case)
                if shaken:
                    self.assertTrue(all(abs(x - (200 - 28 * i)) == 2 for i, x in enumerate(xs)), case)

    def test_blood(self):
        for seq in ([0x20], [0x20, 0x1000], [0x20, 0x1000, 0x2000], [0x40, 0x1000, 0x2000, 0x4000, 0x8000]):
            n = len(seq)
            for lvl in (1, 2):
                for key in (900, 901, 902, 903):
                    m, _, at = self.run_row(0, 'bio', lvl, seq, key=key, budget=key, clock=50)
                    chain = self.walk(m, at, limit=80)
                    covered, i = [], -1
                    for k, (a, ln, w) in enumerate(chain):
                        if ln == 4 and w[0] >> 24 == 0x64:
                            i += 1
                            if k + 2 < len(chain) and chain[k + 1][1] == 1 and chain[k + 2][1] == 5:
                                covered.append(i)
                                after = chain[k + 1:k + 6]
                                self.assertEqual([c[1] for c in after], [1, 5, 5, 5, 1])
                                self.assertEqual(after[0][2][0], 0xE100061F, 'blend mode 0')
                                self.assertEqual(after[-1][2][0], 0xE100063F, "the icon's page back")
                                self.assertTrue(all(c[2][0] == 0x2A100090 for c in after[1:4]), 'translucent red')
                    want = [] if n < 2 else sorted({1 + key % (n - 1)} | ({1 + (key + 1) % (n - 1)} if lvl == 2 and n > 2 else set()))
                    self.assertEqual(covered, want, (seq, lvl, key))
                    self.assertNotIn(0, covered, 'never the final button')
                    self.assertLess(len(covered), n if n > 1 else 2, 'never the whole row')

    def test_justs_shorten_the_blood(self):
        for prof, perfect, cmd, bars, want in (('bio', 1, 5, 3, 2), ('bio', 0, 5, 3, 3), ('bio', 1, 0x7C, 3, 3),
                                               ('bio', 1, 5, 1, 1), ('kelly', 1, 5, 3, 3), ('kitty', 1, 60, 3, 3)):
            mem = self.status8(0, prof, 2 if prof == 'bio' else 1, bars) + [(MS + 0x2B, perfect, 1)]
            m = self.call('Combat_Points', (0, 460, cmd), mem)
            self.assertEqual(m.uc.reg_read(M.R.UC_MIPS_REG_V0), 460, 'points unchanged')
            self.assertEqual((self.state(m, 0)['bars'], self.state(m, 0)['st']), (want, 8), (prof, perfect, cmd, bars))

    def test_cpu_slip(self):
        seq = [0x20, 0x1000]
        for r, slips in ((0, True), (999, False)):
            m, _, _ = self.run_row(0, 'bio', 2, seq, human=False, rand=[r])
            self.assertEqual(m.r(SA + 0x10, 1, True), -1 if slips else 1, r)
        m, _, _ = self.run_row(0, 'bio', 2, seq, human=True, rand=[0])
        self.assertEqual(m.r(SA + 0x10, 1, True), 1, 'a human never slips')

    def test_hit_skips_the_judged_command(self):
        for prof in self.INTERFERES:
            for heavy in (0, 1):
                m = self.resolve_with(0, prof, heavy, [(SA, 777, 4)])
                count = PROFILE[prof]['commands'][heavy]
                self.assertEqual(self.status(m, 0)[:4], (8, heavy + 1, count, 777) if count else (0, 0, 0, 0),
                                 (prof, heavy))

    def test_pop_quiz_cue(self):
        """Tsutomu's light trap (false_cue) adds the false pulse while armed and not sprung; Strike's never."""
        seq = [0x20, 0x1000]
        for prof, lvl, purify, clock, want in (('tsutomu', 1, 2, 162, 2), ('tsutomu', 1, 3, 162, 0),
                                               ('tsutomu', 2, 2, 162, 0), ('tsutomu', 1, 2, 150, 0),
                                               ('strike', 1, 2, 162, 0)):
            m, _, _ = self.run_row(0, prof, lvl, seq, purify=purify, clock=clock, effect=6, step=0)
            rings = [w for w in self.tiles(m) if len(w) == 3 and w[0] == 0x601818D0 and w[2] >> 16 == 2]
            self.assertEqual(len(rings), want, (prof, lvl, purify, clock))


# At the end (it sat before CpuDefence until 2026-11-24, so a direct run skipped every later class).
if __name__ == '__main__':
    unittest.main(verbosity=2)
