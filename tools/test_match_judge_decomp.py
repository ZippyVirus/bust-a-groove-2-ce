"""Differential test: compiled match_judge.c against the native Match_UpdateFrame D6 block.

The native image is Game Flow as Studio holds it before the D6 import (the reviewed bytes pinned by
timing_display.D6_ADOPTED_SHA256: retail D6 plus the 2026-10-28 CPU LEVEL edits and the
CE_TimingNext call). The compiled image is the same program with timing_display.py's planned
regions applied (the five-instruction stub at 8009AD30 and Match_JudgeBar placed by the real
linker script). Both run in unicorn from 8009AD30 until section E (8009C69C) on the same randomized
match state, with the same scripted rand() sequence.

Callees are stubs that record their arguments (and, for Score_UpdateTier, both scores at the call):
PadJudge_FinishBar, Actor_SendEvent, Actor_StartEffect, rand, Sfx_Play, Score_UpdateTier,
Dancer_StartVibration and CE_TimingNext. Every byte either run wrote outside the stack, its final
value, the ordered call list and v1 at section E must be equal.

Mutation checks recompile deliberately wrong copies of match_judge.c and require a difference.

    python tools/test_match_judge_decomp.py            # 20,000 states + mutation checks
    BAG2_D6_STATES=2000 python tools/test_match_judge_decomp.py
"""
import os, random, shutil, struct, sys, tempfile, unittest
import numpy as np
from pathlib import Path
from unicorn import UcError, Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

sys.path.insert(0, str(Path(__file__).resolve().parent))
import timing_display as T
from hamm_studio import Plan

STATES = int(os.environ.get('BAG2_D6_STATES', '20000'))
GF_BASE = 0x8008F6C0
SP = 0x801FE000
STACK = (SP - 0x4000, SP + 0x400)
ENTRY, RESUME = T.D6_STUB, T.D6_RESUME
PARK = 0x80000100           # never executed
RAND_SLOT = 0x80170000
ACTOR = (0x80150000, 0x80154000)
STUBS = {0x80011F00: 'PadJudge_FinishBar', 0x80030600: 'Actor_SendEvent', 0x80019AE0: 'Actor_StartEffect',
         0x8004B5DC: 'rand', 0x8002D230: 'Sfx_Play', 0x800986A8: 'Score_UpdateTier',
         0x800976AC: 'Dancer_StartVibration', 0x80094104: 'CE_TimingNext', 0x80011700: 'PadJudge_OpenWindow'}
RET = 0x80000300            # return sentinel for whole-routine runs (never executed)
MS, SA = 0x8005FC18, 0x8005E2E8          # g_MatchSide (0x32 per side), g_SideAnim (0x24)
G = dict(FlowStep=(0x8005E7BC, 4), BarJudged=(0x8005FC01, 1), BarBeat=(0x8005FB74, 2),
         Good=(0x8005FBF1, 1), Perfect=(0x8005FB4B, 1), XaClock=(0x8008A354, 4), JudgeTick=(0x8005FBC8, 1),
         GameType=(0x8005E6A4, 2), ActiveSide=(0x8005FBB8, 1), BeatAhead=(0x8005FBDA, 2),
         SectionTurn=(0x8005FB4A, 1), Sound=(0x8005F7C2, 2), Started=(0x8005FC06, 1),
         BeatsLeft=(0x8005FB48, 2), TurnOwner=(0x8005FBDE, 1), NextType=(0x8005FC0D, 1),
         SfxSide=(0x80080676, 2))
ARRAYS = dict(DanceRate=0x8005FB98, JustTotal=0x8005FBF8, PerfectCount=0x8005FC88, GoodCount=0x8005FC98,
              Score=0x8005FBE8, BigMove=0x8005FBD0)
BEATS = 0x8005F7E0
CMDS = list(range(1, 43)) + list(range(50, 81)) + [0x6E, 0xAA, 0x81, 0x7C, 0x7F, 0x81, 0xAC]


# The 25 CE words of D6 before the import (2026-10-28 CPU LEVEL edits and the CE_TimingNext call;
# timing_display.D6_ADOPTED_SHA256). With the retail baseline they rebuild the native block after this
# checkout's export already holds the compiled one. CE-authored bytes only; retail comes from the baseline.
D6_CE_WORDS = {0x8009AD94: '9400b2a3', 0x8009AD98: '05004012', 0x8009AD9C: '9500b3a3', 0x8009ADA0: '0680033c',
               0x8009ADA4: '1afc6594', 0x8009ADA8: 'c047000c', 0x8009ADAC: '25200000', 0x8009ADB0: '04006012',
               0x8009ADB4: '0680043c', 0x8009ADB8: '4cfc8594', 0x8009AFB4: '0680083c', 0x8009AFB8: 'a4e60285',
               0x8009AFBC: '2118b503', 0x8009AFC0: '94006390', 0x8009AFC4: '0300422c', 0x8009AFC8: 'b9004010',
               0x8009AFCC: '00000000', 0x8009AFD0: 'b7006014', 0x8009AFD8: '00000000', 0x8009AFDC: '00000000',
               0x8009B0BC: '30006392', 0x8009B178: '30006492', 0x8009B1CC: '30006492', 0x8009B26C: '30006392',
               0x8009C5EC: '4150020c'}


def images(work=None, override=None):
    """(native Game Flow bytes, compiled Game Flow bytes, main executable bytes and base)."""
    p = Plan()
    base, gf = p.data['Game Flow']
    assert base == GF_BASE
    comp = next(c for c in p.m['components'] if c['name'] == 'Game Flow')
    retail = Path(comp['baseline']).read_bytes()
    native = bytearray(gf)
    lo, hi = T.D6_STUB - GF_BASE, T.D6_END - GF_BASE
    native[lo:hi] = retail[lo:hi]
    for a, w in D6_CE_WORDS.items():
        native[a - GF_BASE:a - GF_BASE + 4] = bytes.fromhex(w)
    assert T.digest(bytes(native[lo:hi])) == T.D6_ADOPTED_SHA256, 'pre-import D6 not reproduced'
    blobs, symbols = T.compile_code(work=work, override=override)
    blobs.update(T.hooks(symbols))
    compiled = bytearray(native)
    for a, b in blobs.items():
        compiled[a - GF_BASE:a - GF_BASE + len(b)] = b
    mbase, main = p.data['Main Executable']
    return bytes(native), bytes(compiled), (mbase, bytes(main))


def built_images(native_dir, compiled_dir):
    """Relinked Game Flow and main executable bodies of two built images (relayout.load)."""
    import relayout
    out = []
    for d in (native_dir, compiled_dir):
        mods = {n: (b, body) for n, b, body in relayout.load(d)[2]}
        out.append((mods['Game Flow'][1], mods['Main Executable']))
    return out


class Machine:
    def __init__(self, gf, main, L=lambda a: a, s6=0x80090000, entry=ENTRY, stop=RESUME):
        self.L, self.s6 = L, s6          # address translation for state and stub reads; native D6 base
        self.entry, self.stop = entry, stop   # stop=RET: a routine called with ra=RET
        self.uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.uc.mem_map(0, 0x200000)
        mbase, mbytes = main
        self.uc.mem_write(mbase & 0x1FFFFFFF, mbytes)
        self.uc.mem_write(GF_BASE & 0x1FFFFFFF, gf)
        for a in STUBS:
            self.uc.mem_write(a & 0x1FFFFFFF, struct.pack('<II', 0x03E00008, 0))
        # rand() returns the word at RAND_SLOT, which its hook fills (writing v0 from a code hook
        # entered through a jal derails unicorn's PC): lui v0,hi / jr ra / lw v0,lo(v0)
        self.uc.mem_write(0x8004B5DC & 0x1FFFFFFF, struct.pack('<III', 0x3C020000 | RAND_SLOT >> 16,
                                                                0x03E00008, 0x8C420000 | RAND_SLOT & 0xFFFF))
        self.image = bytes(self.uc.mem_read(0, 0x200000))    # pristine RAM, restored before every run
        for a in STUBS:
            self.uc.hook_add(UC_HOOK_CODE, self.on_stub, begin=a, end=a)
        # Section E is not run: arriving there moves the PC to a parked address and stops
        # (writing the PC from a code hook ends the translated block at once).
        self.uc.hook_add(UC_HOOK_CODE, self.on_resume, begin=stop, end=stop)

    def w(self, a, v, n):
        self.uc.mem_write(a & 0x1FFFFFFF, (v & ((1 << 8 * n) - 1)).to_bytes(n, 'little'))

    def r(self, a, n, signed=False):
        return int.from_bytes(self.uc.mem_read(a & 0x1FFFFFFF, n), 'little', signed=signed)

    def on_resume(self, uc, a, size, _):
        self.arrived = True
        uc.reg_write(R.UC_MIPS_REG_PC, PARK)
        uc.emu_stop()

    def on_stub(self, uc, a, size, _):
        a |= 0x80000000
        name = STUBS.get(a)
        if name is None:
            return
        regs = [uc.reg_read(r) for r in (R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2, R.UC_MIPS_REG_A3)]
        if name == 'rand':
            v = self.rand[self.rand_i] if self.rand_i < len(self.rand) else 0
            self.rand_i += 1
            self.w(RAND_SLOT, v, 4)
            self.calls.append(('rand',))
        elif name == 'Score_UpdateTier':
            self.calls.append((name, regs[0], self.r(self.L(0x8005FBE8), 4), self.r(self.L(0x8005FBEC), 4)))
        elif name in ('PadJudge_FinishBar', 'Actor_SendEvent', 'Actor_StartEffect'):
            self.calls.append((name, regs[0], regs[1] & 0xFFFF if name == 'Actor_StartEffect' else regs[1]))
        elif name == 'Sfx_Play':
            self.calls.append((name, regs[0], regs[1], regs[2], regs[3], self.r(self.L(0x80080676), 2)))
        elif name == 'PadJudge_OpenWindow':
            self.calls.append((name, regs[0]))
        elif name == 'Dancer_StartVibration':
            self.calls.append((name, regs[0]))
        else:
            self.calls.append((name,))

    def run(self, state, rand_values):
        # No memory hooks: unicorn derails when one fires in a jal delay slot. The whole RAM
        # is restored before the run and compared after it.
        self.uc.mem_write(0, self.image)
        self.calls = []
        self.rand, self.rand_i = rand_values, 0
        for a, v, n in state['mem']:
            self.w(self.L(a), self.L(v) if a in (0x80060E30, 0x80060E38) else v, n)
        for reg in (R.UC_MIPS_REG_V0, R.UC_MIPS_REG_V1, R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2,
                    R.UC_MIPS_REG_A3, R.UC_MIPS_REG_T0, R.UC_MIPS_REG_T4, R.UC_MIPS_REG_S0, R.UC_MIPS_REG_S1,
                    R.UC_MIPS_REG_S4, R.UC_MIPS_REG_S5, R.UC_MIPS_REG_S7, R.UC_MIPS_REG_S8):
            self.uc.reg_write(reg, 0x0BADF00D)
        human = state.get('human', (0, 0))
        self.uc.reg_write(R.UC_MIPS_REG_S2, human[0])
        self.uc.reg_write(R.UC_MIPS_REG_S3, human[1])
        self.uc.reg_write(R.UC_MIPS_REG_S6, self.s6)           # native D6 reads g_XaClock through s6
        self.uc.reg_write(R.UC_MIPS_REG_SP, SP)
        self.uc.reg_write(R.UC_MIPS_REG_RA, RET if self.stop == RET else 0x80010000)
        for reg, v in state.get('regs', {}).items():
            self.uc.reg_write(reg, v)
        self.arrived = False
        try:
            self.uc.emu_start(self.entry, 0xFFFFFFFF, count=200000)
        except UcError:
            if not self.arrived:   # unicorn may fault on the parked PC after the stop
                raise
        assert self.arrived, f'did not reach section E: stopped at {self.uc.reg_read(R.UC_MIPS_REG_PC):08X}'
        ram = np.frombuffer(bytes(self.uc.mem_read(0, 0x200000)), dtype=np.uint8)
        self.changed = ram != np.frombuffer(self.image, dtype=np.uint8)
        if self.stop == RET:          # a routine: compare the callee-saved registers instead of v1
            v1 = tuple(self.uc.reg_read(r) for r in (R.UC_MIPS_REG_S0, R.UC_MIPS_REG_S1, R.UC_MIPS_REG_S2,
                       R.UC_MIPS_REG_S3, R.UC_MIPS_REG_S4, R.UC_MIPS_REG_S5, R.UC_MIPS_REG_S6,
                       R.UC_MIPS_REG_S7, R.UC_MIPS_REG_S8))
        else:
            v1 = self.uc.reg_read(R.UC_MIPS_REG_V1)
        return ram, self.calls, v1, self.uc.reg_read(R.UC_MIPS_REG_SP)


def random_state(rng):
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    bar = rng.randrange(0, 40)
    start = rng.choice([rng.randrange(0, 2000), rng.randrange(20000, 32600), rng.randrange(60000, 65000)])
    t = start
    for i in range(80):
        add(BEATS + 2 * i, t, 2)
        t += rng.choice([20, 25, 30, 32, 40]) if rng.random() < .9 else rng.randrange(0, 60)
    good, perfect = rng.choice([5, 5, 5, 3, 7]), rng.choice([1, 1, 2, 0])
    b3 = struct.unpack('<h', struct.pack('<H', (start + 0) & 0xFFFF))[0]
    # XA clock around the judgement point of beat bar+3
    raw3 = None
    beats = [m for m in mem if BEATS <= m[0] < BEATS + 160]
    raw3 = struct.unpack('<h', struct.pack('<H', beats[bar + 3][1] & 0xFFFF))[0]
    add(G['XaClock'][0], raw3 + good + rng.choice([0, 0, 1, 5, 20, -1, -3]), 4)
    add(G['FlowStep'][0], rng.choice([3] * 12 + [0, 2, 4, 5, 7]), 4)
    add(G['BarJudged'][0], 0 if rng.random() < .93 else 1, 1)
    add(G['BarBeat'][0], bar, 2)
    add(G['Good'][0], good, 1)
    add(G['Perfect'][0], perfect, 1)
    add(G['JudgeTick'][0], rng.randrange(2), 1)
    add(G['GameType'][0], rng.choice([0, 0, 1, 1, 1, 2, 2, 3, 3, 5, 0xFFFF]), 2)
    add(G['ActiveSide'][0], rng.randrange(2), 1)
    add(G['BeatAhead'][0], rng.choice([rng.randrange(0, 80), 55, 56, 57]), 2)
    add(G['SectionTurn'][0], rng.choice([3, 3, 3, 1, 2, 0]), 1)
    add(G['Sound'][0], rng.randrange(0x10000), 2)
    add(G['Started'][0], 0 if rng.random() < .15 else 1, 1)
    add(G['BeatsLeft'][0], rng.choice([rng.randrange(0, 20), 3, 4, 0]), 2)
    add(G['TurnOwner'][0], rng.randrange(0, 3), 1)
    add(G['NextType'][0], rng.choice([0, 0, 1, 3]), 1)
    add(G['SfxSide'][0], rng.randrange(0x10000), 2)
    for name, a in ARRAYS.items():
        for s in range(2):
            v = rng.choice([rng.randrange(0, 60000), rng.randrange(0, 500), 0]) if name == 'Score' else rng.randrange(0, 100)
            add(a + 4 * s, v, 4)
    for a in (0x8005FBDC, 0x8005FBDD):                 # g_BonusBars
        add(a, rng.choice([0, 0, 1, 2]), 1)
    for a in (0x8005FBC6, 0x8005FBC7, 0x8005FC12, 0x8005FC13):
        add(a, rng.randrange(2), 1)
    for s in range(2):
        m = MS + s * 0x32
        cmd = rng.choice(CMDS)
        add(m + 0x00, rng.randrange(0x10000), 2)
        add(m + 0x02, cmd, 2)
        add(m + 0x04, rng.choice([0x10, 0x20, 0x40, 0x80, 0x1000]), 2)
        add(m + 0x06, rng.randrange(0x10000), 2)
        add(m + 0x08, rng.randrange(0, 8), 1)
        for k in range(13):
            add(m + 0x09 + k, rng.randrange(2), 1)
        add(m + 0x16, rng.choice([0, 1, 2, 3, 4, 5, 7, 9, rng.randrange(0x10000)]), 2)
        add(m + 0x18, rng.choice([0, cmd, rng.choice(CMDS), 0x7C, 0x7D, 0x80, 0x81, 0xFFFF]), 2)
        add(m + 0x1A, rng.randrange(2), 1)
        add(m + 0x1B, rng.choice([0, 1, 2]), 1)
        add(m + 0x1C, rng.randrange(5), 2)
        add(m + 0x1E, rng.randrange(0, 200), 2)
        add(m + 0x20, rng.choice([0, 0, 0, 1, 2, 3, 0xFFFF]), 2)
        add(m + 0x22, rng.choice([0, 0, 0, 1, 2, 3]), 2)
        add(m + 0x24, rng.randrange(0, 100), 2)
        add(m + 0x26, rng.choice([0, 1, 1, 2, 3, 4]), 2)
        add(m + 0x28, rng.choice([0, 0, 0, 1]), 1)
        add(m + 0x29, rng.randrange(2), 1)
        add(m + 0x2A, rng.randrange(3), 1)
        add(m + 0x2B, rng.randrange(2), 1)
        add(m + 0x2C, rng.choice([0, 0, 1, 1, 2]), 1)
        add(m + 0x2D, rng.randrange(2), 1)
        add(m + 0x2E, rng.randrange(2), 1)
        add(m + 0x2F, rng.choice([0xFF, 0xFF, 6, 7, 15, 0, 8, 21]), 1)
        add(m + 0x30, rng.choice([0, 40, 90, 100, rng.randrange(256)]), 1)
        add(m + 0x31, rng.randrange(256), 1)
        a = SA + s * 0x24
        add(a + 0x00, rng.randrange(0, 40000), 4)
        add(a + 0x04, rng.randrange(0, 40000), 4)
        add(a + 0x08, rng.choice([0xFFFF, 0, 10, 50]), 2)
        add(a + 0x0A, rng.randrange(0x10000), 2)
        add(a + 0x0C, rng.choice([0, 1, 0xFFFF, 2, 0xFFFE, 5, 6, 0xFFFB, 0xFFFA, 9]), 2)
        add(a + 0x0E, rng.randrange(2), 1)
        add(a + 0x0F, rng.randrange(256), 1)
        add(a + 0x10, rng.choice([0xFF, 0, 1, 2, 3, 4, 5, 6, 7]), 1)
        add(a + 0x11, rng.choice([0xFF, 0, 1, 3, 6]), 1)
        add(a + 0x12, rng.randrange(0x10000), 2)
        add(a + 0x14, rng.choice([0, cmd, 0x6E, 0xAA, rng.choice(CMDS)]), 2)
        add(a + 0x16, rng.randrange(0x10000), 2)
        add(a + 0x18, rng.randrange(0x10000), 2)
        add(a + 0x1A, rng.randrange(0x10000), 2)
        add(a + 0x1C, rng.randrange(1 << 32), 4)
        add(a + 0x20, rng.randrange(0x10000), 2)
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(0x80060E34 + 8 * s, 0, 4)
        add(act + 0, rng.choice([0, 0, 1]), 1)
        add(act + 4, rng.choice([6, 6, 7, 15, 0, 2, 4, 8, 11, 17, 21, 23, 25, 26]), 1)
        add(act + 7, rng.choice([0, 0, 1]), 1)
        add(act + 0x1726, rng.randrange(0x10000), 2)
    rand_values = [rng.randrange(0, 32768) if rng.random() < .8 else rng.choice([0, 32, 64, 7, 8, 31])
                   for _ in range(64)]
    return dict(mem=mem, human=(rng.randrange(2), rng.randrange(2))), rand_values


class MatchJudgeDifferential(unittest.TestCase):
    state = staticmethod(random_state)
    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='match_judge_'))
        native, compiled, cls.main = images(cls.work)
        cls.native = Machine(native, cls.main)
        cls.compiled = Machine(compiled, cls.main)

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.work, ignore_errors=True)

    def compare(self, a, b, states, seed):
        mask = np.ones(0x200000, dtype=bool)               # bytes that must be equal after a run
        mask[STACK[0] & 0x1FFFFF:STACK[1] & 0x1FFFFF] = False
        mask[T.D6_STUB & 0x1FFFFF:T.D6_END & 0x1FFFFF] = False   # the code under test itself
        rng = random.Random(seed)
        for i in range(states):
            state, rv = self.state(rng)
            ra, ca, v1a, spa = a.run(state, rv)
            rb, cb, v1b, spb = b.run(state, rv)
            if ca != cb:
                return f'state {i}: calls differ\n native   {ca}\n compiled {cb}'
            if isinstance(v1a, tuple):
                if v1a != v1b:
                    return f'state {i}: callee-saved registers differ {v1a} / {v1b}'
            elif (v1a >> 16) != (v1b >> 16) or v1b >> 16 != 0x8006:
                return f'state {i}: v1 at section E {v1a:08X} / {v1b:08X}'
            if spa != spb:
                return f'state {i}: sp {spa:08X} / {spb:08X}'
            diff = np.nonzero((ra != rb) & (a.changed | b.changed) & mask)[0]
            if len(diff):
                return f'state {i}: {len(diff)} bytes differ, first at ' + ', '.join(
                    f'{0x80000000 | int(k):08X} ({ra[k]:02X}/{rb[k]:02X})' for k in diff[:6])
        return None

    def test_equal_on_random_states(self):
        problem = self.compare(self.native, self.compiled, STATES, 20261117)
        self.assertIsNone(problem, problem)

    def test_mutations_are_detected(self):
        """Each deliberate error in a copy of match_judge.c must produce a difference."""
        source = T.MATCH_JUDGE.read_text()
        mutations = [
            ('rand() % 200 < S->cpu_level + 0x3C', 'rand() % 200 < S->cpu_level + 0x3D'),
            ('pts = (T->attack_power - 1) * 200 + 1000;', 'pts = (T->attack_power - 1) * 200 + 1001;'),
            ('if (k > 4) k = 4;', 'if (k > 3) k = 3;'),
            ('J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 3]', 'J->clip_param = g_BeatTimes[g_BarBeat + nbars * 4 + 2]'),
            ('if (c == 7 || c == 0x0F || c == 6)', 'if (c == 7 || c == 0x0F)'),
            ('S->sitout_bars = 3;', 'S->sitout_bars = 2;'),
            ('g_BonusBars[s] = 0;', ';'),
        ]
        for old, new in mutations:
            with self.subTest(old):
                self.assertIn(old, source)
                path = T.MATCH_JUDGE.with_name('match_judge_mutant.c')
                try:
                    path.write_bytes(source.replace(old, new, 1).encode())
                    work = self.work / 'mutant'
                    _, compiled, _ = images(work, {T.MATCH_JUDGE: path})
                    mutant = Machine(compiled, self.main)
                    problem = self.compare(self.native, mutant, 3000, 99)
                    self.assertIsNotNone(problem, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


def command_select_state(rng):
    """Random state for Command_SelectNext. The [character][mode][side] rows it reads are pointed at
    fabricated sequence tables (the real ones live in character overlays that are not loaded)."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    add(0x8005FB48, rng.choice([rng.randrange(-3, 22), 3, 4, 5, 6, 9, 10, 13, 14, 17, 18]) & 0xFFFF, 2)
    add(0x8005FB4A, rng.choice([0, 1, 2, 3, 3]), 1)
    add(0x8005FC06, rng.choice([0, 1, 1]), 1)
    add(0x8005E6A4, rng.choice([0, 1, 2, 3, 3]), 2)
    add(0x8005FBB8, rng.randrange(2), 1)
    add(0x8005FBF5, rng.choice([5, 5, 3, -2 & 0xFF]), 1)
    for s in range(2):
        m = MS + s * 0x32
        ch, mode = rng.randrange(18), rng.randrange(3)
        add(0x8005FBBC + s, mode, 1)
        act = ACTOR[s]
        add(0x80060E30 + 8 * s, act, 4)
        add(act + 4, ch, 1)
        add(m + 0x02, rng.randrange(0x10000), 2)
        add(m + 0x04, rng.randrange(0x10000), 2)
        add(m + 0x06, rng.randrange(0x10000), 2)
        add(m + 0x08, rng.randrange(256), 1)
        for k in range(13):
            add(m + 0x09 + k, rng.choice([0, 0, 1]), 1)
        add(m + 0x18, rng.choice([0, 0, rng.randrange(1, 43), rng.randrange(43, 90), rng.randrange(50, 81), 42, 43, 80, 81,
                                  0x7C, 0xFFFF, 0xFFF0]), 2)
        add(m + 0x1A, rng.randrange(2), 1)
        add(m + 0x1C, rng.choice([0, 1, 2, 3, 4, 4, rng.randrange(5, 8)]), 2)
        add(m + 0x20, rng.choice([0, 0, 0, 1, 2]), 2)
        add(m + 0x31, rng.randrange(256), 1)
        # fabricated rows: short (ids 0..49) and long (ids 50..)
        for table, base in ((0x8004EDCC, 0x80160000 + s * 0x4000), (0x8004F00C, 0x80168000 + s * 0x4000)):
            add(table + 4 * (s + mode * 2 + ch * 8), base, 4)
            rows = bytearray(4 * 64)
            seqs = bytearray(64 * 16)
            for i in range(64):
                struct.pack_into('<I', rows, 4 * i, base + 0x400 + 16 * i)
                n = rng.randrange(1, 8)
                for j in range(n):
                    struct.pack_into('<H', seqs, 16 * i + 2 * j, rng.choice([0x10, 0x20, 0x40, 0x80, 0x1000, 0x2000, 0x4000, 0x8000]))
            add(base, int.from_bytes(rows, 'little'), len(rows))
            add(base + 0x400, int.from_bytes(seqs, 'little'), len(seqs))
    return dict(mem=mem), []


class CommandSelectDifferential(MatchJudgeDifferential):
    """Native Command_SelectNext (80099280) against command_select.c, called at the same entry
    (the compiled image's entry is the j-veneer). All RAM, callee-saved registers, calls."""
    state = staticmethod(command_select_state)

    @classmethod
    def setUpClass(cls):
        cls.work = Path(tempfile.mkdtemp(prefix='command_select_'))
        native, compiled, cls.main = images(cls.work)
        cls.native = Machine(native, cls.main, entry=0x80099280, stop=RET)
        cls.compiled = Machine(compiled, cls.main, entry=0x80099280, stop=RET)

    def test_mutations_are_detected(self):
        """Deliberate errors in a copy of command_select.c must produce a difference."""
        src = T.COMMAND_SELECT.read_text()
        for old, new in [('id = (r == 0 || r > 42)', 'id = (r == 0 || r > 41)'),
                         ('g_CmdByLevel[16 + band_pick', 'g_CmdByLevel[17 + band_pick'),
                         ('lv * 3 / 4', 'lv * 3 >> 2 | 1'),
                         ('p->cpu_variant = 0;', ';')]:
            with self.subTest(old):
                self.assertIn(old, src)
                path = T.COMMAND_SELECT.with_name('command_select_mutant.c')
                try:
                    path.write_bytes(src.replace(old, new, 1).encode())
                    _, compiled, _ = images(self.work / 'mutant', {T.COMMAND_SELECT: path})
                    problem = self.compare(self.native, Machine(compiled, self.main, entry=0x80099280, stop=RET), 3000, 7)
                    self.assertIsNotNone(problem, f'mutation not detected: {new}')
                finally:
                    path.unlink(missing_ok=True)


class RelinkedDifferential(MatchJudgeDifferential):
    """The same comparison on two BUILT images after the CE relink: the native D6 of a reference
    image (BAG2_D6_NATIVE_BUILD, default the candidate) against the compiled D6 of a test image
    (BAG2_D6_BUILD). State is written at relinked addresses (relayout.linked), so a global the relink
    failed to move in the compiled code shows up as a difference."""
    @classmethod
    def setUpClass(cls):
        import relayout
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with match_judge.c')
        (ga, ma), (gb, mb) = built_images(native_dir, Path(compiled_dir))
        L = lambda a: relayout.linked(a)
        w = struct.unpack_from('<I', ga, 0x8009AD80 - GF_BASE)[0]      # native: lw v0, lo(s6) = g_XaClock
        assert w >> 16 == 0x8EC2, f'{w:08X}'
        s6 = L(0x8008A354) - (((w & 0xFFFF) ^ 0x8000) - 0x8000)
        cls.work = Path(tempfile.mkdtemp(prefix='match_judge_built_'))
        cls.main = mb
        cls.native = Machine(ga, ma, L, s6)
        cls.compiled = Machine(gb, mb, L, s6)
        cls.relinked = True

    def test_mutations_are_detected(self):
        self.skipTest('mutations are checked on the prelink images')


class RelinkedCommandSelect(CommandSelectDifferential):
    """Command_SelectNext on two built, relinked images (as RelinkedDifferential). The command-table
    rows are written at the tables' relinked homes (tools/native_tables.py)."""
    @classmethod
    def setUpClass(cls):
        import relayout, native_tables as N
        N.layout()
        homes = {t.old: t.new for t in N.TABLES if t.name in ('CommandTableShort', 'CommandTableLong')}
        def L(a):
            for old, new in homes.items():
                if old <= a < old + 18 * 4 * 2 * 4:
                    return new + (a - old)
            return relayout.linked(a)
        native_dir = Path(os.environ.get('BAG2_D6_NATIVE_BUILD', T.ROOT / 'BAG2_build/candidate'))
        compiled_dir = os.environ.get('BAG2_D6_BUILD')
        if not compiled_dir:
            raise unittest.SkipTest('set BAG2_D6_BUILD to a built image with command_select.c')
        (ga, ma), (gb, mb) = built_images(native_dir, Path(compiled_dir))
        cls.work = Path(tempfile.mkdtemp(prefix='command_select_built_'))
        cls.main = mb
        cls.native = Machine(ga, ma, L, entry=0x80099280, stop=RET)
        cls.compiled = Machine(gb, mb, L, entry=0x80099280, stop=RET)

    def test_mutations_are_detected(self):
        self.skipTest('mutations are checked on the prelink images')


if __name__ == '__main__':
    unittest.main(verbosity=2)
