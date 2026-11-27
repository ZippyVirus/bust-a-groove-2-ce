"""Port BAG1's ordinary-dance camera director, isolated in Frida's stage overlay.

Original instructions retain their branches, score framing, solo path selection,
interpolation, offsets and mirroring. BAG2 supplies the chart, dancers and clock.
The intro uses BAG1's stage path and decoder. BAG2 keeps special-event cameras.
"""
import struct
from pathlib import Path
from frida_extasm import ExtAssembler
import frida_reloc

ROOT = Path(__file__).resolve().parents[1]
START, END, DIRECTOR = 0x80016EA8, 0x80019774, 0x8001859C
STATE_START, STATE_END = 0x800612B0, 0x80061448
STATIC_START, STATIC_END = 0x8005143C, 0x80051B74


# BAG1's end-of-match event handlers: flag 0x100 win/lose shots, flag 0x200 Fever Time.
EVENTS_START, EVENTS_END = 0x80018CB4, 0x800196B0
# 2026-11-27: BAG1's dancer offset (80016B80) as a helper in the dead mode-3 range; its dispatch jal at 80019734 is nop'd
OFFSET_AT, OFFSET_END, MODE3_CALL = 0x80017EE8, 0x800182B0, 0x80019734
OFFSET_CALLS = (0x800189E0, 0x80018B20, 0x80017E94)   # the director's calls outside the event handlers
# BAG1's side animation records (800693A8), which BAG2 does not have: the win/lose handler's first
# lines hold both dancers' clips there. BAG2's own result poses run on their own.
BAG1_ONLY = (0x80018CF8, 0x80018CFC, 0x80018D08)


def build(base, song_timing=None, events_at=None, frozen=False):
    """events_at: where BAG1's event handlers go when the block's own range holds something else
    (Hamm's camera C). Their bytes are then report['events_code'] (hex) and the range here keeps
    only a jump there. frozen: the block Frida's and Hamm's frozen Studio baselines were generated
    with, event handlers removed; tools/bag1_event_camera.py puts them back as Studio edits."""
    import frida_stage_ovl as ov
    from build_frida_song import bag1_chart
    _, frames, beats, _ = bag1_chart() if song_timing is None else song_timing
    solo_ticks = (16 * frames + beats // 2) // beats
    exe = ov.bag1_exe()
    code = bytearray(exe[START - 0x80010000:END - 0x80010000])
    # BAG1's event handlers stay: every ported stage uses BAG1's win, lose and Fever cameras (user
    # requests 2026-11-02). With neither flag set they fall straight through to the epilogue.
    # (They were removed until then, with BAG2 owning those shots on these stages.)
    if frozen:
        for pc in range(EVENTS_START, EVENTS_END, 4):
            struct.pack_into('<I', code, pc - START, 0)
        for pc in (EVENTS_START, 0x800189C4):
            struct.pack_into('<I', code, pc - START, 0x08000000 | ((EVENTS_END >> 2) & 0x3FFFFFF))
    for pc in BAG1_ONLY if not frozen else ():
        struct.pack_into('<I', code, pc - START, 0)
    # BAG1's Fever close-up targets (80019368..800193B0), 2026-11-27 (BAG1_CAMERA.md item 5, RECIPES.md 5b): rand() % 3
    # -> standing y + hip, head node, chest node. BAG1 nodes are inline (char + 0x14 + i * 0x100, y + 0x44); BAG2's are
    # *(actor + 0x28) + i * 0xB0, y + 0x44. (Until 2026-11-27 all three targets were the body one: `move v1, zero`.)
    # BAG1 field offsets on purpose: the field loop below maps 0x43CC/0x43DC/0x36F2/0x36F3, the jump loop the `j`.
    if not frozen:
        old = (0x00431823, 0x10600005, 0x24020001, 0x10620007, 0x00000000, 0x080064E8, 0x00000000, 0x8E0343CC,
               0x8E0243DC, 0x080064ED, 0x00629021, 0x920236F2, 0x080064EB, 0x00021200, 0x920236F3, 0x00000000,
               0x00021200, 0x02021021, 0x8C520058)
        new = (0x00431823,   # subu v1, v0, v1        r = rand() % 3 (BAG1)
               0x14600005,   # bnez v1, 80019384
               0x24020001,   # addiu v0, zero, 1
               0x8E0343CC,   # lw v1, 0x43CC(s0)      r 0: standing y (-> 0x1528)
               0x8E0243DC,   # lw v0, 0x43DC(s0)      + hip height (-> 0x1538)
               0x080064ED,   # j 800193B4
               0x00629021,   # addu s2, v1, v0
               0x10620002,   # 80019384 beq v1, v0, 80019390
               0x920236F2,   # lbu v0, 0x36F2(s0)     head node index (-> 0x80A)
               0x920236F3,   # lbu v0, 0x36F3(s0)     r 2: chest node index (-> 0x80B)
               0x8E030028,   # 80019390 lw v1, 0x28(s0)   BAG2 node array
               0x00024880,   # sll t1, v0, 2
               0x01224821,   # addu t1, t1, v0        5i
               0x00094840,   # sll t1, t1, 1          10i
               0x01224821,   # addu t1, t1, v0        11i
               0x00094900,   # sll t1, t1, 4          i * 0xB0
               0x01234821,   # addu t1, t1, v1
               0x8D320044,   # lw s2, 0x44(t1)        node translation y
               0x00000000)   # nop
        assert struct.unpack_from('<19I', code, 0x80019368 - START) == old
        struct.pack_into('<19I', code, 0x80019368 - START, *new)
    state = base + len(code)
    static = state + 0x200
    extras = static + STATIC_END - STATIC_START
    wrapper = extras + 0x100
    def addr(old):
        if events_at is not None and EVENTS_START <= old < EVENTS_END:
            return events_at + old - EVENTS_START
        return base + old - START
    shadow = lambda old: state + old - STATE_START
    # Private globals: flags, common-object pointer, mode and beat times.
    variables = {
        0x80068704: extras, 0x80061548: extras + 4,
        0x80061560: extras + 8, 0x80068458: extras + 0x70,
        0x8006872A: extras + 0xC,
        0x800774E0: 0x8006EE84, 0x80097A68: extras + 0xE0,
        0x80054394: extras + 0xB0,
    }
    def remap(old):
        if STATE_START <= old < STATE_END:
            return shadow(old)
        if STATIC_START <= old < STATIC_END:
            return static + old - STATIC_START
        if 0x80068740 <= old < 0x80068748:
            return extras + 0x20 + old - 0x80068740
        if 0x80068758 <= old < 0x80068780:
            return extras + 0x40 + old - 0x80068758
        if 0x80068458 <= old <= 0x80068478:
            return extras + 0x70 + old - 0x80068458
        if old in variables:
            return variables[old]
        return ov.remap(old)
    mem = ov.Mem(START, bytes(code))
    entries = [START, 0x8001705C, 0x800173D4, 0x80017EE8,
               0x800182B0, 0x8001845C, 0x80018504, 0x80018524,
               0x80018550, 0x8001857C, DIRECTOR]
    uses, _, _ = frida_reloc.analyse(mem, entries, START, END)
    pairs = {}
    for kind, pc, defs, old, op in uses:
        if kind == 'memoff' or not 0x80010000 <= old < 0x80100000:
            continue
        new = remap(old)
        assert new is not None, f'camera unmapped {pc:08X} -> {old:08X}'
        for hi in defs:
            pairs.setdefault(hi, []).append((pc, new))
    for hi, uses in pairs.items():
        highs = {((new + 0x8000) >> 16) & 0xFFFF for _, new in uses}
        assert len(highs) == 1, (hex(hi), uses)
        w = struct.unpack_from('<I', code, hi - START)[0]
        struct.pack_into('<I', code, hi - START, (w & 0xFFFF0000) | highs.pop())
        for pc, new in uses:
            w = struct.unpack_from('<I', code, pc - START)[0]
            struct.pack_into('<I', code, pc - START, (w & 0xFFFF0000) | (new & 0xFFFF))
    # External SDK helpers and character accessors.
    angle = wrapper  # assembled first, followed by the per-frame wrapper
    # 2026-11-27 (BAG1_CAMERA.md items 6/7): BAG1's dancer offset 80016B80 is the helper below (spawn, pair midpoint),
    # not BAG2's Actor_GetWorldCenter 80013FC4 (the live anchor; BAG2's pair midpoint only for raw ids 10/14).
    # Frozen builds (Frida's and Hamm's Studio baselines) stay as they were; their copies take the helper as edits
    # (tools/bag1_event_camera.py).
    calls = {**ov.CALLS, 0x80016B80: 0x80013FC4 if frozen else addr(OFFSET_AT),
             0x80016C1C: angle, 0x80016CD4: 0x80017A50,
             0x8004A7CC: 0x800479DC, 0x8004A5EC: 0x8004543C,
             0x80015E24: 0x800128CC, 0x8004AE2C: 0x80045D7C}
    fields = {0x43C8: 0x1524, 0x43CC: 0x1528, 0x43DC: 0x1538, 0x43F0: 0x154C,
              0x3708: 0x824, 0x370C: 0x828,
              0x36F2: 0x80A, 0x36F3: 0x80B}
    for off in range(0, len(code), 4):
        w = struct.unpack_from('<I', code, off)[0]
        op, imm = w >> 26, w & 0xFFFF
        if op in (2, 3):
            target = 0x80000000 | (w & 0x3FFFFFF) << 2
            new = addr(target) if START <= target < END else calls.get(target)
            assert new is not None, f'camera unknown jump {START + off:08X}->{target:08X}'
            w = (op << 26) | ((new >> 2) & 0x3FFFFFF)
        elif op in (35, 37, 36) and imm in fields:
            w = (w & 0xFFFF0000) | fields[imm]
        elif op == 36 and imm in (2, 5):  # BAG1 character id / special-size flag
            w = (w & 0xFFFF0000) | (imm + 2)
        struct.pack_into('<I', code, off, w)
    # BAG1 80016B80 (the dancer offset), 2026-11-27 (BAG1_CAMERA.md items 6/7, RECIPES.md), in the dead mode-3 range
    # (80017EE8..800182AF: only 80018550 starts mode 3 and nothing calls it). BAG1 returns the spawn (+0x36F4, written
    # once at init); here BAG2's spawn +0x1524.., or during Fever (flags 0x200) the live +0x810 that
    # bag1_fever_centre.h follows. A pair (BRANCH 80028A00 [id] 10 or 14: the alien pairs, Capoeira (1G) through his
    # roster slot): BAG1's midpoint, (2 * source + companion.pos - main.pos) >> 1 per axis. After the field loop,
    # which would turn the helper's `lbu 5(a0)` into +7.
    if not frozen:
        o = ExtAssembler(addr(OFFSET_AT))
        o.add(f'''
        la    t3, {extras}
        lw    t3, 0(t3)
        addiu t4, a0, 0x1524
        andi  t3, t3, 0x200
        beq   t3, zero, offset_from
        nop
        addiu t4, a0, 0x810
    offset_from:
        lw    t0, 0(t4)
        lw    t1, 4(t4)
        lw    t2, 8(t4)
        lbu   t3, 4(a0)
        la    t4, 0x80028a00
        addu  t4, t4, t3
        lbu   t3, 0(t4)
        li    t4, 14
        ori   t3, t3, 4
        bne   t3, t4, offset_store
        lbu   t3, 5(a0)
        la    t4, 0x80060e34
        sll   t3, t3, 3
        addu  t4, t4, t3
        lw    t4, 0(t4)
        nop
        beq   t4, zero, offset_store
        nop
        lw    t5, 0x810(t4)
        lw    t6, 0x810(a0)
        sll   t0, t0, 1
        addu  t0, t0, t5
        subu  t0, t0, t6
        sra   t0, t0, 1
        lw    t5, 0x814(t4)
        lw    t6, 0x814(a0)
        sll   t1, t1, 1
        addu  t1, t1, t5
        subu  t1, t1, t6
        sra   t1, t1, 1
        lw    t5, 0x818(t4)
        lw    t6, 0x818(a0)
        sll   t2, t2, 1
        addu  t2, t2, t5
        subu  t2, t2, t6
        sra   t2, t2, 1
    offset_store:
        sw    t0, 0(a1)
        sw    t1, 4(a1)
        jr    ra
        sw    t2, 8(a1)
    ''')
        helper = o.finish()
        assert len(helper) <= OFFSET_END - OFFSET_AT, len(helper)
        code[OFFSET_AT - START:OFFSET_AT - START + len(helper)] = helper
        code[OFFSET_AT - START + len(helper):OFFSET_END - START] = bytes(OFFSET_END - OFFSET_AT - len(helper))
        # mode 3 is never set, but its dispatch must not reach the helper with a0 = 0: 80019734 `jal 80017EE8` -> nop
        assert struct.unpack_from('<I', code, MODE3_CALL - START)[0] == 0x0C000000 | (addr(OFFSET_AT) >> 2) & 0x3FFFFFF
        struct.pack_into('<I', code, MODE3_CALL - START, 0)
    events_code = b''
    if events_at is not None:
        # Moved: their relative branches to the epilogue (800196B0, 800196B4) land on this tail, and
        # the director's relative branch to 80018CB4 lands on the jump left in place.
        n = EVENTS_END - EVENTS_START
        at = EVENTS_START - START
        for off in range(at, at + n, 4):
            w = struct.unpack_from('<I', code, off)[0]
            op = w >> 26
            if op in (1, 4, 5, 6, 7):
                imm = w & 0xFFFF
                target = START + off + 4 + ((imm - 0x10000 if imm & 0x8000 else imm) << 2)
                assert EVENTS_START <= target <= 0x800196B4, f'{START + off:08X} branches out to {target:08X}'
        events_code = bytes(code[at:at + n]) + bytes(code[EVENTS_END - START:EVENTS_END - START + 4]) + \
            struct.pack('<II', 0x08000000 | ((addr(0x800196B4) >> 2) & 0x3FFFFFF), 0)
        code[at:at + n] = struct.pack('<II', 0x08000000 | ((events_at >> 2) & 0x3FFFFFF), 0) + bytes(n - 8)
    a = ExtAssembler(wrapper)
    a.add(f'''
angle:
    la t0, {shadow(0x80061418)}
    la t1, 0x8005e538
    lw t2, 0(t0)
    lw t3, 4(t0)
    lw t4, 8(t0)
    sw t2, 0(t1)
    sw t3, 4(t1)
    sw t4, 8(t1)
    la t0, {shadow(0x80061398)}
    la a0, 0x8005e4a8
    lw t2, 0(t0)
    lw t3, 4(t0)
    lw t4, 8(t0)
    sw t2, 0(a0)
    sw t3, 4(a0)
    sw t4, 8(a0)
    la t0, {shadow(0x80061438)}
    lw t1, 0(t0)
    lui t2, 0x8006
    sw t1, -0x1aa0(t2)
    j 0x80017998
    nop
frame:
    addiu sp, sp, -24
    sw ra, 16(sp)
    lui t0, 0x8006
    lui t1, 0x8009
    lw t1, -0x5cac(t1)       # XA frame clock; 5F7C0 is a beat index
    lh t4, -0x4a6(t0)        # first chart beat, including the XA intro
    nop
    slt t1, t1, t4
    bne t1, zero, intro
    nop
    lh t1, -0x426(t0)          # song beat, negative during fly-in
    lbu t2, -0x450(t0)        # extra dance mode (Fever / shared special)
    bltz t1, native
    nop
    bne t2, zero, native
    nop
    lbu t2, -0x436(t0)        # BAG2 attack camera
    nop
    bne t2, zero, native
    nop
    lbu t2, -0x37f(t0)        # special-event camera active
    nop
    bne t2, zero, native
    nop
    la t3, {extras}
    lbu t2, -0x4b6(t0)        # BAG2 chart type: 1=P1 solo, 2=P2 solo, 3=both
    nop
    sltiu t4, t2, 3
    bne t4, zero, chart
    nop
    move t2, zero             # BAG1 both-dance type is zero
chart:
    sll t2, t2, 2
    sw t2, 0(t3)
    lw t1, -0x418(t0)
    lw t2, -0x414(t0)
    sll t4, t1, 1
    addu t1, t1, t4           # BAG1 score units, consistent with hype conversion
    sll t4, t2, 1
    addu t2, t2, t4
    sw t1, 0x20(t3)
    sw t2, 0x24(t3)
    lui t0, 0x8009
    lw t0, -0x5d38(t0)        # stage object
    nop
    lw t0, 0xa4(t0)          # BAG2 path pointer list
    addiu t1, t3, 0x18
    sw t1, 4(t3)             # fake BAG1 common object
    addiu t0, t0, 4          # skip stage intro, common paths retain BAG1 indices
    sw t0, 0x1c(t3)
    lui t0, 0x8006
    li t1, {solo_ticks}      # BAG1 beat-time[16]-beat-time[0], rounded as in the game
    sh zero, 0x70(t3)
    sh t1, 0x90(t3)
    la t0, {shadow(0x800613B0)}
    lw t1, 0(t0)
    nop
    bne t1, zero, run
    nop
    la t0, 0x8005e538
    la t1, {shadow(0x80061418)}
    lw t2, 0(t0)
    lw t3, 4(t0)
    lw t4, 8(t0)
    sw t2, 0(t1)
    sw t3, 4(t1)
    sw t4, 8(t1)
    la t0, 0x8005e4a8
    la t1, {shadow(0x80061398)}
    lw t2, 0(t0)
    lw t3, 4(t0)
    lw t4, 8(t0)
    sw t2, 0(t1)
    sw t3, 4(t1)
    sw t4, 8(t1)
run:
    jal {addr(DIRECTOR)}
    nop
    b done
    nop
native:
    jal 0x80017a50
    nop
    b done
    nop
intro:
    # Decode BAG1's 150-frame intro directly with its original framing.
    lui t0, 0x8009
    lw t0, -0x5d38(t0)
    la t1, {extras + 0xF0}
    lw t0, 0xa4(t0)
    lw a1, 0(t1)
    lw a0, 0(t0)
    nop
    jal {addr(START)}
    nop
    jal angle
    nop
    jal 0x80017a50
    nop
    la t0, {extras + 0xF0}
    lw t1, 0(t0)
    lui t2, 0x8007
    lw t2, -0x1174(t2)
    nop
    addu t1, t1, t2
    sltiu t2, t1, 150
    bne t2, zero, intro_store
    nop
    addiu t1, zero, 149
intro_store:
    sw t1, 0(t0)
done:
    lw ra, 16(sp)
    nop
    jr ra
    addiu sp, sp, 24
''')
    blob = bytes(code) + bytes(0x200) + exe[STATIC_START - 0x80010000:STATIC_END - 0x80010000] + bytes(0x100) + a.finish()
    return blob, a.labels['frame'], {'base': hex(base), 'state': hex(state), 'frame': hex(a.labels['frame']),
                                     'angle': hex(a.labels['angle']), 'extras': hex(extras), 'solo_ticks': solo_ticks,
                                     'bytes': len(blob), 'relocated_pairs': len(pairs),
                                     'events': hex(addr(EVENTS_START)), 'events_code': events_code.hex()}
