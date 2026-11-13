"""Scan an executable for uses of the stage object (*(global)) at +0x20..+0x5F (read-only research).
    python objscan.py EXE GLOBAL_HEX"""
import capstone,struct,sys
md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
path,glob=sys.argv[1],int(sys.argv[2],16)
LO,HI=(int(x,16) for x in (sys.argv[3:5] if len(sys.argv)>4 else ("20","60")))
code=open(path,'rb').read()[0x800:]; base=0x80010000
lo=glob&0xFFFF; lo=lo-0x10000 if lo>=0x8000 else lo
def ins(a):
    L=list(md.disasm(code[a-base:a-base+4],a)); return (L[0].mnemonic,L[0].op_str.replace(' ','')) if L else ('?','')
for a in range(base,base+len(code)-4,4):
    m,o=ins(a)
    if m=='lw' and f',{hex(lo) if lo>=0 else "-"+hex(-lo)}(' in o:
        reg=o.split(',')[0]
        for b in range(a+4,a+100,4):
            n,p=ins(b)
            for off in range(LO,HI,1):
                if p.endswith(f',{off:#x}({reg})') or (n=='addiu' and p.endswith(f'{reg},{off:#x}')):
                    print(f'{a:08X} {reg} -> {b:08X} {n} {p}')
            if p.startswith(reg+',') and n not in ('sw','sh','sb'): break
