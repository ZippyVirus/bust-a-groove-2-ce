"""BAG2: locate each stage's song chart (exe ptr table 0x8004F280 -> stage DBI at 0x801DB1B8)."""
from mdis import *
d,base=image('b2exe')
u32=lambda a: struct.unpack_from('<I',d,a-base)[0]
STAGE=[struct.unpack_from('<H',d,0x80056958-base+2*i)[0] for i in range(13)]
SB=0x801DB1B8
def stage_body(e): return [x for p,k,n,x in rows_of(bag2_entry(e)) if p=='/0'][0][12:]
def chart(n):
    p=u32(0x8004F280+4*n)
    if p<0x80100000: return None,p,d[p-base:]
    b=stage_body(STAGE[n]); return b,p,b[p-SB:]
if __name__=='__main__':
    for n in range(13):
        b,p,c=chart(n)
        h=struct.unpack_from('<4H',c,0)
        print('stage %2d entry %d ptr %x hdr %s  fpb=%.3f BPM=%.2f'%(n,STAGE[n],p,h,h[1]/h[2],3600*h[2]/h[1]))
        print('   ', c[8:8+96].hex(' '))
