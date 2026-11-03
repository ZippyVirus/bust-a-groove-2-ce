"""Count every code reference to the packed identity bytes and to actor +4/+6, per module (research, read-only).
python notes/character_capacity/research/id_consumers.py [candidate dir]"""
import sys, struct, collections, json
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import relayout as R
src = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT/'BAG2_build/tests/strike1'
P = {n: src/'prelink'/n for n in ('SLUS_011.59', 'BUST2.BIN')}
manifest, files, mods = R.load(P)
prog = R.Program(mods); flows = R.all_flows(prog)
want = {0x8008A318: 'P1', 0x8008A319: 'P2'}
hits = collections.defaultdict(list); seen = set()
for f in flows:
    for (m, j), (k, lo) in f.consumers.items():
        t = R.target(f, k, lo)
        if (m, j) in seen: continue
        if t in want or 0x8008A318 <= t < 0x8008A320:
            seen.add((m, j)); w = prog.mods[m].W[j]
            hits[prog.mods[m].name].append((f'{prog.mods[m].base + 4*j:08X}', f'{t:08X}', k, f'{w>>26:02x}'))
tot = 0
for n, v in sorted(hits.items(), key=lambda x: -len(x[1])):
    tot += len(v); print(f'{n:38} {len(v):4}  ' + ' '.join(a for a, *_ in v[:8]))
print('total', tot)
json.dump(hits, open(ROOT/'notes/character_capacity/research/packed_refs.json', 'w'), indent=0)
