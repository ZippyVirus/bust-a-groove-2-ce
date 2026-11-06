"""Compare original BAG1 and relocated normal director under R3000 load/branch delays."""
import struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'tools'))
import frida_camera as fc
import frida_stage_ovl as ov
from build_frida_stage import kids,clip_list
ROOT=Path(__file__).resolve().parents[2]
def signed(v):return v-0x100000000 if v&0x80000000 else v
class CPU:
 def __init__(self):self.mem=bytearray(2*1024*1024);self.seed=7
 def put(self,a,v,n=4):self.mem[a&0x1fffff:(a&0x1fffff)+n]=(v&((1<<(n*8))-1)).to_bytes(n,'little')
 def get(self,a,n=4):return int.from_bytes(self.mem[a&0x1fffff:(a&0x1fffff)+n],'little')
 def blob(self,a,b):self.mem[a&0x1fffff:(a&0x1fffff)+len(b)]=b
 def run(self,pc):
  r=[0]*32;r[29]=0x801ff000;r[31]=0xdead0000;ld=br=None;hi=lo=0
  for step in range(30000):
   if pc==0xdead0000:return
   if pc in (0x8004a7cc,0x800479dc):
    dst=self.get(r[29]+16)
    for k in range(3):self.put(dst+k*4,(signed(self.get(r[4]+k*4))*signed(r[6])+signed(self.get(r[5]+k*4))*signed(r[7]))>>12)
    pc=r[31];continue
   if pc in (0x800500fc,0x8004b5dc):
    self.seed=(self.seed*1103515245+12345)&0xffffffff;r[2]=(self.seed>>16)&32767;pc=r[31];continue
   if pc in (0x80016b80,0x80013fc4):
    off=0x36f4 if pc==0x80016b80 else 0x810
    for k in range(3):self.put(r[5]+k*4,self.get(r[4]+off+k*4))
    pc=r[31];continue
   if pc in (0x80016c1c,0x80017998,0x80016cd4,0x80017a50):pc=r[31];continue
   w=self.get(pc);op=w>>26;rs=(w>>21)&31;rt=(w>>16)&31;rd=(w>>11)&31;sh=(w>>6)&31;fn=w&63
   imm=w&65535;sim=imm-65536 if imm&32768 else imm
   x,y=r[rs],r[rt];wr=load=jump=None;address=(x+sim)&0xffffffff
   if op==0:
    if fn==0:wr=(rd,y<<sh)
    elif fn==2:wr=(rd,y>>sh)
    elif fn==3:wr=(rd,signed(y)>>sh)
    elif fn==4:wr=(rd,y<<(x&31))                 # sllv / srlv / srav (shift by rs)
    elif fn==6:wr=(rd,y>>(x&31))
    elif fn==7:wr=(rd,signed(y)>>(x&31))
    elif fn==8:jump=x
    elif fn in (0x20,0x21):wr=(rd,x+y)
    elif fn in (0x22,0x23):wr=(rd,x-y)
    elif fn==0x24:wr=(rd,x&y)
    elif fn==0x25:wr=(rd,x|y)
    elif fn==0x26:wr=(rd,x^y)
    elif fn==0x2a:wr=(rd,int(signed(x)<signed(y)))
    elif fn==0x2b:wr=(rd,int(x<y))
    elif fn in (24,25):
     p=(signed(x)*signed(y) if fn==24 else x*y)&0xffffffffffffffff;lo=p&0xffffffff;hi=p>>32
    elif fn==26:
     a,b=signed(x),signed(y);q=abs(a)//abs(b)*(1 if a*b>=0 else -1);lo=q&0xffffffff;hi=(a-q*b)&0xffffffff
    elif fn==27: # DIVU, required by the bounded CE XA-volume implementation
     lo=x//y if y else 0xffffffff;hi=x%y if y else x
    elif fn==16:wr=(rd,hi)
    elif fn==18:wr=(rd,lo)
    else:raise AssertionError((hex(pc),hex(w)))
   elif op==15:wr=(rt,imm<<16)
   elif op in (8,9):wr=(rt,address)
   elif op==10:wr=(rt,int(signed(x)<sim))
   elif op==11:wr=(rt,int(x<(sim&0xffffffff)))
   elif op==12:wr=(rt,x&imm)
   elif op==13:wr=(rt,x|imm)
   elif op==14:wr=(rt,x^imm)
   elif op in (32,33,35,36,37):
    n={32:1,33:2,35:4,36:1,37:2}[op];v=self.get(address,n)
    if op in (32,33) and v&(1<<(n*8-1)):v-=1<<(n*8)
    load=(rt,v&0xffffffff)
   elif op in (40,41,43):self.put(address,y,{40:1,41:2,43:4}[op])
   elif op in (2,3):
    jump=(pc&0xf0000000)|((w&0x3ffffff)<<2)
    if op==3:wr=(31,pc+8)
   elif op in (1,4,5,6,7):
    taken={1:lambda:signed(x)<0 if rt==0 else signed(x)>=0,4:lambda:x==y,5:lambda:x!=y,6:lambda:signed(x)<=0,7:lambda:signed(x)>0}[op]()
    jump=(pc+4+4*sim)&0xffffffff if taken else pc+8
   else:raise AssertionError((hex(pc),hex(w)))
   if ld and ld[0]:r[ld[0]]=ld[1]
   if wr and wr[0]:r[wr[0]]=wr[1]&0xffffffff
   pc=br if br is not None else pc+4;ld,br=load,jump
  raise AssertionError('step limit')

def main():
 rep=ov.build()[3]['camera'];base=int(rep['base'],16);state=int(rep['state'],16);extras=state+0x200+fc.STATIC_END-fc.STATIC_START
 port,_,_=fc.build(base)
 cpus=[CPU(),CPU()]
 cpus[0].blob(0x80010000,ov.bag1_exe());cpus[1].blob(0x80010000,(ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]);cpus[1].blob(base,port)
 paths=clip_list(kids((ROOT/'extracted/BAG1_USA/DFS1/G_COMM_E.DFS').read_bytes())[0])
 for c in cpus:
  p=0x800c4000
  for i,b in enumerate(paths):c.put(0x800c0100+i*4,p);c.blob(p,b);p+=len(b)
  c.put(0x800c0004,0x800c0100);c.put(0x800c0200,2)
 for j,c in enumerate(cpus):
  st=0x800612b0 if j==0 else state
  c.put(0x80061548 if j==0 else extras+4,0x800c0000)
  c.put(0x800979d4 if j==0 else 0x8008a2c8,0x800c0200)
  c.put(0x800774e8 if j==0 else 0x8006ee8c,1)
  for k in range(2):
   ch=0x80100000+k*0x5000;c.put((0x80069390 if j==0 else 0x80060e30)+k*8,ch)
   c.put(ch+(2 if j==0 else 4),k*2,1)
   for off in ([0x36f4,0x43c8] if j==0 else [0x810,0x1524]):c.put(ch+off,(-768 if k==0 else 768))
   c.put(ch+(0x43dc if j==0 else 0x1538),752)
  c.put(st+0x168+4,752);c.put(st+0x168+8,4000);c.put(st+0xe8+4,752)
  c.put(0x80068458 if j==0 else extras+0x70,0,2);c.put(0x80068478 if j==0 else extras+0x90,479,2)
 cases=[(0,0,0),(0,0,2000),(0,9000,0),(0,0,16000),(1,0,16000),(2,0,16000),(0,0,16000),(2,16000,0),(1,16000,0),(0,8000,8000)]
 frames=0;chosen=set()
 for typ,p1,p2 in cases:
  for t in range(520):
   outputs=[]
   for j,c in enumerate(cpus):
    c.put(0x80068704 if j==0 else extras,typ<<2)
    c.put(0x80068740 if j==0 else extras+0x20,p1*3);c.put(0x80068744 if j==0 else extras+0x24,p2*3)
    c.run(fc.DIRECTOR if j==0 else base+fc.DIRECTOR-fc.START)
    st=0x800612b0 if j==0 else state
    outputs.append(tuple(c.get(st+o) for o in (0x158,0xe0,0xa8,0xac,0x168,0x16c,0x170,0xe8,0xec,0xf0)))
   assert outputs[0]==outputs[1],(typ,t,outputs)
   if outputs[0][1]:chosen.add(outputs[0][1])
   frames+=1
 print(f'PASS: original and relocated directors match over {frames} frames, both solo roles, score reversals and ties; {len(chosen)} path choices.')
if __name__=='__main__':main()
