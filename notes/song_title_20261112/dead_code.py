"""Research: Game Flow functions (from decomp/game_flow/annotations.json) that nothing calls in the built
image: no jal/j to their entry anywhere in RAM-resident code images (Game Flow and the main executable)
and no 32-bit word or lui/addiu pair holding their address. Candidates for timing HUD slots; each must
still be checked by hand (jump tables, overlays loaded at the same addresses)."""
import json, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
import timing_display as T

B = ROOT/'BAG2_build/tests/song-title/files'
bust = (B/'BUST2.BIN').read_bytes()
exe = (B/'SLUS_011.59').read_bytes()
GF_BASE = 0x8002EEB4      # BUST2.BIN offset 0 maps here for the Game Flow overlay (from CE_SongTitle_Load)
p = T.Plan()
comp = next(c for c in p.m['components'] if c['name'] == 'Game Flow')
base, size = int(comp['base'], 16), comp['size']
gf = bust[base - GF_BASE: base - GF_BASE + size]
images = [(base, gf), (0x80010000 - 0x800, exe)]
used = {a for _, a, _ in T.SLOTS}


def refs(target):
    jal = 0x0C000000 | (target >> 2) & 0x3FFFFFF
    j = 0x08000000 | (target >> 2) & 0x3FFFFFF
    hi, lo = (target + 0x8000) >> 16, target & 0xFFFF
    n = 0
    for b0, img in images:
        for i in range(0, len(img) - 3, 4):
            w = struct.unpack_from('<I', img, i)[0]
            if w in (jal, j, target):
                n += 1
            elif w >> 16 in (0x3C00 | r for r in range(32)) and False:
                pass
        # lui rX,hi ... addiu rY,rX,lo within 8 instructions
        for i in range(0, len(img) - 3, 4):
            w = struct.unpack_from('<I', img, i)[0]
            if w >> 26 == 0x0F and w & 0xFFFF == hi & 0xFFFF:
                rt = w >> 16 & 31
                for k in range(1, 9):
                    if i + 4 * k + 4 > len(img):
                        break
                    v = struct.unpack_from('<I', img, i + 4 * k)[0]
                    if v >> 26 == 0x09 and v >> 21 & 31 == rt and v & 0xFFFF == lo:
                        n += 1; break
    return n


ann = json.loads((ROOT/'decomp/game_flow/annotations.json').read_text())
funcs = []
def walk(o):
    if isinstance(o, dict):
        if 'entry' in o or ('address' in o and 'name' in o):
            a = int(o.get('entry') or o['address'], 16)
            funcs.append((a, o.get('name'), o.get('size')))
        for v in o.values():
            walk(v)
    elif isinstance(o, list):
        for v in o:
            walk(v)
walk(ann)
funcs = sorted({f[0]: f for f in funcs if base <= f[0] < base + size}.values())
out = []
for i, (a, name, sz) in enumerate(funcs):
    if any(s <= a < s + n for _, s, n in T.SLOTS):
        continue
    if refs(a) == 0:
        nxt = funcs[i + 1][0] if i + 1 < len(funcs) else base + size
        out.append((hex(a), name, nxt - a))
for r in out:
    print(r)
