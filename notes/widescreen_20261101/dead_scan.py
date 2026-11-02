"""Find Main Executable functions with no reference from any code module of the candidate.

Research helper for the widescreen option's resident allocation. A function counts as
referenced if any module contains a jal/j to an address inside it, a 32-bit word equal
to its start, or a lui/(addiu|ori) pair (within 64 instructions, same register) forming
its start. Function ranges come from notes/context_packs (tools/context_pack.py).
Also reports all-zero/nop runs inside the reported dead functions.
Usage: python dead_scan.py [candidate-dir]
"""
import glob
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAIN_CHECKOUT = Path(r'C:\Bust a Groove 2 CE')  # Studio manifest and BAG2_build live there
sys.path.insert(0, str(MAIN_CHECKOUT / 'tools'))
import relayout  # noqa: E402

cand = Path(sys.argv[1] if len(sys.argv) > 1 else r'C:\Bust a Groove 2 CE\BAG2_build\candidate')
_, files, modules = relayout.load(cand)
main = next(body for name, base, body in modules if name == 'Main Executable')

funcs = []
for f in glob.glob(str(ROOT / 'notes/context_packs/8*.md')):
    t = Path(f).read_text(encoding='utf-8')
    m = re.search(r'Size: (\d+) instructions, 0x(\w+)-0x(\w+)', t)
    if m:
        funcs.append((int(m.group(2), 16), int(m.group(3), 16) + 4, t.splitlines()[0][2:]))
funcs.sort()

refs = set()
for name, base, body in modules:
    n = len(body) // 4
    words = struct.unpack_from('<%dI' % n, body)
    lui = {}
    for i, w in enumerate(words):
        refs.add(w)
        op = w >> 26
        if op in (2, 3):
            refs.add(((base + i * 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2))
        if op == 0x0F:
            lui[(w >> 16) & 31] = (i, (w & 0xFFFF) << 16)
        elif op in (0x09, 0x0D) and (w >> 21) & 31 in lui:
            j, hi = lui[(w >> 21) & 31]
            if i - j < 64:
                lo = w & 0xFFFF
                refs.add((hi + (lo - 0x10000 if op == 9 and lo & 0x8000 else lo)) & 0xFFFFFFFF)
targets = sorted(r for r in refs if 0x80010000 <= r < 0x8005E2E0)

import bisect
total = 0
for lo, hi, name in funcs:
    k = bisect.bisect_left(targets, lo)
    if k < len(targets) and targets[k] < hi:
        continue
    body = main[lo - 0x80010000:hi - 0x80010000]
    zero = body.count(b'\0\0\0\0') if False else sum(1 for i in range(0, len(body), 4) if body[i:i + 4] == b'\0' * 4)
    total += hi - lo
    print(f'{lo:08X}-{hi:08X} {hi - lo:5d} B  zero-words {zero:4d}  {name}')
print('unreferenced bytes', total)
