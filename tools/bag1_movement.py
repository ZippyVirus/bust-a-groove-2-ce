"""Shared resident movement policy for every imported BAG1 character.

Imported = a Heat costume 2+ (Frida, Hamm: only Heat has costumes 2+) or a native
added id 19+ (Pinky = 21). Retail ids 0..18 with costumes 0/1 keep the engine paths.

BAG1 (2026-10-29 research, notes/pinky_port/PORTING_LOG.md): at a clip change BAG1
80031574 folds the clip's end-of-clip root motion into the anchor, exactly as BAG2's
rebase 8002A7DC does, so every dancer now runs the native rebase (skipping it made
ported dancers snap back to spawn at each clip change after a travelling finisher).
BAG1's distance limit 8003161C is soft: outside radius 480 of spawn the anchor is pulled
back by 1/32 of the offset per update. BAG2's 8002A858 is a hard clamp (440) centred on
the unframed spawn, which made ported dancers drift. Ported dancers therefore take
Bag1Actor_SoftClamp (decomp/main_executable/readable/bag1_soft_clamp.c, installed at
800403E0 by the final link, tools/bag1_soft_clamp.py) from the clamp guard.
Existing mapped bytes are imported with guarded Studio edits, never regenerated.
"""
from frida_extasm import ExtAssembler

ANCHOR_HOOK,ANCHOR_GUARD=0x8002A7DC,0x8002DA08
CLAMP_HOOK,CLAMP_GUARD=0x8002A858,0x8002DA20   # 8002DA34 until 2026-11-02; grew into the retired guard

def asm(address,source):
    a=ExtAssembler(address);a.add(source);return a.finish()

ANCHOR_NATIVE=bytes.fromhex('d0ffbd272800b0af')   # retail 8002A7DC: addiu sp,sp,-48 ; sw s0,40(sp)
SOFT_CLAMP=0x800403E0

def patches():
    # Clamp guard: native iff costume < 2, id < 19 and the native stage camera is installed.
    # On a BAG1-framed stage the spawn is +-784 and the origin (ctrl+0x28) stays +-520, so a BAG2
    # dancer's hard clamp sat off-centre. Every dancer on a ported stage takes BAG1's limit.
    # Spawn != origin is not a stage test: the ending script deliberately moves the clamp origin
    # (Kitty timer2136: originZ=-4550, spawnZ=0). Soft-clamping that pose pulls her to the old spawn.
    # Reuse the installed-camera predicate already used by BAG1 Fever. The hook's jump delay slot
    # performs the native stack step; the guard's branch delay slot saves ra. The soft path undoes
    # the stack step and enters the soft clamp with the clamp's own arguments
    # (a1 = actor + 0x810).
    clamp=asm(CLAMP_GUARD,f'''lbu t0, -0x80c(a1)
 lbu t1, -0x80a(a1)
 lui t2, 0x8001
 lw t2, 0x3e18(t2)
 lui t3, 0x0c00
 ori t3, t3, 0x5e94
 sltiu t0, t0, 19
 sltiu t1, t1, 2
 and t1, t1, t0
 xor t2, t2, t3
 sltiu t2, t2, 1
 and t1, t1, t2
 bne t1, zero, 0x8002a860
 sw ra, 52(sp)
 j {SOFT_CLAMP}
 addiu sp, sp, 56
''')
    assert len(clamp)==64
    # The retired anchor guard's first five words hold tools/port_clip_reset.py's stub since 2026-11-27 (Strike (1G)'s
    # clip-start prop reset); only its last word is still checked as free.
    import port_clip_reset
    reused=port_clip_reset.STUB+4*len(port_clip_reset.STUB_WORDS)
    assert port_clip_reset.STUB==ANCHOR_GUARD and reused<=CLAMP_GUARD
    return {ANCHOR_HOOK:ANCHOR_NATIVE,              # every dancer rebases (as BAG1)
            reused:bytes(CLAMP_GUARD-reused),       # rest of the retired anchor guard
            CLAMP_HOOK:asm(CLAMP_HOOK,f'j {CLAMP_GUARD}\naddiu sp, sp, -56'),
            CLAMP_GUARD:clamp}
