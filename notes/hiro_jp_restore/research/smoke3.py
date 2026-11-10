import struct, sys, re
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
U = H.children(H.entry(us, H.table(us), 95))[1][12:]; J = H.children(H.entry(jp, H.table(jp), 61))[1][12:]
UB, JB = 0x801CC510, 0x801CC090
def dec(b, base):
    out = []
    for k in range(len(b)//4):
        i = list(md.disasm(b[k*4:k*4+4], base+k*4))
        out.append((base+k*4, i[0].mnemonic, i[0].op_str) if i else (base+k*4, '.word', b[k*4:k*4+4].hex()))
    return out
UI, JI = dec(U, UB), dec(J, JB)
def show(I, base, s, n):
    for a, m, o in I[(s-base)//4:(s-base)//4+n]: print(f'  {a:08X} {m} {o}')
print('=== JP extended routine'); show(JI, JB, JB+0x52C, 46)
print('=== callers'); 
for name, I, t in (('JP', JI, JB+0x52C), ('US', UI, UB+0x52C)):
    print(name, f'{t:08X}', [f'{a:08X}' for a, m, o in I if m in ('jal', 'j') and int(o, 16) == t & 0xFFFFFFF | (0x80000000 if int(o,16)>>28==8 else 0)][:10], [f'{a:08X}' for a, m, o in I if m == '.word' and int(o[6:8]+o[4:6]+o[2:4]+o[:2], 16) == t][:10])
print('=== writers of the state byte (struct + 0xE)')
for name, I, hi in (('JP', JI, '0x11c8'), ('US', UI, '0x1638')):
    for n, (a, m, o) in enumerate(I):
        if m in ('sb', 'lbu', 'lb') and re.search(r', 0xe\(', o):
            ctx = I[max(0, n-14):n+3]
            if any(hi in x[2] for x in ctx):
                print(name, f'{a:08X}', m, o, '| value src', [x[1:] for x in ctx if x[1] in ('addiu', 'lbu', 'move') and o.split(',')[0] in x[2]][-1:] )
print('=== JP 801CCA1C head'); show(JI, JB, 0x801CCA1C, 40)
print('=== JP 801CCFF8'); show(JI, JB, 0x801CCFF8, 59)
