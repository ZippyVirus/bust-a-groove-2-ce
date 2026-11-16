import struct
from pathlib import Path
def word(m,a,f='<I'): return struct.unpack_from(f,m,a-0x80010000+0x800)[0]
def chart(m,tbl,i):
    p=word(m,tbl+4*i); s,fr,b=(word(m,p+2*k,'<H') for k in range(3)); secs=[];q=p+6
    while (v:=word(m,q,'<H'))!=0xFFFF: secs.append((v&0xFF,v>>8)); q+=2
    return p,s,fr,b,secs
U=open(str(Path(__file__).resolve().parents[3]/'extracted')+'/BAG1_USA/SCUS_942.63','rb').read(); J=open(str(Path(__file__).resolve().parents[3]/'extracted')+'/BAG1_JPN/SLPS_012.32','rb').read()
for i in range(12):
    u=chart(U,0x800513DC,i); j=chart(J,0x8004D980,i)
    print(i,'USA %08X'%u[0],u[1:4],u[4],'| JP %08X'%j[0],j[1:4],j[4],'SAME' if u[1:]==j[1:] else 'DIFF')
