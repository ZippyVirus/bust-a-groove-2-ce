"""Function-by-function fingerprint of Hiro's P1 overlays, USA vs JPN: calls, constants, fields (registers ignored)."""
import collections, struct, sys
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN); md.detail = False
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
BASE = 0x801CA810
def funcs(blob):
    """(start addr, list of (mnemonic, op_str))"""
    n = len(blob)//4; out = []; cur = None
    for k in range(n):
        i = list(md.disasm(blob[k*4:k*4+4], BASE+k*4))
        ins = (i[0].mnemonic, i[0].op_str) if i else None
        if ins and ins[0] == 'addiu' and ins[1].startswith('$sp, $sp, -'):
            cur = [BASE+k*4, []]; out.append(cur)
        if cur is not None and ins: cur[1].append(ins)
    return out
def finger(ins):
    calls = [i[1] for i in ins if i[0] == 'jal']
    imm = collections.Counter()
    for m, o in ins:
        p = o.replace('(', ',').replace(')', '').split(', ')
        if m in ('addiu', 'ori', 'slti', 'sltiu', 'andi', 'lui') and p[-1].lstrip('-').startswith(('0x', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9')):
            imm[(m, p[-1])] += 1
    return len(ins), calls, imm
ue, je = int(sys.argv[1]) if len(sys.argv) > 1 else 95, int(sys.argv[2]) if len(sys.argv) > 2 else 61
a = H.children(H.entry(us, H.table(us), ue))[1][12:]; b = H.children(H.entry(jp, H.table(jp), je))[1][12:]
A, B = funcs(a), funcs(b)
print('functions', len(A), len(B))
for n, (x, y) in enumerate(zip(A, B)):
    fa, fb = finger(x[1]), finger(y[1])
    d1 = fa[2]-fb[2]; d2 = fb[2]-fa[2]
    # ignore lui and large address-like immediates
    keep = lambda c: {k: v for k, v in c.items() if k[0] != 'lui' and abs(int(k[1], 0)) < 0x800}
    d1, d2 = keep(d1), keep(d2)
    if fa[0] != fb[0] or len(fa[1]) != len(fb[1]) or d1 or d2:
        print(f'#{n} US {x[0]:08X} n={fa[0]} calls={len(fa[1])} | JP {y[0]:08X} n={fb[0]} calls={len(fb[1])}')
        if d1 or d2: print('    only US', d1, '\n    only JP', d2)
