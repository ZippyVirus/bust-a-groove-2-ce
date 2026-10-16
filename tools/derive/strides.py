import re
L=open('disp.txt').read().splitlines()
calls=[];cur={}
for l in L:
    m=re.search(r'lw\s+\$6, (0x[0-9a-f]+)\(\$16\)',l)
    if m: cur['p']=int(m.group(1),16)
    m=re.search(r'lh\s+\$4, (0x[0-9a-f]+)\(\$16\)',l)
    if m: cur['c']=int(m.group(1),16)
    m=re.search(r'jal\s+0x(3[678][0-9a-f]+)',l)
    if m:
        f=0x80000000+int(m.group(1),16)
        if f>=0x80036230 and 'c' in cur: calls.append((cur['p'],cur['c'],f))
        cur={}
S=open('main.s').read().splitlines()
idx={int(l.split(':')[0],16):n for n,l in enumerate(S) if re.match(r'^[0-9a-f]{8}:',l)}
R=[]
for p,c,f in sorted(calls):
    n=idx[f]; body=[]
    while True:
        body.append(S[n])
        if 'jr\t$ra' in S[n]: body.append(S[n+1]); break
        n+=1
    txt='\n'.join(body)
    st=re.findall(r'addiu\t\$6, \$6, (0x[0-9a-f]+)',txt)
    gp=re.findall(r'addiu\t\$5, \$5, (0x[0-9a-f]+)',txt)
    R.append(((p-0x14)//4,p,c,f,st,gp,body))
    print(f'k={(p-0x14)//4:2d} ptr+{p:#x} cnt+{c:#x} fn {f:#x} in-stride {st} gpu-size {gp} len {len(body)}')
import sys
for k,p,c,f,st,gp,body in R:
    if str(k) in sys.argv[1:]:
        print(f'===== k={k} stride {st} gpu {gp}'); print('\n'.join(body))
