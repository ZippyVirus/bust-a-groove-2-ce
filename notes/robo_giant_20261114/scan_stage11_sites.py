"""Find every stage-kind-11 test (byte 0 of *g_StageObject == 11) in BAG2 USA retail code. NEW CE research tool.

Static, read-only (2026-11-14). Scans the executable (extracted/USA/SLUS_011.59), the Game Flow overlay (BUST2.BIN row
4, RAM 8008F6C0) and the dancer overlays (rows 87..122; rows 159..194 hold byte-identical DBI_ children and are
checked for that, not rescanned). For each test it reports how the stage pointer was obtained, whether the pointer
register (or the kind byte) is used again, and what the kind-11 branch reaches: g_Stage11Side 801EA08C reads, calls
or data references into the stage overlay window (801DB1B8..801EC000), reads of the stage's camera-path table
(+0xA4), and the rider-side constants used there (1/14 = 0x92492493 multiply, other magic divisors, shifts).

Method (heuristic, not a full decompiler): from every `lw rP, -0x5D38(rB)` (g_StageObject 8008A2C8) a bounded
forward exploration follows both branch successors (delay slots executed, jal clobbers the caller-saved registers,
stops at `jr ra`), tracking which registers hold the stage pointer, the kind byte, small constants and lui values.
A kind test is a beq/bne of the kind byte against 11 (constant register or xori/addiu -11 + beqz/bnez form).

    python scan_stage11_sites.py                      # text report
    python scan_stage11_sites.py --json out.json      # also write the raw results
Run from anywhere; paths resolve from the repository root (three levels up).
"""
import argparse
import bisect
import glob
import json
import struct
import sys
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[2]
EXE = ROOT / 'extracted/USA/SLUS_011.59'
BIN = ROOT / 'extracted/USA/BUST2.BIN'

STAGE_PTR_LO = 0xA2C8                  # lw rP, -0x5D38(rB) with rB = 0x80090000 -> 8008A2C8 g_StageObject
SIDE = 0x801EA08C                      # g_Stage11Side
STAGE_WIN = (0x801DB1B8, 0x801EC000)   # stage overlay body + bss (row 241: 801DB1B8..801EA098)
DANCER_BASES = (0x801CC510, 0x801D3B64)   # P1 / P2 overlay body (tools/*_overlay.py BASES)
GAME_FLOW = (4, 0x8008F6C0)
# BAG2 roster names by id (tools/bag2_moves.py NAMES); a dancer DBI_'s first body word is 9 + id (P1), 28 + id (P2).
NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander', 'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira',
         'Robo-Z Gold', 'Columbo', 'Sushi Boy', 'Chichi & Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']
CALLER_SAVED = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31}
MAGIC = {0x92492493: '/14', 0x2AAAAAAB: '/6', 0x66666667: '/5 or /10', 0x55555556: '/3', 0x88888889: '/15',
         0x38E38E39: '/9 or /18', 0x4EC4EC4F: '/13', 0x2E8BA2E9: '/11 or /22', 0x51EB851F: '/100 or /50'}
MD = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
RN = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 's0', 's1',
      's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
LOADS = {32: 'lb', 33: 'lh', 34: 'lwl', 35: 'lw', 36: 'lbu', 37: 'lhu', 38: 'lwr'}
STORES = {40: 'sb', 41: 'sh', 42: 'swl', 43: 'sw', 46: 'swr'}


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def text(w, pc):
    L = list(MD.disasm(struct.pack('<I', w), pc))
    return f'{L[0].mnemonic} {L[0].op_str}' if L else f'.word {w:08x}'


def defs_uses(w):
    """(defined regs, used regs, kind) for one instruction; kind in {'branch','jump','jal','jr','jalr',None}."""
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
    if op == 0:
        if fn in (0, 2, 3):
            return {rd}, {rt}, None
        if fn in (4, 6, 7):
            return {rd}, {rt, rs}, None
        if fn == 8:
            return set(), {rs}, 'jr'
        if fn == 9:
            return {rd}, {rs}, 'jalr'
        if fn in (16, 18):
            return {rd}, set(), None
        if fn in (17, 19):
            return set(), {rs}, None
        if fn in (24, 25, 26, 27):
            return set(), {rs, rt}, None
        if 32 <= fn <= 43:
            return {rd}, {rs, rt}, None
        return set(), set(), None
    if op == 1:
        return ({31} if rt in (16, 17) else set()), {rs}, 'branch'
    if op == 2:
        return set(), set(), 'jump'
    if op == 3:
        return {31}, set(), 'jal'
    if op in (4, 5):
        return set(), {rs, rt}, 'branch'
    if op in (6, 7):
        return set(), {rs}, 'branch'
    if 8 <= op <= 14:
        return {rt}, {rs}, None
    if op == 15:
        return {rt}, set(), None
    if op == 18:                                    # COP2
        if rs in (0, 2):
            return {rt}, set(), None
        if rs in (4, 6):
            return set(), {rt}, None
        return set(), set(), None
    if op in LOADS:
        return {rt}, {rs} | ({rt} if op in (34, 38) else set()), None
    if op in STORES:
        return set(), {rs, rt}, None
    if op in (50, 58):                              # lwc2 / swc2
        return set(), {rs}, None
    return set(), set(), None


def btarget(pc, w):
    return pc + 4 + (s16(w & 0xFFFF) << 2)


class Code:
    def __init__(self, name, base, body):
        self.name, self.base, self.body = name, base, body
        self.n = len(body) // 4
        self.words = struct.unpack_from(f'<{self.n}I', body)
        self.fstarts = [base + 4 * i for i, w in enumerate(self.words)
                        if w >> 16 == 0x27BD and w & 0x8000]          # addiu sp, sp, -N

    def has(self, pc):
        return self.base <= pc < self.base + 4 * self.n

    def w(self, pc):
        return self.words[(pc - self.base) >> 2]

    def func(self, pc):
        i = bisect.bisect_right(self.fstarts, pc) - 1
        return self.fstarts[i] if i >= 0 else None


def explore(code, start, state, limit, on_insn):
    """Bounded forward walk over both branch successors. state is a dict of frozensets/dicts copied per path.
    on_insn(pc, w, state, path) may return 'stop' to end a path."""
    seen = set()
    work = [(start, state, 0, None)]
    steps = 0
    while work and steps < 4000:
        pc, st, depth, pending = work.pop()
        while code.has(pc) and depth < limit:
            key = (pc, pending, st['key']())
            if key in seen:
                break
            seen.add(key)
            steps += 1
            w = code.w(pc)
            if on_insn(pc, w, st) == 'stop':
                break
            d, u, k = defs_uses(w)
            st = st['step'](st, pc, w, d)
            depth += 1
            if pending is not None:                  # this was a delay slot
                kind, tgt = pending
                if kind == 'jr':
                    break
                if kind == 'jal':
                    st = st['clobber'](st)
                    pc += 4
                    pending = None
                    continue
                if kind == 'jump':
                    pc, pending = tgt, None
                    continue
                if kind == 'branch':
                    work.append((tgt, st['copy'](st), depth, None))
                    pc, pending = pc + 4, None
                    continue
                if kind == 'always':
                    pc, pending = tgt, None
                    continue
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            if k == 'jr':
                pending = ('jr', None)
            elif k == 'jalr':
                pending = ('jal', None)
            elif k == 'jal':
                pending = ('jal', None)
            elif k == 'jump':
                pending = ('jump', (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2))
            elif k == 'branch':
                always = op == 4 and rs == 0 and rt == 0
                pending = ('always' if always else 'branch', btarget(pc, w))
            pc += 4


def new_state(P=(), K=(), H=None, C=None, X=(), I=()):
    st = {'P': set(P), 'K': set(K), 'X': set(X), 'H': dict(H or {}), 'C': dict(C or {}), 'I': set(I)}

    def key():
        return (frozenset(st['P']), frozenset(st['K']), frozenset(st['X']))

    def copy(s):
        return new_state(s['P'], s['K'], s['H'], s['C'], s['X'], s['I'])

    def clobber(s):
        n = copy(s)
        for r in CALLER_SAVED:
            for f in ('P', 'K', 'X'):
                n[f].discard(r)
            n['H'].pop(r, None)
            n['C'].pop(r, None)
        return n

    def step(s, pc, w, d):
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        imm = w & 0xFFFF
        n = s                                      # in place (paths copy at branches)
        newP = newK = newX = False
        newH = newC = None
        if op == 35 and imm == STAGE_PTR_LO:
            newP = True
        elif op in (32, 36) and imm == 0 and rs in s['P']:
            newK = True
        elif op == 15:
            newH = imm << 16
        elif op == 9 and rs == 0:
            newC = s16(imm)
        elif op == 13 and rs == 0:
            newC = imm
        elif op == 9 and rs in s['H']:
            newH = (s['H'][rs] + s16(imm)) & 0xFFFFFFFF
        elif op == 14 and rs in s['K'] and imm == 11:
            newX = True
        elif op == 9 and rs in s['K'] and s16(imm) == -11:
            newX = True
        elif op == 0 and fn in (33, 37) and rt == 0 and rs in s['P']:
            newP = True                            # move
        elif op == 0 and fn in (33, 37) and rt == 0 and rs in s['K']:
            newK = True
        elif op == 0 and fn in (33, 37) and rt == 0 and rs in s['H']:
            newH = s['H'][rs]
        elif op == 0 and fn in (33, 37) and rt == 0 and rs in s['C']:
            newC = s['C'][rs]
        for r in d:
            for f in ('P', 'K', 'X', 'I'):
                n[f].discard(r)
            n['H'].pop(r, None)
            n['C'].pop(r, None)
        tgt = rt if op else rd
        if op == 36 and imm == 4:
            n['I'].add(tgt)                        # an actor's character id byte (+4)
        if newP:
            n['P'].add(tgt)
        if newK:
            n['K'].add(tgt)
        if newX:
            n['X'].add(tgt)
        if newH is not None:
            n['H'][tgt] = newH
        if newC is not None:
            n['C'][tgt] = newC
        n['P'].discard(0)
        return n

    st.update(key=key, copy=copy, clobber=clobber, step=step)
    return st


def kind_compare(pc, w, st):
    """(eq_pc, ne_pc, operand) if this branch tests kind == 11, else None. Also returns other-constant tests."""
    op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
    if op not in (4, 5):
        return None
    tgt, fall = btarget(pc, w), pc + 8
    a, b = (rs, rt)
    for x, y in ((a, b), (b, a)):
        if x in st['K'] and st['C'].get(y) == 11:
            return (tgt, fall) if op == 4 else (fall, tgt), 'K==11'
        if x in st['K'] and y in st['C']:
            return ('other', st['C'][y])
        if x in st['X'] and y == 0:
            return (tgt, fall) if op == 4 else (fall, tgt), 'X==0'
    for x, y in ((a, b), (b, a)):
        if x in st['K'] and y in st['I']:
            return ('other', 'id')                 # id == 11 using the kind register as the constant
        if x in st['K'] and y != 0 and y not in st['K']:
            return (tgt, fall) if op == 4 else (fall, tgt), f'K=={RN[y]}?'   # constant not resolved
    return None


def scan(code, side_sites):
    tests = {}
    for i, w0 in enumerate(code.words):
        if w0 >> 26 != 35 or w0 & 0xFFFF != STAGE_PTR_LO:
            continue
        spl = code.base + 4 * i
        rP, rB = (w0 >> 16) & 31, (w0 >> 21) & 31
        st = new_state(H={rB: 0x80090000} if rB != rP else {}, C=seed_const(code, spl))
        found = []

        def on_insn(pc, w, s, spl=spl, rP=rP, rB=rB):
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            if pc == spl:
                return None
            r = kind_compare(pc, w, s)
            if r and r[0] != 'other':
                found.append((pc, r[0], r[1], s['copy'](s)))
            elif r and r[0] == 'other':
                found.append((pc, None, f'kind=={r[1]}', None))
            return None

        explore(code, spl, st, 60, on_insn)
        for pc, succ, how, cst in found:
            if succ is None:
                continue
            t = tests.setdefault(pc, {'cmp': pc, 'spl': set(), 'eq': succ[0], 'ne': succ[1], 'how': how,
                                      'state': cst})
            t['spl'].add(spl)
    out = []
    for pc, t in sorted(tests.items()):
        out.append(analyse(code, t, side_sites))
    return out


def analyse(code, t, side_sites):
    spl = min(t['spl'])
    w0 = code.w(spl)
    rP, rB = (w0 >> 16) & 31, (w0 >> 21) & 31
    info = {'code': code.name, 'cmp': f"{t['cmp']:08X}", 'func': f"{code.func(t['cmp']) or 0:08X}",
            'spl': [f'{x:08X}' for x in sorted(t['spl'])], 'ptr_reg': RN[rP], 'base_reg': RN[rB],
            'how': t['how']}
    # pointer / kind uses from the pointer load(s): every reachable use except the byte-0 kind read
    ptr_uses, kind_reads, kind_uses, base_hi_at_read = [], [], [], []
    for s0 in sorted(t['spl']):
        w = code.w(s0)
        rp, rb = (w >> 16) & 31, (w >> 21) & 31
        st = new_state(H={rb: 0x80090000} if rb != rp else {})

        def on_insn(pc, w, s):
            if pc == s0:
                return None
            op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
            d, u, k = defs_uses(w)
            if op in (32, 36) and (w & 0xFFFF) == 0 and rs in s['P']:
                kind_reads.append(f'{pc:08X} {text(w, pc)}')
                base_hi_at_read.append(any(v == 0x80090000 for v in s['H'].values()))
                return None
            if u & s['P']:
                ptr_uses.append(f'{pc:08X} {text(w, pc)}')
            if k == 'jal' and s['P'] & {4, 5, 6, 7}:
                ptr_uses.append(f'{pc:08X} {text(w, pc)} (pointer in an argument register)')
            if u & s['K'] and not (op in (4, 5) and kind_compare(pc, w, s)):
                kind_uses.append(f'{pc:08X} {text(w, pc)}')
            return None

        explore(code, s0, st, 50, on_insn)
    info['kind_reads'] = sorted(set(kind_reads))
    info['hi8009_live_at_read'] = bool(base_hi_at_read) and all(base_hi_at_read)
    info['ptr_uses'] = sorted(set(ptr_uses))
    info['kind_uses'] = sorted(set(kind_uses))
    info['other_kind_tests'] = []
    # kind-11 branch
    ev = {'side': set(), 'stage_calls': set(), 'stage_data': set(), 'path_table': set(), 'magic': set(),
          'jalr': set(), 'calls': set(), 'shifts': set()}

    def on_eq(pc, w, s):
        op, rs, rt, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 63
        imm = w & 0xFFFF
        if op in LOADS or op in STORES:
            if rs in s['H']:
                a = (s['H'][rs] + s16(imm)) & 0xFFFFFFFF
                if a == SIDE:
                    ev['side'].add(f'{pc:08X}')
                elif STAGE_WIN[0] <= a < STAGE_WIN[1] and not code.has(a):
                    ev['stage_data'].add(f'{pc:08X}->{a:08X}')
            if op == 35 and imm == 0xA4 and rs in s['P']:
                ev['path_table'].add(f'{pc:08X}')
        if op == 3:
            tgt = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if STAGE_WIN[0] <= tgt < STAGE_WIN[1] and not code.has(tgt):
                ev['stage_calls'].add(f'{pc:08X}->{tgt:08X}')
            else:
                ev['calls'].add(f'{tgt:08X}')
        if op == 0 and fn == 9:
            ev['jalr'].add(f'{pc:08X}')
        if op == 13 and rs in s['H']:
            v = (s['H'][rs] | imm) & 0xFFFFFFFF
            if v in MAGIC:
                ev['magic'].add(MAGIC[v])
        if op == 0 and fn in (2, 3) and ((w >> 6) & 31) in (3, 2):
            ev['shifts'].add(f'>>{(w >> 6) & 31}')
        if op == 0 and fn == 8 and rs == 31:
            return 'stop'
        return None

    st = t['state']['copy'](t['state'])
    for r, v in seed_hi(code, t['cmp']).items():
        st['H'].setdefault(r, v)
    dw = code.w(t['cmp'] + 4)                      # the branch delay slot runs on both successors
    on_eq(t['cmp'] + 4, dw, st)
    st = st['step'](st, t['cmp'] + 4, dw, defs_uses(dw)[0])
    explore(code, t['eq'], st, 45, on_eq)
    for k2, v in ev.items():
        info[k2] = sorted(v)
    info['side_sites_in_func'] = sorted(f'{x:08X}' for x in side_sites
                                        if code.func(x) == code.func(t['cmp']))
    return info


def seed_hi(code, pc, back=40):
    """lui values still in their registers at pc, from a linear backward look (heuristic)."""
    hi, dead = {}, set()
    for k in range(1, back):
        q = pc - 4 * k
        if not code.has(q):
            break
        w = code.w(q)
        if w == 0x03E00008:
            break
        d, u, kind = defs_uses(w)
        for r in d:
            if r not in dead:
                if w >> 26 == 15:
                    hi[r] = (w & 0xFFFF) << 16
                dead.add(r)
    return hi


def seed_const(code, pc, back=40):
    """small constants (addiu/ori r, zero, imm) still in their registers at pc (linear backward look)."""
    c, dead = {}, set()
    for k in range(1, back):
        q = pc - 4 * k
        if not code.has(q):
            break
        w = code.w(q)
        if w == 0x03E00008:
            break
        d, u, kind = defs_uses(w)
        for r in d:
            if r not in dead:
                if w >> 26 == 9 and (w >> 21) & 31 == 0:
                    c[r] = s16(w & 0xFFFF)
                elif w >> 26 == 13 and (w >> 21) & 31 == 0:
                    c[r] = w & 0xFFFF
                dead.add(r)
    return c


# Executable functions whose kind-11 branch must keep seeing the real stage (stage 25 scales and frames itself).
EXE_KEEP = {0x800128CC: 'Clip_RootOffset', 0x80027B10: 'Actor_RequestClip', 0x80029088: 'Actor_BindData',
            0x80017A50: 'Camera_BuildView'}
EXE_CAMERA = (0x80013000, 0x80019D20)            # camera director / shot code (Exe_FrameUpdateA .. 80019D20)


def classify(code, r):
    """(group, reason). a = one-word pointer swap at the lw; b = other small patch; c = do not redirect."""
    f = int(r['func'], 16)
    if r['stage_calls'] or r['stage_data'] or r['jalr']:
        return 'c', 'kind-11 branch reaches the stage-11 overlay (call/data/jalr)'
    if code.name == 'EXE' and f in EXE_KEEP:
        return 'c', EXE_KEEP[f] + ' (CE stage 25 does its own scaling/framing)'
    if r['path_table']:
        return 'c', 'reads the stage camera-path table +0xA4'
    if code.name == 'EXE' and EXE_CAMERA[0] <= f < EXE_CAMERA[1]:
        return 'c', 'camera code'
    why = []
    other = [u for u in r['ptr_uses'] if not u.endswith('(pointer in an argument register)') and
             not ((' lh ' in f' {u.split(" ", 1)[1]}' or
                                               ' lhu ' in f' {u.split(" ", 1)[1]}') and ', 4($' in u)]
    if other:
        why.append('pointer used for other fields: ' + '; '.join(other[:3]))
    if r['kind_uses']:
        why.append('kind byte used again (other value tests / index)')
    if r['how'].endswith('?'):
        why.append('11 held in a register set elsewhere (unresolved)')
    if why:
        alt = ' ; one-word lbu->CE kind byte possible' if r['hi8009_live_at_read'] else ''
        return 'b', ', '.join(why) + alt
    if r['ptr_uses']:
        return 'a', 'pointer also reads +4 (stage scale s16): the view object must mirror it'
    return 'a', 'pointer only feeds this byte-0 read'


def side_reads(code):
    out = []
    for i, w in enumerate(code.words):
        if w & 0xFFFF == 0xA08C and (w >> 26) in (32, 36, 40):
            rs = (w >> 21) & 31
            for k in range(1, 80):
                if i - k < 0:
                    break
                p = code.words[i - k]
                if p >> 26 == 15 and (p >> 16) & 31 == rs and p & 0xFFFF == 0x801F:
                    out.append(code.base + 4 * i)
                    break
    return out


def side_index_uses(code, sides):
    """Side reads whose value (or value ^ 1) is shifted into an index within 8 instructions: actor[side] etc.
    With g_Stage11Side = -1 these index outside the table."""
    out = []
    for pc in sides:
        w = code.w(pc)
        regs = {(w >> 16) & 31}
        for k in range(1, 9):
            q = pc + 4 * k
            if not code.has(q):
                break
            x = code.w(q)
            op, rs, rt, rd, fn = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31, x & 63
            before = set(regs)
            regs -= defs_uses(x)[0]
            if op == 14 and rs in before and (x & 0xFFFF) == 1:
                regs.add(rt)
            elif op == 0 and fn == 0 and rt in before and ((x >> 6) & 31) in (1, 2, 3):
                out.append(f'{pc:08X} ({q:08X} {text(x, q)})')
                break
            elif op == 0 and fn == 0 and rt in before and ((x >> 6) & 31) == 24:
                regs.add(rd)                       # sign-extension pair sll 24 / sra 24
            elif op == 0 and fn == 3 and rt in before:
                regs.add(rd)
                if ((x >> 6) & 31) in (21, 22, 23):  # sra 0x15: (byte << 24) >> 21 = byte * 8
                    out.append(f'{pc:08X} ({q:08X} {text(x, q)})')
                    break
    return out


def side_arms(code, pc, n=16):
    """The two arms of the first branch that tests the side value read at pc: (branch pc, how, arm texts)."""
    w = code.w(pc)
    regs = {(w >> 16) & 31}
    q = pc
    for k in range(1, 14):
        q = pc + 4 * k
        if not code.has(q):
            return None
        x = code.w(q)
        op, rs, rt = x >> 26, (x >> 21) & 31, (x >> 16) & 31
        d, u, kind = defs_uses(x)
        if kind == 'branch' and u & regs:
            tgt, fall = btarget(q, x), q + 8
            def arm(a):
                out = []
                for i in range(n):
                    if not code.has(a + 4 * i):
                        break
                    y = code.w(a + 4 * i)
                    out.append(f'{a + 4 * i:08X} {text(y, a + 4 * i)}')
                    if y >> 26 in (2, 3) or (y >> 26 == 0 and (y & 63) == 8):
                        out.append(f'{a + 4 * i + 4:08X} {text(code.w(a + 4 * i + 4), a + 4 * i + 4)}')
                        break
                return out
            delay = f'{q + 4:08X} {text(code.w(q + 4), q + 4)}'
            return {'branch': f'{q:08X} {text(x, q)}', 'delay': delay, 'taken': arm(tgt), 'fall': arm(fall)}
        if op == 14 and rs in regs:
            regs.add(rt)
        elif op == 0 and (x & 63) in (0, 3) and rt in regs:
            regs.add((x >> 11) & 31)
        else:
            regs -= d
    return None


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def load_codes():
    exe = EXE.read_bytes()
    base = struct.unpack_from('<I', exe, 0x18)[0]
    codes = [Code('EXE', base, exe[0x800:])]
    d = BIN.read_bytes()
    n = struct.unpack_from('<I', d, 4)[0]
    ents = [struct.unpack_from('<2I', d, 8 + i * 8) for i in range(n)]

    def dbi(row):
        o, s = ents[row]
        b = d[o:o + s]
        if b[:4] == b'DBI_':
            return b
        return next(c for c in kids(b) if c[:4] == b'DBI_')

    g = dbi(GAME_FLOW[0])
    codes.append(Code('row4 Game Flow', GAME_FLOW[1], g[12:12 + struct.unpack_from('<I', g, 4)[0]]))
    identical = []
    for row in range(87, 123):
        b = dbi(row)
        size = struct.unpack_from('<I', b, 4)[0]
        body = b[12:12 + size]
        w0 = struct.unpack_from('<I', body, 0)[0]
        side = 0 if w0 < 28 else 1
        cid = w0 - (9 if side == 0 else 28)
        name = NAMES[cid] if 0 <= cid < len(NAMES) else f'id{cid}'
        codes.append(Code(f'row{row} {name} P{side + 1}', DANCER_BASES[side], body))
        identical.append((row, row + 72, dbi(row + 72) == b))
    return codes, identical


def names():
    out = {}
    for f in glob.glob(str(ROOT / 'decomp/*/annotations.json')):
        try:
            j = json.load(open(f, encoding='utf-8'))
        except Exception:
            continue

        def walk(o):
            if isinstance(o, dict):
                a, nm = o.get('address'), o.get('name')
                if isinstance(a, str) and isinstance(nm, str):
                    try:
                        out.setdefault(int(a, 16), nm)
                    except ValueError:
                        pass
                for v in o.values():
                    walk(v)
            elif isinstance(o, list):
                for v in o:
                    walk(v)
        walk(j)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json')
    ap.add_argument('--arms', help='code name prefix (e.g. "row93 "): print both arms of every side compare')
    args = ap.parse_args()
    codes, identical = load_codes()
    if args.arms:
        for c in codes:
            if not c.name.startswith(args.arms):
                continue
            for pc in side_reads(c):
                a = side_arms(c, pc)
                print(f'== {c.name} side read {pc:08X} (fn {c.func(pc) or 0:08X})')
                if a:
                    print('  ', a['branch'], '| delay', a['delay'])
                    print('   taken:', ' / '.join(x.split(' ', 1)[1] for x in a['taken']))
                    print('   fall: ', ' / '.join(x.split(' ', 1)[1] for x in a['fall']))
        return 0
    nm = names()
    results = []
    for c in codes:
        sides = side_reads(c)
        res = scan(c, sides)
        covered = {x for r in res for x in r['side']}
        for r in res:
            f = int(r['func'], 16)
            r['func_name'] = nm.get(f, '') if c.name == 'EXE' else ''
            r['group'], r['reason'] = classify(c, r)
        by_load = {}
        for r in res:
            for x in r['spl']:
                by_load.setdefault(x, set()).add(r['group'])
        for r in res:                              # a pointer swap at a shared lw also reaches the other tests
            if r['group'] == 'a' and any('c' in by_load[x] for x in r['spl']):
                r['group'] = 'b'
                r['reason'] = ('its pointer load also feeds a group-c test (swap the kind read instead)'
                               + (' ; one-word lbu->CE kind byte possible' if r['hi8009_live_at_read'] else ''))
        results.append({'code': c.name, 'side_reads': [f'{x:08X}' for x in sides],
                        'side_index_uses': side_index_uses(c, sides),
                        'side_reads_without_kind_test_in_func': [f'{x:08X}' for x in sides
                                                                 if f'{x:08X}' not in covered],
                        'tests': res})
    print('costume-2 rows identical to costume-1:', all(x[2] for x in identical))
    for blk in results:
        if not blk['tests'] and not blk['side_reads']:
            continue
        print(f"\n== {blk['code']}: {len(blk['tests'])} kind-11 tests, {len(blk['side_reads'])} side reads"
              + (f", side reads with no kind test in their function: {blk['side_reads_without_kind_test_in_func']}"
                 if blk['side_reads_without_kind_test_in_func'] else ''))
        if blk['side_index_uses']:
            print(f"  side used as an index: {'; '.join(blk['side_index_uses'])}")
        for r in blk['tests']:
            flags = []
            if r['ptr_uses']:
                flags.append('PTR-LIVE')
            if r['kind_uses']:
                flags.append('KIND-USED')
            if r['stage_calls'] or r['stage_data']:
                flags.append('STAGE11-OVERLAY')
            if r['path_table']:
                flags.append('PATH-TABLE')
            if r['jalr']:
                flags.append('JALR')
            print(f"  [{r['group']}] {r['cmp']} fn {r['func']} {r.get('func_name', '')} ptr {r['ptr_reg']}<-lw @{','.join(r['spl'])}"
                  f" base {r['base_reg']} hi8009@read={r['hi8009_live_at_read']} eq->{r['how']} {' '.join(flags)}")
            print(f"      group {r['group']}: {r['reason']}")
            for k in ('kind_reads', 'ptr_uses', 'kind_uses', 'side', 'stage_calls', 'stage_data', 'path_table',
                      'magic', 'shifts', 'calls'):
                if r[k]:
                    print(f'      {k}: {"; ".join(r[k][:8])}{" ..." if len(r[k]) > 8 else ""}')
    if args.json:
        Path(args.json).write_text(json.dumps(results, indent=1))


if __name__ == '__main__':
    sys.exit(main())
