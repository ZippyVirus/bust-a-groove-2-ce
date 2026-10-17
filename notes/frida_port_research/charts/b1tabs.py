from mdis import *
d,base=image('b1exe')
ST=['HEAT','STRI','FRIE','HAM','KERY','SYOW','PINK','KITY','HIRO','GAS','KAPO','ROBO']
SB=0x801E17B0
def body(n): return [x for p,k,m,x in rows_of(open(os.path.join(B1,'STAGEE','ST_%s.DFS'%ST[n]),'rb').read()) if k=='DBI_'][0][12:]
for tb in (0x80056D7C,0x80058FC4):
    print('table %x'%tb)
    for n in range(12):
        p=struct.unpack_from('<I',d,tb-base+4*n)[0]; b=body(n); o=p-SB
        print(' %2d %-4s %x off %x len %x :'%(n,ST[n],p,o,len(b)), b[o:o+48].hex(' ') if 0<=o<len(b) else 'OUT')
