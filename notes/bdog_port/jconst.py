"""Per-routine multiset of immediate constants (addiu/ori/slti/sltiu/andi immediates, lw/sw
displacements on non-overlay bases, exe call targets) for USA vs JP listings. Read-only helper."""
import re, sys, collections
def load(fn):
    F=[];cur=None
    for line in open(fn):
        if 'FUN_' in line: cur=[];F.append((line.split('FUN_')[1].strip(),cur));continue
        m=re.match(r'([0-9A-F]{8}): ([0-9A-F]{8})  (.*)',line)
        if m and cur is not None: cur.append(m.group(3))
    return F
def consts(ins):
    c=collections.Counter()
    for t in ins:
        if ';' in t and ('801D' in t.split(';')[1] or '801E' in t.split(';')[1]): continue
        m=re.match(r'(addiu|ori|slti|sltiu|andi|xori) \$\w+, \$(\w+), (-?0x[0-9a-f]+|-?\d+)',t)
        if m and not re.match(r'-0x[4-7][0-9a-f]{3}$',m.group(3)) and m.group(2)!='sp':
            c[m.group(1)[:3]+' '+hex(int(m.group(3),0)&0xFFFFFFFF if int(m.group(3),0)<0 else int(m.group(3),0))]+=1
        m=re.match(r'(jal) (0x[0-9a-f]+)',t)
        if m and not m.group(2).startswith('0x801d'): c['jal '+m.group(2)]+=1
        m=re.match(r'(lw|sw|lh|lhu|sh|lb|lbu|sb) \$\w+, (0x[0-9a-f]+|\d+)\(\$(\w+)\)',t)
        if m and m.group(3)!='sp' and int(m.group(2),0)>=0x100: c['mem +'+m.group(2)]+=1
        if 'lui' in t and not '0x801' in t: c[t.split(',')[-1].strip()+' lui']+=1
    return c
A,B=load(sys.argv[1]),load(sys.argv[2])
for (na,a),(nb,b) in zip(A,B):
    ca,cb=consts(a),consts(b)
    onlya=ca-cb; onlyb=cb-ca
    print(f'== USA {na} / JP {nb}')
    if onlya: print('   USA only:',dict(onlya))
    if onlyb: print('   JP only: ',dict(onlyb))
