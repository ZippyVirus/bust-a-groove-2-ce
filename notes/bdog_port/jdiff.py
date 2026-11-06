"""USA vs JP diff of one character overlay, routine by routine (routines matched by order).
Masks: overlay-local addresses (-> F<n> for routine starts, OVL for data/bss) and executable
addresses (-> EXE:<addr>, kept for reading), so constant/logic differences stand out.
usage: python jdiff.py usa.lst jp.lst. Read-only helper."""
import re, sys, difflib
def load(fn):
    L=[];starts=[]
    for line in open(fn):
        if 'FUN_' in line: starts.append(int(line.split('FUN_')[1],16))
        m=re.match(r'([0-9A-F]{8}): ([0-9A-F]{8})  (.*)',line)
        if m: L.append((int(m.group(1),16),m.group(3)))
    return L,starts
def norm(L,starts):
    fn={a:'F%d'%i for i,a in enumerate(starts)}
    out=[]
    for a,t in L:
        t=re.sub(r'0x801d[0-9a-f]{4}',lambda m: fn.get(int(m.group(0),16),'L'),t)
        t=re.sub(r'; [\[=](801D[0-9A-F]{4}|801E[0-9A-F]{4})\]?','; OVL',t)
        t=re.sub(r'-0x[0-9a-f]{3,4}\((\$\w+)\)',r'LO(\1)',t)
        t=re.sub(r'(addiu \$\w+, \$\w+), -0x[0-9a-f]{4}$',r'\1, LO',t)
        t=re.sub(r'(addiu \$\w+, \$\w+), -0x[0-9a-f]{4}(  ;)',r'\1, LO\2',t)
        out.append((a,t))
    return out
(A,sa),(B,sb)=load(sys.argv[1]),load(sys.argv[2])
A=norm(A,sa);B=norm(B,sb)
sa.append(10**10);sb.append(10**10)
for i in range(len(sa)-1):
    x=[e for e in A if sa[i]<=e[0]<sa[i+1]]; y=[e for e in B if sb[i]<=e[0]<sb[i+1]]
    sm=difflib.SequenceMatcher(None,[t for _,t in x],[t for _,t in y],autojunk=False)
    print(f'===== F{i}: USA {sa[i]:08X} ({len(x)})  JP {sb[i]:08X} ({len(y)})  ratio {sm.ratio():.3f}')
    for op,i1,i2,j1,j2 in sm.get_opcodes():
        if op=='equal':continue
        print('  --',op)
        for a,t in x[i1:i2]: print(f'   U {a:08X} {t}')
        for a,t in y[j1:j2]: print(f'   J {a:08X} {t}')
