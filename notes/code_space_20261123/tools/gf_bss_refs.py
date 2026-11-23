"""Every static reference into the Game Flow overlay's BSS window (body end .. P1 overlay),
by data flow from each lui (tools/relayout.py Flow) plus 32-bit pointer words. Read-only."""
import collections, json, struct, sys, time
from pathlib import Path
WT = Path(sys.argv[1]); SRC = Path(sys.argv[2]); OUT = Path(sys.argv[3])
LO = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0x8009EDFB
HI = int(sys.argv[5], 16) if len(sys.argv) > 5 else 0x801CC510
sys.path.insert(0, str(WT / 'tools'))
import relayout as R
m, files, mods = R.load(SRC)
prog = R.Program(mods)
t0 = time.time()
refs = collections.defaultdict(set)      # target -> {(module, at, kind)}
his = set(range((LO + 0x8000) >> 16, ((HI + 0x8000) >> 16) + 1)) | set(range(LO >> 16, (HI >> 16) + 1))
nflows = 0
for mi, mod in enumerate(prog.mods):
    for i, w in enumerate(mod.W):
        if w >> 26 == 0x0F and (w & 0xFFFF) in his and not (w >> 21) & 31:
            f = R.Flow(prog, mi, i); nflows += 1
            for (cm, cj), (k, lo) in f.consumers.items():
                t = R.target(f, k, lo)
                if LO <= t < HI:
                    refs[t].add((prog.mods[cm].name, f'{prog.mods[cm].base + 4 * cj:08X}', k))
words = collections.defaultdict(set)
for mod in prog.mods:
    for i, w in enumerate(mod.W):
        if LO <= w < HI:
            words[w].add((mod.name, f'{mod.base + 4 * i:08X}'))
out = dict(lo=f'{LO:08X}', hi=f'{HI:08X}', flows=nflows, seconds=round(time.time() - t0, 1),
           modules=[(mod.name, f'{mod.base:08X}', f'{mod.end:08X}') for mod in prog.mods],
           refs={f'{t:08X}': sorted(v) for t, v in sorted(refs.items())},
           words={f'{t:08X}': sorted(v) for t, v in sorted(words.items())})
OUT.write_text(json.dumps(out, indent=0))
print('flows', nflows, 'targets', len(refs), 'pointer words', len(words), 'secs', out['seconds'])
for t in sorted(refs)[:25]:
    print(f'{t:08X}', sorted(refs[t])[:3])
