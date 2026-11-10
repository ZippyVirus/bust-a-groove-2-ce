"""Compare Hiro's character overlays between retail USA and JPN (read-only, extracted/)."""
import difflib, struct, sys
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
EX = Path(H.ROOT)/'extracted'
us, jp = (EX/'USA/BUST2.BIN').read_bytes(), (EX/'JPN/BUST2.BIN').read_bytes()
ut, jt = H.table(us), H.table(jp)
def show(words, base, a, b):
    code = struct.pack(f'<{b-a}I', *words[a:b])
    return [f'    {i.address:08X} {i.mnemonic} {i.op_str}' for i in md.disasm(code, base+a*4)]
for name, ue, je in (('main P1', 95, 61), ('main P2', 96, 62), ('alt P1', 167, 133), ('alt P2', 168, 134)):
    uk, jk = H.children(H.entry(us, ut, ue)), H.children(H.entry(jp, jt, je))
    print('==', name, [(k[:4].hex(), len(k)) for k in uk], '|', [(k[:4].hex(), len(k)) for k in jk])
    for i, (a, b) in enumerate(zip(uk, jk)):
        if a[:4] != b'DBI_':
            continue
        print(' child', i, 'hdr', a[4:12].hex(), b[4:12].hex())
        ua, ja = a[12:], b[12:]
        uw = list(struct.unpack(f'<{len(ua)//4}I', ua[:len(ua)&~3])); jw = list(struct.unpack(f'<{len(ja)//4}I', ja[:len(ja)&~3]))
        # compare with immediates of branches/jumps kept: opcode-level first
        sm = difflib.SequenceMatcher(None, uw, jw, autojunk=False)
        base = 0x80184000 if False else 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag != 'equal':
                print('  ', tag, f'us +{i1*4:#x}..{i2*4:#x} jp +{j1*4:#x}..{j2*4:#x}')
                if i2-i1 < 40 and j2-j1 < 40:
                    print('\n'.join(['   US:']+show(uw, 0, i1, i2)+['   JP:']+show(jw, 0, j1, j2)))
