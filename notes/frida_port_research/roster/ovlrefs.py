import bag,collections,sys
n=int(sys.argv[1]); m=bag.OVL[n]
refs=collections.defaultdict(list)
for a,v,op in bag.xrefs(m,(0x80000000,0x80200000)):
    refs[v].append('%08X'%a)
L=sorted(refs)
for i,v in enumerate(L):
    nxt=L[i+1] if i+1<len(L) else 0
    inside = m.has(v)
    print('%08X %s size<=%d %s'%(v,'OVL' if inside else '   ',(nxt-v) if inside else 0,' '.join(refs[v][:10])))
