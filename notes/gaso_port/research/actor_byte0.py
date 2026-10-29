"""Does the actor/character byte +0 mean the same in both engines? Lists code that loads a
pointer from the character table (BAG1 80069390, BAG2 80060E30) and then reads byte +0 of it."""
import struct, re
from capstone import *
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32+CS_MODE_LITTLE_ENDIAN); md.skipdata = True
def scan(path, lo, name):
    e = open(path, 'rb').read()[0x800:]; ins = list(md.disasm(e, 0x80010000))
    for k, i in enumerate(ins):
        if i.mnemonic in ('addiu', 'lw') and i.op_str.endswith(lo) or (i.mnemonic == 'lw' and lo+'(' in i.op_str):
            regs = {i.op_str.split(',')[0]}
            for w in ins[k+1:k+25]:
                ops = [o.strip() for o in w.op_str.split(',')]
                if w.mnemonic == 'lw' and re.search(r'\((\$\w+)\)', ops[-1]) and re.search(r'\((\$\w+)\)', ops[-1]).group(1) in regs:
                    regs.add(ops[0]); continue
                if w.mnemonic == 'move' and ops[1] in regs: regs.add(ops[0]); continue
                if w.mnemonic in ('lbu', 'lb') and (ops[1] in ['(%s)' % r for r in regs]):
                    print(name, hex(i.address), hex(w.address), w.mnemonic, w.op_str)
                    break
scan('extracted/BAG1_USA/SCUS_942.63', '-0x6c70', 'BAG1')
scan('extracted/USA/SLUS_011.59', '0xe30', 'BAG2')
