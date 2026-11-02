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
    code = []  # move v0, s7 / sw s1, 0x10(sp) / sw s3, 0x14(sp) are at the end of build_copy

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
    rare = [ins for entry in chain[10:] for ins in block(*entry)]
    code += test + [i_type(4, 't0', 'zero', len(rare) + 1), 0] + rare     # beq t0, zero, done / nop
    code += [2 << 26 | (EPILOGUE >> 2) & 0x3FFFFFF, 0]           # done: j epilogue / nop
    assert START + 4 * len(code) <= END, hex(START + 4 * len(code))
    out = bytearray(END - START)
    struct.pack_into(f'<{len(code)}I', out, 0, *code)
    return bytes(out)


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
    here = COPY_START + 4 * len(code)
    code += [i_type(4, 'zero', 'zero', (START - here - 4) // 4),  # b     START
             i_type(43, 'sp', 's3', 0x14)]                        # sw    s3, 0x14(sp)  (delay)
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
