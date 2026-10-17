from mdis import *
d,base=image('b1exe')
def u32(a): return struct.unpack_from('<I',d,a-base)[0]
def u8(a): return d[a-base]
DIR={0x10:'U',0x20:'R',0x40:'D',0x80:'L'}
BTN={1:'Tri',2:'O',4:'X',8:'Sq'}
def seqbytes(p):
    out=[];a=p
    while u8(a)!=0xff and len(out)<20: out.append(u8(a)); a+=1
    return out
print('masks 80054ed0',[hex(u8(0x80054ed0+i)) for i in range(10)])
def dump(tab):
    t=u32(tab)
    print('table %x'%t)
    for i in range(10):
        p=u32(t+4*i)
        if p in (0,0xffffffff): print(' slot',i,hex(p)); continue
        print(' slot',i,'%x'%p)
        while u32(p):
            c=u32(p); r=u32(p+4)
            b=seqbytes(c)
            print('   %x res=%x hdr=%02x %s'%(c,r,b[0],' '.join(DIR.get(x) or BTN.get(x) or hex(x) for x in b[1:])))
            p+=8
import sys
for a in sys.argv[1:]: dump(int(a,16))
