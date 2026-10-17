# usage: python d.py exe|o3|o4|o5 START [COUNT]  -- disassemble with lui pair resolution
import sys, bag, struct
m = bag.exe if sys.argv[1]=='exe' else bag.OVL[int(sys.argv[1][1:])]
a=int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 64
lui={}
for i in bag.dis(m,a,n):
    w=struct.unpack_from('<I',m.data,i.address-m.base)[0]
    op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; imm=w&0xffff; simm=imm-0x10000 if imm&0x8000 else imm
    note=''
    if op==0x0f: lui[rt]=imm<<16
    elif rs in lui and op in (0x09,0x23,0x21,0x25,0x20,0x24,0x2b,0x29,0x28,0x22,0x26,0x2a,0x2e,0x0d):
        v=(lui[rs]+ (imm if op==0x0d else simm))&0xffffffff; note='  ; =%08X'%v
    if op==3 or op==2: note='  ; '+i.op_str
    print('%08X: %08X %-7s %s%s'%(i.address,w,i.mnemonic,i.op_str,note))
