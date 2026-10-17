from mdis import *
import re
for img in ['b1exe','b2exe']:
    d,base=image(img)
    n=len(d)//4
    for i in range(n):
        a=base+4*i
        ins=list(md.disasm(d[4*i:4*i+4],a))
        if not ins: continue
        s=ins[0].mnemonic+' '+ins[0].op_str
        if re.search(r'andi .*0xf0f|nor \$\w+, \$zero',s) :
            print(img,'%08x'%a,s)
