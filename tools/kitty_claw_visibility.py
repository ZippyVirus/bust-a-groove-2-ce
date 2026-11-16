"""New CE hold policy, imported as guarded Kitty instructions in Studio.

The original hold writes both victim anchors before raising the claw, and its
release waits on the native control timer. Keep those operations and timers.
On a ported stage, crossing the native 3000 ceiling instead parks the claw at
a far offscreen height (PORTED_PARK_Y=20000; native stage 11 uses 7000). A larger gradual ceiling alone can
outlast a short attack and leave the victim visible. Native stages retain
their3000/7000 ceilings. See decomp/kitty/readable/claw_hold_excerpt.c.
"""
import struct
from frida_extasm import ExtAssembler

NATIVE_CAMERA_CALL=0x0C005E94
# Ported (BAG1-camera) stages: the claw parks here instead of 7000. BAG1 cameras frame more of the sky, so the
# native stage-11 height (7000) left the victim visible along the top edge (2026-11-13, Kitty-N on a 1G stage).
PORTED_PARK_Y=20000
VARIANTS={
 'Kitty-N - Costume 1 - P1':(0x801CE6AC,0x801CE618,0x2CA6,0x2CA7),
 'Kitty-N - Costume 2 - P1':(0x801CE6AC,0x801CE618,0x2CA6,0x2CA7),
 'Kitty-N - Costume 1 - P2':(0x801D54C8,0x801D5434,0x7EFA,0x7EFB),
 'Kitty-N - Costume 2 - P2':(0x801D54C8,0x801D5434,0x7EFA,0x7EFB),
}
SIZE=0xB0  # stop before the original tail's lui v1,0x801D

def code(name):
    base,branch,done,arg=VARIANTS[name]
    a=ExtAssembler(base)
    a.add(f'''
    lui a0, 0x8009
    move s4, a0
    lh v0, 0x1a(a2)
    lhu v1, 0x0a(a2)
    lw a1, -0x5d38(a0)
    sll v0, v0, 1
    addu a0, v1, v0
    sh a0, 0x0a(a2)
    sh a0, 0x12(a2)
    sll a0, a0, 16
    sra a0, a0, 16
    lbu v1, 0(a1)
    li v0, 7000
    li a1, 11
    beq v1, a1, clamp
    lui a1, 0x8001
    li v0, 3000
clamp:
    slt v1, v0, a0
    beq v1, zero, cleanup
    nop
    lw a0, 0x3e18(a1)
    lui v1, 0x0c00
    ori v1, v1, 0x5e94
    beq a0, v1, store
    nop
    li v0, {PORTED_PARK_Y}
store:
    j cleanup
    sh v0, 0x0a(a2)
release:
    lui v0, 0x8009
    move s4, v0
    lw v0, -0x5d38(v0)
    nop
    lbu v0, 0(v0)
    li v1, 11
    bne v0, v1, off
    li v1, 7
    sh v1, 0x40(a0)
    li v1, 1
    beq zero, zero, cleanup
    sb v1, {arg}(s2)
off:
    sb zero, 0x44(a0)
cleanup:
    sb zero, {done}(s2)
    nop
    nop
''')
    blob=a.finish()
    assert len(blob)==SIZE,(name,len(blob))
    return blob,a.labels['release']

def patches(name):
    base,branch,_,_=VARIANTS[name]
    blob,release=code(name)
    displacement=(release-(branch+4))//4
    return {base:blob,branch:struct.pack('<I',0x18600000|(displacement&65535))}
