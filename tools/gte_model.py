"""A small PS1 GTE (COP2) model for differential tests in unicorn (2026-11-16).

Unicorn has no GTE. `GTE.attach(uc, lo, hi)` adds a code hook over [lo, hi) that executes every mfc2/cfc2/mtc2/ctc2,
lwc2/swc2 and GTE command found there on this model and skips the instruction. Commands not modelled raise, so a test
never passes by ignoring one. Modelled: the register file's packing (16-bit pairs, sign extension, LZCS/LZCR), and
the commands GPF, GPL, OP, SQR (and since 2026-11-18 RTPS, with the UNR divide) with their sf/lm bits, IR saturation and the colour FIFO push of GPF/GPL. FLAG is not
modelled (nothing tested reads it). Exactness against hardware matters less than determinism and faithful register
packing: retail and new code run on the same model, so a different command, operand or register access shows up.
"""
import struct

S16 = lambda v: ((v & 0xFFFF) ^ 0x8000) - 0x8000
S32 = lambda v: ((v & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000
U32 = lambda v: v & 0xFFFFFFFF
PAIRS_D = {0: (0, 1), 2: (2, 3), 4: (4, 5)}         # VXY0..2 -> their halves in self.v
PAIRS_C = (0, 1, 2, 3)                              # R11R12, R13R21, R22R23, R31R32
UNR = [max(0, (0x40000 // (i + 0x100) + 1) // 2 - 0x101) for i in range(0x101)]   # the GTE's divide table (psx-spx)


class GTE:
    def __init__(self, seed_words=None):
        self.d = [0] * 32       # data registers as read back (32-bit unsigned views where raw)
        self.c = [0] * 32
        self.v = [0] * 6        # VX0 VY0 VX1 VY1 VX2 VY2 (s16)
        self.vz = [0] * 3       # VZ0..2 (s16)
        self.ir = [0] * 4       # IR0..3 (s16)
        self.mac = [0] * 4      # MAC0..3 (s32)
        self.lzcs = 0
        self.rot = [0] * 9      # R11 R12 R13 R21 R22 R23 R31 R32 R33 (s16)
        self.rgb = [0, 0, 0]    # colour FIFO RGB0..2 (raw words)
        self.ops = []           # executed commands (name, sf, lm) for tests
        if seed_words:
            for r, w in seed_words.items():
                self.mtc2(r, w)

    # ---- register file
    def mtc2(self, r, w):
        w = U32(w)
        if r in (0, 2, 4):
            i = r
            self.v[i], self.v[i + 1] = S16(w), S16(w >> 16)
        elif r in (1, 3, 5):
            self.vz[r // 2] = S16(w)
        elif 8 <= r <= 11:
            self.ir[r - 8] = S16(w)
        elif 24 <= r <= 27:
            self.mac[r - 24] = S32(w)
        elif r == 30:
            self.lzcs = S32(w)
        elif r == 31:
            pass                # read-only
        else:
            self.d[r] = w

    def mfc2(self, r):
        if r in (0, 2, 4):
            return U32((self.v[r + 1] << 16) | (self.v[r] & 0xFFFF))
        if r in (1, 3, 5):
            return U32(self.vz[r // 2])
        if 8 <= r <= 11:
            return U32(self.ir[r - 8])
        if 24 <= r <= 27:
            return U32(self.mac[r - 24])
        if r == 30:
            return U32(self.lzcs)
        if r == 31:
            x = U32(self.lzcs)
            if x & 0x80000000:
                x = ~x & 0xFFFFFFFF
            n = 0
            while n < 32 and not (x & (0x80000000 >> n)):
                n += 1
            return n
        if 20 <= r <= 22:
            return self.rgb[r - 20]
        return self.d[r]

    def ctc2(self, r, w):
        w = U32(w)
        if r < 4:
            self.rot[2 * r], self.rot[2 * r + 1] = S16(w), S16(w >> 16)
        elif r == 4:
            self.rot[8] = S16(w)
        else:
            self.c[r] = w

    def cfc2(self, r):
        if r < 4:
            return U32((self.rot[2 * r + 1] << 16) | (self.rot[2 * r] & 0xFFFF))
        if r == 4:
            return U32(self.rot[8])
        return self.c[r]

    # ---- commands
    def _set(self, macs, sf, lm):
        lo = 0 if lm else -0x8000
        for i, m in enumerate(macs, 1):
            m >>= 12 * sf
            self.mac[i] = S32(m)
            self.ir[i] = max(lo, min(0x7FFF, m))

    def _push_colour(self):
        code = (self.d[6] >> 24) & 0xFF
        c = [max(0, min(255, self.mac[i] >> 4)) for i in (1, 2, 3)]
        self.rgb = self.rgb[1:] + [c[0] | c[1] << 8 | c[2] << 16 | code << 24]

    def command(self, word):
        op, sf, lm = word & 0x3F, (word >> 19) & 1, (word >> 10) & 1
        ir0, ir1, ir2, ir3 = self.ir
        if op == 0x3D:                                       # GPF
            self._set([ir0 * ir1, ir0 * ir2, ir0 * ir3], sf, lm)
            self._push_colour()
            name = 'GPF'
        elif op == 0x3E:                                     # GPL
            self._set([(self.mac[i] << (12 * sf)) + ir0 * x for i, x in ((1, ir1), (2, ir2), (3, ir3))], sf, lm)
            self._push_colour()
            name = 'GPL'
        elif op == 0x0C:                                     # OP (cross product with the rotation diagonal)
            d1, d2, d3 = self.rot[0], self.rot[4], self.rot[8]
            self._set([ir3 * d2 - ir2 * d3, ir1 * d3 - ir3 * d1, ir2 * d1 - ir1 * d2], sf, lm)
            name = 'OP'
        elif op == 0x28:                                     # SQR
            self._set([ir1 * ir1, ir2 * ir2, ir3 * ir3], sf, lm)
            name = 'SQR'
        elif op == 0x01:                                     # RTPS (2026-11-18; psx-spx, UNR divide, FLAG not modelled)
            v, r = (self.v[0], self.v[1], self.vz[0]), self.rot
            tr = [S32(self.c[5]), S32(self.c[6]), S32(self.c[7])]
            self._set([(tr[i] << 12) + r[3 * i] * v[0] + r[3 * i + 1] * v[1] + r[3 * i + 2] * v[2] for i in range(3)],
                      sf, lm)
            sz = max(0, min(0xFFFF, self.mac[3] if sf else self.mac[3] >> 12))
            self.d[16:20] = self.d[17:20] + [sz]
            h = self.c[26] & 0xFFFF
            if h < sz * 2:
                z = 16 - sz.bit_length()
                n, d = h << z, sz << z
                u = UNR[(d - 0x7FC0) >> 7] + 0x101
                d = (0x2000080 - d * u) >> 8
                d = (0x0000080 + d * u) >> 8
                q = min(0x1FFFF, (n * d + 0x8000) >> 16)
            else:
                q = 0x1FFFF
            sat = lambda x, lo, hi: max(lo, min(hi, x))
            sx = sat((q * self.ir[1] + S32(self.c[24])) >> 16, -0x400, 0x3FF)
            sy = sat((q * self.ir[2] + S32(self.c[25])) >> 16, -0x400, 0x3FF)
            self.d[12:15] = self.d[13:15] + [U32((sy << 16) | (sx & 0xFFFF))]
            self.mac[0] = S32(q * S16(self.c[27]) + S32(self.c[28]))
            self.ir[0] = sat(self.mac[0] >> 12, 0, 0x1000)
            name = 'RTPS'
        else:
            raise NotImplementedError(f'GTE command {word:08X} not modelled')
        self.ops.append((name, sf, lm))

    def state(self):
        return (tuple(self.v), tuple(self.vz), tuple(self.ir), tuple(self.mac), self.lzcs, tuple(self.rot),
                tuple(self.rgb), tuple(self.d), tuple(self.c))

    # ---- unicorn
    def attach(self, m, lo, hi):
        """m: a test Machine (m.u unicorn, m.reg, m.r, m.w). Executes COP2 instructions in [lo, hi)."""
        from unicorn import UC_HOOK_CODE
        import unicorn.mips_const as R
        names = ('ZERO AT V0 V1 A0 A1 A2 A3 T0 T1 T2 T3 T4 T5 T6 T7 S0 S1 S2 S3 S4 S5 S6 S7 T8 T9 K0 K1 GP SP FP RA'
                 .split())

        def gpr(i, v=None):
            if v is None:
                return 0 if i == 0 else m.reg(names[i])
            if i:
                m.reg(names[i], v)

        def hook(u, address, size, _):
            w = struct.unpack('<I', m.r(address, 4))[0]
            op = w >> 26
            if op == 0x12:
                rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
                if rs & 0x10:
                    self.command(w & 0x1FFFFFF)
                elif rs == 0:
                    gpr(rt, self.mfc2(rd))
                elif rs == 2:
                    gpr(rt, self.cfc2(rd))
                elif rs == 4:
                    self.mtc2(rd, gpr(rt))
                elif rs == 6:
                    self.ctc2(rd, gpr(rt))
                else:
                    raise NotImplementedError(f'{address:08X}: cop2 {w:08X}')
            elif op in (0x32, 0x3A):
                rs, rt = (w >> 21) & 31, (w >> 16) & 31
                a = U32(gpr(rs) + S16(w))
                if op == 0x32:
                    self.mtc2(rt, struct.unpack('<I', m.r(a, 4))[0])
                else:
                    m.w(a, struct.pack('<I', self.mfc2(rt)))
            else:
                return
            u.reg_write(R.UC_MIPS_REG_PC, address + 4)
        m.u.hook_add(UC_HOOK_CODE, hook, begin=lo, end=hi - 1)
