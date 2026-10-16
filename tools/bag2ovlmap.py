"""bag2ovlmap.py: recover each character's animation slot -> track list from its code overlay.

At set-up the game fills char+0x7CC (30 bytes, one per matrix slot) with 0xFF, then a function inside the
character overlay writes slot -> track numbers (e.g. 0x801CF1E8 in entry 87). Some characters choose between
two lists on the byte at char+6 (a variant flag set by the caller of 0x80030704).
This finds that function (the one doing `sb $zero, 0x7CC(rX)`) and runs it in a tiny MIPS emulator
(constants, char-relative pointers, sb, branches with delay slots) for variant 0 and 1.
Slots are matrix slots: nodes of the model's first two roots, in load order (0x80022578).
"""
import struct


def _emulate(W, start, variant):
    regs = {0: ('c', 0), 4: ('b', 0)}            # ('c', const) or ('b', offset from char pointer)
    mem = {}
    pc = start; steps = 0; pending = None

    def val(r): return regs.get(r)

    while steps < 4000:
        steps += 1
        w = W[pc]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31
        imm = w & 0xFFFF; simm = imm - 0x10000 if imm & 0x8000 else imm
        nxt = pc + 1; target = None
        if w == 0x03E00008:                      # jr ra
            target = 'ret'
        elif op == 0 and (w & 0x3F) == 0x25 and rt == 0 and rs in regs:      # move rd, rs (or rd, rs, zero)
            regs[rd] = regs[rs]
        elif op == 0 and (w & 0x3F) == 0x21 and rt == 0 and rs in regs:      # addu rd, rs, zero
            regs[rd] = regs[rs]
        elif op == 9:                             # addiu
            v = val(rs)
            if v: regs[rt] = (v[0], v[1] + simm if v[0] == 'b' else (v[1] + simm) & 0xFFFFFFFF)
            else: regs.pop(rt, None)
        elif op == 13:                            # ori
            v = val(rs)
            if v and v[0] == 'c': regs[rt] = ('c', v[1] | imm)
            else: regs.pop(rt, None)
        elif op == 0x24:                          # lbu
            v = val(rs)
            regs[rt] = ('c', variant) if (v and v[0] == 'b' and v[1] + simm == 6) else None
            if regs[rt] is None: regs.pop(rt)
        elif op == 0x28:                          # sb
            v, d = val(rs), val(rt)
            if v and v[0] == 'b' and d and d[0] == 'c': mem[v[1] + simm] = d[1] & 0xFF
        elif op in (4, 5):                        # beq / bne
            a, b = val(rs), val(rt)
            if a and b and a[0] == b[0] == 'c':
                if (a[1] == b[1]) == (op == 4): target = pc + 1 + simm
            else:
                return None                       # unknown condition: give up
        elif op == 2:                             # j
            target = (w & 0x3FFFFFF) - start_off_word
        elif op == 0x2B or op == 0x23 or op == 3:  # sw/lw/jal: ignore (stack saves, calls)
            if op == 0x23: regs.pop(rt, None)
        if pending is not None:                   # we were in a delay slot
            if pending == 'ret': break
            pc = pending; pending = None; continue
        if target is not None:
            pending = target
        pc = nxt
    return mem


start_off_word = 0


def find_maps(body, base_addr):
    """-> {variant: [30 slot -> track bytes]}, or None if no writer is found."""
    global start_off_word
    W = struct.unpack_from('<%dI' % (len(body) // 4), body)
    start_off_word = (base_addr & 0x0FFFFFFF) >> 2
    hits = [i for i, w in enumerate(W) if (w >> 26) == 0x28 and ((w >> 16) & 31) == 0 and (w & 0xFFFF) == 0x7CC]
    if not hits: return None
    i = hits[0]
    while i > 0 and W[i - 2] != 0x03E00008: i -= 1    # function starts after previous jr ra + delay slot
    out = {}
    for v in (0, 1):
        mem = _emulate(W, i, v)
        if mem is None: return None
        out[v] = [mem.get(0x7CC + k, 0xFF) for k in range(30)]
    return out
