# Map every data label in exe 0x8004F000-0x80060000 referenced from exe or overlays 2-6
import bag, collections, struct, sys
lo,hi=0x8004F000,0x8008F6C0
refs=collections.defaultdict(list)
for name,m in [('exe',bag.exe)]+[('o%d'%k,v) for k,v in bag.OVL.items()]:
    for a,v,op in bag.xrefs(m,(lo,hi)):
        refs[v].append('%s:%08X'%(name,a))
# also pointer words in exe data
labels=sorted(refs)
with open('datarefs.txt','w') as f:
    for i,v in enumerate(labels):
        nxt=labels[i+1] if i+1<len(labels) else hi
        f.write('%08X size<=%5d  %s\n'%(v,nxt-v,' '.join(refs[v][:8])+(' ...%d'%len(refs[v]) if len(refs[v])>8 else '')))
print(len(labels))
