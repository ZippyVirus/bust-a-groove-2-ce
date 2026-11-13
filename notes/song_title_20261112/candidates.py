"""Research: Game Flow functions not yet in the timing slots, with size, jal callers (built image,
Game Flow + main exe) and annotation name, largest first. Candidates for a compact C rewrite."""
import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import timing_display as T

B = ROOT/'BAG2_build/tests/song-title-2/files'
bust = (B/'BUST2.BIN').read_bytes(); exe = (B/'SLUS_011.59').read_bytes()
GF_BASE = 0x8002EEB4
comp = next(c for c in T.Plan().m['components'] if c['name'] == 'Game Flow')
base, size = int(comp['base'], 16), comp['size']
gf = bust[base - GF_BASE: base - GF_BASE + size]
ann = json.loads((ROOT/'decomp/game_flow/annotations.json').read_text())
funcs = {}
for sec in ann['sections']:
    for f in sec['functions']:
        a = int(f['entry'], 16)
        if base <= a < base + size:
            funcs[a] = f
starts = sorted(funcs)
calls = {}
for b0, img in ((base, gf), (0x80010000 - 0x800, exe)):
    for i in range(0, len(img) - 3, 4):
        w = struct.unpack_from('<I', img, i)[0]
        if w >> 26 == 3:
            t = 0x80000000 | (w & 0x3FFFFFF) << 2
            calls.setdefault(t, []).append(b0 + i)
rows = []
for k, a in enumerate(starts):
    if any(s <= a < s + n for _, s, n in T.SLOTS):
        continue
    end = starts[k + 1] if k + 1 < len(starts) else base + size
    rows.append((end - a, a, funcs[a]['name'], calls.get(a, [])))
for n, a, name, c in sorted(rows, reverse=True)[:45]:
    print(f'{a:08X} {n:5d} {name:40s} callers {len(c)}: ' + ' '.join(f'{x:08X}' for x in c[:4]))
