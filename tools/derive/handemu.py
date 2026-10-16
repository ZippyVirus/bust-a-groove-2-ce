"""handemu.py: recover each dancer's hand-swap behaviour by running its overlay code in a tiny MIPS interpreter.

What the game does (USA; MODEL_FORMAT.md -> Hand swaps):
  * loader 0x80022170 copies the file's node links into each runtime node (0xB0 bytes): +0x90 parent, +0x94 next
    sibling, +0x98 first child, +0x9C next root. Draw (0x80029C6C) and matrix code walk +0x94/+0x98 from root 1 only.
  * character set-up (0x80030FC8 calls the overlay's set-up function; per-character table 0x800549FC) and then
    0x80030FF0 clears +0x98 of every node in the second root's chain, so those nodes hang free.
  * the overlay set-up copies the 40-byte transform (+0x00..+0x27, plus the word at +0x28) of each default hand into
    its alternates, so an alternate sits exactly where the default hand sits.
  * events: 0x80030600(char, code) -> per-character handler (table 0x800565DC, P1 19 words, index = char id).
    Codes relink a node: node[f]+0x98 = &node[h]  (or 0 = detach).
This script runs set-up (variant = char+6) and then the handler for each code, with a symbolic node array, and
records relinks and transform copies. Calls into the overlay are followed; calls into the main program are skipped.
Usage: handemu.py main.bin ovl_dir > out.json     (library use: see links_for_codes)
"""
import sys, json, struct, glob, os

BASE = 0x801CC510
NODES = 0x40000000          # symbolic node array (char+0x28)
CHAR = 0x30000000           # symbolic character struct
SYM = 0x50000000            # value loaded from node memory: SYM + byte offset in the node array
STACK = 0x7FFF0000
RET = 0xDEAD0000
M32 = 0xFFFFFFFF
INIT_TABLE = 0x800549FC     # P1 per-character set-up functions (index = char id)   [Likely: used once at set-up]
EVENT_TABLE = 0x800565DC    # P1 per-character event handlers (index = char id)    [Confirmed: 0x80030600]
CHAR_ID = {87: 9, 89: 10, 91: 2, 93: 0, 95: 8, 97: 4, 99: 7, 101: 6, 103: 11, 105: 5, 107: 1, 109: 3,
           111: 14, 113: 12, 115: 17, 117: 16, 119: 15, 121: 13}   # P1 overlay -> char id (checked: handler and
                                                                    # set-up both start a function in that overlay)


def s16(x): return x - 0x10000 if x & 0x8000 else x


def sx32(x): return x - 0x100000000 if x & 0x80000000 else x


class Emu:
    def __init__(self, img, variant):
        self.img = img; self.variant = variant
        self.mem = {}            # byte-addressed writes (overlay BSS/data, stack)
        self.links = []          # (forearm node, child node or None) in store order
        self.copies = {}         # dst node -> src node (transform copy)

    # ---------------------------------------------------------------- memory
    def load(self, addr, size, signed):
        if addr is None: return None
        if CHAR <= addr < CHAR + 0x10000:
            off = addr - CHAR
            if off == 0x28 and size == 4: return NODES
            if off == 6 and size == 1: return self.variant
            return 0
        if NODES <= addr < NODES + 0x10000:
            return SYM + (addr - NODES) if size == 4 else None
        if all((addr + k) in self.mem for k in range(size)):
            v = sum(self.mem[addr + k] << (8 * k) for k in range(size))
        elif BASE <= addr and addr + size <= BASE + len(self.img):
            v = int.from_bytes(self.img[addr - BASE:addr - BASE + size], 'little')
        elif BASE + len(self.img) <= addr < BASE + 0x10000:
            return None          # overlay BSS never written by set-up
        else:
            return None          # main-program data: unknown
        if signed and v & (1 << (size * 8 - 1)): v -= 1 << (size * 8)
        return v & M32

    def store(self, addr, size, val):
        if addr is None: return
        if NODES <= addr < NODES + 0x10000:
            if size != 4 or val is None: return
            fo, fr = divmod(addr - NODES, 0xB0)
            if fr == 0x98:
                if val == 0: self.links.append((fo, None))
                elif NODES <= val < NODES + 0x10000 and (val - NODES) % 0xB0 == 0:
                    self.links.append((fo, (val - NODES) // 0xB0))
            elif fr < 0x28 and SYM <= val < SYM + 0x10000:
                so, sr = divmod(val - SYM, 0xB0)
                if sr == fr: self.copies.setdefault(fo, set()).add(so)
            return
        if val is None:
            for k in range(size): self.mem.pop(addr + k, None)
        else:
            for k in range(size): self.mem[addr + k] = (val >> (8 * k)) & 0xFF

    # ---------------------------------------------------------------- execution
    def call(self, func, a0, a1, max_steps=6000, depth=0):
        r = [None] * 32; r[0] = 0; r[4] = a0; r[5] = a1; r[29] = STACK - 0x1000 * depth; r[31] = RET
        return self._run(func, r, max_steps, depth)

    def _run(self, pc, r, max_steps, depth):
        npc = pc + 4; steps = 0
        img = self.img
        while steps < max_steps:
            steps += 1
            if pc == RET: return 'ok'
            if not (BASE <= pc < BASE + len(img)): return 'left-overlay@%x' % pc
            w = struct.unpack_from('<I', img, pc - BASE)[0]
            op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; sh = (w >> 6) & 31
            fn = w & 63; imm = w & 0xFFFF; tgt = w & 0x3FFFFFF
            a, b = r[rs], r[rt]
            k = lambda *xs: all(x is not None for x in xs)
            jump = None; dst = None; val = None; call = None
            if op == 0:
                if fn == 0x08: jump = a if a is not None else RET
                elif fn == 0x09: dst, val = 2, None; jump_link = None
                elif fn == 0x00: dst, val = rd, (b << sh) & M32 if k(b) else None
                elif fn == 0x02: dst, val = rd, b >> sh if k(b) else None
                elif fn == 0x03: dst, val = rd, (sx32(b) >> sh) & M32 if k(b) else None
                elif fn == 0x04: dst, val = rd, (b << (a & 31)) & M32 if k(a, b) else None
                elif fn == 0x06: dst, val = rd, b >> (a & 31) if k(a, b) else None
                elif fn in (0x20, 0x21): dst, val = rd, (a + b) & M32 if k(a, b) else None
                elif fn in (0x22, 0x23): dst, val = rd, (a - b) & M32 if k(a, b) else None
                elif fn == 0x24: dst, val = rd, a & b if k(a, b) else None
                elif fn == 0x25: dst, val = rd, a | b if k(a, b) else None
                elif fn == 0x26: dst, val = rd, a ^ b if k(a, b) else None
                elif fn == 0x27: dst, val = rd, ~(a | b) & M32 if k(a, b) else None
                elif fn == 0x2A: dst, val = rd, int(sx32(a) < sx32(b)) if k(a, b) else None
                elif fn == 0x2B: dst, val = rd, int(a < b) if k(a, b) else None
                elif fn in (0x10, 0x12): dst, val = rd, None
                elif fn in (0x18, 0x19, 0x1A, 0x1B, 0x11, 0x13, 0x0C, 0x0D): pass
                else: dst, val = rd, None
            elif op == 2: jump = (pc & 0xF0000000) | (tgt << 2)
            elif op == 3: call = (pc & 0xF0000000) | (tgt << 2)
            elif op in (4, 5, 0x14, 0x15):
                if not k(a, b): return 'unknown-branch@%x' % pc
                if (a == b) == (op in (4, 0x14)): jump = npc + (s16(imm) << 2)
            elif op in (6, 7):
                if not k(a): return 'unknown-branch@%x' % pc
                if (sx32(a) <= 0) == (op == 6): jump = npc + (s16(imm) << 2)
            elif op == 1:
                if not k(a): return 'unknown-branch@%x' % pc
                if (sx32(a) < 0) == (rt in (0, 0x10)): jump = npc + (s16(imm) << 2)
                if rt in (0x10, 0x11): dst, val = 31, None
            elif op in (8, 9): dst, val = rt, (a + s16(imm)) & M32 if k(a) else None
            elif op == 0x0A: dst, val = rt, int(sx32(a) < s16(imm)) if k(a) else None
            elif op == 0x0B: dst, val = rt, int(a < (s16(imm) & M32)) if k(a) else None
            elif op == 0x0C: dst, val = rt, a & imm if k(a) else None
            elif op == 0x0D: dst, val = rt, a | imm if k(a) else None
            elif op == 0x0E: dst, val = rt, a ^ imm if k(a) else None
            elif op == 0x0F: dst, val = rt, (imm << 16) & M32
            elif op in (0x20, 0x21, 0x23, 0x24, 0x25):
                size = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4}[op]
                dst, val = rt, self.load((a + s16(imm)) & M32 if k(a) else None, size, op in (0x20, 0x21))
            elif op in (0x28, 0x29, 0x2B):
                size = {0x28: 1, 0x29: 2, 0x2B: 4}[op]
                self.store((a + s16(imm)) & M32 if k(a) else None, size,
                           None if b is None else b & ((1 << (8 * size)) - 1))
            elif op in (0x22, 0x26):            # lwl/lwr: give up on the value
                dst, val = rt, None
            elif op in (0x2A, 0x2E): pass       # swl/swr
            elif op in (0x12, 0x32, 0x3A): dst, val = (rt, None) if op == 0x12 else (0, 0)   # COP2
            else: dst, val = rt, None
            if dst: r[dst] = val
            r[0] = 0
            if jump is not None or call is not None:
                # delay slot
                ds_pc = npc
                self._step_one(ds_pc, r)
                if call is not None:
                    if BASE <= call < BASE + len(img) and depth < 6:
                        saved = list(r)
                        why = self.call(call, r[4], r[5], max_steps // 2, depth + 1)
                        r = saved; r[2] = None
                    else:
                        r[2] = None
                    pc, npc = ds_pc + 4, ds_pc + 8
                else:
                    if jump == RET: return 'ok'
                    pc, npc = jump, jump + 4
                continue
            pc, npc = npc, npc + 4
        return 'steps'

    def _step_one(self, pc, r):
        """Execute one non-branch instruction (a delay slot)."""
        if not (BASE <= pc < BASE + len(self.img)): return
        saved_max = None
        w = struct.unpack_from('<I', self.img, pc - BASE)[0]
        op = w >> 26
        if op in (2, 3, 4, 5, 6, 7, 1) or (op == 0 and (w & 63) in (8, 9)): return
        # run it through _run for exactly one step by pointing at it with a fake follow-up
        tmp_ret = r[31]
        self._single(pc, r)

    def _single(self, pc, r):
        img = self.img
        w = struct.unpack_from('<I', img, pc - BASE)[0]
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; sh = (w >> 6) & 31
        fn = w & 63; imm = w & 0xFFFF
        a, b = r[rs], r[rt]
        k = lambda *xs: all(x is not None for x in xs)
        dst = None; val = None
        if op == 0:
            if fn == 0x00: dst, val = rd, (b << sh) & M32 if k(b) else None
            elif fn == 0x02: dst, val = rd, b >> sh if k(b) else None
            elif fn == 0x03: dst, val = rd, (sx32(b) >> sh) & M32 if k(b) else None
            elif fn in (0x20, 0x21): dst, val = rd, (a + b) & M32 if k(a, b) else None
            elif fn in (0x22, 0x23): dst, val = rd, (a - b) & M32 if k(a, b) else None
            elif fn == 0x24: dst, val = rd, a & b if k(a, b) else None
            elif fn == 0x25: dst, val = rd, a | b if k(a, b) else None
            elif fn == 0x2A: dst, val = rd, int(sx32(a) < sx32(b)) if k(a, b) else None
            elif fn == 0x2B: dst, val = rd, int(a < b) if k(a, b) else None
            elif fn in (0x18, 0x19, 0x1A, 0x1B): pass
            else: dst, val = rd, None
        elif op in (8, 9): dst, val = rt, (a + s16(imm)) & M32 if k(a) else None
        elif op == 0x0A: dst, val = rt, int(sx32(a) < s16(imm)) if k(a) else None
        elif op == 0x0B: dst, val = rt, int(a < (s16(imm) & M32)) if k(a) else None
        elif op == 0x0C: dst, val = rt, a & imm if k(a) else None
        elif op == 0x0D: dst, val = rt, a | imm if k(a) else None
        elif op == 0x0E: dst, val = rt, a ^ imm if k(a) else None
        elif op == 0x0F: dst, val = rt, (imm << 16) & M32
        elif op in (0x20, 0x21, 0x23, 0x24, 0x25):
            size = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4}[op]
            dst, val = rt, self.load((a + s16(imm)) & M32 if k(a) else None, size, op in (0x20, 0x21))
        elif op in (0x28, 0x29, 0x2B):
            size = {0x28: 1, 0x29: 2, 0x2B: 4}[op]
            self.store((a + s16(imm)) & M32 if k(a) else None, size,
                       None if b is None else b & ((1 << (8 * size)) - 1))
        elif op in (0x2A, 0x2E): pass
        else: dst, val = rt, None
        if dst: r[dst] = val
        r[0] = 0


def analyse(img, init_fn, handler, codes, variant):
    """-> (set-up copies {dst: [src]}, {code: {'links': [(forearm, child or None)], 'copies': {dst: [src]}}}, status)"""
    e = Emu(img, variant)
    st = e.call(init_fn, CHAR, 0) if BASE <= init_fn < BASE + len(img) else 'no-init'
    copies = {d: sorted(s) for d, s in e.copies.items()}
    base_mem = dict(e.mem)
    out = {}
    for c in codes:
        e2 = Emu(img, variant); e2.mem = dict(base_mem)
        e2.call(handler, CHAR, c)
        if e2.links or e2.copies:
            out[c] = {'links': e2.links, 'copies': {d: sorted(v) for d, v in e2.copies.items()}}
    return copies, out, st


def tables(main):
    return (struct.unpack_from('<19I', main, INIT_TABLE - 0x80010000),
            struct.unpack_from('<19I', main, EVENT_TABLE - 0x80010000))


if __name__ == '__main__':
    m = open(sys.argv[1], 'rb').read()
    INIT, EVT = tables(m)
    out = {}
    for ov, cid in sorted(CHAR_ID.items()):
        img = open(glob.glob(os.path.join(sys.argv[2], '%d_1_*.bin' % ov))[0], 'rb').read()
        res = {}
        for var in (0, 1):
            copies, links, st = analyse(img, INIT[cid], EVT[cid], range(0, 7), var)
            res[var] = {'init': st, 'copies': copies, 'codes': links}
        out[ov] = res
    json.dump(out, sys.stdout, indent=1)
