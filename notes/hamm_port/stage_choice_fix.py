from current_bytes import *
from hamm_studio import request
from frida_extasm import ExtAssembler
base,b=current('Main Executable');a=0x800403e0
s=ExtAssembler(a)
s.add('''
 lui t0, 0x8009
 lbu t1, -0x5cf8(t0)
 lbu t2, -0x5ce7(t0)
 bne t1, zero, native
 nop
 lui t3, 0x8003
 lbu t3, -0x12b7(t3)
 li t4, 0x8e
 beq t3, t4, hamm
 andi t2, t2, 0xdf
 bne t3, zero, native
 li t4, 0x80
 bne t2, t4, native
 nop
hamm:
 la t3, 0x800396dc
 li t4, 14
copy:
 lw t5, 0(t3)
 lw t6, 4(t3)
 addiu t3, t3, 8
 addiu t4, t4, -1
 bne t4, zero, copy
 sw t6, 0(t5)
 li a0, 49
 j 0x8001f5e8
 nop
native:
 lui t3, 0x8005
 la t4, 0x80054a94
 j 0x80018818
 sw t4, 0x5f64(t3)
''')
data=s.finish();assert len(data)<=144;data+=bytes(144-len(data))
q=dict(address=f'{a:08X}',old=bytes(b[a-base:a-base+144]).hex(),new=data.hex(),disassemble=True)
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/Main Executable',changes=json.dumps([q])))
