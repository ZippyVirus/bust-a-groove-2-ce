"""A small R3000 interpreter (load delay, branch delay) with Python hooks at resident addresses, for tests that run
compiled CE MIPS exactly as the console orders loads and branches. Moved here on 2026-11-18 from
tools/test_soundtrack_pages.py (retired with TWEAKS > SOUNDTRACK); test_debug_page, test_roster_template_branches,
test_victim_framing and test_soundtrack_songs import it."""


def s32(v):
    return v - (1 << 32) if v & 0x80000000 else v

class Machine:
    """A small R3000 interpreter (load delay, branch delay) with Python hooks at resident addresses."""

    def __init__(self):
        self.mem = bytearray(0x200000)
        self.hooks = {}
        self.calls = []

    def put(self, a, v, n=4):
        a &= 0x1FFFFF
        self.mem[a:a + n] = (v & ((1 << 8 * n) - 1)).to_bytes(n, 'little')

    def get(self, a, n=4):
        a &= 0x1FFFFF
        return int.from_bytes(self.mem[a:a + n], 'little')

    def blob(self, a, b):
        a &= 0x1FFFFF
        self.mem[a:a + len(b)] = b

    def cstr(self, a):
        a &= 0x1FFFFF
        return bytes(self.mem[a:self.mem.index(0, a)]).decode()

    def run(self, pc, *args):
        r = [0] * 32
        r[29], r[31] = 0x801FF000, 0xDEAD0000
        for i, v in enumerate(args):
            r[4 + i] = v
        hi = lo = 0
        load = branch = None
        for _ in range(200000):
            if pc == 0xDEAD0000:
                self.regs = r                  # registers at the return, for callers that read v0 etc.
                return
            if pc in self.hooks:
                stack = [self.get(r[29] + 16 + 4 * i) for i in range(12)]
                h = self.hooks[pc]
                self.calls.append((getattr(h, '__name__', h), r[4:8] + stack))
                if load:
                    r[load[0]] = load[1]
                if callable(h):                # 2026-11-18: a hook may act (set r[2], write memory) before returning
                    h(self, r)
                load = branch = None
                pc = r[31]
                continue
            w = self.get(pc)
            op, rs, rt, rd, sh, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
            imm = w & 0xFFFF
            sim = imm - 0x10000 if imm & 0x8000 else imm
            x, y = r[rs], r[rt]
            wr = new_load = jump = None
            ea = (x + sim) & 0xFFFFFFFF
            if op == 0:
                if fn == 0: wr = (rd, y << sh)
                elif fn == 2: wr = (rd, y >> sh)
                elif fn == 3: wr = (rd, s32(y) >> sh)
                elif fn == 4: wr = (rd, y << (x & 31))
                elif fn == 6: wr = (rd, y >> (x & 31))
                elif fn == 7: wr = (rd, s32(y) >> (x & 31))
                elif fn == 8: jump = x
                elif fn == 9: jump = x; wr = (rd, pc + 8)
                elif fn == 16: wr = (rd, hi)
                elif fn == 18: wr = (rd, lo)
                elif fn in (24, 25):
                    p = (s32(x) * s32(y) if fn == 24 else x * y) & 0xFFFFFFFFFFFFFFFF
                    lo, hi = p & 0xFFFFFFFF, p >> 32
                elif fn == 26:
                    a, b = s32(x), s32(y)
                    q = int(a / b) if b else 0
                    lo, hi = q & 0xFFFFFFFF, (a - q * b) & 0xFFFFFFFF
                elif fn == 27: lo, hi = (x // y if y else 0xFFFFFFFF), (x % y if y else x)
                elif fn in (32, 33): wr = (rd, x + y)
                elif fn in (34, 35): wr = (rd, x - y)
                elif fn == 36: wr = (rd, x & y)
                elif fn == 37: wr = (rd, x | y)
                elif fn == 38: wr = (rd, x ^ y)
                elif fn == 39: wr = (rd, ~(x | y))
                elif fn == 42: wr = (rd, int(s32(x) < s32(y)))
                elif fn == 43: wr = (rd, int(x < y))
                else: raise AssertionError(f'{pc:08X}: {w:08X}')
            elif op == 1:
                taken = s32(x) < 0 if rt in (0, 16) else s32(x) >= 0
                if rt in (16, 17): wr = (31, pc + 8)
                jump = (pc + 4 + 4 * sim) & 0xFFFFFFFF if taken else pc + 8
            elif op in (2, 3):
                jump = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if op == 3: wr = (31, pc + 8)
            elif op in (4, 5, 6, 7):
                taken = {4: x == y, 5: x != y, 6: s32(x) <= 0, 7: s32(x) > 0}[op]
                jump = (pc + 4 + 4 * sim) & 0xFFFFFFFF if taken else pc + 8
            elif op in (8, 9): wr = (rt, x + sim)
            elif op == 10: wr = (rt, int(s32(x) < sim))
            elif op == 11: wr = (rt, int(x < (sim & 0xFFFFFFFF)))
            elif op == 12: wr = (rt, x & imm)
            elif op == 13: wr = (rt, x | imm)
            elif op == 14: wr = (rt, x ^ imm)
            elif op == 15: wr = (rt, imm << 16)
            elif op in (32, 33, 35, 36, 37):
                n = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2}[op]
                v = self.get(ea, n)
                if op in (32, 33) and v & (1 << (8 * n - 1)):
                    v -= 1 << (8 * n)
                new_load = (rt, v & 0xFFFFFFFF)
            elif op in (40, 41, 43): self.put(ea, y, {40: 1, 41: 2, 43: 4}[op])
            else: raise AssertionError(f'{pc:08X}: {w:08X}')
            if load and load[0]:
                r[load[0]] = load[1]
            if wr and wr[0]:
                r[wr[0]] = wr[1] & 0xFFFFFFFF
            pc = branch if branch is not None else pc + 4
            load, branch = new_load, jump
        raise AssertionError('step limit')

