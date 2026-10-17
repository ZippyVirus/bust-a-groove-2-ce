import sys,bag
m = bag.exe if sys.argv[1]=='exe' else bag.OVL[int(sys.argv[1][1:])]
a=int(sys.argv[2],16); n=int(sys.argv[3],0); w=int(sys.argv[4]) if len(sys.argv)>4 else 2
for o in range(0,n,16):
    b=m.data[a-m.base+o:a-m.base+o+16]
    if w==2: vals=' '.join('%4X'%int.from_bytes(b[i:i+2],'little') for i in range(0,len(b),2))
    elif w==4: vals=' '.join('%08X'%int.from_bytes(b[i:i+4],'little') for i in range(0,len(b),4))
    else: vals=' '.join('%02X'%x for x in b)
    print('%08X: %s  %s'%(a+o,vals,''.join(chr(x) if 32<=x<127 else '.' for x in b)))
