"""Hiro P1 overlay, USA vs JPN, with real load bases. Functions from jal targets; each JP function matched to its USA twin by shape."""
import difflib, struct, sys, re
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
U = H.children(H.entry(us, H.table(us), 95))[1]; J = H.children(H.entry(jp, H.table(jp), 61))[1]
UB = 0x801CC510
def decode(blob, base):
    out = []
    for k in range(len(blob)//4):
        i = list(md.disasm(blob[k*4:k*4+4], base+k*4))
        out.append((base+k*4, i[0].mnemonic, i[0].op_str) if i else (base+k*4, '.word', blob[k*4:k*4+4].hex()))
    return out
def starts(I, base, size):
    s = set()
    for a, m, o in I:
        if m == 'jal':
            t = int(o, 16)
            if base <= t < base+size: s.add(t)
        if m == 'addiu' and o.startswith('$sp, $sp, -'): s.add(a)
    return sorted(s)
Ub, Jb = U[12:], J[12:]
UI = decode(Ub, UB)
# JP base: the JP jal target of the first shared call site vs the USA one, refined to the value that makes jal targets land on frame setups
JIraw = decode(Jb, 0)
cands = {}
for base in range(UB-0x800, UB, 4):
    hits = 0
    for a, m, o in JIraw:
        if m == 'jal':
            t = int(o, 16) | 0x80000000
            if base <= t < base+len(Jb) and struct.unpack_from('<I', Jb, t-base)[0] >> 16 == 0x27BD and struct.unpack_from('<h', Jb, t-base)[0] < 0: hits += 1
    cands[base] = hits
JB = max(cands, key=cands.get)
print(f'JP base {JB:08X} jal-on-frame hits {cands[JB]}; total internal jal', sum(1 for a,m,o in JIraw if m=='jal'))
JI = decode(Jb, JB)
def bodies(I, base, size):
    st = starts(I, base, size); out = {}
    for n, s in enumerate(st):
        e = st[n+1] if n+1 < len(st) else base+size
        out[s] = I[(s-base)//4:(e-base)//4]
    return out
UF, JF = bodies(UI, UB, len(Ub)), bodies(JI, JB, len(Jb))
print('functions', len(UF), len(JF))
shape = lambda f: [x[1] for x in f]
twin = {}
used = set()
for ja, jf in JF.items():
    best = max(UF, key=lambda ua: difflib.SequenceMatcher(None, shape(jf), shape(UF[ua]), autojunk=False).quick_ratio() + (0 if ua not in used else -0.02))
    r = difflib.SequenceMatcher(None, shape(jf), shape(UF[best]), autojunk=False).ratio()
    twin[ja] = (best, r); used.add(best)
rows = sorted(JF)
for ja in rows:
    ua, r = twin[ja]
    flag = '' if r > .9 and abs(len(JF[ja])-len(UF[ua])) < 8 else '  <--'
    print(f'JP {ja:08X} n={len(JF[ja]):4d} -> US {ua:08X} n={len(UF[ua]):4d} r={r:.3f}{flag}')
print('US functions with no JP twin:', [f'{a:08X}/{len(UF[a])}' for a in UF if a not in used])
import json
json.dump({'jp_base':JB}, open(Path(__file__).parent/'bases.json','w'))
