"""Linear scan: registers holding the BAG1 stage object (lw 0x79d4) and pointers loaded from it; list their uses."""
import struct,re,sys
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
md=Cs(CS_ARCH_MIPS, CS_MODE_MIPS32+CS_MODE_LITTLE_ENDIAN); md.skipdata=True
B=0x801E17B0; body=open('st_pink_body.bin','rb').read()
ins=list(md.disasm(body[:0x801E3440-B],B))
for k,i in enumerate(ins):
    if i.mnemonic=='lw' and '0x79d4(' in i.op_str:
        r=i.op_str.split(',')[0]; tr={r:'obj'}
        print('==',hex(i.address),i.op_str)
        for j in ins[k+1:k+60]:
            ops=[o.strip() for o in j.op_str.split(',')]
            m=re.match(r'(-?0x[0-9a-f]+|\d+)?\((\$\w+)\)',ops[-1]) if ops else None
            if m and m.group(2) in tr:
                print('  ',hex(j.address),j.mnemonic,j.op_str,'<-',tr[m.group(2)])
                if j.mnemonic in ('lw',) : tr[ops[0]]=tr[m.group(2)]+'+'+(m.group(1) or '0')
                elif ops[0] in tr and not j.mnemonic.startswith('s'): del tr[ops[0]]
                continue
            if j.mnemonic in ('addu','addiu','move','or') and any(o in tr for o in ops[1:]):
                src=[o for o in ops[1:] if o in tr][0]; tr[ops[0]]=tr[src]+'~'; print('  ',hex(j.address),j.mnemonic,j.op_str,'<-',tr[src]); continue
            if ops and ops[0] in tr and not j.mnemonic.startswith('s') and not j.mnemonic.startswith('b') and j.mnemonic not in('jal','j','jr','nop','mult','multu'):
                del tr[ops[0]]
            if j.mnemonic in ('jr',) : break
