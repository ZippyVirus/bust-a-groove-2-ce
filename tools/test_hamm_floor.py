"""Hamm's stage floor (tools/hamm_floor.py, decomp/hamm/hamm_floor.c), 2026-11-19.

Runs the installed code (the receipt's bytes) in unicorn: GTE control-register reads (cfc2 H/OFX/OFY) are replaced by
constants in the test copy only (unicorn has no COP2).
"""
import json, random, struct, sys, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import hamm_floor as HF
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN as UC_MODE_LITTLE
from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_V0, UC_MIPS_REG_A0, UC_MIPS_REG_A1, \
    UC_MIPS_REG_A2, UC_MIPS_REG_A3

H, OFX, OFY = 384, 256, 120
VIEW, PRIM_NEXT, PRIM_BUF, PARITY, OT_PTR = 0x8005E4D0, 0x80052E10, 0x80080BA8, 0x8005E7C8, 0x8006EE88
OT, PKT, RGB, ROWS, STOP = 0x80100000, 0x80110000, 0x80110100, 0x80110200, 0x80001000


def stub_cfc2(code):
    out = bytearray(code)
    for i in range(0, len(out), 4):
        w = struct.unpack_from('<I', out, i)[0]
        if w >> 21 == 0x242:                              # cfc2 rt, rd (COP2, rs = CF)
            rt, rd = (w >> 16) & 31, (w >> 11) & 31
            v = {26: H, 24: OFX << 16, 25: OFY << 16}[rd]
            new = (0x0F << 26 | rt << 16 | v >> 16) if v > 0xFFFF else (0x09 << 26 | rt << 16 | v)   # lui / addiu
            struct.pack_into('<I', out, i, new)
    return bytes(out)


def view_for(eye, target, aspect=1.6):
    import math
    f = [t - e for t, e in zip(target, eye)]
    n = math.sqrt(sum(x * x for x in f)); f = [x / n for x in f]
    up = (0, 1.0, 0)
    d = [-(u - sum(a * b for a, b in zip(up, f)) * x) for u, x in zip(up, f)]
    n = math.sqrt(sum(x * x for x in d)); d = [x / n for x in d]
    r = [d[1] * f[2] - d[2] * f[1], d[2] * f[0] - d[0] * f[2], d[0] * f[1] - d[1] * f[0]]
    m = [[round(4096 * aspect * x) for x in r], [round(4096 * x) for x in d], [round(4096 * x) for x in f]]
    t = [-round(sum(m[i][j] * eye[j] for j in range(3)) / 4096) for i in range(3)]
    return m, t


class Floor(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = HF.receipt()
        cls.sym = {k: int(v, 16) for k, v in cls.data['symbols'].items()}

    def machine(self, m, t):
        u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE)
        u.mem_map(0, 0x200000)                            # kseg0 0x80000000.. is physical 0.. in unicorn
        u.mem_map(0x1F800000, 0x1000)
        w, r = u.mem_write, u.mem_read
        u.mem_write = lambda a, d: w(a & 0x1FFFFFFF, d)
        u.mem_read = lambda a, n: r(a & 0x1FFFFFFF, n)
        u.mem_write(HF.EYE, stub_cfc2(bytes.fromhex(self.data['eye'])))
        u.mem_write(HF.PRE, stub_cfc2(bytes.fromhex(self.data['pre'])))
        u.mem_write(HF.FAR, stub_cfc2(bytes.fromhex(self.data['far'])))
        u.mem_write(HF.LOW, stub_cfc2(bytes.fromhex(self.data['low'])))
        u.mem_write(HF.BLOCK, stub_cfc2(bytes.fromhex(self.data['code'])))
        u.mem_write(VIEW, struct.pack('<9hxx3i', *(x for row in m for x in row), *t))
        u.mem_write(PRIM_NEXT, struct.pack('<I', PRIM_BUF))
        u.mem_write(PARITY, struct.pack('<i', 0))
        u.mem_write(OT_PTR, struct.pack('<I', OT))
        return u

    def call(self, u, fn, *args, stack=()):
        sp = 0x801F0000 - 0x100
        for i, a in enumerate(stack):
            u.mem_write(sp + 16 + 4 * i, struct.pack('<I', a & 0xFFFFFFFF))
        u.reg_write(UC_MIPS_REG_SP, sp)
        u.reg_write(UC_MIPS_REG_RA, STOP)
        for reg, a in zip((UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3), args):
            u.reg_write(reg, a & 0xFFFFFFFF)
        u.emu_start(fn, STOP, count=200000)
        return u.reg_read(UC_MIPS_REG_V0)

    def test_receipt_matches_sources_and_edits(self):
        import ce_ghidra as g
        doc = json.loads(g.EDITS.read_text())
        m = json.loads(g.MANIFEST.read_text())
        c = next(x for x in m['components'] if x['name'] == HF.COMPONENT)
        base, img = int(c['base'], 16), bytearray(Path(c['baseline']).read_bytes())
        for ch in next(x for x in doc['components'] if x['name'] == HF.COMPONENT)['changes']:
            img[ch['offset']:ch['offset'] + len(ch['new']) // 2] = bytes.fromhex(ch['new'])
        for address, _, code, why in HF.edits(self.data):
            self.assertEqual(bytes(img[address - base:address - base + len(code)]), code, why)

    def test_eye_above_floor(self):
        for aspect in (1.6, 1.2):
            for y, want in ((1500, 1), (40, 1), (3, 1), (-3, 0), (-80, 0), (-900, 0)):
                for target in ((0, 600, -2000), (500, 2500, 800), (-800, -300, 100)):
                    m, t = view_for((1200, y, 2500), target, aspect)
                    u = self.machine(m, t)
                    self.assertEqual(self.call(u, self.sym['CE_HammEyeAboveFloor']), want, (aspect, y, target))

    def test_near_tiles_fit_the_gpu(self):
        rnd = random.Random(1119)
        pkt = bytearray(0x28)
        pkt[7] = 0x2C
        for o, (uu, vv) in zip((0x0C, 0x14, 0x1C, 0x24), ((0, 0), (63, 0), (0, 63), (63, 63))):
            pkt[o], pkt[o + 1] = uu, vv
        struct.pack_into('<H', pkt, 0x1E, 0x100)
        drawn = 0
        for trial in range(300):
            eye = (rnd.uniform(-4000, 4000), rnd.choice((4, 10, 30, 80, 200, 600)), rnd.uniform(-4000, 4000))
            target = (eye[0] + rnd.uniform(-3000, 3000), rnd.uniform(-600, 900), eye[2] + rnd.uniform(-3000, 3000))
            m, t = view_for(eye, target)
            u = self.machine(m, t)
            u.mem_write(PKT, bytes(pkt))
            u.mem_write(RGB, struct.pack('<HH', 0x8080, 0x80))
            col = max(0, min(19, int((eye[0] + 0x1478) // 0x20C) + rnd.randint(-1, 1)))
            row = max(1, min(20, int((eye[2] + 0x1478) // 0x20C) + rnd.randint(0, 2)))
            zcur = -0x1478 + 0x20C * row
            u.mem_write(ROWS, bytes(16))                   # GTE points (only used for corners beyond H/2)
            self.call(u, self.sym['CE_HammFloorNear'], PKT, zcur, col, RGB, stack=(ROWS, ROWS + 8))
            end = struct.unpack('<I', u.mem_read(PRIM_NEXT, 4))[0]
            for p in range(PRIM_BUF, end, 32):
                w = struct.unpack('<8I', u.mem_read(p, 32))
                self.assertEqual(w[0] >> 24, 7)
                self.assertEqual(w[1] >> 24, 0x24)
                pts = [((v & 0xFFFF) - (0x10000 if v & 0x8000 else 0), (v >> 16) - (0x10000 if v & 0x80000000 else 0))
                       for v in (w[2], w[4], w[6])]
                xs, ys = [x for x, _ in pts], [y for _, y in pts]
                self.assertLess(max(xs) - min(xs), 1024, (trial, pts))
                self.assertLess(max(ys) - min(ys), 512, (trial, pts))
                self.assertTrue(all(-1024 <= c < 1024 for c in xs + ys), (trial, pts))
                drawn += 1
        self.assertGreater(drawn, 100)


if __name__ == '__main__':
    unittest.main()
