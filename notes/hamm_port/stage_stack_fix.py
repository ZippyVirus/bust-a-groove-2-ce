"""Keep Hamm executable bytes below the native rendering stack reservation."""
from current_bytes import *
from hamm_studio import request
from frida_extasm import ExtAssembler
import hamm_stage,frida_camera
import hamm_assets as h
base,b=current('Hamm - Stage');changes=[]
def put(a,data):
    for i in range(0,len(data),2048):
        chunk=data[i:i+2048];old=bytes(b[a-base+i:a-base+i+len(chunk)])
        if old!=chunk:changes.append(dict(address=f'{a+i:08X}',old=old.hex(),new=chunk.hex(),disassemble=True))
def imm(a,v):
    w=struct.unpack_from('<I',b,a-base)[0];put(a,struct.pack('<I',(w&0xffff0000)|v))
# Move the entire director into the reserved prefix, away from the measured
# SP=801EA278 in the native renderer (watchpoint at the first corrupted word).
camera,frame,report=frida_camera.build(base+0x1000,hamm_stage.chart()[1])
region=bytearray(len(h.source('STAGEE/ST_HAM.DFS')[14]));region[:len(camera)]=camera
assert base+0x1000+len(region)<0x801e17b0
put(base+0x1000,region)
# The SDK's 16 KB interleaved sin/cos table is identical in both executables.
# Use BAG2's resident copy, confirmed by a full byte match, not a second copy.
for off in (0x20,0x48):imm(base+0xc00+off,0x8006)
for off in (0x28,0x50):imm(base+0xc00+off,0x9820)
asm=ExtAssembler(base+0x300)
asm.add(f'''
 lui t0, 0x8009
 lw t0, -0x5d38(t0)
 nop
 lw t2, 0xa4(t0)
 la t3, {base+0xe0c}
 addiu t2, t2, 112
 sw t2, 0xac(t0)
 sw t3, 0xb0(t0)
 sw zero, 0xa8(t0)
 j 0x801e3b38
 nop
''')
put(base+0x300,asm.finish())
Path('notes/hamm_port/stage_stack_fix.json').write_text(json.dumps(changes,indent=2)+'\n')
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/CE Additions/Hamm/Hamm - Stage',changes=json.dumps(changes)))
# Retain the stage installer/table allocation, changing only its camera jal.
mb,main=current('Main Executable');a=0x800396dc
for off in range(0,112,8):
    if struct.unpack_from('<I',main,a-mb+off)[0]==0x80013e18:
        old=bytes(main[a-mb+off+4:a-mb+off+8]);new=struct.pack('<I',0x0c000000|(frame>>2)&0x3ffffff)
        q=dict(address=f'{a+off+4:08X}',old=old.hex(),new=new.hex(),disassemble=True)
        print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/Main Executable',changes=json.dumps([q])))
        break
else:raise AssertionError('Stage camera installation word missing')
print('Relocated camera:',report)
