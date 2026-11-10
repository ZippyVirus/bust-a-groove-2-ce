import struct,capstone,sys
from pathlib import Path
B1=open(str(Path(__file__).resolve().parents[3]/'extracted')+'/BAG1_USA/SCUS_942.63','rb').read()[0x800:]; B2=open(str(Path(__file__).resolve().parents[3]/'extracted')+'/USA/SLUS_011.59','rb').read()[0x800:]; L=0x80010000
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
def dis(B,a,n):
    return [f'{i.mnemonic} {i.op_str}' for i in md.disasm(B[a-L:a-L+n],a)]
a1,n=int(sys.argv[1],16),int(sys.argv[2])
for a2 in sys.argv[3:]:
    a2=int(a2,16); x=dis(B1,a1,n); y=dis(B2,a2,n)
    diff=[(k,p,q) for k,(p,q) in enumerate(zip(x,y)) if p!=q]
    print(f'{a1:08X} vs {a2:08X}: {len(diff)} differing of {len(x)}'); [print('   ',k,p,'|',q) for k,p,q in diff[:20]]
