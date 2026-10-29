"""Stage-object field scanner for Gas-O's stage body (after notes/pinky_port/research/objscan.py).
Linear scan from every load of the BAG1 stage-object pointer (lw 0x79D4 off lui 0x800A) and of the
character table (80069390): follows the registers holding the object / pointers loaded from it and
prints every access through them. Second part: every load/store with offset >= 0x100 (character
fields such as the colour matrix 0x4420 or position 0x36F4) and every node-stride multiply (sll 8)."""
import struct, re, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32+CS_MODE_LITTLE_ENDIAN); md.skipdata = True
B, CODE, END = 0x801E17B0, 0x801E1808, 0x801E5388
body = f.kids((f.BAG1/'STAGEE/ST_GAS.DFS').read_bytes())[0][12:]
ins = list(md.disasm(body[CODE-B:END-B], CODE))
assert len(ins) == (END-CODE)//4
for k, i in enumerate(ins):
    if i.mnemonic == 'lw' and ('0x79d4(' in i.op_str):
        r = i.op_str.split(',')[0]; tr = {r: 'obj'}
        print('==', hex(i.address), i.op_str)
        for j in ins[k+1:k+80]:
            ops = [o.strip() for o in j.op_str.split(',')]
            m = re.match(r'(-?0x[0-9a-f]+|\d+)?\((\$\w+)\)', ops[-1]) if ops else None
            if m and m.group(2) in tr:
                print('  ', hex(j.address), j.mnemonic, j.op_str, '<-', tr[m.group(2)])
                if j.mnemonic == 'lw': tr[ops[0]] = tr[m.group(2)]+'+'+(m.group(1) or '0')
                elif ops[0] in tr and not j.mnemonic.startswith('s'): del tr[ops[0]]
                continue
            if j.mnemonic in ('addu', 'addiu', 'move', 'or') and any(o in tr for o in ops[1:]):
                src = [o for o in ops[1:] if o in tr][0]; tr[ops[0]] = tr[src]+'~'
                print('  ', hex(j.address), j.mnemonic, j.op_str, '<-', tr[src]); continue
            if ops and ops[0] in tr and not j.mnemonic.startswith(('s', 'b')) and j.mnemonic not in ('jal', 'j', 'jr', 'nop', 'mult', 'multu'):
                del tr[ops[0]]
            if j.mnemonic == 'jr': break
print('\n== large offsets / node stride')
for i in ins:
    m = re.search(r'(-?0x[0-9a-f]+)\((\$\w+)\)', i.op_str)
    if m and i.mnemonic[0] in 'ls' and 0x100 <= int(m.group(1), 16) < 0x5000 and m.group(2) not in ('$sp',):
        # skip lui-paired globals (bss of the body / exe) by checking previous lui on the base
        print(hex(i.address), i.mnemonic, i.op_str)
    if i.mnemonic == 'sll' and i.op_str.endswith(', 8'):
        print(hex(i.address), i.mnemonic, i.op_str, '(x0x100?)')
