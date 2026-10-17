"""reloc.py: constant-propagation over MIPS code to find every lui/lo address pair (control-flow aware), and
re-target them through a remap function. Used to move BAG1 overlay code to BAG2 exe data addresses in place.

Model: a register holds either an unknown value or a constant (value, defs) where defs are the pcs of the lui
(and optional addiu/ori) that formed it. Transfer follows the CFG with delay slots; calls (jal/jalr) keep only
s0-s7/fp/sp/gp; merges keep registers equal on both edges. Each function entry starts with nothing known.
"""
import struct

M32 = 0xFFFFFFFF
CALLEE_SAVED = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30}
LOADS = {32, 33, 34, 35, 36, 37, 38, 50}
STORES = {40, 41, 42, 43, 46, 58}


def s16(v): return v - 0x10000 if v & 0x8000 else v


def writes(w):
    """register written by instruction w (None if none / zero)."""
    op = w >> 26; rt = (w >> 16) & 31; rd = (w >> 11) & 31
    if op == 0:
        fn = w & 63
        if fn in (8, 24, 25, 26, 27, 17, 19, 12, 13): return None
        return rd or None
    if op == 3: return 31
    if op == 1: return 31 if (rt & 16) else None
    if op in (2, 4, 5, 6, 7) or op in STORES: return None
    if op == 18:
        rs = (w >> 21) & 31
        return rt if rs in (0, 2) and not (w & (1 << 25)) else None
    if op in LOADS and op != 50: return rt or None
    if op == 50: return None
    return rt or None


def branch_info(w, pc):
    """-> (kind, target): kind in None, 'b' (cond), 'j' (uncond), 'call', 'ret', 'jr'"""
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; si = s16(w & 0xFFFF)
    if op == 0 and (w & 63) == 8: return ('ret' if rs == 31 else 'jr', None)
    if op == 0 and (w & 63) == 9: return ('call', None)
    if op == 2: return ('j', ((pc + 4) & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    if op == 3: return ('call', ((pc + 4) & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    if op == 4 and rs == 0 and rt == 0: return ('j', (pc + 4 + 4 * si) & M32)
    if op in (4, 5, 6, 7): return ('b', (pc + 4 + 4 * si) & M32)
    if op == 1: return ('call' if rt & 16 else 'b', (pc + 4 + 4 * si) & M32)
    return (None, None)


def step(state, w, pc, uses):
    """apply one instruction to state (dict reg -> (value, defs)); record address uses."""
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; imm = w & 0xFFFF
    st = dict(state)
    if op == 15:
        if rt: st[rt] = ((imm << 16) & M32, frozenset([pc]), None)
        return st
    if op in (9, 13) and rs in st and st[rs][2] is None:
        v, luis, _ = st[rs]
        nv = (v + s16(imm)) & M32 if op == 9 else (v | imm)
        uses.append(('pair', pc, luis, nv, op))
        if rt: st[rt] = (nv, luis, pc)
        return st
    if (op in LOADS or op in STORES) and rs in st:
        v, luis, lo = st[rs]
        uses.append(('mem' if lo is None else 'memoff', pc, luis if lo is None else (luis, lo), (v + s16(imm)) & M32, op))
    if op == 0 and (w & 63) in (33, 37) and (rt == 0 or rs == 0):    # move
        src = rs if rt == 0 else rt
        if rd:
            if src in st and src != 0: st[rd] = st[src]
            else: st.pop(rd, None)
        return st
    r = writes(w)
    if r is not None: st.pop(r, None)
    return st


def analyse(mem, entries, lo, hi):
    """mem: object with u32(addr); entries: function entry pcs; code range [lo, hi).
    Fixpoint of register states per pc (delay slots included), then the address uses from the final states.
    Returns (uses, reached pcs, states)."""
    states = {}
    work = [(e, {}) for e in entries]

    def merge(pc, st):
        if pc in states:
            old = states[pc]
            m = {}
            for k, v in old.items():
                o = st.get(k)
                if o is not None and o[0] == v[0] and o[2] == v[2]: m[k] = (v[0], v[1] | o[1], v[2])
            if m == old: return None
            states[pc] = m; return m
        states[pc] = dict(st); return states[pc]

    dummy = []
    while work:
        pc, st = work.pop()
        while lo <= pc < hi:
            st = merge(pc, st)
            if st is None: break
            w = mem.u32(pc)
            kind, tgt = branch_info(w, pc)
            if kind is None:
                st = step(st, w, pc, dummy); pc += 4; continue
            st_b = step(st, w, pc, dummy)
            sst = merge(pc + 4, st_b)
            if sst is None:
                sst = states[pc + 4]
            st_after = step(sst, mem.u32(pc + 4), pc + 4, dummy)
            if kind == 'call':
                if tgt is not None and lo <= tgt < hi: work.append((tgt, {}))
                st = {k: v for k, v in st_after.items() if k in CALLEE_SAVED}; pc += 8; continue
            if kind in ('ret', 'jr'): break
            if kind == 'j': pc = tgt; st = st_after; continue
            work.append((tgt, st_after)); pc += 8; st = st_after
    uses = []
    for pc in sorted(states):
        step(states[pc], mem.u32(pc), pc, uses)
    return uses, set(states), states
