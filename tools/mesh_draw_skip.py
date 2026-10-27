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


def build(exe, ot_offset):
    """One 9-instruction block per primitive type, in the original call order.

    Empty type: lh count / lw list / beq / lui (4 instructions, 2 loads; the original spent 10 on
    argument setup plus 4 in the renderer). Non-empty type: the same arguments as the original call,
    with the ordering-table pointer re-read for every call as before. Stack slots 0x10/0x14 hold
    s1/s3 for every call in the original too; no renderer writes them (they save s0/s1 at 0-8(sp)),
    so they are stored once.
    """
    code = [
        r_type('s7', 'zero', 'v0', 0x21),                         # move  v0, s7   packet
        i_type(43, 'sp', 's1', 0x10),                             # sw    s1, 0x10(sp)
        i_type(43, 'sp', 's3', 0x14),                             # sw    s3, 0x14(sp)
    ]
    for count, lst, func in original_chain(exe):
        here = START + 4 * len(code)
        code += [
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
        assert START + 4 * len(code) == here + 36
    code += [2 << 26 | (EPILOGUE >> 2) & 0x3FFFFFF, 0]           # j epilogue / nop
    assert START + 4 * len(code) <= END
    out = bytearray(END - START)
    struct.pack_into(f'<{len(code)}I', out, 0, *code)
    return bytes(out)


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
