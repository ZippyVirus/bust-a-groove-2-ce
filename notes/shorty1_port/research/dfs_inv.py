import struct,sys,hashlib
def kids(b):
    assert b[:4]==b'DFS_',b[:4]; n=struct.unpack_from('<I',b,4)[0]
    return [b[o:o+s] for o,s in (struct.unpack_from('<II',b,8+8*i) for i in range(n))]
def tag(c): return c[:4].decode('latin1') if c[:4].isascii() and c[:4].isalpha() or c[:4] in (b'DBI_',b'SEDT',b'DFS_') else c[:4].hex()
pairs=[(a,b) for a,b in zip(sys.argv[1::2],sys.argv[2::2])]
for a,b in pairs:
    ka=kids(open(a,'rb').read()); kb=kids(open(b,'rb').read())
    print(a.split('/')[-3:], 'vs', b.split('/')[-2:], len(ka), len(kb))
    for i in range(max(len(ka),len(kb))):
        x=ka[i] if i<len(ka) else b''; y=kb[i] if i<len(kb) else b''
        print('  %d %-6s %7d %7d %s'%(i,tag(x),len(x),len(y),'same' if x==y else 'DIFFERS'))
