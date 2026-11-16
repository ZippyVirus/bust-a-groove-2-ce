"""Differential tests of tools/stage_speed.py: each new routine against the retail one it replaces (2026-11-15).

Both run in unicorn from the same memory (random ordering table, primitive buffers, scratchpad, globals); the GTE
helpers they call are stubs that fill the same buffers from the same random stream and record their arguments. After
each run every byte of RAM and of the scratchpad, the call sequence and the callee-saved registers must be equal.
The new code is also checked for R3000 load-delay hazards (unicorn does not model the load delay; the retail code
never relies on it). Needs unicorn; the receipt is checked against the assembler sources.
"""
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


class Receipt(unittest.TestCase):
    def test_receipt_matches_the_sources(self):
        S.receipt()

    def test_retail_bytes_are_the_function_the_receipt_replaces(self):
        """The replaced range starts with the retail prologue and ends with its return; the next routine follows."""
        for name, (comp, entry, src, sym, lo, hi, why) in S.ROUTINES.items():
            if name in S.PARTIAL:
                continue
            code = overlay(entry)
            words = struct.unpack_from(f'<{(hi - lo) // 4}I', code, lo - S.BASE)
            self.assertEqual(words[-2], 0x03E00008, name)                    # jr ra
            self.assertEqual(words[-1] & 0xFFFF0000, 0x27BD0000, name)       # addiu sp, sp, N (delay slot)
            nxt = struct.unpack_from('<I', code, hi - S.BASE)[0]
            self.assertEqual(nxt & 0xFFFF8000, 0x27BD8000, name)              # the next function's addiu sp, sp, -N


if __name__ == '__main__':
    unittest.main()
