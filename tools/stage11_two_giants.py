"""Two giant Robo-Zs on BAG2 Robo-Z Gold's stage (stage 11, g_Stage11Side -1): placement, travel and water. NEW CE.

User (2026-11-16/17): "the water effects by the feet need to be corrected for both sides. they are also too close to
each other"; "The giants probably need to be closer together, but while taking normal steps to ensure they stay within
the pill box".

Runtime findings (notes/robo_stage_fixes_20261116/HANDOFF.md, runtime gseat / gsplash):
- A giant's root position (actor +0x14B8 anchor, +0x810 node 0) is drawn further from the stage centre than its value
  (splash markers, runtime/shots/sheet_k.png: a splash at foot + 0.5 x node-0 lands under the drawn foot). The 2026-11-15 layout (roots near 0, separation in the base matrix +0x14D8 = -/+1100 world)
  therefore drew every step magnified and let the giants cross, and effects / Robo-Z Gold's reticle, which use the
  root values, landed near the centre.
- With the separation in the dancers' own positions (control centre ctrl+0x28 [80060CC8 + side * 0x98], anchor +0x14B8,
  spawn +0x1524) and the base matrix at x 0, the executable's effects and Gold's attack land on the other giant.
- The footsteps (801E5570, called by the per-frame update 801DB990 at 801DBCE8) run for one actor only
  (actor[g_Stage11Side == 1]); their splash particles (pool 801E972C, 15 x 156 bytes, drawn in world space by
  801E5C7C) sit at the foot node's value, i.e. nearer the centre than the drawn foot.

Installed in Robo-Z Gold's stage overlay (Studio component 'Robo-Z Gold'); none of it runs unless g_Stage11Side is -1:
- Stage11_Place 'both' arm (robo1_studio.place_words): base matrix x 0 for both giants, P1 seated at -SEAT_X and P2 at
  +SEAT_X in all three position fields.
- frame() replaces the per-frame callback's call of the update (801E6078 jal 801DB990). Two giants: each frame it
  serves ONE giant, alternately, with g_Stage11Side = 0 or 1 for that call, so the footsteps run for both giants;
  swap() keeps the footstep counters 801E6812/14/16 per giant (stash). Then both anchors are kept inside +-TRAVEL of
  their seat in x and z (clamp(); normal-size steps on screen), and the splashes spawned this frame (timer +138 equal
  to one frame's advance) move out to the served giant's drawn root: + OFFSET_K / 4096 x its node-0 x.
Single giant (side 0 / 1) runs the retail update unchanged.
"""
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
STAGE11 = 'Robo-Z Gold'
SIDE_LO = -0x5F74                     # g_Stage11Side 801EA08C = 0x801F0000 - 0x5F74
SEAT_X = 600                          # local units each side of the centre
TRAVEL = 150                          # anchor box half-size, local units
OFFSET_K = 0x800                      # 0.5 * 4096: drawn root (about 1.5 x, runtime calibration) minus the value
UPDATE, FEET, PUFF_COUNTER = 0x801DB990, 0x801E5570, 0x801E65CC
PUFF_POS, PUFF_POS_END = 0x801DB954 + 0x200, 0x801DBB78   # 801DBB54..801DBB77: the puff's position (9 words)
FRAME_CALL = 0x801E6078               # jal 801DB990 in the stage's per-frame callback 801E6070
POOL = 0x801E972C
# The rewritten INIT view block (robo1_studio.view_words) falls through its zero tail to 801DB4C8 (runtime 2026-11-17:
# code placed there ran at stage load and hung it). REGION_A starts with `j 801DB4C8; nop`, the code after it.
VIEW_TAIL, VIEW_END = 0x801DB46C, 0x801DB4C8
REGION_A = (VIEW_TAIL + 8, VIEW_END)


def hi(a):
    return ((a + 0x8000) >> 16) & 0xFFFF


def lo(a):
    return a - (((a + 0x8000) >> 16) << 16)


def region_b():
    """Zero tail of the rewritten light mirror, after the 7-word thunks (robo1_studio)."""
    import robo1_studio as S
    return S.mirror_end(), S.MIRROR_END


def region_a_source():
    """clamp() (REGION_A): a0 = actor, a1 = seat x. Keeps anchor x (+0x14B8) in seat +- TRAVEL and z (+0x14C0) in
    0 +- TRAVEL. The stash (8 bytes) follows it."""
    return f'''
clamp:
    addiu a0, a0, 0x14B8
    addiu t3, zero, 2
clampl:
    lw v0, 0(a0)
    addiu t1, a1, {-TRAVEL}
    slt t0, v0, t1
    bne t0, zero, clampw
    addiu t2, a1, {TRAVEL}
    slt t0, t2, v0
    beq t0, zero, clampn
    move t1, t2
clampw:
    sw t1, 0(a0)
clampn:
    addiu t3, t3, -1
    addiu a0, a0, 8
    bne t3, zero, clampl
    move a1, zero
    jr ra
    nop
'''


def frame_source(clamp_at, stash):
    """frame() and swap() (REGION_B). stash: word = the other giant's 801E6814/16, halfword = its 801E6812, halfword =
    parity (the giant served this frame), halfword = its puff counter 801E65CC."""
    parity = stash + 6
    return f'''
frame:
    lui t0, 0x801F
    lb t1, {SIDE_LO}(t0)
    lui t2, {hi(parity)}
    bgez t1, 0x{UPDATE:08X}
    lhu t3, {lo(parity)}(t2)
    addiu sp, sp, -24
    sw ra, 16(sp)
    sw s0, 20(sp)
    xori s0, t3, 1
    jal swap
    sh s0, {lo(parity)}(t2)
    jal 0x{UPDATE:08X}
    sb s0, {SIDE_LO}(t0)
    lui t0, 0x801F
    addiu t1, zero, -1
    sb t1, {SIDE_LO}(t0)
    lui t5, 0x8006
    lw a0, 0x0E30(t5)
    jal 0x{clamp_at:08X}
    addiu a1, zero, {-SEAT_X}
    lw a0, 0x0E38(t5)
    jal 0x{clamp_at:08X}
    addiu a1, zero, {SEAT_X}
    lw a0, 0x0E30(t5)
    beq s0, zero, served
    lui t1, 0x8007
    lw a0, 0x0E38(t5)
served:
    lw t1, -4468(t1)
    lw t3, 0x810(a0)
    ori t2, zero, {OFFSET_K}
    mult t3, t2
    sll t1, t1, 5
    lui a1, 0x801F
    addiu a1, a1, {POOL - 0x801F0000}
    addiu a2, zero, 15
    mflo t3
    sra t3, t3, 12
pool:
    lbu v0, 151(a1)
    lh v1, 138(a1)
    beq v0, zero, next
    lhu v0, 0(a1)
    bne v1, t1, next
    addu v0, v0, t3
    sh v0, 0(a1)
next:
    addiu a2, a2, -1
    bne a2, zero, pool
    addiu a1, a1, 156
    lw ra, 16(sp)
    lw s0, 20(sp)
    jr ra
    addiu sp, sp, 24
swap:
    lui t1, 0x801E
    lui t2, {hi(stash)}
    lw v0, 0x6814(t1)
    lw v1, {lo(stash)}(t2)
    sw v0, {lo(stash)}(t2)
    sw v1, 0x6814(t1)
    lhu v0, 0x6812(t1)
    lhu v1, {lo(stash) + 4}(t2)
    sh v0, {lo(stash) + 4}(t2)
    sh v1, 0x6812(t1)
    lhu v0, {PUFF_COUNTER - 0x801E0000}(t1)
    lhu v1, {lo(stash) + 8}(t2)
    sh v0, {lo(stash) + 8}(t2)
    jr ra
    sh v1, {PUFF_COUNTER - 0x801E0000}(t1)
'''


def seat_source(set_base, epi):
    """Stage11_Place's 'both' arm (robo1_studio.place_words): base matrix x 0 for both giants (the identity matrix is
    at sp+0x30, its x at sp+0x44), then each giant's control centre, anchor and spawn x at its seat."""
    return f'''
    sw zero, 0x44(sp)
    move a0, zero
    jal 0x{set_base:08X}
    addiu a1, sp, 0x30
    addiu a0, zero, 1
    jal 0x{set_base:08X}
    addiu a1, sp, 0x30
    lui t0, 0x8006
    lw t1, 0x0E30(t0)
    lw t2, 0x0E38(t0)
    addiu t3, zero, {-SEAT_X}
    sw t3, 0x0CF0(t0)
    sw t3, 0x14B8(t1)
    sw t3, 0x1524(t1)
    addiu t3, zero, {SEAT_X}
    sw t3, 0x0D88(t0)
    sw t3, 0x14B8(t2)
    j 0x{epi:08X}
    sw t3, 0x1524(t2)
'''


def assemble(at, source):
    from frida_extasm import ExtAssembler
    a = ExtAssembler(at)
    a.add(source)
    return a.finish(), a.labels


def seat_words(at, set_base, epi):
    return assemble(at, seat_source(set_base, epi))[0]


def build():
    """Code for REGION_A (clamp + stash) and REGION_B (frame + swap); routine addresses."""
    code_a, la = assemble(REGION_A[0], region_a_source())
    stash = REGION_A[0] + len(code_a)
    region_a = code_a + bytes(12)                    # stash: 801E6814/16, 801E6812, parity, 801E65CC
    if REGION_A[0] + len(region_a) > REGION_A[1]:
        raise ValueError(f'two-giant clamp: {len(region_a)} bytes for {REGION_A[1] - REGION_A[0]}')
    start, end = region_b()
    frame, lf = assemble(start, frame_source(la['clamp'], stash))
    if start + len(frame) > end:
        raise ValueError(f'two-giant frame(): {len(frame)} bytes for {end - start}')
    return dict(region_a=region_a, frame=frame, clamp=la['clamp'], swap=lf['swap'], stash=stash, frame_at=lf['frame'],
                region_b=(start, end))


def puff_retail():
    """801DBB54..801DBB77 retail: (x, x, x) from the giant's anchor x (+0x14B8 low half)."""
    return struct.pack('<9I', 0x948314B8, 0, 0xA7A30010, 0x948214B8, 0, 0xA7A20012, 0x948314B8, 0, 0xA7A30014)


def puff_words():
    """The puff at the giant's drawn feet: (1.5 x anchor x, 0 = water, anchor z). NEW CE 2026-11-17 (retail's (x, x, x)
    put it nearer the centre and as high above the water as the giant stood from the centre; its one giant
    stands near 0, where both agree)."""
    return assemble(PUFF_POS, f'''
    lw v1, 0x14B8(a0)
    ori v0, zero, {0x1000 + OFFSET_K}
    mult v1, v0
    lw v0, 0x14C0(a0)
    sh zero, 18(sp)
    sh v0, 20(sp)
    mflo v1
    sra v1, v1, 12
    sh v1, 16(sp)
''')[0]


def frame_call_word():
    return struct.pack('<I', 0x0C000000 | (region_b()[0] >> 2) & 0x3FFFFFF)


def edits(p):
    """Studio plan: the two regions (zero, or region B's old thunk tail) and the per-frame call. Run after
    robo1_studio.both_giant_edits (which shortens the thunks)."""
    b = build()
    skip = struct.pack('<II', 0x08000000 | (VIEW_END >> 2) & 0x3FFFFFF, 0)
    have = p.get(STAGE11, VIEW_TAIL, 8)
    if have != skip:
        assert have == bytes(8), f'{VIEW_TAIL:08X}: view block tail not free'
        p.put(STAGE11, VIEW_TAIL, skip, 'stage 11 INIT view block: jump over the two-giant helpers (NEW CE)', True)
    for (start, end), code in ((REGION_A, b['region_a']), (b['region_b'], b['frame'])):
        have = p.get(STAGE11, start, end - start)
        new = code + bytes(end - start - len(code))
        if have != new:
            p.put(STAGE11, start, new, 'two giants on stage 11: footsteps for both, travel box (NEW CE, '
                  'stage11_two_giants.py)', True)
    have = p.get(STAGE11, PUFF_POS, PUFF_POS_END - PUFF_POS)
    if have != puff_words():
        assert have == puff_retail(), f'{PUFF_POS:08X}: not the retail puff position'
        p.put(STAGE11, PUFF_POS, puff_words(), 'stage 11 giant puff at the drawn feet (NEW CE, stage11_two_giants.py)', True)
    have = p.get(STAGE11, FRAME_CALL, 4)
    new = frame_call_word()
    if have != new:
        assert have == struct.pack('<I', 0x0C000000 | (UPDATE >> 2) & 0x3FFFFFF), f'{FRAME_CALL:08X}: not jal 801DB990'
        p.put(STAGE11, FRAME_CALL, new, 'stage 11 per-frame update through stage11_two_giants.frame (NEW CE)', True)


if __name__ == '__main__':
    b = build()
    print({k: (hex(v) if isinstance(v, int) else (len(v) if isinstance(v, bytes) else v)) for k, v in b.items()})
