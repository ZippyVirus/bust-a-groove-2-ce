import struct, sys
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
def dec(b, base):
    out = []
    for k in range(len(b)//4):
        i = list(md.disasm(b[k*4:k*4+4], base+k*4))
        out.append((base+k*4, i[0].mnemonic, i[0].op_str) if i else (base+k*4, '.word', ''))
    return out
UB, JB = 0x801CC510, 0x801CC090
def analyse(name, b, base):
    I = dec(b, base); words = struct.unpack(f'<{len(b)//4}I', b[:len(b)&~3])
    # function starts: frame setups; report callers (jal/j) and pointer refs
    fs = [a for a, m, o in I if m == 'addiu' and o.startswith('$sp, $sp, -')]
    out = {}
    for f in fs:
        callers = [a for a, m, o in I if m in ('jal', 'j') and o and int(o, 16) == f]
        ptr = [base+k*4 for k, w in enumerate(words) if w == f]
        lo = [(a, m, o) for a, m, o in I if m == 'addiu' and o.endswith(hex(f & 0xFFFF))]
        out[f] = (callers, ptr, lo)
    return I, fs, out
UI, Ufs, Ucalls = analyse('US', H.children(H.entry(us, H.table(us), 95))[1][12:], UB)
JI, Jfs, Jcalls = analyse('JP', H.children(H.entry(jp, H.table(jp), 61))[1][12:], JB)
print('US uncalled:', [(hex(f), (Ufs[n+1]-f)//4 if n+1 < len(Ufs) else '?') for n, f in enumerate(Ufs) if not Ucalls[f][0] and not Ucalls[f][1] and not Ucalls[f][2]])
print('JP uncalled:', [(hex(f), (Jfs[n+1]-f)//4 if n+1 < len(Jfs) else '?') for n, f in enumerate(Jfs) if not Jcalls[f][0] and not Jcalls[f][1] and not Jcalls[f][2]])
for lab, f in (('US 801CCD70', 0x801CCD70), ('US 801CCE30', 0x801CCE30), ('US 801CD440', 0x801CD440)):
    print(lab, 'callers', [hex(a) for a in Ucalls.get(f, ([],))[0]], 'ptrs', Ucalls.get(f, ([], []))[1:])
for lab, f in (('JP 801CC95C', 0x801CC95C), ('JP 801CCA1C', 0x801CCA1C), ('JP 801CCFF8', 0x801CCFF8)):
    print(lab, 'callers', [hex(a) for a in Jcalls.get(f, ([],))[0]])
