"""Dump BAG2 per-character command tables (exe ptr tables 0x8004EDCC [ids 1-42] / 0x8004F00C [ids 50-80])."""
from mdis import *
d,base=image('b2exe')
def u32(a): return struct.unpack_from('<I',d,a-base)[0]
ENT=[struct.unpack_from('<H',d,0x80056778-base+2*i)[0] for i in range(36)]
def ovl(e):
    return [x for p,k,n,x in rows_of(bag2_entry(e)) if k=='DBI_'][0][12:]
BTN={0x1000:'U',0x2000:'R',0x4000:'D',0x8000:'L',0x10:'Tri',0x20:'O',0x40:'X',0x80:'Sq',0x8:'R1',0x4:'L1',0x2:'R2',0x1:'L2'}
def name(m):
    return '+'.join(v for k,v in BTN.items() if m&k) or '0'
def seq(b,ob,p):
    o=p-ob; out=[]
    while True:
        v=struct.unpack_from('<H',b,o)[0]
        if v==0: break
        out.append(name(v)); o+=2
        if len(out)>20: break
    return out
if __name__=='__main__':
    ch=int(sys.argv[1]); cfg=int(sys.argv[2]) if len(sys.argv)>2 else 0
    for tb,first,cnt in ((0x8004EDCC,1,42),(0x8004F00C,50,31)):
        for slot,obase in ((0,0x801CC510),(1,0x801D3B64)):
            e=ENT[ch+18*slot]; b=ovl(e)
            t=u32(tb+ch*32+cfg*8+slot*4)
            print('char',ch,'cfg',cfg,'slot',slot,'entry',e,'table %x'%t)
            for i in range(first, first+cnt):
                idx = i if tb==0x8004EDCC else i  # second table indexed (id*4-0xc8)
                a = t+4*i if tb==0x8004EDCC else t+4*i-0xc8
                p=struct.unpack_from('<I',b,a-obase)[0]
                print('  id%2d %x %s'%(i,p,' '.join(seq(b,obase,p)) if obase<=p<obase+len(b) else '?'))
            break
