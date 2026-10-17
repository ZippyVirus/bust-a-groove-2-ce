"""Brute-force scan a blob for BAG2-style song header: u16 h0(start frame), h1(total frames), h2(total beats), h3(intro beats),
then u16 sections (low byte = beats, high byte = type) terminated by 0xFFFF, with sum(beats)==h2."""
from common import *
import glob
def scan(b, maxsec=64):
    hits=[]
    for o in range(0,len(b)-12,2):
        h0,h1,h2,h3=struct.unpack_from('<4H',b,o)
        if not (16<=h2<=600 and 10<=h1/h2<=50): continue
        s=0; secs=[]; p=o+8
        while p+2<=len(b) and len(secs)<maxsec:
            v=struct.unpack_from('<H',b,p)[0]; p+=2
            if v==0xffff: break
            secs.append((v&0xff, v>>8)); s+=v&0xff
        else: continue
        if s==h2 and len(secs)>=3: hits.append((o,(h0,h1,h2,h3),secs))
    return hits
def fmt(secs): return ' '.join('%d:%d'%(t,l) for l,t in secs)
if __name__=='__main__':
    print('== BAG2 stages')
    for e in range(231,246):
        b=[d for p,k,n,d in rows_of(bag2_entry(e)) if p=='/0'][0][12:]
        for o,h,s in scan(b): print(e,'off %x (ram %x)'%(o,0x801DB1B8+o),h,'BPM %.2f'%(3600*h[2]/h[1]),fmt(s))
    print('== BAG1 stages / exe / char overlays')
    for f in sorted(glob.glob(os.path.join(B1,'STAGEE','*.DFS'))):
        b=[d for p,k,n,d in rows_of(open(f,'rb').read()) if k=='DBI_'][0][12:]
        for o,h,s in scan(b): print(os.path.basename(f),'off %x'%o,h,'BPM %.2f'%(3600*h[2]/h[1]),fmt(s))
    x=open(os.path.join(B1,'SCUS_942.63'),'rb').read()[0x800:]
    for o,h,s in scan(x): print('SCUS ram %x'%(0x80010000+o),h,'BPM %.2f'%(3600*h[2]/h[1]),fmt(s))
