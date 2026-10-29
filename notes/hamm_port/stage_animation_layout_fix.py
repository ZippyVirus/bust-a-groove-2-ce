from current_bytes import *
from hamm_studio import request
from frida_extasm import ExtAssembler
import hamm_assets as h
base,b=current('Hamm - Stage');changes=[]
def put(a,data):
    for i in range(0,len(data),2048):
        chunk=data[i:i+2048];old=bytes(b[a-base+i:a-base+i+len(chunk)])
        if old!=chunk:changes.append(dict(address=f'{a+i:08X}',old=old.hex(),new=chunk.hex(),disassemble=True))
clips,_=h.f.anim.clip_list(h.source('STAGEE/ST_HAM.DFS')[14])
ptrs=[0x801df700,0x801e4b54,0x801e4b54+len(clips[1])]
assert ptrs[0]+len(clips[0])<=0x801e17b0
assert ptrs[2]+len(clips[2])<0x801e8000
for a,c in zip(ptrs,clips):put(a,c)
put(base+0xe00,struct.pack('<3I3H2x',*ptrs,*[struct.unpack_from('<H',c,4)[0] for c in clips]))
asm=ExtAssembler(base+0x300)
asm.add(f'''
 lui t0, 0x8009
 lw t0, -0x5d38(t0)
 la t2, {base+0xe00}
 sw t2, 0xac(t0)
 addiu t2, t2, 12
 sw t2, 0xb0(t0)
 sw zero, 0xa8(t0)
 j 0x801e3b38
 nop
''')
put(base+0x300,asm.finish())
Path('notes/hamm_port/stage_animation_layout_fix.json').write_text(json.dumps(changes,indent=2)+'\n')
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/CE Additions/Hamm/Hamm - Stage',changes=json.dumps(changes)))
