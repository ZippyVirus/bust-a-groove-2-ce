"""Guarded refinements to Hamm's already imported Stage program."""
import sys,struct,json
sys.path.insert(0,'tools');sys.path.insert(0,'notes/hamm_port')
from current_bytes import current
from hamm_studio import request
from pathlib import Path
name='Hamm - Stage';base,b=current(name);changes=[]
def put(a,data):
    old=b[a-base:a-base+len(data)]
    changes.append(dict(address=f'{a:08X}',old=old.hex(),new=data.hex(),disassemble=True))
def imm(a,v):
    w=struct.unpack_from('<I',b,a-base)[0];put(a,struct.pack('<I',(w&0xffff0000)|v))
for a,v in {0x801E3D94:0x2c,0x801E3D98:0x28,0x801E3DAC:0x2c,0x801E3DB0:0x28,
            0x801E3DC4:0x2c,0x801E3DC8:0x28,0x801E3DDC:0x30,0x801E3DF0:0x30,
            0x801E3E04:0x30}.items():imm(a,v)
# Skip the BAG1-only PET node suppression while retaining the init argument.
put(0x801E3BDC,struct.pack('<II',0x08000000|(0x801E3C58>>2)&0x3ffffff,0x02002021))
# The SDK rotation has 408 bytes, including its return delay slot.
# Move the complete routine into unused mapped prefix padding.
e=Path('extracted/BAG1_USA/SCUS_942.63').read_bytes();old=0x8004bf7c
code=bytearray(e[old-0x80010000+0x800:old-0x80010000+0x800+408]);new=base+0xc00
assert code[-8:-4]==bytes.fromhex('0800e003')
for off in range(0,len(code),4):
    w=struct.unpack_from('<I',code,off)[0]
    if w>>26 in (2,3):
        target=0x80000000|(w&0x3ffffff)<<2
        assert old<=target<old+len(code)
        struct.pack_into('<I',code,off,(w&0xfc000000)|((new+target-old)>>2)&0x3ffffff)
for off in (0x20,0x48):
    w=struct.unpack_from('<I',code,off)[0];struct.pack_into('<I',code,off,(w&0xffff0000)|0x801e)
for off in (0x28,0x50):
    w=struct.unpack_from('<I',code,off)[0];struct.pack_into('<I',code,off,(w&0xffff0000)|0x4b54)
put(new,code);put(0x801e4a3c,struct.pack('<II',0x08000000|(new>>2)&0x3ffffff,0))
Path('notes/hamm_port/stage_fix.json').write_text(json.dumps(changes,indent=2)+'\n')
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/CE Additions/Hamm/Hamm - Stage',changes=json.dumps(changes)))
