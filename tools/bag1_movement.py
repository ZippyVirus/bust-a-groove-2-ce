"""Shared resident movement policy for every imported BAG1 character.

Imported = a Heat costume 2+ (Frida, Hamm: only Heat has costumes 2+) or a native
added id 19+ (Pinky = 21). Retail ids 0..18 with costumes 0/1 keep the engine paths.

Both anchor recomputation at clip changes and the native distance clamp can
move a dancer's permanent anchor. BAG1 clips keep their local root motion;
neither routine should accumulate that motion into the stage anchor. Retail
characters, including Heat costumes 0/1, retain the original engine behavior.
Existing mapped bytes are imported with guarded Studio edits, never regenerated.
"""
from frida_extasm import ExtAssembler

ANCHOR_HOOK,ANCHOR_GUARD=0x8002A7DC,0x8002DA08
CLAMP_HOOK,CLAMP_GUARD=0x8002A858,0x8002DA34

def asm(address,source):
    a=ExtAssembler(address);a.add(source);return a.finish()

def patches():
    # native iff costume < 2 and id < 19. The native prologue's stack step sits in the
    # branch delay slot; the imported path undoes it on return.
    anchor=asm(ANCHOR_GUARD,'''lbu t0, 4(a0)
 lbu t1, 6(a0)
 sltiu t0, t0, 19
 sltiu t1, t1, 2
 and t1, t1, t0
 bne t1, zero, native
 addiu sp, sp, -48
 jr ra
 addiu sp, sp, 48
native:
 j 0x8002a7e4
 sw s0, 40(sp)
''')
    clamp=asm(CLAMP_GUARD,'''lbu t0, -0x80c(a1)
 lbu t1, -0x80a(a1)
 sltiu t0, t0, 19
 sltiu t1, t1, 2
 and t1, t1, t0
 beq t1, zero, done
 addiu sp, sp, -56
 j 0x8002a860
 sw ra, 52(sp)
done:
 jr ra
 addiu sp, sp, 56
''')
    assert len(anchor)==44 and len(clamp)==44
    return {ANCHOR_HOOK:asm(ANCHOR_HOOK,f'j {ANCHOR_GUARD}\nnop'),
            ANCHOR_GUARD:anchor,
            CLAMP_HOOK:asm(CLAMP_HOOK,f'j {CLAMP_GUARD}\nnop'),
            CLAMP_GUARD:clamp}
