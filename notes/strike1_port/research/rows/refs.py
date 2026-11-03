"""Every lui+offset reference into an address range, through tools/relayout.py's data flow, in every code
module of retail or the candidate.   refs.py [retail|cand] LO HI [LO HI ...]"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import modules
import relayout as R

def refs(which, ranges):
    mods = modules.get(which)
    mods = [(n, b, d) for n, b, d in mods if b is not None]
    prog = R.Program(mods)
    flows = R.all_flows(prog)
    out = []
    for f in flows:
        for (m, j), (k, lo) in f.consumers.items():
            t = R.target(f, k, lo)
            for a, b in ranges:
                if a <= t < b:
                    mod = prog.mods[m]
                    out.append((mod.name, mod.base + 4 * j, k, t))
    return sorted(set(out))

if __name__ == '__main__':
    which = sys.argv[1]
    v = [int(x, 16) for x in sys.argv[2:]]
    for r in refs(which, list(zip(v[::2], v[1::2]))):
        print(f'{r[0]:30} {r[1]:08X} {r[2]:6} -> {r[3]:08X}')
