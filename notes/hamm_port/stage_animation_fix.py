"""Guarded Studio corrections reviewed against BAG1 and BAG2 in Ghidra."""
from current_bytes import *
from hamm_studio import request
from frida_extasm import ExtAssembler
import hamm_assets as h
base,b=current('Hamm - Stage');changes=[]
def put(a,data):
    if len(data)>2048:
        for i in range(0,len(data),2048):put(a+i,data[i:i+2048])
        return
    old=bytes(b[a-base:a-base+len(data)])
    assert len(old)==len(data)
    changes.append(dict(address=f'{a:08X}',old=old.hex(),new=data.hex(),disassemble=True))
def imm(a,v):
    w=struct.unpack_from('<I',b,a-base)[0]
    put(a,struct.pack('<I',(w&0xffff0000)|v))
# stage.nodes, node stride 100 -> B0; mesh pointer DC ->8C.
for a,v in {0x801E2498:0x20,0x801E24F8:0x20,0x801E2550:0x20,
            0x801E25A4:0x20,0x801E2604:0x20,
            0x801E24A0:19*0xb0,0x801E2500:21*0xb0,
            0x801E2558:23*0xb0,0x801E25AC:25*0xb0,
            0x801E260C:29*0xb0+0x8c,
            0x801E21EC:0x28,0x801E2218:0xb0}.items():imm(a,v)
# The three BAG1 stage animation streams use the same decoder ABI, confirmed
# by Ghidra 80015C44 vs 800126B8. Host stage 0 does not install this extra list.
# Keep the original streams and static pointer/duration tables in mapped pad.
data=h.source('STAGEE/ST_HAM.DFS')[14];start=base+0x1000
clips,_=h.f.anim.clip_list(data);assert len(clips)==3
ptrs=[];off=0
for clip in clips:ptrs.append(start+off+4);off+=4+len(clip)
put(start,data)
table=base+0xe00
put(table,struct.pack('<3I3H2x',*ptrs,*[struct.unpack_from('<H',c,4)[0] for c in clips]))
asm=ExtAssembler(base+0x300)
asm.add(f'''
 lui t0, 0x8009
 lw t0, -0x5d38(t0)
 li t1, 3
 la t2, {table}
 sw t1, 0xa8(t0)
 sw t2, 0xac(t0)
 addiu t2, t2, 12
 sw t2, 0xb0(t0)
 j 0x801e3b38
 nop
''')
put(base+0x300,asm.finish())
put(base+0x108,struct.pack('<III',0x08000000|((base+0x300)>>2)&0x3ffffff,0,0))
# Find the original animation-pointer field load in the reviewed draw prefix.
for a in range(0x801e2190,0x801e21e4,4):
    w=struct.unpack_from('<I',b,a-base)[0]
    if w>>26==35 and w&65535==0x70:imm(a,0xac)
Path('notes/hamm_port/stage_animation_fix.json').write_text(json.dumps(changes,indent=2)+'\n')
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/CE Additions/Hamm/Hamm - Stage',changes=json.dumps(changes)))
