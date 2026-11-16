import sys, struct, re
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
BASE = 0x801CA810
U = H.children(H.entry(us, H.table(us), 95))[1][12:]; J = H.children(H.entry(jp, H.table(jp), 61))[1][12:]
def ins(blob):
    return [(BASE+k*4, *(lambda i:(i[0].mnemonic,i[0].op_str) if i else ('.word',blob[k*4:k*4+4].hex()))(list(md.disasm(blob[k*4:k*4+4],BASE+k*4)))) for k in range(len(blob)//4)]
UI, JI = ins(U), ins(J)
def refs(I, hi, lo):
    return [(a,m,o) for a,m,o in I if re.search(rf'(?<![0-9a-fx]){lo}\(', o)]
for name, I, lo in (('JP 11d6', JI, '0x11d6'), ('JP 11d8', JI, '0x11d8'), ('US 1646', UI, '0x1646'), ('US 1648', UI, '0x1648'), ('JP 11d5', JI,'0x11d5'), ('US 1645', UI,'0x1645')):
    print(name, refs(I, None, lo))
def dump(I, s, e):
    for a,m,o in I[(s-BASE)//4:(e-BASE)//4]: print(f'  {a:08X} {m} {o}')
print('JP A 801cc658'); dump(JI, 0x801cc658, 0x801cc6a0)
print('JP B 801cca1c'); dump(JI, 0x801cca1c, 0x801cca38)
print('JP C 801ccff8'); dump(JI, 0x801ccff8, 0x801cd040)
# calls per region for orientation
print('JP calls to 801cca1c/cc658/ccff8:', [(a,m,o) for a,m,o in JI if m in('jal','j') and any(t in o for t in('801cca1c','801cc658','801ccff8'))])
print('head JP', [hex(struct.unpack_from('<I',J,k*4)[0]) for k in range(1,23)])
print('head US', [hex(struct.unpack_from('<I',U,k*4)[0]) for k in range(1,23)])
