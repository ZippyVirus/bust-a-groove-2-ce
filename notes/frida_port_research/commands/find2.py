from mdis import *
import re,collections
d,base=image('b1exe')
n=len(d)//4
hits=collections.defaultdict(list)
for i in range(n):
    a=base+4*i
    ins=list(md.disasm(d[4*i:4*i+4],a))
    if not ins: continue
    s=ins[0].mnemonic+' '+ins[0].op_str
    m=re.search(r'(andi|ori|addiu|slti|xori) .*, (0x[0-9a-f]+)$',s)
    if m and int(m.group(2),16) in (0xf000,0xf0f0,0xf0fa,0x1000,0x2000,0x4000,0x8000,0xf0,0x93,0x94,0x95):
        hits[int(m.group(2),16)].append('%08x %s'%(a,s))
for k,v in hits.items():
    print(hex(k),len(v)); print('  '+'\n  '.join(v[:40]))
