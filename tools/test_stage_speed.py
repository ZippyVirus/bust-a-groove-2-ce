"""Differential tests of tools/stage_speed.py: each new routine against the retail one it replaces (2026-11-15).

Both run in unicorn from the same memory (random ordering table, primitive buffers, scratchpad, globals); the GTE
helpers they call are stubs that fill the same buffers from the same random stream and record their arguments. After
each run every byte of RAM and of the scratchpad, the call sequence and the callee-saved registers must be equal.
The new code is also checked for R3000 load-delay hazards (unicorn does not model the load delay; the retail code
never relies on it). Needs unicorn; the receipt is checked against the assembler sources.
"""
import math
import random
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import stage_speed as S

try:
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
    import unicorn.mips_const as R
except ImportError:            # pragma: no cover
    Uc = None

RAM, PAD = 0x200000, 0x1F800000
RET = 0x80001000                # where the routine returns to (a stop address)
SAVED = ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP', 'SP', 'RA')
_OVERLAY = {}
from gte_waits import EXTRACTED
EXE = (EXTRACTED / 'SLUS_011.59').read_bytes()[0x800:]


def overlay(entry):
    if entry not in _OVERLAY:
        _OVERLAY[entry] = S.overlay(entry)
    return _OVERLAY[entry]


class Machine:
    def __init__(self, code_at, code, entry):
        u = self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        u.mem_map(0, RAM)
        u.mem_map(PAD, 0x1000)
        u.mem_write(0x10000, EXE)                     # retail executable (SetPolyGT4 and friends run for real)
        u.mem_write(S.BASE & 0x1FFFFFFF, overlay(entry))
        if code is not None:
            u.mem_write(code_at & 0x1FFFFFFF, code)
        self.calls = []
        self.stubs = {}
        self.nargs = {}

    def w(self, a, data):
        self.u.mem_write(a if a >= PAD and a < PAD + 0x1000 else a & 0x1FFFFFFF, data)

    def r(self, a, n):
        return bytes(self.u.mem_read(a if a >= PAD and a < PAD + 0x1000 else a & 0x1FFFFFFF, n))

    def reg(self, name, value=None):
        k = getattr(R, 'UC_MIPS_REG_' + name)
        if value is None:
            return self.u.reg_read(k)
        self.u.reg_write(k, value & 0xFFFFFFFF)

    def stub(self, address, fn, args=5):
        """fn(machine) runs instead of the routine at `address`, which then returns to ra. The call is recorded with
        its first `args` arguments (a0-a3, then the word at 0x10(sp)): only those the routine reads."""
        self.stubs[address] = fn
        self.nargs[address] = args

    def run(self, start, limit=2_000_000):
        def hook(u, address, size, _):
            fn = self.stubs.get(address)
            if fn is not None:
                sp = self.reg('SP')
                args = (self.reg('A0'), self.reg('A1'), self.reg('A2'), self.reg('A3'),
                        struct.unpack('<I', self.r(sp + 0x10, 4))[0])
                self.calls.append((address,) + args[:self.nargs[address]])
                fn(self)
                u.reg_write(R.UC_MIPS_REG_PC, u.reg_read(R.UC_MIPS_REG_RA))
        self.u.hook_add(UC_HOOK_CODE, hook, begin=min(self.stubs), end=max(self.stubs) + 4)
        self.reg('RA', RET)
        self.u.emu_start(start, RET, count=limit)
        assert self.reg('PC') == RET, f'stopped at {self.reg("PC"):08X}'

    def snapshot(self, lo, hi, frame=0):
        """RAM (with the replaced routine's own range blanked: it is the one intended difference, and the routine's
        dead stack frame below the caller's stack pointer when `frame` says how big it is), scratchpad, calls,
        callee-saved registers."""
        ram = bytearray(self.r(0x80000000, RAM))
        ram[lo & 0x1FFFFFFF:hi & 0x1FFFFFFF] = bytes(hi - lo)
        sp = self.reg('SP') & 0x1FFFFFFF
        ram[sp - frame:sp] = bytes(frame)
        return bytes(ram), self.r(PAD, 0x1000), self.calls, tuple(self.reg(n) for n in SAVED)


# ---- Comet's floor grid -----------------------------------------------------------------------------------------
OT, QUADS, LIGHT = 0x80100000, 0x80120000, 0x80140000


def floor_world(m, rng, hidden=False, frame=None):
    """Globals and buffers FloorGrid_Draw reads; stubs for its helpers that draw from `rng`."""
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    w32(0x8005E53C, -1 if hidden else rng.choice((0, 1, 0x1234)))
    w32(0x8008A2C8, LIGHT)
    w32(0x8006EE90, rng.randrange(2) if frame is None else frame)
    w32(0x8006EE88, OT)
    w32(0x801E7120, QUADS)
    m.w(OT, bytes(rng.randrange(256) for _ in range(0x4000)))
    quads = bytearray(rng.randrange(256) for _ in range(2 * 400 * 40))
    for i in range(800):
        struct.pack_into('<H', quads, 40 * i + 0x1E, rng.randrange(0x1000))
    m.w(QUADS, bytes(quads))
    m.w(PAD, bytes(rng.randrange(256) for _ in range(0x400)))
    m.w(0x801FF000 - 0x100, bytes(rng.randrange(256) for _ in range(0x100)))     # the stack below the caller
    for a in (0x80045F4C, 0x80045FDC, 0x80045F7C):
        m.stub(a, lambda m: None)

    def x():
        k = rng.random()
        return rng.randrange(0, 512) if k < .4 else rng.randrange(-900, 0) if k < .65 else \
            rng.randrange(512, 1500) if k < .9 else rng.choice((-1, 0, 511, 512, -32768, 32767))

    def sz():
        k = rng.random()
        return rng.randrange(0x180, 0x4180) if k < .6 else rng.choice(
            (0, 0x17F, 0x180, 0x417F, 0x4180, 0xFFFF, 0xFFFFFFFF, 0x80000000, rng.randrange(1 << 32)))

    def project(m):
        z, xs, sxy, szs = (m.reg(n) for n in ('A0', 'A1', 'A2', 'A3'))
        depthq = struct.unpack('<I', m.r(m.reg('SP') + 0x10, 4))[0]
        same = rng.random() < .6            # whole rows off one side as well
        base = rng.choice((rng.randrange(-900, -45), rng.randrange(555, 1500), x()))
        for i in range(21):
            px = max(-32768, min(32767, base + rng.randrange(-40, 40))) if same else x()
            m.w(sxy + 4 * i, struct.pack('<hh', px, rng.randrange(-600, 900)))
            m.w(szs + 4 * i, struct.pack('<I', sz()))
            m.w(depthq + 4 * i, struct.pack('<I', rng.randrange(1 << 32)))

    def light(m):
        m.w(m.reg('A1'), bytes(rng.randrange(256) for _ in range(84)))
    m.stub(0x801E3410, project)
    m.stub(0x801E33A8, light)


def run_floor(code, seed, **kw):
    name = 'comet_floor_grid'
    comp, entry, src, sym, lo, hi, why = S.ROUTINES[name]
    m = Machine(lo, code, entry)
    rng = random.Random(seed)
    floor_world(m, rng, **kw)
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('SP', 0x801FF000)
    m.run(lo)
    return m.snapshot(lo, hi)


@unittest.skipIf(Uc is None, 'unicorn missing')
class FloorGrid(unittest.TestCase):
    name = 'comet_floor_grid'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_same_memory_calls_and_registers_as_retail(self):
        for seed in range(40):
            for frame in (0, 1):
                old = run_floor(None, seed, frame=frame)
                new = run_floor(self.new, seed, frame=frame)
                self.assertEqual(old[2], new[2], f'seed {seed}: calls differ')
                self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
                self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
                if old[0] != new[0]:
                    i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                    self.fail(f'seed {seed} frame {frame}: RAM differs first at {0x80000000 + i:08X}')
                self.assertEqual(len(old[2]), 3 + 21 + 20)

    def test_hidden_floor_draws_nothing(self):
        old = run_floor(None, 7, hidden=True)
        new = run_floor(self.new, 7, hidden=True)
        self.assertEqual(old[2], [])
        self.assertEqual(old, new)

    def test_detects_a_wrong_link(self):
        """A one-instruction change in the new code (the ordering-table mask) is caught."""
        lo = S.ROUTINES[self.name][4]
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x00B31024)        # and v0, a1, s3
        words[at] = 0x00B71024                                               # and v0, a1, s7
        bad = struct.pack(f'<{len(words)}I', *words)
        self.assertNotEqual(run_floor(None, 3)[0], run_floor(bad, 3)[0])

    def test_every_cell_path_is_exercised(self):
        """The random scenes reach each retail outcome many times (replayed from the stub data in Python)."""
        counts = dict(depth=0, left=0, right=0, drawn_fast=0, drawn_slow=0)
        for seed in range(10):
            m = Machine(S.ROUTINES[self.name][4], None, S.ROUTINES[self.name][1])
            rng = random.Random(seed)
            floor_world(m, rng)
            rows = []
            orig = m.stubs[0x801E3410]

            def project(m, orig=orig):
                orig(m)
                rows.append((m.r(0x1F8000A8, 168), m.r(0x1F800150, 84)))
            m.stubs[0x801E3410] = project
            m.reg('SP', 0x801FF000)
            m.run(S.ROUTINES[self.name][4])
            for k in range(1, 21):
                buf, depth = rows[k]
                cur = buf[84:] if not (k - 1) & 1 else buf[:84]
                prev = buf[:84] if not (k - 1) & 1 else buf[84:]
                for i in range(20):
                    d = struct.unpack_from('<I', depth, 4 * i)[0]
                    xs = [struct.unpack_from('<h', b, 4 * j)[0] for b, j in ((cur, i), (cur, i + 1), (prev, i), (prev, i + 1))]
                    if ((d >> 2) - 0x60) & 0xFFFFFFFF >= 0x1000:
                        counts['depth'] += 1
                    elif 0 <= xs[0] < 512:
                        counts['drawn_fast'] += 1
                    elif all(v < 0 for v in xs):
                        counts['left'] += 1
                    elif all(v >= 512 for v in xs):
                        counts['right'] += 1
                    else:
                        counts['drawn_slow'] += 1
        for k, v in counts.items():
            self.assertGreater(v, 100, (k, counts))


# ---- Shorty's strip ----------------------------------------------------------------------------------------------
PACKETS = 0x80160000


def strip_world(m, rng):
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    w32(0x8006EE88, OT)
    w32(0x80052E10, PACKETS)
    m.w(0x8005E532, struct.pack('<h', rng.randrange(-32768, 32768)))
    m.w(OT, bytes(rng.randrange(256) for _ in range(0x4000)))
    m.w(PACKETS, bytes(rng.randrange(256) for _ in range(62 * 0x34 + 64)))
    m.w(0x80055244, bytes(rng.randrange(256) for _ in range(0x48)))
    m.w(0x801E4084 + 0xA8, bytes(rng.randrange(256) for _ in range(8)))
    m.w(0x801E4CD4, bytes(rng.randrange(256) for _ in range(128)))       # shades: signed halfwords, any value
    m.w(0x801FF000 - 0x300, bytes(rng.randrange(256) for _ in range(0x300)))
    for a in (0x80045F4C, 0x80045FDC):
        m.stub(a, lambda m: None)

    def transform(m):
        sxy, sz = m.reg('A1'), m.reg('A2')
        assert (m.reg('A0'), m.reg('A3')) == (0x801E4AD4, 64)
        for i in range(64):
            k = rng.random()
            z = rng.randrange(0, 0x4000) * 4 if k < .5 else rng.randrange(0x300, 0x8300) if k < .9 else                 rng.choice((0, 0x2FF, 0x300, 0x82FF, 0x8300, -4, 0x7FFFFFFF, -0x80000000))
            m.w(sxy + 4 * i, struct.pack('<hh', rng.randrange(-1024, 1024), rng.randrange(-1024, 1024)))
            m.w(sz + 4 * i, struct.pack('<i', z))
    m.stub(0x8001F278, transform)


def run_strip(code, seed):
    comp, entry, src, sym, lo, hi, why = S.ROUTINES['shorty_strip']
    m = Machine(lo, code, entry)
    strip_world(m, random.Random(seed))
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('SP', 0x801FF000)
    m.run(lo)
    return m.snapshot(lo, hi, frame=0x278)


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortyStrip(unittest.TestCase):
    name = 'shorty_strip'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_same_memory_calls_and_registers_as_retail(self):
        drawn = culled = 0
        for seed in range(60):
            old = run_strip(None, seed)
            new = run_strip(self.new, seed)
            self.assertEqual(old[2], new[2], f'seed {seed}: calls differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            pk = old[0][PACKETS & 0x1FFFFFFF:]
            for q in range(62):
                linked = any(old[0][(OT & 0x1FFFFFFF) + 4 * k:(OT & 0x1FFFFFFF) + 4 * k + 3] ==
                             ((PACKETS + 0x34 * q) & 0xFFFFFF).to_bytes(3, 'little') for k in range(0x200, 0x1300))
                drawn += linked
                culled += not linked
            self.assertEqual(struct.unpack_from('<I', old[0], 0x52E10)[0], PACKETS + 62 * 0x34)
        self.assertGreater(drawn, 1000)
        self.assertGreater(culled, 300)

    def test_detects_a_wrong_midpoint(self):
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x00042043)        # sra a0, a0, 1
        words[at] = 0x00042083                                               # sra a0, a0, 2
        bad = struct.pack(f'<{len(words)}I', *words)
        self.assertNotEqual(run_strip(None, 5)[0], run_strip(bad, 5)[0])


# ---- Comet's background sprites (the item loop inside 801E2360) ---------------------------------------------------
SKY_FN = 0x801E2360
ITEMS = 0x80170000


def sky_world(m, rng):
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    w32(0x8006EE88, OT)
    w32(0x80052E10, PACKETS)
    m.w(0x8005E532, struct.pack('<H', rng.randrange(0x10000)))
    m.w(0x8005E500, bytes(rng.randrange(256) for _ in range(0x20)))
    m.w(OT, bytes(rng.randrange(256) for _ in range(0x4000)))
    m.w(PACKETS, bytes(rng.randrange(256) for _ in range(80 * 0x28)))
    m.w(0x80054E54 + 0xA4, bytes(rng.randrange(256) for _ in range(4)))
    nsprites = 12
    table = bytearray(rng.randrange(256) for _ in range(20 * nsprites))
    for i in range(nsprites):
        struct.pack_into('<i', table, 20 * i + 8, rng.choice((rng.randrange(0, 0x180), rng.randrange(-0x100, 0x400),
                                                             rng.randrange(-(1 << 31), 1 << 31))))
    m.w(0x801E3FE8, bytes(table))
    lists = []
    at = ITEMS
    for k in range(2):
        lists.append(at)
        for _ in range(rng.randrange(0, 25)):
            x = rng.choice((rng.randrange(-0x900, 0x900), rng.randrange(-(1 << 31), 1 << 31)))
            m.w(at, struct.pack('<iiiihh', x, rng.randrange(-0x400, 0x400), rng.randrange(0x100), rng.randrange(0x100),
                                rng.randrange(nsprites), rng.randrange(0x10000) - 0x8000))
            at += 20
        m.w(at, struct.pack('<iiiihh', 0, 0, 0, 0, 999, 0))
        at += 20
    w32(0x801DB2D0, lists[0])
    w32(0x801DB2D4, lists[1])
    m.w(0x801FF000 - 0x100, bytes(rng.randrange(256) for _ in range(0x100)))
    for a in (0x80045F4C, 0x80045FDC):
        m.stub(a, lambda m: None, 1)
    m.stub(0x8002E96C, lambda m: None, 3)        # Stage_DrawBackRect(rect, colour, ot): its first word sets a3

    def apply(m):
        m.w(m.reg('A1'), bytes(rng.randrange(256) for _ in range(12)))

    def rtp(m):
        m.w(m.reg('A1'), struct.pack('<hh', rng.randrange(-300, 600), rng.randrange(-300, 600)))
        m.w(m.reg('A2'), bytes(rng.randrange(256) for _ in range(4)))
        m.w(m.reg('A3'), bytes(rng.randrange(256) for _ in range(4)))
        m.reg('V0', rng.randrange(1 << 32))
    m.stub(0x8004540C, apply, 2)
    m.stub(0x800460AC, rtp, 4)


def run_sky(code, seed):
    comp, entry, src, sym, lo, hi, why = S.ROUTINES['comet_sky_items']
    m = Machine(lo, code, entry)
    sky_world(m, random.Random(seed))
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('SP', 0x801FF000)
    m.run(SKY_FN)
    return m.snapshot(lo, hi)


@unittest.skipIf(Uc is None, 'unicorn missing')
class CometSky(unittest.TestCase):
    name = 'comet_sky_items'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_no_branch_of_the_function_lands_inside_the_replaced_range(self):
        """Only the loop's own branches (and its call of SetPolyFT4, now in line) cross 801E246C-801E2827."""
        lo, hi = S.ROUTINES[self.name][4:6]
        code = overlay(233)
        for a in range(SKY_FN, 0x801E28A0, 4):
            w = struct.unpack_from('<I', code, a - S.BASE)[0]
            op = w >> 26
            if op in (1, 4, 5, 6, 7):
                off = w & 0xFFFF
                t = a + 4 + 4 * (off - 0x10000 if off & 0x8000 else off)
                self.assertEqual(lo <= a < hi, lo <= t < hi, f'{a:08X} -> {t:08X}')

    def test_same_memory_calls_and_registers_as_retail(self):
        drawn = 0
        for seed in range(80):
            old = run_sky(None, seed)
            new = run_sky(self.new, seed)
            self.assertEqual(old[2], new[2], f'seed {seed}: calls differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            drawn += (struct.unpack_from('<I', old[0], 0x52E10)[0] - PACKETS) // 0x28
        self.assertGreater(drawn, 300)

    def test_detects_a_wrong_window(self):
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x2469FC00)        # addiu t1, v1, -0x400
        words[at] ^= 0x0800                                                  # -0x400 -> -0x0C00
        bad = struct.pack(f'<{len(words)}I', *words)
        self.assertTrue(any(run_sky(None, s)[0] != run_sky(bad, s)[0] for s in range(10)))


# ---- The line stepper (Shorty 801DEB10, Comet 801E220C) ---------------------------------------------------------
OUT = 0x80180000


def stepper_case(rng):
    """(x, y, tx, ty, n): mostly the closed form's range, plus large and wrapping distances and odd counts."""
    def coord():
        k = rng.random()
        return (rng.randrange(-0x800, 0x800) if k < .55 else rng.randrange(-0x2000, 0x2000) if k < .75 else
                rng.randrange(-0x8000, 0x8000) if k < .95 else rng.choice((-0x8000, 0x7FFF, 0, 0x4000, -0x4000)))
    x, y = coord(), coord()
    k = rng.random()
    if k < .15:
        tx, ty = (x, y) if rng.random() < .3 else (x + rng.randrange(-3, 4), y + rng.randrange(-3, 4))   # zero, tiny
    elif k < .25:
        d = rng.randrange(0, 0x4100)
        tx, ty = x + rng.choice((d, -d)), y + rng.choice((d, -d, d - 1, 1 - d))   # diagonals, near the 0x4000 edge
    else:
        tx, ty = coord(), coord()
    k = rng.random()
    n = (rng.randrange(1, 80) if k < .6 else rng.randrange(-5, 1) if k < .7 else rng.randrange(80, 0x900) if k < .97
         else rng.choice((0x7FFF, 0x3FFF, 0x4001)))
    return x, y, tx, ty, n


class Stepper:
    """One machine per code version; each case resets the registers, the arguments and the output words."""
    def __init__(self, name, code):
        comp, entry, src, sym, self.lo, self.hi, why = S.ROUTINES[name]
        self.m = Machine(self.lo, code, entry)
        self.m.w(0x801FF000 - 0x40, bytes(range(0x40)))

    def __call__(self, case, junk=None):
        """junk: high halves for the four coordinate arguments and n's halfword neighbour (retail reads 16 bits)."""
        m = self.m
        x, y, tx, ty, n = case
        m.w(OUT - 8, bytes((0xA5,)) * 24)
        for k, v in zip(('A0', 'A1', 'A2', 'A3'), (x, y, tx, ty)):
            m.reg(k, v if junk is None else (v & 0xFFFF) | (junk << 16))
        for r in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
            m.reg(r, 0x5A5A0000 + len(r) * 77 + ord(r[-1]))
        m.reg('SP', 0x801FF000 - 0x30)
        m.w(0x801FF000 - 0x20, struct.pack('<IHH', OUT, n & 0xFFFF, 0x1234 if junk is None else junk))
        m.reg('RA', RET)
        m.u.emu_start(self.lo, RET, count=20_000_000)
        assert m.reg('PC') == RET
        return m.r(OUT - 8, 24), m.reg('V0'), tuple(m.reg(r) for r in SAVED)


def stepper_path(case):
    """Which path the new code takes: 'slow', 'none' (n <= 0), 'zero' (no distance) or 'x'/'y' (major axis)."""
    x, y, tx, ty, n = case
    s16 = lambda v: ((v + 0x8000) & 0xFFFF) - 0x8000
    dx, dy = s16(tx - x), s16(ty - y)
    if n <= 0:
        return 'none'
    if not (abs(dx) < 0x4000 and abs(dy) < 0x4000):
        return 'slow'
    if dx == dy == 0:
        return 'zero'
    return 'y' if abs(dx) < abs(dy) else 'x'


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortyStepper(unittest.TestCase):
    name, other = 'shorty_stepper', 'comet_stepper'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines']
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.code = bytes.fromhex(data[cls.name]['code'])
        cls.new = cls.code + bytes(hi - lo - len(cls.code))
        cls.wrong = bytes.fromhex(data[cls.other]['code'])          # the other overlay's return test
        cls.wrong = (cls.wrong + bytes(hi - lo))[:hi - lo]

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_same_output_return_and_registers_as_retail(self):
        old, new = Stepper(self.name, None), Stepper(self.name, self.new)
        rng = random.Random(self.name)
        paths = {}
        for i in range(4000):
            case = stepper_case(rng)
            junk = None if i % 2 else rng.randrange(0x10000)
            self.assertEqual(old(case, junk), new(case, junk), f'case {i} {case} junk {junk}')
            p = stepper_path(case)
            paths[p] = paths.get(p, 0) + 1
        for p, at_least in (('x', 800), ('y', 800), ('slow', 150), ('none', 100), ('zero', 50)):
            self.assertGreaterEqual(paths.get(p, 0), at_least, paths)

    def test_whole_memory_is_the_same(self):
        old, new = Stepper(self.name, None), Stepper(self.name, self.new)
        rng = random.Random(1)
        for i in range(40):
            case = stepper_case(rng)
            old(case), new(case)
            self.assertTrue(old.m.snapshot(old.lo, old.hi)[:2] == new.m.snapshot(old.lo, old.hi)[:2], case)

    def test_detects_the_other_overlays_return_test(self):
        old, bad = Stepper(self.name, None), Stepper(self.name, self.wrong)
        rng = random.Random(2)
        self.assertTrue(any(old(c)[1] != bad(c)[1] for c in (stepper_case(rng) for _ in range(300))))


class CometStepper(ShortyStepper):
    name, other = 'comet_stepper', 'shorty_stepper'


# ---- Shorty's linked sprites (801E2E64) --------------------------------------------------------------------------
SPRITES = 0x801E4394


def sprite_world(m, rng):
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    rnd = lambda n: bytes(rng.randrange(256) for _ in range(n))
    w32(0x8006EE88, OT)
    w32(0x80052E10, PACKETS + 0x28 * rng.randrange(4))
    m.w(OT, rnd(0x4000))
    m.w(PACKETS, rnd(0x200))
    m.w(0x80055244, rnd(0x48))
    m.w(0x801E4084 + 0x50, rnd(0x10))
    m.w(0x801DB208, rnd(0x20))
    m.w(0x8005E4D0, rnd(0x20))
    m.w(SPRITES, rnd(32 * 0x38))
    for i in range(32):                         # hidden flag mostly clear; each record's packet is real memory
        if rng.random() < .8:
            m.w(SPRITES + 0x38 * i + 0x32, bytes(2))
        w32(SPRITES + 0x38 * i, PACKETS + 0x100 + 0x28 * (i % 4))
    m.w(0x801FF000 - 0x200, rnd(0x200))

    def record(m, *blocks):
        m.calls.append(tuple(m.r(a, n) for a, n in blocks))

    def rot_y(m):
        record(m, (m.reg('A1'), 0x20))
        m.w(m.reg('A1'), rnd(18))

    def scale(m):
        record(m, (m.reg('A0'), 0x20), (m.reg('A1'), 12))
        m.w(m.reg('A0'), rnd(18))

    def comp(m):
        record(m, (m.reg('A0'), 0x20), (m.reg('A1'), 0x20))
        m.w(m.reg('A2'), rnd(0x20))

    def set_matrix(m):
        record(m, (m.reg('A0'), 0x20))

    def rtp4(m):
        sp = m.reg('SP')
        args = struct.unpack('<6I', m.r(sp + 0x10, 24))
        record(m, *((m.reg(r), 6) for r in ('A0', 'A1', 'A2', 'A3')))
        m.calls.append(args)
        for a in args[:4]:
            m.w(a, struct.pack('<hh', rng.randrange(-600, 600), rng.randrange(-600, 600)))
        m.w(args[4], rnd(4))
        m.w(args[5], rnd(4))
        k = rng.random()
        m.reg('V0', rng.randrange(0x60, 0x1060) if k < .7 else rng.choice((0x5F, 0x1060, 0x105F, 0, -1, 0x7FFFFFFF)))
    m.stub(0x80046E2C, rot_y, 2)
    m.stub(0x80045E0C, scale, 2)
    m.stub(0x8004572C, comp, 3)
    m.stub(0x80045F4C, set_matrix, 1)
    m.stub(0x80045FDC, set_matrix, 1)
    m.stub(0x8004627C, rtp4, 4)


def sprite_machine(code, seed):
    comp, entry, src, sym, lo, hi, why = S.ROUTINES['shorty_sprite']
    rng = random.Random(seed)
    index = rng.choice((0, 1, 31, 30, 2)) if seed % 3 == 0 else rng.randrange(32)
    m = Machine(lo, code, entry)
    sprite_world(m, rng)
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('A0', index)
    m.reg('SP', 0x801FF000)
    return m, index


def run_sprite(code, seed):
    lo, hi = S.ROUTINES['shorty_sprite'][4:6]
    m, index = sprite_machine(code, seed)
    before = m.r(OT, 0x4000)
    m.run(lo)
    return m.snapshot(lo, hi, frame=0xB0) + (index, m.r(OT, 0x4000) != before)


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortySprite(unittest.TestCase):
    name = 'shorty_sprite'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_same_memory_calls_and_registers_as_retail(self):
        seen, linked = set(), 0
        for seed in range(150):
            old = run_sprite(None, seed)
            new = run_sprite(self.new, seed)
            self.assertEqual(old[2], new[2], f'seed {seed}: calls (or the data behind their pointers) differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            seen.add(old[4])
            linked += old[5]
        self.assertTrue({0, 1, 31} <= seen and len(seen) > 20, seen)
        self.assertGreater(linked, 50)
        self.assertLess(linked, 140)

    def test_detects_a_wrong_colour(self):
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x34426464)        # ori v0, v0, 0x6464
        words[at] += 1
        bad = struct.pack(f'<{len(words)}I', *words)
        self.assertNotEqual(run_sprite(None, 4)[0], run_sprite(bad, 4)[0])


# ---- Shorty's panels (801DF8D4) ----------------------------------------------------------------------------------
PANELS = 0x801E4F34


def panel_world(m, rng):
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    rnd = lambda n: bytes(rng.randrange(256) for _ in range(n))
    w32(0x8006EE88, OT)
    w32(0x80052E10, PACKETS + 0x28 * rng.randrange(4))
    m.w(OT, rnd(0x4000))
    m.w(PACKETS, rnd(0x200))
    m.w(0x80055244, rnd(0x48))
    m.w(0x801E4084 + 0x60, rnd(0x10))
    m.w(0x80052000, rnd(0x20))
    m.w(0x8005E4D0, rnd(0x20))
    m.w(PANELS, rnd(16 * 0x60))
    m.w(0x801FF000 - 0x200, rnd(0x200))

    def record(m, *blocks):
        m.calls.append(tuple(m.r(a, n) for a, n in blocks))

    def rot(m):
        record(m, (m.reg('A0'), 6), (m.reg('A1'), 0x20))
        m.w(m.reg('A1'), rnd(18))

    def comp(m):
        record(m, (m.reg('A0'), 0x20), (m.reg('A1'), 0x20))
        m.w(m.reg('A2'), rnd(0x20))

    def set_matrix(m):
        record(m, (m.reg('A0'), 0x20))

    def project(m):
        n = m.reg('A3')
        record(m, (m.reg('A0'), 8 * n))
        for i in range(n):
            k = rng.random()
            z = (rng.randrange(0x180, 0x4180) if k < .6 else rng.randrange(0x4180, 0x10000) if k < .8 else
                 rng.choice((0, 0x17F, 0x180, 0x417F, 0x4180, -4, 0x7FFFFFFF, -0x80000000)))
            m.w(m.reg('A1') + 4 * i, struct.pack('<hh', rng.randrange(-700, 700), rng.randrange(-700, 700)))
            m.w(m.reg('A2') + 4 * i, struct.pack('<i', z))
    m.stub(0x8001EEF8, rot, 2)
    m.stub(0x8004572C, comp, 3)
    m.stub(0x80045F4C, set_matrix, 1)
    m.stub(0x80045FDC, set_matrix, 1)
    m.stub(0x8001F278, project, 4)


def run_panel(code, seed):
    comp, entry, src, sym, lo, hi, why = S.ROUTINES['shorty_panel']
    rng = random.Random(seed)
    m = Machine(lo, code, entry)
    panel_world(m, rng)
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    index = rng.randrange(14)
    m.reg('A0', index | (rng.randrange(0x10000) << 16))       # a halfword argument: the high half is ignored
    m.reg('SP', 0x801FF000)
    before = m.r(OT, 0x4000)
    m.run(lo)
    after = m.r(OT, 0x4000)
    links = sum(before[i:i + 4] != after[i:i + 4] for i in range(0, 0x4000, 4))
    return m.snapshot(lo, hi, frame=0xD8) + (links,)


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortyPanel(unittest.TestCase):
    name = 'shorty_panel'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_same_memory_calls_and_registers_as_retail(self):
        links = {0: 0, 1: 0, 2: 0}
        for seed in range(150):
            old = run_panel(None, seed)
            new = run_panel(self.new, seed)
            self.assertEqual(old[2], new[2], f'seed {seed}: calls (or the data behind their pointers) differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            links[min(old[4], 2)] += 1
        self.assertTrue(all(v > 15 for v in links.values()), links)     # neither, one and both quads linked

    def test_detects_a_wrong_texture_rectangle(self):
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x91A90062)        # lbu t1, 0x62(t5)  (v)
        words[at] += 2                                                       # 0x62 -> 0x64
        bad = struct.pack(f'<{len(words)}I', *words)
        self.assertTrue(any(run_panel(None, s)[0] != run_panel(bad, s)[0] for s in range(6)))


# ---- Shorty's sky: the backdrop once (inside 801E1394) -----------------------------------------------------------
SHORTY_SKY = 0x801E1394
TILE_ADD = 0x8002E96C


def shorty_sky_world(m, rng):
    w32 = lambda a, v: m.w(a, struct.pack('<I', v & 0xFFFFFFFF))
    rnd = lambda n: bytes(rng.randrange(256) for _ in range(n))
    w32(0x8006EE88, OT)
    w32(0x80052E10, PACKETS)
    m.w(OT, rnd(0x4000))
    m.w(PACKETS, rnd(80 * 0x28))
    m.w(0x8005E4CC, struct.pack('<I', rng.choice((0, 0, 1))))
    m.w(0x8005E532, struct.pack('<H', rng.randrange(0x10000)))
    m.w(0x801E4A9E, struct.pack('<H', rng.randrange(0x10000)))
    m.w(0x8005E500, rnd(0x20))
    m.w(0x80055244, rnd(0x48))
    m.w(0x801E4384, rnd(8))
    nsprites = 12
    table = bytearray(rnd(20 * nsprites + 0x20))
    for i in range(nsprites):
        struct.pack_into('<i', table, 8 + 20 * i, rng.choice((rng.randrange(0, 0x180), rng.randrange(-0x100, 0x400))))
    m.w(0x801E429C, bytes(table))
    lists, at = [], ITEMS
    for k in range(2):
        lists.append(at)
        for _ in range(rng.randrange(0, 12)):
            x = rng.choice((rng.randrange(-0x900, 0x900), rng.randrange(-(1 << 31), 1 << 31)))
            m.w(at, struct.pack('<iiiihh', x, rng.randrange(-0x400, 0x400), rng.randrange(0x100), rng.randrange(0x100),
                                rng.randrange(nsprites), rng.randrange(0x10000) - 0x8000))
            at += 20
        m.w(at, struct.pack('<iiiihh', 0, 0, 0, 0, 999, 0))
        at += 20
    w32(0x801DB22C, lists[0])
    w32(0x801DB230, lists[1])
    m.w(0x801FF000 - 0x200, rnd(0x200))
    for a in (0x80045F4C, 0x80045FDC):
        m.stub(a, lambda m: None, 1)

    def apply(m):
        m.w(m.reg('A1'), rnd(12))

    def rtp(m):
        m.w(m.reg('A1'), struct.pack('<hh', rng.randrange(-300, 600), rng.randrange(-300, 600)))
        m.w(m.reg('A2'), rnd(4))
        m.w(m.reg('A3'), rnd(4))
        m.reg('V0', rng.randrange(1 << 32))

    def tile(m):
        a2 = m.reg('A2')
        m.calls.append((m.r(m.reg('A0'), 8), m.r(m.reg('A1'), 4), m.r(a2, 4)))      # rect, colour, the slot's word
    m.stub(0x8004540C, apply, 2)
    m.stub(0x800460AC, rtp, 4)
    m.stub(TILE_ADD, tile, 3)


def run_shorty_sky(code, seed):
    comp, entry, src, sym, lo, hi, why = S.ROUTINES['shorty_backdrop_once']
    m = Machine(lo, code, entry)
    shorty_sky_world(m, random.Random(seed))
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('SP', 0x801FF000)
    m.run(SHORTY_SKY)
    return m.snapshot(lo, hi)


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortyBackdropOnce(unittest.TestCase):
    name = 'shorty_backdrop_once'

    @classmethod
    def setUpClass(cls):
        data = S.receipt()['routines'][cls.name]
        cls.code = bytes.fromhex(data['code'])
        lo, hi = S.ROUTINES[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        self.assertEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])

    def test_retail_adds_the_same_tile_twice_and_the_new_code_once(self):
        drawn = 0
        for seed in range(80):
            old = run_shorty_sky(None, seed)
            new = run_shorty_sky(self.new, seed)
            tiles = [i for i, c in enumerate(old[2]) if c[0] == TILE_ADD]
            self.assertEqual(len(tiles), 2, f'seed {seed}')
            a, b = tiles
            self.assertEqual(old[2][a], old[2][b], f'seed {seed}: the two retail calls differ in their arguments')
            self.assertEqual(old[2][a + 1][:2], old[2][b + 1][:2], f'seed {seed}: rectangle or colour differ')
            self.assertEqual(old[2][a][3], OT + 0x3FFC, f'seed {seed}: not ot[0xFFF]')
            expect = old[2][:b] + old[2][b + 2:]                     # without the second call and its data
            self.assertEqual(new[2], expect, f'seed {seed}: calls differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            drawn += (struct.unpack_from('<I', old[0], 0x52E10)[0] - PACKETS) // 0x28
        self.assertGreater(drawn, 100)        # sprites were drawn between and around the two calls

    def test_no_branch_of_the_function_lands_inside_the_replaced_range(self):
        lo, hi = S.ROUTINES[self.name][4:6]
        code = overlay(242)
        for a in range(SHORTY_SKY, 0x801E17D8, 4):
            w = struct.unpack_from('<I', code, a - S.BASE)[0]
            if w >> 26 in (1, 4, 5, 6, 7):
                off = w & 0xFFFF
                t = a + 4 + 4 * (off - 0x10000 if off & 0x8000 else off)
                self.assertTrue(not (lo < t < hi) or lo <= a < hi, f'{a:08X} -> {t:08X}')


# ---- The dancers' joint blend (main executable 80012140) ---------------------------------------------------------
BLEND_ENTRY = 0x80012140
JA, JB, JOUT = 0x80100000, 0x80101000, 0x80102000


def blend_case(rng):
    def row():
        k = rng.random()
        if k < .75:                      # a unit row in 4.12, as the animation data holds
            a, b = rng.random() * 6.283, rng.random() * 1.6 - .8
            return [int(4096 * math.cos(a) * math.cos(b)), int(4096 * math.sin(a) * math.cos(b)),
                    int(4096 * math.sin(b))]
        if k < .85:
            return [0, 0, 0]
        if k < .95:
            return [rng.randrange(-0x8000, 0x8000) for _ in range(3)]
        return [rng.choice((-0x8000, 0x7FFF, 1, -1, 0)) for _ in range(3)]
    n = rng.choice((0, 1, 2, 3, 5, 8, -1)) if rng.random() < .3 else rng.randrange(1, 8)
    joints = []
    for _ in range(max(n, 0) + 1):
        pair = []
        for _ in range(2):
            flag = 0x80000000 if rng.random() < .12 else rng.randrange(1 << 32)
            pair.append(struct.pack('<9hH', *(row() + row() + row()), rng.randrange(0x10000)) +   # rows, pad
                        struct.pack('<I', flag) + bytes(rng.randrange(256) for _ in range(8)))      # +0x14 marker
        joints.append(pair)
    t = rng.choice((0, 0x1000, 0x800, 1, 0xFFF)) if rng.random() < .25 else rng.randrange(0, 0x1001)
    gte = {r: rng.randrange(1 << 32) for r in (0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 24, 25, 26, 27, 30)}
    ctrl = {r: rng.randrange(1 << 32) for r in range(8)}
    return n, joints, t, gte, ctrl


def run_blend(code, case):
    from gte_model import GTE
    n, joints, t, gte, ctrl = case
    m = Machine(0x800120CC, code, 233)
    g = GTE(gte)
    for r, w in ctrl.items():
        g.ctc2(r, w)
    g.attach(m, 0x800120CC, 0x800123E8)
    for k, (a, b) in enumerate(joints):
        m.w(JA + 0x20 * k, a)
        m.w(JB + 0x20 * k, b)
    m.w(JOUT, bytes(range(256)) * 2)
    m.w(PAD, bytes((0x5A,)) * 0x40)
    m.w(0x801FF000 - 0x100, bytes(range(0x100)))
    for r in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(r, 0x5A5A0000 + len(r) * 77 + ord(r[-1]))
    m.reg('SP', 0x801FF000)
    m.w(0x801FF010, struct.pack('<i', n))
    for r, v in (('A0', JA), ('A1', JB), ('A2', JOUT), ('A3', t)):
        m.reg(r, v)
    m.stub(0x80000004, lambda m: None)          # (run() hooks its stubs' range; this routine calls nothing outside)
    m.run(BLEND_ENTRY)
    return m.snapshot(0x800120CC, 0x800123E8, frame=0x40) + (g.state(), tuple(g.ops))


@unittest.skipIf(Uc is None, 'unicorn missing')
class JointBlend(unittest.TestCase):
    """Shelved (S.SHELVED: exact, but not built in); assembled here when the toolchain is present."""
    name = 'joint_blend'

    @classmethod
    def setUpClass(cls):
        try:
            cls.code = S.assemble(cls.name, S.SHELVED[cls.name])
        except (OSError, KeyError, ImportError) as e:      # no assembler in this checkout
            raise unittest.SkipTest(f'cannot assemble the shelved routine: {e}')
        lo, hi = S.SHELVED[cls.name][4:6]
        cls.new = cls.code + bytes(hi - lo - len(cls.code))

    def test_receipt_fits_enters_at_80012140_and_has_no_load_delay_hazard(self):
        lo, hi = S.SHELVED[self.name][4:6]
        self.assertLessEqual(len(self.code), hi - lo)
        self.assertEqual(S.load_delay_hazards(self.code, lo), [])
        self.assertEqual(struct.unpack_from('<I', self.code, BLEND_ENTRY - lo)[0], 0x27BDFFD0)   # addiu sp, sp, -0x30

    def test_nothing_else_enters_the_range_but_80012140(self):
        exe = overlay(None)
        lo, hi = S.SHELVED[self.name][4:6]
        for a in range(0x80010000, 0x80010000 + len(exe) - 4, 4):
            w = struct.unpack_from('<I', exe, a - 0x80010000)[0]
            if w >> 26 in (2, 3) and not lo <= a < hi:
                t = (a & 0xF0000000) | (w & 0x3FFFFFF) << 2
                self.assertFalse(lo <= t < hi and t != BLEND_ENTRY, f'{a:08X} -> {t:08X}')

    def test_same_memory_registers_gte_state_and_commands_as_retail(self):
        rng = random.Random('blend')
        joints = skipped = 0
        for i in range(300):
            case = blend_case(rng)
            old, new = run_blend(None, case), run_blend(self.new, case)
            self.assertEqual(old[5], new[5], f'case {i}: GTE commands differ')
            self.assertEqual(old[4], new[4], f'case {i}: GTE state differs')
            self.assertEqual(old[3], new[3], f'case {i}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'case {i}: scratchpad differs')
            if old[0] != new[0]:
                k = next(k for k in range(RAM) if old[0][k] != new[0][k])
                self.fail(f'case {i}: RAM differs first at {0x80000000 + k:08X}')
            n = max(case[0], 0)
            done = sum(1 for a, b in case[1][:n] if struct.unpack_from('<I', a, 0x14)[0] != 0x80000000)
            joints += done
            skipped += n - done
            self.assertEqual(len(old[5]), 12 * done)
        self.assertGreater(joints, 800)
        self.assertGreater(skipped, 60)

    def test_detects_a_wrong_operand(self):
        words = list(struct.unpack(f'<{len(self.new) // 4}I', self.new))
        at = next(i for i, w in enumerate(words) if w == 0x48888000 | (9 << 11) or w == 0x48884800)   # mtc2 t0, $9
        words[at] = 0x48894800                                                 # mtc2 t1, $9
        bad = struct.pack(f'<{len(words)}I', *words)
        case = blend_case(random.Random(3))
        while case[0] < 1:
            case = blend_case(random.Random(case[2] + 7))
        self.assertNotEqual(run_blend(None, case)[0], run_blend(bad, case)[0])


class Receipt(unittest.TestCase):
    def test_receipt_matches_the_sources(self):
        S.receipt()

    def test_retail_bytes_are_the_function_the_receipt_replaces(self):
        """The replaced range starts with the retail prologue and ends with its return; the next routine follows."""
        for name, (comp, entry, src, sym, lo, hi, why) in S.ROUTINES.items():
            if name in S.PARTIAL:
                continue
            code = overlay(entry)
            words = struct.unpack_from(f'<{(hi - lo) // 4}I', code, lo - S.base(entry))
            self.assertEqual(words[-2], 0x03E00008, name)                    # jr ra
            if name not in S.LEAF:
                self.assertEqual(words[-1] & 0xFFFF0000, 0x27BD0000, name)   # addiu sp, sp, N (delay slot)
            nxt = struct.unpack_from('<I', code, hi - S.base(entry))[0]
            called = 0x0C000000 | (hi & 0x3FFFFFF) >> 2                       # jal to the next word
            self.assertTrue(nxt & 0xFFFF8000 == 0x27BD8000 or                 # the next function's addiu sp, sp, -N
                            called in struct.unpack(f'<{len(code) // 4}I', code[:len(code) // 4 * 4]), name)


# ---- Shorty's sky with WIDESCREEN: the panorama window and sprite (801E1494, 801E17D8; 2026-11-16) ----------------
WS_SAVE = 0x8005495D            # g_Save + 0x91 at its final address (after the save-block relink): bit 7 = WIDESCREEN
WS_ALIAS = 0x8004F6E1           # the Studio alias the relink leaves alone (0 at run time); must not switch anything


def run_shorty_sky_ws(names, seed, ws):
    """ShortySky_Draw on the retail overlay with the named routines installed (their receipt code)."""
    data = S.receipt()['routines']
    m = Machine(0, None, 242)
    for n in names:
        lo, hi = S.ROUTINES[n][4:6]
        code = bytes.fromhex(data[n]['code'])
        m.w(lo, code + bytes(hi - lo - len(code)))
    rng = random.Random(seed)
    shorty_sky_world(m, rng)
    m.w(WS_SAVE, bytes((random.Random(seed + 1000).randrange(0x80) | (0x80 if ws else 0),)))
    m.w(WS_ALIAS, bytes((random.Random(seed + 2000).randrange(0x80) | (0 if ws else 0x80),)))
    for n in ('S0', 'S1', 'S2', 'S3', 'S4', 'S5', 'S6', 'S7', 'FP'):
        m.reg(n, 0x5A5A0000 + len(n) * 77 + ord(n[-1]))
    m.reg('SP', 0x801FF000)
    world = m.r(0x80000000, RAM)
    m.run(SHORTY_SKY)
    snap = m.snapshot(0x801E1494, 0x801E14A8, 168 + 0x48)          # ShortySky_Draw's and AddSprite's frames
    ram = bytearray(snap[0])
    lo, hi = 0x801E17D8 & 0x1FFFFFFF, 0x801E1964 & 0x1FFFFFFF
    ram[lo:hi] = bytes(hi - lo)
    return (bytes(ram),) + snap[1:], world


def sky_model(world, d):
    """(left, right) of every sprite ShortySky_Draw draws with window half-width d, in drawing order, before any
    WIDESCREEN mapping (retail: d = 256)."""
    rd = lambda a, f, n: struct.unpack_from(f, world, (a & 0x1FFFFFFF))[0]
    yaw = -rd(0x8005E532, '<H', 2)
    if rd(0x8005E4CC, '<I', 4):
        yaw -= rd(0x801E4A9E, '<H', 2)
    a0 = yaw & 0x3FF
    s1, s3 = a0 - d, a0 + d
    out = []
    for p in (0x801DB22C, 0x801DB230):
        it = rd(p, '<I', 4)
        while rd(it + 16, '<h', 2) != 999:
            x, w = rd(it, '<i', 4), rd(it + 8, '<i', 4)
            sw = rd(0x801E429C + 8 + 20 * rd(it + 16, '<h', 2), '<i', 4) * 2
            s32 = lambda v: (v + (1 << 31)) % (1 << 32) - (1 << 31)
            t = 9999
            if s1 < s32(x + sw) and x < s3:
                t = s1
            if s1 < s32(x + sw + 1024) and s32(x + 1024) < s3:
                t = s1 - 1024
            if s1 < s32(x + sw - 1024) and s32(x - 1024) < s3:
                t = s1 + 1024
            if t != 9999:
                out.append((s32(x - t), s32(x - t + w)))
            it += 20
    return out


@unittest.skipIf(Uc is None, 'unicorn missing')
class ShortySkyWidescreen(unittest.TestCase):
    BEFORE = ('shorty_backdrop_once',)
    AFTER = ('shorty_backdrop_once', 'shorty_sky_window', 'shorty_sky_sprite')

    def test_receipt_fits_and_has_no_load_delay_hazard(self):
        data = S.receipt()['routines']
        for n in self.AFTER[1:]:
            lo, hi = S.ROUTINES[n][4:6]
            code = bytes.fromhex(data[n]['code'])
            self.assertLessEqual(len(code), hi - lo)
            self.assertEqual(S.load_delay_hazards(code, lo), [])
        code = bytes.fromhex(data['shorty_sky_sprite']['code'])
        self.assertEqual(0x801E17D8 + 0x154, 0x801E192C)            # CE_ShortySky_Window, called from 801E1494
        self.assertEqual(struct.unpack_from('<4I', code, 0x154), (0x3C014002, 0x3421A4AE, 0x00010840, 0x90220001))
        # lui at, 0x4002; ori at, at, 0xA4AE; sll at, at, 1; lbu v0, 1(at): the WIDESCREEN byte at 8005495D
        call = struct.unpack_from('<I', bytes.fromhex(data['shorty_sky_window']['code']))[0]
        self.assertEqual(call, 0x0C000000 | (0x801E192C & 0x0FFFFFFF) >> 2)

    def test_widescreen_byte_is_g_save_0x91_after_the_relink(self):
        import save_block
        g_save = next(s for s in save_block.INSTANCES if s.name == 'g_Save')
        self.assertEqual(g_save.new + 0x91, WS_SAVE)
        self.assertEqual(save_block.VERSION_AT, 0x91)
        self.assertEqual(0x4002A4AE * 2 + 1, WS_SAVE)
        code = bytes.fromhex(S.receipt()['routines']['shorty_sky_sprite']['code'])
        words = struct.unpack(f'<{len(code) // 4}I', code)
        self.assertEqual(sum(w >> 16 == 0x3C0E and w & 0xFFFF == 0x4002 or w == 0x3C014002 for w in words), 2)
        self.assertFalse(any(w >> 26 == 0x24 and w & 0xFFFF == 0xF6E1 for w in words))   # no lbu of the old alias

    def test_widescreen_off_is_the_same_memory_as_before(self):
        drawn = 0
        for seed in range(80):
            old, _ = run_shorty_sky_ws(self.BEFORE, seed, False)
            new, _ = run_shorty_sky_ws(self.AFTER, seed, False)
            self.assertEqual(old[2], new[2], f'seed {seed}: calls differ')
            self.assertEqual(old[3], new[3], f'seed {seed}: saved registers differ')
            self.assertTrue(old[1] == new[1], f'seed {seed}: scratchpad differs')
            if old[0] != new[0]:
                i = next(i for i in range(RAM) if old[0][i] != new[0][i])
                self.fail(f'seed {seed}: RAM differs first at {0x80000000 + i:08X}')
            drawn += (struct.unpack_from('<I', old[0], 0x52E10)[0] - PACKETS) // 0x28
        self.assertGreater(drawn, 100)

    def test_retail_window_matches_the_model(self):
        for seed in range(40):
            old, world = run_shorty_sky_ws(self.BEFORE, seed, False)
            got = [struct.unpack_from('<hh', old[0], (PACKETS & 0x1FFFFFFF) + 0x28 * k + o)[0] for k in range(
                (struct.unpack_from('<I', old[0], 0x52E10)[0] - PACKETS) // 0x28) for o in (8, 0x10)]
            want = [(v + 0x8000) % 0x10000 - 0x8000 for e in sky_model(world, 256) for v in e]
            self.assertEqual(got, want, f'seed {seed}')

    def test_widescreen_on_squeezes_the_panorama_about_the_centre(self):
        drawn = 0
        squeeze = lambda x: 256 + (((x - 342) * 3) >> 2)
        for seed in range(80):
            new, world = run_shorty_sky_ws(self.AFTER, seed, True)
            base = PACKETS & 0x1FFFFFFF
            n = (struct.unpack_from('<I', new[0], 0x52E10)[0] - PACKETS) // 0x28
            model = sky_model(world, 342)
            self.assertEqual(n, len(model), f'seed {seed}: sprite count')
            for k, (l, r) in enumerate(model):
                q = base + 0x28 * k
                xs = [struct.unpack_from('<h', new[0], q + o)[0] for o in (8, 0x10, 0x18, 0x20)]
                want = [(v + 0x8000) % 0x10000 - 0x8000 for v in (squeeze(l), squeeze(r), squeeze(l), squeeze(r))]
                self.assertEqual(xs, want, f'seed {seed} sprite {k}')
            drawn += n
            old, _ = run_shorty_sky_ws(self.BEFORE, seed, True)   # the backdrop tile is unchanged
            self.assertEqual([c for c in old[2] if len(c) == 3 and isinstance(c[0], bytes)],
                             [c for c in new[2] if len(c) == 3 and isinstance(c[0], bytes)], f'seed {seed}')
        self.assertGreater(drawn, 100)

    def test_items_that_meet_still_meet(self):
        squeeze = lambda x: 256 + (((x - 342) * 3) >> 2)
        for x in range(-2000, 2000, 7):
            for w in (1, 31, 64, 128, 255):
                self.assertEqual(squeeze(x) + (squeeze(x + w) - squeeze(x)), squeeze(x + w))
                self.assertLessEqual(squeeze(x + w) - squeeze(x), w)
        self.assertLessEqual(squeeze(0), 0)                          # the window's ends reach the picture's
        self.assertGreaterEqual(squeeze(684), 511)


if __name__ == '__main__':
    unittest.main()
