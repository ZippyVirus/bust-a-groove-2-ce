"""Register and stack-slot liveness for Match_UpdateFrame (Game Flow), from an objdump listing.

Usage: python liveness.py <gf.dis> <entry> <exit_targets...>
Prints what is live into D6 (read before written from the entry, until the exits)
and what is live out of D6 (read before written after the exits, until the function returns).
"""
import re, sys
FUNC = (0x8009A058, 0x8009D594)
REGS = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra'.split()
BR = {'beq','bne','beqz','bnez','blez','bgtz','bltz','bgez','b','bltzal','bgezal'}

def load(path):
    ins = {}
    for line in open(path):
        m = re.match(r'([0-9a-f]{8}):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)', line)
        if m:
            a = int(m[1], 16)
            if FUNC[0] <= a < FUNC[1]:
                ins[a] = (m[3], [x.strip() for x in m[4].split(',')] if m[4] else [])
    return ins

def regs_in(s):
    return [r for r in re.findall(r'\b([a-z][a-z0-9]+)\b', s) if r in REGS]

def uses_defs(op, args):
    """(reads, writes) as sets of registers and 'sp+N' slots."""
    r, w = set(), set()
    if op in ('nop',):
        return r, w
    if op.startswith(('s',)) and op in ('sb','sh','sw','swl','swr'):
        r |= set(regs_in(args[0])); m = re.match(r'(-?\d+)\((\w+)\)', args[1]); r.add(m[2])
        if m[2] == 'sp':
            w.add('sp+%d' % int(m[1]))
        return r, w
    if op in ('lb','lbu','lh','lhu','lw','lwl','lwr'):
        m = re.match(r'(-?\d+)\((\w+)\)', args[1]); r.add(m[2]); w.add(args[0])
        if m[2] == 'sp':
            r.add('sp+%d' % int(m[1]))
        return r, w
    if op in BR or op in ('jr',):
        for a in args:
            if not a.startswith('0x'):
                r |= set(regs_in(a))
        return r, w
    if op in ('j',):
        return r, w
    if op in ('jal', 'jalr'):
        # o32 call: reads a0-a3, sp; clobbers caller-saved
        r |= {'a0','a1','a2','a3','sp'} | set(regs_in(' '.join(args)))
        w |= {'v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9','at','ra'}
        return r, w
    if op in ('mult','multu','div','divu'):
        return set(regs_in(' '.join(args))), {'hi','lo'}
    if op in ('mflo','mfhi'):
        return {op[2:]}, {args[0]}
    if op in ('break','syscall','teq','tne'):
        return set(regs_in(' '.join(args))), set()
    if args:
        return set(regs_in(' '.join(args[1:]))), {args[0]}
    return r, w

def succ(ins, a):
    op, args = ins[a]
    nxt = a + 8  # after delay slot
    if op == 'j':
        return [int(args[0], 16)]
    if op == 'jr':
        return []
    if op in BR:
        t = int(args[-1], 16)
        return [t] if op == 'b' else [t, nxt]
    return [a + 4]

def live_read(ins, start, stop, limit=None):
    """Set of registers/slots read before written on some path from start; stops at `stop` addresses."""
    seen = {}; out = set(); first = {}
    work = [(start, frozenset())]
    while work:
        a, written = work.pop()
        if a in stop or a not in ins or (limit and not (limit[0] <= a < limit[1])):
            continue
        if a in seen and seen[a] <= written:
            continue
        seen[a] = written if a not in seen else (seen[a] & written)
        written = seen[a]
        op, args = ins[a]
        r, w = uses_defs(op, args)
        if op in BR or op in ('j', 'jal', 'jr', 'jalr'):
            # delay slot executes first for our purposes (reads of branch happen before slot writes)
            dop, dargs = ins.get(a + 4, ('nop', []))
            dr, dw = uses_defs(dop, dargs)
            for x in (r | dr) - written - {'zero'}:
                out.add(x); first.setdefault(x, a)
            written = written | dw | w
            if op in ('jal', 'jalr'):
                nexts = [a + 8]
            else:
                nexts = succ(ins, a)
        else:
            for x in r - written - {'zero'}:
                out.add(x); first.setdefault(x, a)
            written = written | w
            nexts = [a + 4]
        for n in nexts:
            work.append((n, frozenset(written)))
    return out, first

if __name__ == '__main__':
    ins = load(sys.argv[1])
    entry = int(sys.argv[2], 16); exits = {int(x, 16) for x in sys.argv[3:]}
    live_in, f1 = live_read(ins, entry, exits)
    print('LIVE INTO D6:', sorted(live_in, key=str))
    for x in sorted(live_in, key=str): print('   %-8s first read %08X' % (x, f1[x]))
    allout = set(); fo = {}
    for e in exits:
        lo, f2 = live_read(ins, e, set())
        allout |= lo; [fo.setdefault(k, v) for k, v in f2.items()]
    print('LIVE AFTER D6:', sorted(allout, key=str))
    for x in sorted(allout, key=str): print('   %-8s first read %08X' % (x, fo[x]))
