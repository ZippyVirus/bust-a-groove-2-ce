"""Every call of Archive_StartRead/LoadEntry in every code module: is the returned size (v0) read before it is
overwritten? Follows straight-line code and both arms of a branch for a short window (research, read-only)."""
import sys, struct
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import relayout as R
src = ROOT/'BAG2_build/tests/strike1'
manifest, files, mods = R.load({n: src/'prelink'/n for n in ('SLUS_011.59', 'BUST2.BIN')})
prog = R.Program(mods)
T = {0x8001F5E8: 'StartRead', 0x8001F6C0: 'LoadEntry'}
V0 = 2
def walk(m, i, depth=0, seen=None):
    """first use of v0 from word i on: returns list of (addr, word) readers."""
    W = prog.mods[m].W; out = []; seen = seen if seen is not None else set()
    work = [i]
    while work:
        j = work.pop()
        for _ in range(40):
            if j >= len(W) or j in seen: break
            seen.add(j); w = W[j]
            if any(r == V0 for r, _r in R.source_regs(w)):
                out.append(prog.mods[m].base + 4*j)
            if R.is_transfer(w):
                d = W[j+1]
                if any(r == V0 for r, _r in R.source_regs(d)): out.append(prog.mods[m].base + 4*(j+1))
                if R.dest_reg(d) == V0: break
                if w == 0x03E00008: out.append(('returns', prog.mods[m].base + 4*j)); break
                s, call, unres = prog.successors(m, j)
                if call: break                      # v0 clobbered by the callee
                for mm, k in s:
                    if mm == m: work.append(k)
                break
            if R.dest_reg(w) == V0: break
            j += 1
    return out
for m, mod in enumerate(prog.mods):
    for i, w in enumerate(mod.W):
        if w >> 26 in (2, 3):
            t = 0x80000000 | (w & 0x3FFFFFF) << 2
            if t in T:
                u = walk(m, i + 2)
                print(f'{mod.name:32} {mod.base+4*i:08X} {T[t]:9} {"j " if w>>26==2 else "jal"} v0 users:', [hex(a) if isinstance(a,int) else (a[0],hex(a[1])) for a in u])
