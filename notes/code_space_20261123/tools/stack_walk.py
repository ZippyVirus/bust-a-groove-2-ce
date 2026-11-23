"""Walk the MIPS call stack in a RAM dump taken at a breakpoint (gfx_check.py --watch), from the code in RAM.

python stack_walk.py RAM.bin PC RA SP

For each frame: find the function's prologue by scanning back from pc (addiu sp,sp,-N or the large-frame
lui t4 / ori t4 / subu sp,sp,t4 form), find where it saves ra (sw ra, k(sp) in its first instructions), then
caller pc = saved ra and caller sp = sp + frame. The leaf (still at the hit) uses the live ra if it never saved it.
"""
import struct, sys
RAM0 = 0x80000000
ram = open(sys.argv[1], 'rb').read()
pc, ra, sp = (int(x, 16) for x in sys.argv[2:5])
def w(a): return struct.unpack_from('<I', ram, a - RAM0)[0]

def prologue(pc):
    a = pc & ~3
    for _ in range(4000):
        x = w(a)
        if x >> 16 == 0x27BD and x & 0x8000:                                  # addiu sp, sp, -N
            return a, 0x10000 - (x & 0xFFFF)
        if x == 0x03ACE823 and w(a - 4) >> 16 == 0x358C and w(a - 8) >> 16 == 0x3C0C:   # subu sp,sp,t4
            return a - 8, ((w(a - 8) & 0xFFFF) << 16) | (w(a - 4) & 0xFFFF)
        a -= 4
    return None, None

def ra_slot(start, frame):
    for k in range(0, 4 * 48, 4):
        x = w(start + k)
        if x >> 16 == 0xAFBF:                                                  # sw ra, off(sp)
            return x & 0xFFFF
        if x == 0x03E00008:
            break
    if frame and frame > 0x7FFF:                                               # big frames save ra via t5 (= sp+t4)
        for k in range(0, 4 * 48, 4):
            x = w(start + k)
            if x >> 16 == 0xADBF:                                              # sw ra, off(t5)
                return frame + (x & 0xFFFF) - 0x10000
    return None

total = 0
for depth in range(40):
    start, frame = prologue(pc)
    if start is None:
        print(f'{depth:2d} pc {pc:08X}: no prologue found'); break
    slot = ra_slot(start, frame)
    saved = w(sp + slot) if slot is not None and RAM0 <= sp + slot < RAM0 + len(ram) else None
    print(f'{depth:2d} pc {pc:08X} fn {start:08X} frame {frame:#7x} sp {sp:08X} ra@{slot} -> '
          f'{saved:08X}' if saved is not None else f'{depth:2d} pc {pc:08X} fn {start:08X} frame {frame:#x} sp {sp:08X} (ra not saved)')
    nxt = saved if saved is not None else ra
    if depth == 0 and saved is None:
        nxt = ra
    sp += frame; total += frame; pc = nxt
    if sp >= 0x801FFFF0 or not (0x80010000 <= pc < 0x80200000):
        print(f'   reached sp {sp:08X} (stack top 801FFFF0), pc {pc:08X}; total frames {total:#x}'); break
