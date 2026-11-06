"""Coverage and data references of BAG1 Strike's USA stage body (ST_STRI.DFS child 0): entries = DRAW, INIT
and every in-body code address formed by a lui/addiu pair (runtime-built call tables), iterated to a
fixed point. Prints unreached code ranges, every indirect jump, and every exe data address with its
REMAP status. Run: python notes/strike1_port/research/stage_coverage.py"""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import frida_stage_ovl as ov, frida_reloc as reloc
OLD, CODE, END = 0x801E17B0, 0x801E17B4, 0x801E286C
DRAW, INIT = 0x801E25DC, 0x801E2810   # USA tables 80056D7C[1] / 80058FC4[1]
dbi = f.kids((f.BAG1/'STAGEE/ST_STRI.DFS').read_bytes())[0]
size, bss = struct.unpack_from('<II', dbi, 4)
body = dbi[12:12+size]; body += bytes(-len(body) % 4 + bss + 4)
mem = ov.Mem(OLD, body)
for pc in range(CODE, END, 4):
    w = mem.u32(pc)
    if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
        print('indirect', hex(pc), hex(w))
entries = {DRAW, INIT}
while True:
    uses, reached, _ = reloc.analyse(mem, sorted(entries), CODE, END)
    new = {a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END} - entries
    if not new: break
    print('pair entries', sorted(hex(a) for a in new)); entries |= new
words = (END-CODE)//4
print('reached', len(reached), 'of', words)
miss = sorted(set(range(CODE, END, 4)) - set(reached))
runs = []
for a in miss:
    if runs and runs[-1][1] == a: runs[-1][1] = a+4
    else: runs.append([a, a+4])
for lo, hi in runs: print('unreached', hex(lo), hex(hi))
refs = {}
for k, pc, d, a, op in uses:
    if k == 'memoff' or not 0x80010000 <= a < 0x80100000: continue
    refs.setdefault(a, []).append((k, pc))
for a, s in sorted(refs.items()):
    print(f'{a:08X} -> {ov.remap(a) and hex(ov.remap(a))}  {len(s)}x  ' + ' '.join(f'{p:08X}{k[0]}' for k, p in s[:6]))
print('entries', sorted(hex(a) for a in entries))
