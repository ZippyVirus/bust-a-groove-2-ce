# classify 64-byte blocks of an image as code (C) / data (d) / zero (0)
from mdis import *
im=sys.argv[1]; data,base=image(im)
n=len(data)//4; W=struct.unpack_from('<%dI'%n,data,0)
def iscode(w):
    op=w>>26
    if w==0: return False
    if (w&0xffff0000) in (0x27bd0000,0x8fbf0000,0xafbf0000): return True
    return op in (0,2,3,4,5,6,7,8,9,0xa,0xb,0xc,0xd,0xf,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b,0x12,0x32,0x3a) and not (w<0x10000 and op==0)
line=''
for i in range(0,n,16):
    blk=W[i:i+16]
    z=sum(1 for w in blk if w==0); c=sum(1 for w in blk if iscode(w) and w>0xffff)
    ch='0' if z==len(blk) else ('C' if c>=11 else 'd')
    line+=ch
for k in range(0,len(line),64): print('%08x %s'%(base+k*64,line[k:k+64]))
