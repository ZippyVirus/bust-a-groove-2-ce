"""Align Hiro's USA and JPN P1 overlays by instruction shape (registers/addresses ignored); print real differences."""
import difflib, struct, sys
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
BASE = 0x801CA810   # P1 overlay base (CE registry 2149369104)
def dis(blob):
    w = len(blob)//4; out = []
    for k in range(w):
        i = list(md.disasm(blob[k*4:k*4+4], BASE+k*4))
        out.append((i[0].mnemonic, i[0].op_str) if i else ('.word', blob[k*4:k*4+4].hex()))
    return out
ue, je = int(sys.argv[1]) if len(sys.argv) > 1 else 95, int(sys.argv[2]) if len(sys.argv) > 2 else 61
a = H.children(H.entry(us, H.table(us), ue))[1][12:]; b = H.children(H.entry(jp, H.table(jp), je))[1][12:]
A, B = dis(a), dis(b)
sm = difflib.SequenceMatcher(None, [x[0] for x in A], [x[0] for x in B], autojunk=False)
print(len(A), len(B), 'ratio', round(sm.ratio(), 4))
calls = {}
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == 'equal':
        for k in range(i2-i1):
            if A[i1+k][0] == 'jal' and A[i1+k][1] != B[j1+k][1]:
                calls.setdefault(A[i1+k][1], set()).add(B[j1+k][1])
        continue
    print(f'{tag} US {BASE+i1*4:08X}+{i2-i1} JP {BASE+j1*4:08X}+{j2-j1}')
    ctx = 3
    for k in range(max(0, i1-ctx), min(len(A), i2+ctx)): print('   U', f'{BASE+k*4:08X}', *A[k])
    for k in range(max(0, j1-ctx), min(len(B), j2+ctx)): print('   J', f'{BASE+k*4:08X}', *B[k])
print('call map (US -> JP):', {k: sorted(v) for k, v in sorted(calls.items())})
