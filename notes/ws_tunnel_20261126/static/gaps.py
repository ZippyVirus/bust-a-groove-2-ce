"""Zero runs of the Shorty stage component (baseline + current edits) that stay zero in CE RAM dumps, with any
references into them (lui/addiu|lw|sw pairs and plain words) from the component, the edited exe being out of scope."""
import json, glob, struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
WS = Path('C:/Bust a Groove 2 CE/BAG2_build/generated/ghidra/workspace.json')
comp = next(c for c in json.loads(WS.read_text())['components'] if c['name'] == 'Shorty')
base = int(comp['base'], 16)
data = bytearray(Path(comp['baseline']).read_bytes())
ed = next(c for c in json.loads((ROOT / 'patches/ghidra/edits.json').read_text())['components'] if c['name'] == 'Shorty')
for ch in ed['changes']:
    data[ch['offset']:ch['offset'] + len(ch['new']) // 2] = bytes.fromhex(ch['new'])
rams = sorted(glob.glob(str(ROOT / 'notes/vanilla_stage_render_20261125/runtime/out/ce_ws_on/*/*.ram')))
mems = [Path(r).read_bytes() for r in rams]
print(len(rams), 'dumps')
end = base + len(data)
# references: words pointing into the component, lui/lo pairs
refs = []
words = [struct.unpack_from('<I', data, i)[0] for i in range(0, len(data) - 3, 4)]
hi = {}
for i, w in enumerate(words):
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
    if op == 0x0F:
        hi[rt] = (imm << 16, i)
    elif op in (0x09, 0x23, 0x2B, 0x21, 0x25, 0x24, 0x20, 0x28, 0x29, 0x0D) and rs in hi and i - hi[rs][1] < 40:
        a = (hi[rs][0] + (imm - 0x10000 if imm & 0x8000 and op != 0x0D else imm)) & 0xFFFFFFFF
        refs.append((base + 4 * i, a))
    if base <= w < end:
        refs.append((base + 4 * i, w))
runs = []
i = 0
while i < len(data):
    if data[i]:
        i += 1; continue
    k = i
    while k < len(data) and not data[k]:
        k += 1
    if k - i >= 32:
        lo, hi_ = (i + 7) & ~7, k & ~3
        live = [j for j in range(lo, hi_) if any(m[(base + j) & 0x1FFFFF] for m in mems)]
        runs.append((base + i, base + k, live))
    i = k
for a, b, live in runs:
    inside = sorted({r for r in refs if a <= r[1] < b})
    print(f'{a:08X}..{b:08X} {b-a:5d} B  live-nonzero={len(live)}{"" if not live else " first %08X" % (base + live[0])}  refs={[(f"{s:08X}", f"{t:08X}") for s, t in inside][:6]}')
