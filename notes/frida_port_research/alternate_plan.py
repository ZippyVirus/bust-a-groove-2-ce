"""Prepare guarded Studio edits; never writes the disc or the Ghidra baseline."""
import json
import struct
import sys
from pathlib import Path
sys.path.insert(0, 'tools')
from frida_extasm import ExtAssembler
from build_frida_cpu import prove_dead

ROOT = Path('.')
workspace = json.loads(Path('BAG2_build/generated/ghidra/workspace.json').read_text())
export = json.loads(Path('patches/ghidra/edits.json').read_text())
images = {}
for c in workspace['components']:
    data = bytearray(Path(c['baseline']).read_bytes())
    for e in next((e['changes'] for e in export['components'] if e['name'] == c['name']), []):
        off, new = e['offset'], bytes.fromhex(e['new'])
        data[off:off+len(new)] = new
    images[c['name']] = (int(c['base'],16), data)

changes = {}
def put(addr, new, name='Main Executable', code=True):
    base, data = images[name]
    off = addr-base
    old = bytes(data[off:off+len(new)])
    assert len(old)==len(new)
    if old != new:
        changes.setdefault(name,[]).append(dict(address=f'{addr:08x}',old=old.hex(),new=new.hex(),disassemble=code))
        data[off:off+len(new)] = new

def asm(addr, src):
    a = ExtAssembler(addr); a.add(src); return a.finish()

exe = Path('extracted/USA/SLUS_011.59').read_bytes()
binary = Path('extracted/USA/BUST2.BIN').read_bytes()
for lo, hi in [(0x800448cc,0x80044a6c),(0x8003b8bc,0x8003b9ec)]:
    assert not prove_dead(exe,binary,lo,hi)
    assert images['Main Executable'][1][lo-0x80010000:hi-0x80010000] == exe[lo-0x8000f800:hi-0x8000f800]

# Four complete costume rows, including both player-side allocations.
for oldbase,newbase,values in [(0x8004a790,0x800448cc,(44,45)),(0x8004a868,0x8003b8bc,(37,37))]:
    data = images['Main Executable'][1]
    rows = bytes(data[oldbase-0x80010000:oldbase-0x80010000+216])
    alt = bytearray(rows[-72:])
    struct.pack_into('<H',alt,0,values[0]);struct.pack_into('<H',alt,36,values[1])
    put(newbase, rows+alt,code=False)
for addr,reg,base in [(0x80033f7c,'a1',0x800448cc),(0x800340ac,'a2',0x800448cc),
                       (0x80034284,'a1',0x8003b8bc),(0x800343c0,'a2',0x8003b8bc)]:
    # LUI and ADDIU are not always adjacent; preserve their native scheduling.
    code=asm(addr,f'la {reg}, {base}')
    put(addr,code[:4]);put({0x80033f7c:0x80033fa4,0x800340ac:0x800340b0,
                           0x80034284:0x800342a4,0x800343c0:0x800343c4}[addr],code[4:])
for i in range(36):
    at=0x80056704+2*i
    value=struct.unpack_from('<H',exe,at-0x8000f800)[0]
    if value in (44,45):put(at,struct.pack('<H',33),code=False)

# Frida's two costumes share portrait/name and HUD records.
for addr,reg in [(0x8004a950,'t1'),(0x8004a97c,'t1'),(0x8004a9a8,'t1'),(0x8004a9d8,'t2')]:
    dest='t3' if reg=='t2' else 't2'
    put(addr,asm(addr,f'srl {reg}, v0, 6\naddiu {dest}, zero, 1'))
put(0x8004a9f8,asm(0x8004a9f8,'sltiu v0, t0, 2\nbeq v0, zero, 0x8004aa18'))
# Schedule the costume range test after the R3000 load delay.
put(0x8004aa70,asm(0x8004aa70,'''lbu t0, 6(a2)
 lhu a0, 0(v0)
 sltiu t0, t0, 2
 bne t0, zero, 0x8004aa90
 addiu t1, zero, 20
 bne a0, t1, 0x8004aa90
 nop
 addiu a0, zero, 42
 j 0x8001f5e8
 nop'''))

cpu=asm(0x800449ec,Path('ghidra/assembly/frida_costumes.s').read_text())
assert 0x800449ec+len(cpu)<=0x80044a6c
put(0x800449ec,cpu)
put(0x800187e8,asm(0x800187e8,'j 0x800449ec\nnop'))

# Keep all existing resident entry points and the following map-UV data fixed.
source=Path('ghidra/assembly/frida_runtime.s').read_text()
source=source.replace(' addiu t1, t1, -0x5ce8\n addu t1, t1, t0\n lbu t0, 0(t1)',
                      ' addu t1, t1, t0\n lbu t0, -0x5ce8(t1)')
source=source.replace(' addiu t1, zero, 0x40\n bne t0, t1, sfx_done',
                      ' addiu t1, zero, 0x40\n andi t0, t0, 0xdf\n bne t0, t1, sfx_done')
source=source.replace(' lbu t4, -0x12b7(t4)\n nop',' lbu t4, -0x12b7(t4)\n andi t2, t2, 0xdf')
source=source.replace(' addiu t0, zero, 2\n bne t1, t0, native_anchor',
                      ' sltiu t1, t1, 2\n bne t1, zero, native_anchor')
resident=asm(0x8002d868,source.format(select_init=0x8008f76c))
assert len(resident)==0x1cc
put(0x8002d868,resident)
Path('ghidra/assembly/frida_runtime.s').write_text(source)

# The native selector already resolves identical VS costumes. Convert its
# 0/1 choice to Frida's rows 2/3 only after that resolution.
select='''lui t0, 0x8006
 lw t1, -0x470(t0)
 addiu t2, zero, 18
 bne t1, t2, select_p2
 lbu t3, -0x4a8(t0)
 sw zero, -0x470(t0)
 andi t3, t3, 1
 ori t3, t3, 2
 sb t3, -0x4a8(t0)
select_p2:
 lw t1, -0x46c(t0)
 nop
 bne t1, t2, select_done
 lbu t3, -0x4a7(t0)
 sw zero, -0x46c(t0)
 andi t3, t3, 1
 ori t3, t3, 2
 sb t3, -0x4a7(t0)
select_done:
 j 0x80090b34
 nop'''
Path('ghidra/assembly/frida_select_costumes.s').write_text(select+'\n')
put(0x8002da6c,asm(0x8002da6c,select))
put(0x80096e00,asm(0x80096e00,'j 0x8002da6c\nnop'),name='Character Select')
Path('notes/frida_port_research/alternate_ghidra_plan.json').write_text(json.dumps(changes,indent=2))
print({k:len(v) for k,v in changes.items()})
