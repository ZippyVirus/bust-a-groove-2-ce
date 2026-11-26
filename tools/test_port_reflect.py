"""Parry reflect for BAG1 ports (NEW CE, 2026-11-12): decomp/ports/port_reflect.h against native BAG2.

1. Differential (unicorn): native Heat P1's Heat_CheckArrival 801CC860 (retail overlay, retail exe) and
   port_result() compiled from decomp/ports/port_reflect.h decide the same on the same MatchSide state:
   no judgement / hit / counter / dodge / re-counter after a reflect, with the same swap and the same
   wait (Heat_Relaunch +0xA) and flight (Heat_ProjectileSetup speed 0x800 / frames).
2. Frida's hand-written reflect (tools/frida_fx.py reflect=True) run in unicorn on the same cases.
3. Static: every native character overlay (both costumes, both sides) has exactly one attack_state == 2
   test; every port's compiled effect has one too and reads g_JudgeTick (tools/port_reflect_check.py,
   the scan check_port_compatibility.check_attacks runs on the built disc); Frida's generated default
   (the Studio baseline) is unchanged.

python tools/test_port_reflect.py
"""
import json, struct, subprocess, sys, tempfile, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / 'extracted/USA/SLUS_011.59'
ARCHIVE = ROOT / 'extracted/USA/BUST2.BIN'
HEADER = ROOT / 'decomp/ports/port_reflect.h'
BIN = ROOT / 'tools/toolchains/psn00bsdk-0.24/bin'
GCC = BIN / 'mipsel-none-elf-gcc-12.3.0.exe'
NM = BIN / 'mipsel-none-elf-nm.exe'
OBJCOPY = BIN / 'mipsel-none-elf-objcopy.exe'

HEAT_P1, HEAT_ROW = 0x801CC510, (93, 1)                   # Heat costume 1, P1 overlay
CHECK, PAIR, SLOT, PROJ = 0x801CC860, 0x801D1370, 0x801D1380, 0x801D13C0
SFX_PLAY = 0x8002D230
MATCH, TICK, ACTORS = 0x8005FC18, 0x8005FBC8, 0x80060E30
A, B = 0x80150000, 0x80152000                             # side 0 / side 1 dancers
BLOB, PP, RET, SP = 0x80180000, 0x80170000, 0x80010000, 0x801FF000
BAR = 120                                                 # timer_0x24: one bar of frames

HARNESS = r'''
typedef unsigned char u8;
typedef short s16;
#include "port_reflect.h"
int h_result(PortPair *p, const u8 *c) { return port_result(p, c); }
int h_wait(const u8 *c) { return port_reflect_wait(c); }
int h_flight(const u8 *c) { return port_reflect_flight(c); }
void h_arm(PortPair *p, const u8 *c) { port_pair_arm(p, c); }
'''


def build_harness():
    out = Path(tempfile.mkdtemp(prefix='reflect_'))
    src, elf = out / 'h.c', out / 'h.elf'
    src.write_text(HARNESS)
    subprocess.run([str(GCC), '-Os', '-G0', '-march=r3000', '-mabi=32', '-EL', '-msoft-float', '-mno-abicalls',
                    '-fno-pic', '-ffreestanding', '-fno-builtin', '-nostdlib', '-std=c11', '-Wall', '-Werror',
                    '-I', str(HEADER.parent), f'-Wl,-Ttext=0x{BLOB:08X}', '-Wl,-e,0',
                    f'-Wl,--defsym,g_match_side=0x{MATCH:08X}', f'-Wl,--defsym,g_judge_tick=0x{TICK:08X}',
                    '-o', str(elf), str(src)], check=True)
    subprocess.run([str(OBJCOPY), '-O', 'binary', '-j', '.text', str(elf), str(out / 'h.bin')], check=True)
    syms = {}
    for line in subprocess.run([str(NM), str(elf)], check=True, capture_output=True, text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            syms[parts[2]] = int(parts[0], 16)
    return (out / 'h.bin').read_bytes(), syms


def heat_overlay():
    from bag2font import children
    row, child = HEAT_ROW
    dbi = children(children(ARCHIVE.read_bytes())[row])[child]
    assert dbi[:4] == b'DBI_'
    return dbi[12:]


# (name, judge tick, hit_flag_a of side 0 / side 1, attack_state of the launcher (side 0), target side)
CASES = [
    ('no judgement', 0, (0, 0), 2, 1),
    ('hit', 1, (0, 1), 0, 1),
    ('counter', 1, (0, 0), 2, 1),
    ('dodge', 1, (0, 0), 0, 1),
    ('cancelled counter (section end)', 1, (0, 0), 0, 1),
    ('hit flag 2 is not a hit', 1, (0, 2), 0, 1),
    ('reflected hit on the launcher', 1, (1, 0), 0, 0),
    ('re-counter', 1, (0, 0), 2, 0),
]


class Emu:
    def __init__(self, test):
        from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
        import unicorn.mips_const as R
        self.R = R
        self.uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.uc.mem_map(0, 0x200000)
        exe = EXE.read_bytes()
        t_addr, t_size = struct.unpack_from('<II', exe, 0x18)
        self.write(t_addr, exe[0x800:0x800 + t_size])
        self.write(SFX_PLAY, struct.pack('<II', 0x03E00008, 0))       # Sfx_Play stubbed: jr ra; nop

    def write(self, a, data): self.uc.mem_write(a & 0x1FFFFFFF, bytes(data))
    def read(self, a, n): return bytes(self.uc.mem_read(a & 0x1FFFFFFF, n))
    def u8(self, a): return self.read(a, 1)[0]
    def s16(self, a): return struct.unpack('<h', self.read(a, 2))[0]
    def u32(self, a): return struct.unpack('<I', self.read(a, 4))[0]

    def call(self, addr, *args):
        R = self.R
        for reg, v in zip((R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2, R.UC_MIPS_REG_A3), args):
            self.uc.reg_write(reg, v & 0xFFFFFFFF)
        self.uc.reg_write(R.UC_MIPS_REG_SP, SP)
        self.uc.reg_write(R.UC_MIPS_REG_RA, RET)
        self.uc.emu_start(addr, RET, count=2000000)
        return self.uc.reg_read(R.UC_MIPS_REG_V0)

    def world(self, tick, hits, state):
        self.write(TICK, bytes([tick]))
        for side in (0, 1):
            rec = MATCH + side * 0x32
            self.write(rec + 0x2D, bytes([hits[side]]))
            self.write(rec + 0x2C, bytes([state if side == 0 else 0]))
            self.write(rec + 0x24, struct.pack('<h', BAR))
        self.write(ACTORS, struct.pack('<IIII', A, 0, B, 0))
        for actor, side in ((A, 0), (B, 1)):
            self.write(actor + 4, bytes([0, side]))
            self.write(actor + 0x810, struct.pack('<iii', 0x100 * (1 + side), 0, 0x200))


@unittest.skipUnless(GCC.exists() and EXE.exists() and ARCHIVE.exists(), 'toolchain or retail files missing')
class ReflectDecisions(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        import unicorn  # noqa: F401  (skip cleanly below if missing)
        cls.blob, cls.syms = build_harness()
        cls.heat = heat_overlay()

    def native(self, tick, hits, state, dst):
        """Heat_CheckArrival on slot 0 with the pair aimed at side dst: (decision, wait, frames)."""
        e = Emu(self)
        e.write(HEAT_P1, self.heat)
        e.world(tick, hits, state)
        src_actor, dst_actor = (A, B) if dst == 1 else (B, A)
        e.write(PAIR, struct.pack('<IIII', src_actor, 0, dst_actor, 0))
        e.write(SLOT, struct.pack('<hhhhhh', 1, 1, 0, 0, BAR, 0))
        e.call(CHECK, A, 0)
        active, stage, result, elapsed, duration, wait = struct.unpack('<hhhhhh', e.read(SLOT, 12))
        swapped = e.u32(PAIR) != src_actor
        if result == 2:
            return 'hit', None, None, swapped
        if result == 10 and not active:
            return 'dodged', None, None, swapped
        if swapped:
            speed = e.s16(PROJ + 0x4E)                 # Heat_ProjectileSetup: 0x800 / frames
            return 'reflect', wait, speed, swapped
        return 'pending', None, None, swapped

    def port(self, tick, hits, state, dst):
        e = Emu(self)
        e.write(BLOB, self.blob)
        e.world(tick, hits, state)
        e.write(PP, bytes([1, dst ^ 1, dst, 0]))
        r = e.call(self.syms['h_result'], PP, A)
        armed, src, d, seen = e.read(PP, 4)
        names = {0: 'pending', 1: 'hit', 2: 'reflect', 3: 'dodged'}
        wait = e.call(self.syms['h_wait'], A) if r == 2 else None
        flight = e.call(self.syms['h_flight'], A) if r == 2 else None
        return names[r], wait, flight, (src, d) != (dst ^ 1, dst), armed, seen, e

    def test_native_and_port_decide_alike(self):
        for name, tick, hits, state, dst in CASES:
            with self.subTest(name):
                n_dec, n_wait, n_speed, n_swap = self.native(tick, hits, state, dst)
                p_dec, p_wait, p_flight, p_swap, armed, seen, _ = self.port(tick, hits, state, dst)
                self.assertEqual(p_dec, n_dec)
                self.assertEqual(p_swap, n_swap)
                self.assertEqual(armed, int(p_dec in ('pending', 'reflect')))
                if n_dec == 'reflect':
                    self.assertEqual(p_wait, n_wait)                     # BAR / 5 * 3
                    self.assertEqual(0x800 // p_flight, n_speed)         # flight BAR / 5

    def test_one_reading_per_judgement(self):
        """A second call on the same judgement frame (or a pause on it) changes nothing; the next
        judgement after a non-judgement frame is read again."""
        e = Emu(self)
        e.write(BLOB, self.blob)
        e.world(1, (0, 0), 2)
        e.write(PP, bytes([1, 0, 1, 0]))
        f = self.syms['h_result']
        self.assertEqual(e.call(f, PP, A), 2)
        self.assertEqual(e.call(f, PP, A), 0)
        self.assertEqual(list(e.read(PP, 3)), [1, 1, 0])           # swapped once
        e.write(TICK, b'\0')
        self.assertEqual(e.call(f, PP, A), 0)
        e.world(1, (1, 0), 0)                                      # the reflected attack lands on side 0
        self.assertEqual(e.call(f, PP, A), 1)
        self.assertEqual(e.u8(PP), 0)

    def test_unarmed_pair_reads_nothing(self):
        e = Emu(self)
        e.write(BLOB, self.blob)
        e.world(1, (0, 1), 2)
        e.write(PP, bytes([0, 0, 1, 0]))
        self.assertEqual(e.call(self.syms['h_result'], PP, A), 0)
        e.call(self.syms['h_arm'], PP, B)                          # side 1 arms: 1 -> 0
        self.assertEqual(list(e.read(PP, 4)), [1, 1, 0, 0])

    def test_frida_assembly_decides_alike(self):
        """frida_fx reflect=True: fx_frame with the wolf idle runs only the result check."""
        import frida_fx
        base = 0x801CC510
        patch, labels = frida_fx.build(base, reflect=True)
        st = labels['st']
        for name, tick, hits, state, dst in CASES:
            with self.subTest(name):
                e = Emu(self)
                e.write(base + frida_fx.OFF_FX, patch[frida_fx.OFF_FX])
                e.world(tick, hits, state)
                e.write(st + 0x58, bytes([1, dst ^ 1, dst, 0]))
                e.call(labels['fx_frame'], A)
                armed, src, d, seen = e.read(st + 0x58, 4)
                countdown, frames = struct.unpack('<ii', e.read(st + 0x50, 8))
                n_dec, n_wait, n_speed, n_swap = self.native(tick, hits, state, dst)
                self.assertEqual((src, d) != (dst ^ 1, dst), n_swap)
                self.assertEqual(armed, int(n_dec in ('pending', 'reflect')))
                if n_dec == 'reflect':
                    self.assertEqual(countdown, n_wait)
                    self.assertEqual(0x800 // frames, n_speed)
                    self.assertEqual(e.u8(st + 0x4C), 0)           # the wolf is hidden for the wait
                else:
                    self.assertEqual(countdown, 0)


class ReflectScans(unittest.TestCase):
    def test_every_native_overlay_tests_attack_state_once(self):
        """Native: one `lbu +0x2C` compared with 2 per character overlay (the decisive read)."""
        from bag2font import children
        manifest = ROOT / 'BAG2_build/generated/ghidra/workspace.json'
        if not manifest.exists() or not ARCHIVE.exists():
            self.skipTest('Studio manifest or retail archive missing')
        rows = children(ARCHIVE.read_bytes())
        found = 0
        for c in json.loads(manifest.read_text())['components']:
            if '/Characters/' not in c['project_path']:
                continue
            row, child = c['locator']['path']
            body = children(rows[row])[child][12:]
            words = struct.unpack('<%dI' % (len(body) // 4), body[:len(body) // 4 * 4])
            hits = 0
            for i, w in enumerate(words):
                if w >> 26 == 0x24 and w & 0xFFFF == 0x2C:
                    r = (w >> 16) & 31
                    two = {(y >> 16) & 31 for y in words[max(0, i - 3):i + 5]
                           if y >> 26 == 9 and (y >> 21) & 31 == 0 and y & 0xFFFF == 2}
                    hits += any(y >> 26 in (4, 5) and {(y >> 21) & 31, (y >> 16) & 31} & {r} and
                                {(y >> 21) & 31, (y >> 16) & 31} & two for y in words[i + 1:i + 5])
            self.assertEqual(hits, 1, c['name'])
            found += 1
        self.assertGreaterEqual(found, 70)

    def test_every_port_effect_reads_the_reflect(self):
        import port_reflect_check as P
        import hamm_burger as H, frida_fx
        for mod in ('gaso_overlay', 'heat1_overlay', 'strike1_overlay', 'bdog_overlay', 'kelly1_overlay',
                    'shorty1_overlay', 'pinky_overlay', 'hiro1_overlay', 'kittyn1_overlay',
                    'capoeira1_overlay', 'robo1_overlay', 'columbo1_overlay'):
            O = __import__(mod)
            for base in O.BASES:
                body = bytearray(0x8000)
                for off, code in O.compile_side(base).items():
                    body[off:off + len(code)] = code
                with self.subTest(mod=mod, base=hex(base)):
                    compared, loads, tick = P.scan(bytes(body))
                    self.assertEqual(len(compared), 1)
                    self.assertEqual(len(loads), 1)
                    self.assertGreater(tick, 0)
        for base in (0x801CC510, 0x801D3B64):
            writes, _ = H.build(base, b'\0' * 8)
            body = bytearray(0x8000)
            for address, code in writes.items():
                body[address - base:address - base + len(code)] = code
            with self.subTest('hamm', base=hex(base)):
                self.assertTrue(P.reflects(bytes(body)))
            with self.subTest('frida', base=hex(base)):
                self.assertTrue(P.reflects(frida_fx.build(base, reflect=True)[0][frida_fx.OFF_FX]))
                self.assertFalse(P.scan(frida_fx.build(base)[0][frida_fx.OFF_FX])[1],
                                 'the generated default (Studio baseline) must stay without the reflect')

    def test_frida_relink_sites_follow_the_reflect(self):
        """native_tables.MANUAL rewrites Frida's texture-table stride at hand-checked addresses in her
        draw routine; the reflect code moves draw by FRIDA_REFLECT_SHIFT, which must stay its length."""
        import frida_fx, native_tables as nt
        for base in (0x801CC510, 0x801D3B64):
            d, r = frida_fx.build(base), frida_fx.build(base, reflect=True)
            self.assertEqual(r[1]['draw'] - d[1]['draw'], nt.FRIDA_REFLECT_SHIFT)
            code, start = r[0][frida_fx.OFF_FX], base + frida_fx.OFF_FX
            sites = [(ref, k) for (mod, ref), edits in nt.MANUAL.items() if mod.startswith('Frida - Blue')
                     for k, old, new in edits if start <= ref < start + len(code)]
            for ref, k in sites:
                if struct.unpack_from('<I', code, k - start)[0] == nt.FRIDA_STRIDE:
                    self.assertEqual(struct.unpack_from('<I', code, ref - start)[0] & 0xFFFF, 0x48CC)
                    break
            else:
                self.fail(f'no MANUAL stride site matches the reflect build at {base:08X}')

    def test_bag1_effects_have_no_reflect(self):
        """The scan is not vacuous: the pre-reflect Hamm burger compared attack_state with 1 only."""
        import port_reflect_check as P
        import frida_fx
        self.assertEqual(P.scan(frida_fx.build(0x801CC510)[0][frida_fx.OFF_FX]), ([], [], 0))
        # a synthetic `lbu v1, 0x2C(v0)` off MatchSide compared with 1 is a load, not a reflect
        code = struct.pack('<6I', 0x3C028006, 0x2442FC18, 0x9043002C, 0x24020001, 0x14620002, 0)
        compared, loads, tick = P.scan(code)
        self.assertEqual((compared, len(loads)), ([], 1))


if __name__ == '__main__':
    unittest.main()
