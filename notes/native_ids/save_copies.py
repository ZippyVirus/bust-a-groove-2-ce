"""Find 0x84-byte struct copies: addiu end, ptr, 0x80 + 16-byte lw/sw loop + tail word."""
import sys
sys.path.insert(0, 'tools')
import relayout as R
P = {n: R.ROOT/'BAG2_build/candidate/prelink'/n for n in ('SLUS_011.59','BUST2.BIN')}
_, _, mods = R.load(P); prog = R.Program(mods, fixes=False)
for mod in prog.mods:
    W = mod.W
    for i, w in enumerate(W):
        if w >> 26 == 9 and (w & 0xFFFF) in (0x80, 0x90, 0x100) and (w >> 21) & 31 != (w >> 16) & 31:
            ptr = (w >> 21) & 31
            # a 16-byte copy loop nearby that steps ptr by 0x10
            win = W[i:i + 24]
            if any(x == (9 << 26 | ptr << 21 | ptr << 16 | 0x10) for x in win) and \
               sum(1 for x in win if x >> 26 == 0x23) >= 4 and sum(1 for x in win if x >> 26 == 0x2B) >= 4:
                print(f'{mod.name:24s} {mod.base + 4*i:08X} size {w & 0xFFFF:#x}+4 ptr r{ptr}')
