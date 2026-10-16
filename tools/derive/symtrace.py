"""Symbolically trace one BAG2 primitive renderer (straight-line loop body) and the packet builder
section for the same list, to recover: packet slot -> (vertex index field | uv record bytes | color source)."""
import re, sys
exec(open('strides.py').read().split('import sys')[0])   # builds R: (k,p,c,f,st,gp,body)

def parse(l):
    m = re.match(r'([0-9a-f]{8}):\s+(\S+)\s*(.*)', l)
    if not m: return None
    a, op, args = m.groups()
    return int(a, 16), op, [x.strip() for x in args.split(',')] if args else []

def mem(s):
    m = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((\$\w+)\)', s)
    return int(m.group(1), 16 if 'x' in m.group(1) else 10), m.group(2)

def trace_renderer(body):
    reg = {'$6': ('REC', 0), '$5': ('PKT', 0), '$7': ('SXYBUF',), '$9': ('COLBUF',), '$8': ('ZBUF',), '$10': ('OT',)}
    cop = {}
    out = {}
    recoff = 0
    started = False
    for l in body:
        p = parse(l)
        if not p: continue
        a, op, ar = p
        if op == 'lw' and ar[1].endswith('($6)'):
            o, _ = mem(ar[1]); reg[ar[0]] = ('W', o + recoff); started = True; continue
        if op == 'addiu' and ar[0] == '$6' and ar[1] == '$6':
            recoff += int(ar[2], 16); continue   # later -off loads are relative to the advanced pointer
        if op == 'srl' and ar[1] in reg and reg[ar[1]][0] == 'W':
            reg[ar[0]] = ('WS', reg[ar[1]][1], int(ar[2], 16)); continue
        if op == 'sll' and ar[1] in reg and reg[ar[1]][0] in ('W', 'WS'):
            src = reg[ar[1]]; sh = src[2] if src[0] == 'WS' else 0
            reg[ar[0]] = ('WS', src[1], sh - int(ar[2], 16)); continue
        if op in ('andi', 'and') and ar[1] in reg and reg[ar[1]][0] == 'WS':
            src = reg[ar[1]]
            if op == 'andi': mask = int(ar[2], 16)
            else: mask = 0x3fffc
            # field = (word >> shift) & mask, mask aligned to *4 -> index bits
            sh = src[2]  # positive: right shift; negative: left shift
            lo = (mask & -mask).bit_length() - 1      # = 2 (index*4)
            width = mask.bit_length() - lo
            bit = sh + lo
            reg[ar[0]] = ('FIELD', src[1], bit, width); continue
        if op == 'addu':
            x, y = reg.get(ar[1]), reg.get(ar[2])
            for f, b in ((x, y), (y, x)):
                if f and b and f[0] == 'FIELD' and b[0] in ('SXYBUF', 'COLBUF', 'ZBUF'):
                    reg[ar[0]] = ('ADDR', b[0], f[1:]); break
            else:
                reg[ar[0]] = ('?',)
            continue
        if op == 'lwc2' and ar[1].endswith(')'):
            o, r = mem(ar[1]); s = reg.get(r)
            if s and s[0] == 'ADDR': cop[ar[0]] = (s[1], s[2])
            continue
        if op == 'lw' and ar[1].endswith('($sp)'): continue
        if op == 'lw' and ar[1].endswith(')'):
            o, r = mem(ar[1]); s = reg.get(r)
            reg[ar[0]] = ('VAL', s[1], s[2]) if s and s[0] == 'ADDR' else ('?',); continue
        if op == 'swc2':
            o, r = mem(ar[1])
            if r == '$5':
                src = cop.get(ar[0], ('cop2', ar[0]))
                out[o] = ('XY',) + tuple(src) if ar[0] in ('$12', '$13', '$14') else ('COP2', ar[0])
            continue
        if op in ('sw', 'swl') and ar[1].endswith('($5)'):
            o, _ = mem(ar[1]); s = reg.get(ar[0], ('?',))
            if op == 'swl': o -= 2   # swl at +6 writes bytes 4..6 (rgb)
            out[o] = s if s[0] == 'VAL' else ('?', ar[0], s)
            continue
        if op == 'sll' and ar[1] in reg and reg[ar[1]][0] == 'VAL':
            reg[ar[0]] = reg[ar[1]]; continue
        if op == 'mtc2' or op == 'move':
            if op == 'move' and ar[1] in reg: reg[ar[0]] = reg[ar[1]]
            continue
    return out

if __name__ == '__main__':
    for k, p, c, f, st, gp, body in R:
        if sys.argv[1:] and str(k) not in sys.argv[1:]: continue
        o = trace_renderer(body)
        print(f'k={k:2d} rec={int(st[0],16):2d} pkt={int(gp[0],16):#x}')
        for off in sorted(o): print(f'    pkt+{off:#04x} <- {o[off]}')

def trace_builder():
    body = open('builder.s').read().splitlines()
    segs = []; cur = None
    for l in body:
        m = re.search(r'lh\s+\$2, (0x[0-9a-f]+)\(\$21\)', l)
        if m:
            c = int(m.group(1), 16)
            if cur is None or cur[0] != c:
                cur = [c, []]; segs.append(cur)
        if cur: cur[1].append(l)
    res = {}
    for c, ls in segs:
        k = (c - 0xac) // 2
        if k in res: continue
        base = {'$18': 0}; reg = {}; out = {}; calls = []; listreg = set(); rec = set()
        for l in ls:
            p = parse(l)
            if not p: continue
            a, op, ar = p
            if op == 'jal':
                calls.append((ar[0], base.get('$4')))
            if op == 'lw' and ar[1].endswith('($21)') and 0x14 <= mem(ar[1])[0] <= 0x90:
                listreg.add(ar[0]); continue
            if op == 'addu' and len(ar) == 3 and (ar[1] in listreg or ar[2] in listreg):
                rec.add(ar[0]); continue
            if op == 'addiu' and len(ar) == 3 and ar[1] in base:
                base[ar[0]] = base[ar[1]] + int(ar[2], 16); continue
            if op == 'move' and len(ar) == 2:
                if ar[1] in base: base[ar[0]] = base[ar[1]]
                elif ar[1] in rec: rec.add(ar[0])
                elif ar[1] in reg: reg[ar[0]] = reg[ar[1]]
                continue
            if op in ('lbu', 'lwr') and ar[1].endswith(')') and mem(ar[1])[1] in rec:
                reg[ar[0]] = ('REC', mem(ar[1])[0], op); continue
            if op == 'lwl': continue
            if op in ('lbu', 'lhu') and ar[1].endswith(')'):
                reg[ar[0]] = ('SLOT', mem(ar[1])[0]); continue
            if op == 'addu' and len(ar) == 3:
                x, y = reg.get(ar[1]), reg.get(ar[2])
                r = x if (x and x[0] == 'REC') else y if (y and y[0] == 'REC') else (x or y)
                if r: reg[ar[0]] = r
                continue
            if op in ('sb', 'sh', 'swr'):
                o, r = mem(ar[1])
                if r in base and ar[0] in reg:
                    out[base[r] + o] = (op,) + reg[ar[0]]
        res[k] = (out, calls)
    return res
