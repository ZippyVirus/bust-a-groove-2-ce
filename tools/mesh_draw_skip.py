"""Mesh draw dispatcher that skips empty primitive lists (USA exe, retail addresses).

The mesh draw dispatcher (exe 0x80029588, called per mesh by 0x80029DBC) transforms the mesh's
vertices, lights them, then calls all 32 primitive renderers 0x80036230-0x8003804C in a fixed
order, one call per primitive type, with 10 instructions of argument setup each. Every renderer
starts `beq a0, zero, exit / li t3, 0` and exits with `jr ra / move v0, a1`, so a call whose count
is 0 only returns the packet pointer unchanged. On Comet's stage about 91% of these calls are empty.

This replaces the call chain 0x80029740-0x80029C3F with the same 32 calls in the same order (read
from the original chain), each guarded by its count, so an empty type costs 4 instructions instead
of 14. Arguments, stack slots 0x10/0x14/0x18 and the returned packet pointer are produced exactly
as before. A first version looped over a table; its 9-instruction iteration barely beat the
original argument setup, so the calls are now unrolled.

usage: python tools/mesh_draw_skip.py [--ot-offset -0x1178] [--hex]
  --ot-offset: displacement of the ordering-table pointer from s2 (= 0x80070000). Retail and the
  Ghidra Studio use -0x1178 (0x8006EE88); the relinked CE build uses +0x328 (0x80070328).
"""
import argparse
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# extracted/ lives in the main checkout; a git worktree under .claude/worktrees/ has none
EXE = next(p / 'extracted' / 'USA' / 'SLUS_011.59' for p in (ROOT, *ROOT.parents)
           if (p / 'extracted' / 'USA' / 'SLUS_011.59').exists())
START, END, EPILOGUE = 0x80029740, 0x80029C40, 0x80029C40
RARE_CODE = 40                              # instructions of the loop over primitive types 10-31
CHAIN = START + 16                          # the renderer calls, after the "no renderers" test
COPY_LIMIT = 0x800296E0                     # tools/added_stages.py owns 800296E0-8002973F
RARE_TABLE = CHAIN + 4 * (90 + 21 + 2 + RARE_CODE)          # their 22 renderers
BOX_CULL = RARE_TABLE + 4 * 22              # 800299B0 CE_MeshBoxCull
BOX_CULL_WORDS = 66
PROLOGUE = 0x800295D8                       # mesh draw: nine slots to 800295FB (depth buffer choice)
FREE_TAIL = 0x80029B18                      # FREE_TAIL..END after CE_MeshBoxCull: tools/shorty_tunnel_clip.py (2026-11-26)
NO_RENDER = 0x844                           # free word of the mesh draw's frame: its third argument
NODE_CALL, NODE_ARG = 0x80029E5C, 0x80029EBC    # Stage_DrawNode: jal SetTransMatrix, the dead a2
NODE_FLAG = 0x1C                            # free word of Stage_DrawNode's frame
NODE_LIST = 0x80029F04                      # Stage_DrawNodeList, 33 slots to 80029F87
GUARD = 16                                  # pixels a bounding box must clear the picture by
REG = {n: i for i, n in enumerate(
    'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'
    .split())}


def word(exe, addr):
    return struct.unpack_from('<I', exe, addr - 0x80010000 + 0x800)[0]


def simm(w):
    return (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF


def original_chain(exe):
    """(count offset, list offset, renderer) per call, read from the retail call chain."""
    calls = []
    a = START
    while a < END:
        block = [word(exe, a + 4 * i) for i in range(10)]
        # move a1,v0 | lw a2,L(s0) | lw v0,ot(s2) | lui a3,1f80 | sw s1,10(sp) | sw s3,14(sp)
        # | lh a0,C(s0) | addiu v0,v0,-180 | jal R | sw v0,18(sp)   (first call: move a1,s7)
        assert block[1] >> 16 == 0x8E06 and block[6] >> 16 == 0x8604 and block[8] >> 26 == 3, hex(a)
        calls.append((simm(block[6]), simm(block[1]), 0x80000000 | (block[8] & 0x3FFFFFF) << 2))
        a += 40
    assert a == END and len(calls) == 32
    return calls


def i_type(op, rs, rt, imm):
    return op << 26 | REG[rs] << 21 | REG[rt] << 16 | imm & 0xFFFF


def r_type(rs, rt, rd, funct, shamt=0):
    return REG[rs] << 21 | REG[rt] << 16 | REG[rd] << 11 | shamt << 6 | funct


COPY_START = 0x80029624  # after the lighting call's delay slot; the copy loops end at START


def build_calls(exe, ot_offset):
    """Guarded renderer calls, 0x80029740-0x80029C3F, in the original call order.

    One 9-instruction block per primitive type. Empty type: lh count / lw list / beq / lui
    (4 instructions, 2 loads; the original spent 10 on argument setup plus 4 in the renderer).
    Non-empty type: the same arguments as the original call, with the ordering-table pointer re-read
    for every call as before. Stack slots 0x10/0x14 hold s1/s3 for every call in the original too; no
    renderer writes them (they save s0/s1 at 0-8(sp)), so they are stored once.
    Types 10-31 keep their counts in order at 0xC0-0xEB and are rarely used: when all 11 count words
    are 0, their 22 blocks are skipped with one test.
    """
    chain = original_chain(exe)
    assert [c for c, _, _ in chain[10:]] == list(range(0xC0, 0xEC, 2))
    # move v0, s7 / sw s1, 0x10(sp) and the load of t0 are at the end of build_copy
    code = [
        i_type(43, 'sp', 's3', 0x14),                             # sw    s3, 0x14(sp)  (was the copy code's last store)
        i_type(9, 't0', 't0', 1),                                 # addiu t0, t0, 1     the third argument + 1
        i_type(4, 't0', 'zero', (EPILOGUE - START - 12) // 4),    # beq   t0, zero, epilogue   (-1: off the picture;
        0,                                                        # nop                  v0 = the packet pointer)
    ]
    assert len(code) == (CHAIN - START) // 4

    def block(count, lst, func):
        return [
            i_type(33, 's0', 'a0', count),                        # lh    a0, count(s0)
            i_type(35, 's0', 'a2', lst),                          # lw    a2, list(s0)
            i_type(4, 'a0', 'zero', 6),                           # beq   a0, zero, next block
            i_type(15, 'zero', 'a3', 0x1F80),                     # lui   a3, 0x1f80
            i_type(35, 's2', 't3', ot_offset),                    # lw    t3, ot(s2)
            r_type('v0', 'zero', 'a1', 0x21),                     # move  a1, v0
            i_type(9, 't3', 't3', -0x180),                        # addiu t3, t3, -0x180
            3 << 26 | (func >> 2) & 0x3FFFFFF,                    # jal   renderer
            i_type(43, 'sp', 't3', 0x18),                         # sw    t3, 0x18(sp)
        ]

    for entry in chain[:10]:
        code += block(*entry)
    # t0 = OR of the 11 count words; loads alternate t1/t2 so each has one instruction before use
    words = list(range(0xC0, 0xEC, 4))
    test = [i_type(35, 's0', 't0', words[0]), i_type(35, 's0', 't1', words[1]),
            i_type(35, 's0', 't2', words[2])]
    regs = ['t1', 't2']
    for k, off in enumerate(words[3:]):
        test += [r_type('t0', regs[k % 2], 't0', 0x25),          # or    t0, t0, tN
                 i_type(35, 's0', regs[k % 2], off)]              # lw    tN, next word
    test += [r_type('t0', regs[len(words[3:]) % 2], 't0', 0x25),
             r_type('t0', regs[(len(words[3:]) + 1) % 2], 't0', 0x25)]
    # Types 10-31 (2026-11-15): one loop over a table of their renderers instead of 22 unrolled
    # blocks; it frees the room CE_MeshBoxCull lives in. Their counts are at 0xC0 + 2k and their
    # lists at 0x3C + 4k, both in call order (asserted above and here). Stage scenery is made of
    # these types (pre-lit polygons), so the loop reads two counts as one word: an empty pair costs
    # 6 instructions (two unrolled empty blocks cost 8). s7 = the count pointer; it is free, since
    # the packet pointer it held went to v0 before the first call and the epilogue reloads it.
    assert [l for _, l, _ in chain[10:]] == list(range(0x3C, 0x94, 4))
    table = START + 4 * (len(code) + len(test) + 2 + RARE_CODE)
    assert table == RARE_TABLE

    def call(pair_slot):
        # t0 = 2 * (s7 - s0) = 0x188 + 8p for pair p (s7 is already past the pair)
        lst = 0x3C + 4 * pair_slot - 0x188
        entry = table + 4 * pair_slot - 0x188
        return [
            r_type('t0', 's0', 't1', 0x21),                       # addu  t1, t0, s0
            i_type(15, 'zero', 't2', (entry + 0x8000) >> 16),     # lui   t2, hi(table)
            r_type('t2', 't0', 't2', 0x21),                       # addu  t2, t2, t0
            i_type(35, 't2', 't6', entry & 0xFFFF),               # lw    t6, lo(table)(t2)  renderer
            i_type(35, 't1', 'a2', lst),                          # lw    a2, list(t1)
            i_type(35, 's2', 't3', ot_offset),                    # lw    t3, ot(s2)
            r_type('v0', 'zero', 'a1', 0x21),                     # move  a1, v0
            i_type(9, 't3', 't3', -0x180),                        # addiu t3, t3, -0x180
            i_type(15, 'zero', 'a3', 0x1F80),                     # lui   a3, 0x1f80
            r_type('t6', 'zero', 'ra', 9),                        # jalr  t6
            i_type(43, 'sp', 't3', 0x18),                         # sw    t3, 0x18(sp)
        ]

    def half(offset, slot, skip):
        return [
            i_type(33, 's7', 'a0', offset),                       # lh    a0, -4 or -2(s7)   count
            r_type('s7', 's0', 't0', 0x23),                       # subu  t0, s7, s0
            i_type(4, 'a0', 'zero', skip),                        # beq   a0, zero, past the call
            r_type('zero', 't0', 't0', 0, 1),                     # sll   t0, t0, 1
        ] + call(slot)

    loop = [
        i_type(35, 's7', 't0', 0),                                # loop: lw t0, 0(s7)   two counts
        i_type(9, 's0', 't4', 0xEC),                              # addiu t4, s0, 0xec   end of the counts
        i_type(5, 't0', 'zero', 5),                               # bne   t0, zero, pair
        i_type(9, 's7', 's7', 4),                                 # addiu s7, s7, 4
        i_type(5, 's7', 't4', -5),                                # tail: bne s7, t4, loop
        0,                                                        # nop
        2 << 26 | (EPILOGUE >> 2) & 0x3FFFFFF, 0,                 # done: j epilogue / nop
    ]
    loop += half(-4, 0, 12) + half(-2, 1, 12)                     # pair: the first, then the second type
    loop += [i_type(4, 'zero', 'zero', -(len(loop) - 4 + 1)),     # b     tail
             i_type(9, 's0', 't4', 0xEC)]                         # addiu t4, s0, 0xec  (the calls clobber it)
    assert len(loop) == RARE_CODE
    code += test + [i_type(4, 't0', 'zero', 7),                   # beq   t0, zero, done
                    i_type(9, 's0', 's7', 0xC0)] + loop           # addiu s7, s0, 0xc0  (delay) first count
    code += [func for _, _, func in chain[10:]]                   # the renderer table
    assert START + 4 * len(code) == BOX_CULL
    code += build_box_cull()
    assert START + 4 * len(code) <= FREE_TAIL, hex(START + 4 * len(code))
    out = bytearray(END - START)
    struct.pack_into(f'<{len(code)}I', out, 0, *code)
    return bytes(out)


def cop2(kind, rt, rd):
    """mfc2 (0), cfc2 (2), mtc2 (4), ctc2 (6): GTE register rd <-> CPU register rt."""
    return 0x12 << 26 | kind << 21 | REG[rt] << 16 | rd << 11


def build_box_cull():
    """CE_MeshBoxCull (new CE code, 2026-11-15), in the room the rare-type loop freed.

    Called by Stage_DrawNode (80029DBC) in place of SetTransMatrix, with a0 = the node's screen
    MATRIX (its rotation is already loaded), s1 = the type-1 mesh and s2 = the object's work area
    + 0x10000. Loads the translation, as SetTransMatrix did, then projects the eight corners of the
    mesh's own bounding box (mesh +0xF0 min, +0xF8 max; the model files carry it, the retail draw
    never read it) with the GTE. When all eight lie beyond the same side of the picture by more
    than GUARD pixels, nothing of the mesh can reach the 512 x 240 buffer and the routine stores -1
    in Stage_DrawNode's free frame word (0x1C), which that function passes to the mesh draw as its
    third argument: the mesh is still transformed and lit and its seam vertices are still copied,
    so every table other meshes read holds what it held in retail, but none of the 32 primitive
    renderers runs. Otherwise it stores 0 and the mesh draws as before.

    Why eight corners are enough although projection is not linear: the set of points the GTE
    projects left of x = -GUARD is  x_view < -t(z)  with  t(z) = (256 + GUARD) * max(z, H/2) / H
    (below H/2 the divide saturates and sx = 256 + 2 x_view). t is convex in z, so that set is
    convex, and a box whose corners are all inside it lies inside it; likewise right, top and
    bottom. Every vertex of the mesh is in the box, so every polygon is off the picture with the
    very coordinates the renderers would compute. The x/y saturation at +-1024 keeps the side.
    A corner with SZ3 >= 0x8000 (view z past 32,768: the 16-bit view x could saturate into the
    picture) ends the test with "draw".

    Seams. A mesh with a copy-in table (+0xA8) also draws polygons on vertices that earlier meshes
    of the same object copied out (+0xA4). The first argument home of Stage_DrawNodeList's caller
    (unused in retail; Stage_DrawNodeList now starts it at 15) holds the sides that EVERY copy-out
    mesh of the object so far was beyond; a copy-in mesh is only off the picture on sides it shares
    with that word, and a copy-out mesh narrows the word by its own sides (0 when it is in view).
    Clobbers v0, t0-t6, t9 and the GTE data registers, which the mesh draw reloads.
    """
    sx_lo, sx_hi, sy_lo, sy_hi = -GUARD, 512 + GUARD, -GUARD, 240 + GUARD
    head = [
        i_type(35, 'a0', 't0', 0x14),                             # lw    t0, 0x14(a0)
        i_type(35, 'a0', 't1', 0x18),                             # lw    t1, 0x18(a0)
        i_type(35, 'a0', 't2', 0x1C),                             # lw    t2, 0x1c(a0)
        cop2(6, 't0', 5),                                         # ctc2  t0, TRX
        cop2(6, 't1', 6),                                         # ctc2  t1, TRY
        cop2(6, 't2', 7),                                         # ctc2  t2, TRZ   (SetTransMatrix)
        i_type(9, 'zero', 'v0', 15),                              # li    v0, 15   sides still shared
        i_type(9, 'zero', 't9', 7),                               # li    t9, 7    corner index
    ]
    corner = [
        i_type(12, 't9', 't0', 1),                                # andi  t0, t9, 1
        r_type('zero', 't0', 't0', 0, 3),                         # sll   t0, t0, 3
        r_type('t0', 's1', 't0', 0x21),                           # addu  t0, t0, s1
        i_type(37, 't0', 't1', 0xF0),                             # lhu   t1, 0xf0(t0)   x: min or max
        i_type(12, 't9', 't0', 2),                                # andi  t0, t9, 2
        r_type('zero', 't0', 't0', 0, 2),                         # sll   t0, t0, 2
        r_type('t0', 's1', 't0', 0x21),                           # addu  t0, t0, s1
        i_type(37, 't0', 't2', 0xF2),                             # lhu   t2, 0xf2(t0)   y
        i_type(12, 't9', 't0', 4),                                # andi  t0, t9, 4
        r_type('zero', 't0', 't0', 0, 1),                         # sll   t0, t0, 1
        r_type('t0', 's1', 't0', 0x21),                           # addu  t0, t0, s1
        i_type(33, 't0', 't3', 0xF4),                             # lh    t3, 0xf4(t0)   z
        r_type('zero', 't2', 't2', 0, 16),                        # sll   t2, t2, 16
        r_type('t1', 't2', 't1', 0x25),                           # or    t1, t1, t2
        cop2(4, 't1', 0),                                         # mtc2  t1, VXY0
        cop2(4, 't3', 1),                                         # mtc2  t3, VZ0
        0,                                                        # nop
        0x4A180001,                                               # RTPS
        cop2(0, 't1', 14),                                        # mfc2  t1, SXY2
        cop2(0, 't3', 19),                                        # mfc2  t3, SZ3
        r_type('zero', 't1', 't0', 0, 16),                        # sll   t0, t1, 16
        r_type('zero', 't0', 't0', 3, 16),                        # sra   t0, t0, 16     sx
        r_type('zero', 't1', 't1', 3, 16),                        # sra   t1, t1, 16     sy
        r_type('zero', 't3', 't3', 2, 15),                        # srl   t3, t3, 15
        i_type(5, 't3', 'zero', 31),                              # bne   t3, zero, deep
        i_type(10, 't0', 't2', sx_lo),                            # slti  t2, t0, -GUARD        left
        i_type(10, 't0', 't4', sx_hi),                            # slti  t4, t0, 512 + GUARD
        i_type(14, 't4', 't4', 1),                                # xori  t4, t4, 1             right
        r_type('zero', 't4', 't4', 0, 1),                         # sll   t4, t4, 1
        r_type('t2', 't4', 't2', 0x25),                           # or    t2, t2, t4
        i_type(10, 't1', 't4', sy_lo),                            # slti  t4, t1, -GUARD        top
        r_type('zero', 't4', 't4', 0, 2),                         # sll   t4, t4, 2
        r_type('t2', 't4', 't2', 0x25),                           # or    t2, t2, t4
        i_type(10, 't1', 't4', sy_hi),                            # slti  t4, t1, 240 + GUARD
        i_type(14, 't4', 't4', 1),                                # xori  t4, t4, 1             bottom
        r_type('zero', 't4', 't4', 0, 3),                         # sll   t4, t4, 3
        r_type('t2', 't4', 't2', 0x25),                           # or    t2, t2, t4
        r_type('v0', 't2', 'v0', 0x24),                           # and   v0, v0, t2
        i_type(4, 'v0', 'zero', 3),                               # beq   v0, zero, done  (in view)
        i_type(9, 't9', 't9', -1),                                # addiu t9, t9, -1
    ]
    corner += [i_type(1, 't9', 'at', -(len(corner) + 1)), 0]      # bgez  t9, corner / nop
    done = [
        i_type(35, 's2', 't5', 0x5048),                           # done: lw t5, 0x5048(s2)  the object's list
        i_type(35, 's1', 't0', 0xA8),                             # lw    t0, 0xa8(s1)   seam copy-in count
        i_type(35, 't5', 't6', 0),                                # lw    t6, 0(t5)      sides its sources are beyond
        i_type(35, 's1', 't1', 0xA4),                             # lw    t1, 0xa4(s1)   seam copy-out count
        i_type(4, 't0', 'zero', 2),                               # beq   t0, zero, own
        r_type('v0', 'zero', 't2', 0x21),                         # move  t2, v0
        r_type('t2', 't6', 't2', 0x24),                           # and   t2, t2, t6     seam vertices too
        i_type(4, 't1', 'zero', 3),                               # own: beq t1, zero, flag
        r_type('zero', 't2', 't2', 0x2B),                         # sltu  t2, zero, t2   1: off the picture
        r_type('t6', 'v0', 't6', 0x24),                           # and   t6, t6, v0
        i_type(43, 't5', 't6', 0),                                # sw    t6, 0(t5)      for the meshes that copy it in
        r_type('zero', 't2', 't2', 0x23),                         # flag: subu t2, zero, t2   -1: no renderers
        r_type('ra', 'zero', 'zero', 8),                          # jr    ra
        i_type(43, 'sp', 't2', NODE_FLAG),                        # sw    t2, 0x1c(sp)
        i_type(4, 'zero', 'zero', -15),                           # deep: b done
        r_type('zero', 'zero', 'v0', 0x21),                       # move  v0, zero
    ]
    code = head + corner + done
    assert len(head) + 24 + 1 + 31 == len(code) - 2               # bne t3 -> deep
    assert len(head) + 38 + 1 + 3 == len(head) + len(corner)      # beq v0 -> done
    assert len(code) == BOX_CULL_WORDS
    return code


def _jal(a):
    return 3 << 26 | (a >> 2) & 0x3FFFFFF


def stage_node_edits():
    """[(address, retail bytes, new bytes)]: Stage_DrawNode 80029DBC, two instructions.

    80029E5C  jal SetTransMatrix (a0 = the node's screen matrix)  ->  jal CE_MeshBoxCull, same a0;
    80029EBC  addiu a2, s3, 0x2c, the mesh draw's third argument, which that routine never read
              ->  lw a2, 0x1c(sp): what CE_MeshBoxCull stored (0 draw, -1 off the picture).
    0x1C is the one word of Stage_DrawNode's 0x38-byte frame it does not use (0x10/0x14 outgoing
    arguments, 0x18 the work pointer, 0x20-0x34 saved registers).
    """
    return [(NODE_CALL, struct.pack('<I', _jal(0x80045FDC)), struct.pack('<I', _jal(BOX_CULL))),
            (NODE_ARG, struct.pack('<I', i_type(9, 's3', 'a2', 0x2C)),
             struct.pack('<I', i_type(35, 'sp', 'a2', NODE_FLAG)))]


def prologue_edit():
    """(address, retail bytes, new bytes): the mesh draw keeps its third argument, 800295D8-800295FB.

    Retail chooses the depth buffer in nine slots (bnez / lui s5 / addiu s1,sp,0x20 / j / move a2,s1 /
    lui a2 / ori a2 / lui s1 / ori s1). Six do the same work (s5 = 0x1F800000 serves as the base of
    0x1F800200), which leaves the first for  sw a2, 0x844(sp): the frame's unused last word.
    """
    old = [i_type(5, 'v0', 'zero', 4), i_type(15, 'zero', 's5', 0x1F80), i_type(9, 'sp', 's1', 0x20),
           2 << 26 | (0x800295FC >> 2) & 0x3FFFFFF, r_type('s1', 'zero', 'a2', 0x21),
           i_type(15, 'zero', 'a2', 0x1F80), i_type(13, 'a2', 'a2', 0x200),
           i_type(15, 'zero', 's1', 0x1F80), i_type(13, 's1', 's1', 0x200)]
    new = [
        i_type(43, 'sp', 'a2', NO_RENDER),                        # 800295D8 sw    a2, 0x844(sp)
        i_type(15, 'zero', 's5', 0x1F80),                         # 800295DC lui   s5, 0x1f80
        i_type(5, 'v0', 'zero', 2),                               # 800295E0 bne   v0, zero, 800295EC
        i_type(13, 's5', 's1', 0x200),                            # 800295E4 ori   s1, s5, 0x200   scratchpad
        i_type(9, 'sp', 's1', 0x20),                              # 800295E8 addiu s1, sp, 0x20    large mesh: frame
        r_type('s1', 'zero', 'a2', 0x21),                         # 800295EC move  a2, s1
        0, 0, 0,
    ]
    return PROLOGUE, struct.pack('<9I', *old), struct.pack('<9I', *new)


def node_list_edit():
    """(address, retail bytes, new bytes): Stage_DrawNodeList 80029F04-80029F87, same work in fewer instructions.

    Retail (33 instructions) rebuilds the 0x15068-byte frame's addresses with a lui/ori pair for each
    use. t5 already holds the caller's stack pointer, where the argument homes are: +4 the count
    list, +8 the visibility bytes, and +0 a word retail never wrote. That word now starts each object
    at 15, the seam sides CE_MeshBoxCull keeps. Epilogue as retail.
    """
    old = None
    new = [
        i_type(15, 'zero', 't4', 1),                              # lui   t4, 0x1
        i_type(13, 't4', 't4', 0x5068),                           # ori   t4, t4, 0x5068
        r_type('sp', 't4', 'sp', 0x23),                           # subu  sp, sp, t4
        r_type('t4', 'sp', 't5', 0x21),                           # addu  t5, t4, sp     the caller's sp
        i_type(43, 't5', 's0', -8),                               # sw    s0, -8(t5)
        i_type(43, 't5', 'ra', -4),                               # sw    ra, -4(t5)
        i_type(43, 't5', 'a1', 4),                                # sw    a1, 4(t5)      list: vertex counts
        i_type(43, 't5', 'a2', 8),                                # sw    a2, 8(t5)            visibility bytes
        i_type(9, 'zero', 'v1', 15),                              # li    v1, 15
        i_type(43, 't5', 'v1', 0),                                # sw    v1, 0(t5)      CE: seam sides, all four
        i_type(9, 'sp', 'v0', 0x10),                              # addiu v0, sp, 0x10   work area (Stage_DrawNode's v0)
        i_type(15, 'zero', 'v1', 1),                              # lui   v1, 0x1
        r_type('v0', 'v1', 's0', 0x21),                           # addu  s0, v0, v1
        i_type(43, 's0', 't5', 0x5048),                           # sw    t5, 0x5048(s0)
        i_type(9, 'zero', 'v1', -1),                              # li    v1, -1
        _jal(0x80029DBC),                                         # jal   Stage_DrawNode
        i_type(43, 's0', 'v1', 0x5040),                           # sw    v1, 0x5040(s0) node index
        i_type(15, 'zero', 't4', 1),                              # lui   t4, 0x1
        i_type(13, 't4', 't4', 0x5068),                           # ori   t4, t4, 0x5068
        r_type('t4', 'sp', 't5', 0x21),                           # addu  t5, t4, sp
        i_type(35, 's0', 'v0', 0x5040),                           # lw    v0, 0x5040(s0)
        i_type(35, 't5', 'ra', -4),                               # lw    ra, -4(t5)
        i_type(35, 't5', 's0', -8),                               # lw    s0, -8(t5)
        i_type(9, 'v0', 'v0', 1),                                 # addiu v0, v0, 1      nodes walked
        r_type('ra', 'zero', 'zero', 8),                          # jr    ra
        r_type('sp', 't4', 'sp', 0x21),                           # addu  sp, sp, t4
    ]
    new += [0] * (33 - len(new))
    return NODE_LIST, old, struct.pack('<33I', *new)


def edits(exe):
    """Every range outside COPY_START..END: [(address, retail bytes, new bytes)]."""
    out = list(stage_node_edits()) + [prologue_edit()]
    address, _, new = node_list_edit()
    out.append((address, exe[address - 0x80010000 + 0x800:][:len(new)], new))
    return out


def build_copy():
    """Seam-vertex copy loops, 0x80029624-0x8002973F (16 instructions per entry instead of 31).

    Same stores as the original. The original re-reads the table pointer, the entry and the count
    every iteration; those live in the model's mesh data, while the loops write the per-model work
    area (s6, s4), the scratchpad (s5) and the depth buffer (s1: scratchpad or this stack frame), so
    they are read once. Each entry's two sources are read before its two stores; sources and
    destinations are different buffers in both loops.
    """
    code = [i_type(15, 'zero', 's2', 0x8007)]                     # lui   s2, 0x8007 (used later)

    def loop(count_off, table_off, body):
        return [
            i_type(35, 's0', 't4', count_off),                    # lw    t4, count(s0)
            i_type(35, 's0', 't5', table_off),                    # lw    t5, table(s0)
            i_type(6, 't4', 'zero', len(body) + 3),               # blez  t4, after
            r_type('zero', 't4', 't4', 0, 2),                     # sll   t4, t4, 2
            r_type('t5', 't4', 't4', 0x21),                       # addu  t4, t5, t4  (end)
        ] + body[:-1] + [i_type(5, 't5', 't4', -len(body) & 0xFFFF)] + body[-1:]

    # loop 1: work[d] = scratch[s]; work16[d] = (u16) depth[s]   (s = e & 0xff, d = e >> 16)
    body1 = [
        i_type(35, 't5', 'v0', 0),                                # lw    v0, 0(t5)
        i_type(9, 't5', 't5', 4),                                 # addiu t5, t5, 4
        i_type(12, 'v0', 'v1', 0xFF),                             # andi  v1, v0, 0xff
        r_type('zero', 'v1', 'v1', 0, 2),                         # sll   v1, v1, 2
        r_type('zero', 'v0', 'a0', 2, 16),                        # srl   a0, v0, 16
        r_type('v1', 's5', 't6', 0x21),                           # addu  t6, v1, s5
        i_type(35, 't6', 't7', 0),                                # lw    t7, 0(t6)
        r_type('v1', 's1', 'v1', 0x21),                           # addu  v1, v1, s1
        i_type(37, 'v1', 't8', 0),                                # lhu   t8, 0(v1)
        r_type('zero', 'a0', 'a1', 0, 2),                         # sll   a1, a0, 2
        r_type('a1', 's6', 'a1', 0x21),                           # addu  a1, a1, s6
        i_type(43, 'a1', 't7', 0),                                # sw    t7, 0(a1)
        r_type('zero', 'a0', 'a0', 0, 1),                         # sll   a0, a0, 1
        r_type('a0', 's4', 'a0', 0x21),                           # addu  a0, a0, s4
        i_type(41, 'a0', 't8', 0),                                # sh    t8, 0(a0)  (branch delay)
    ]
    # loop 2: scratch[d] = work[s]; depth[d] = (s16) work16[s]   (s = e & 0xffff, d = e >> 16)
    body2 = [
        i_type(35, 't5', 'v0', 0),                                # lw    v0, 0(t5)
        i_type(9, 't5', 't5', 4),                                 # addiu t5, t5, 4
        i_type(12, 'v0', 'v1', 0xFFFF),                           # andi  v1, v0, 0xffff
        r_type('zero', 'v1', 'a0', 0, 2),                         # sll   a0, v1, 2
        r_type('a0', 's6', 'a0', 0x21),                           # addu  a0, a0, s6
        i_type(35, 'a0', 't7', 0),                                # lw    t7, 0(a0)
        r_type('zero', 'v1', 'v1', 0, 1),                         # sll   v1, v1, 1
        r_type('v1', 's4', 'v1', 0x21),                           # addu  v1, v1, s4
        i_type(33, 'v1', 't8', 0),                                # lh    t8, 0(v1)
        r_type('zero', 'v0', 'a1', 2, 16),                        # srl   a1, v0, 16
        r_type('zero', 'a1', 'a1', 0, 2),                         # sll   a1, a1, 2
        r_type('a1', 's5', 'a2', 0x21),                           # addu  a2, a1, s5
        i_type(43, 'a2', 't7', 0),                                # sw    t7, 0(a2)
        r_type('a1', 's1', 'a1', 0x21),                           # addu  a1, a1, s1
        i_type(43, 'a1', 't8', 0),                                # sw    t8, 0(a1)  (branch delay)
    ]
    code += loop(0xA4, 0x0C, body1) + loop(0xA8, 0x10, body2)
    code += [r_type('s7', 'zero', 'v0', 0x21),                # move  v0, s7   packet
             i_type(43, 'sp', 's1', 0x10)]                        # sw    s1, 0x10(sp)
    # 2026-11-15: the third argument (kept at NO_RENDER by the prologue) is -1 for a mesh whose
    # bounding box is off the picture: transformed, lit and seam-copied as always, no renderers.
    # The word is loaded here and tested at START; this code must end before COPY_LIMIT, where
    # tools/added_stages.py owns the old padding (Pinky's values, AddedStage_Finish).
    here = COPY_START + 4 * len(code)
    code += [i_type(4, 'zero', 'zero', (START - here - 4) // 4),  # b     START
             i_type(35, 'sp', 't0', NO_RENDER)]                   # lw    t0, 0x844(sp)  (delay)
    assert COPY_START + 4 * len(code) <= COPY_LIMIT, hex(COPY_START + 4 * len(code))
    code += [0] * ((START - COPY_START) // 4 - len(code))
    assert COPY_START + 4 * len(code) == START
    out = bytearray(START - COPY_START)
    struct.pack_into(f'<{len(code)}I', out, 0, *code)
    return bytes(out)


def build(exe, ot_offset):
    """The whole replaced range, COPY_START to END."""
    return build_copy() + build_calls(exe, ot_offset)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--ot-offset', type=lambda s: int(s, 0), default=-0x1178)
    p.add_argument('--hex', action='store_true')
    args = p.parse_args()
    exe = EXE.read_bytes()
    data = build(exe, args.ot_offset)
    if args.hex:
        print(data.hex())
    else:
        for i, (c, l, f) in enumerate(original_chain(exe)):
            print(f'{i:2d} count +{c:#05x} list +{l:#04x} -> {f:08X}')
        print(f'{START:08X}-{END - 1:08X}: {len(data)} bytes')


if __name__ == '__main__':
    main()
