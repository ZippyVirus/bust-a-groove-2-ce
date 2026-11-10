"""Reachability of the USA Hiro P1 overlay: every jal/j/pointer/lo-half target, then which code words nothing can reach."""
import struct, sys, collections
from pathlib import Path
import capstone as c
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import hiro_jp as H
md = c.Cs(c.CS_ARCH_MIPS, c.CS_MODE_MIPS32 | c.CS_MODE_LITTLE_ENDIAN)
us = (Path(H.ROOT)/'extracted/USA/BUST2.BIN').read_bytes(); toc = H.table(us)
exe = (Path(H.ROOT)/'extracted/USA/SLUS_011.59').read_bytes()
base = 0x801CC510
d = H.children(H.entry(us, toc, 95))[1]; b = d[12:]; size = struct.unpack_from('<I', d, 4)[0]
words = struct.unpack(f'<{len(b)//4}I', b[:len(b) & ~3]); W = len(words)
inside = lambda a: base <= a < base+size
# roots: pointers stored in overlay data, exe, and every other overlay in the archive
ptr = {w for w in words if inside(w)}
all_words = set(struct.unpack(f'<{len(exe)//4}I', exe[:len(exe) & ~3]))
print('pointer words into overlay:', len(ptr))
targets = set(ptr)
for i, w in enumerate(words):
    if w >> 26 in (2, 3):
        t = (w & 0x3FFFFFF) << 2 | 0x80000000
        if inside(t): targets.add(t)
    if w >> 26 == 9:   # addiu: lo halves paired with lui 0x801C/0x801D nearby
        lo = struct.unpack('<h', struct.pack('<H', w & 0xFFFF))[0]
        for hi in (0x801C0000, 0x801D0000):
            t = (hi+lo) & 0xFFFFFFFF
            if inside(t) and any(words[j] >> 16 & 0xFC00 == 0x3C00 and (words[j] & 0xFFFF) == hi >> 16 for j in range(max(0, i-12), i)): targets.add(t)
code = lambda a: words[(a-base)//4]
# walk: linear sweep from each target until jr ra + delay / j
reached = set(); stack = [t for t in targets if t % 4 == 0]
while stack:
    a = stack.pop()
    while inside(a) and a not in reached:
        reached.add(a); w = code(a); op = w >> 26
        if op in (4, 5, 6, 7, 1):
            t = a+4+(struct.unpack('<h', struct.pack('<H', w & 0xFFFF))[0] << 2)
            if inside(t): stack.append(t)
        if w == 0x03E00008 or op == 2 or (op == 0 and w & 63 == 8):
            reached.add(a+4); break
        a += 4
runs = []; a = base
code_end = max(reached)+4
while a < code_end:
    if a not in reached:
        s = a
        while a < code_end and a not in reached: a += 4
        runs.append((s, (a-s)//4))
    else: a += 4
print('code end', hex(code_end), 'unreached runs:')
for s, n in runs:
    txt = [i.mnemonic for i in md.disasm(bytes(struct.pack('<I', code(s))), s)]
    print(f'  {s:08X} {n:4d} words  first {txt}')
for f in (0x801CC9DC, 0x801CC9E4, 0x801CCA3C, 0x801CCE30, 0x801CD440):
    print(hex(f), 'targeted' if f in targets else 'NOT targeted', 'reached' if f in reached else 'not reached')
