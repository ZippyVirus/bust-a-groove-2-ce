"""Code in a stage overlay that nothing can reach (2026-11-18, static, on a RAM dump of a running match).

    overlay_reach.py <stage> [dump]      dump = 1: boot a Debug Stage Select match first and dump RAM to shots/stage<N>.ram

Adapted from notes/ws_shorty_20261116/runtime/overlay_reach.py (Shorty's stage). Recursive descent from the stage-table
entries of that stage kind (update / pre-draw / post-draw / init), from every word in RAM that points into the
overlay's code, and from every jal / j anywhere in RAM whose target lies in the overlay (CE hooks write such calls).
Follows branches, j, jal; jr ends a path (switch tables are reached through their pointer words). Prints the
unreached ranges (>= 32 bytes) of the overlay with their first instructions.
"""
import struct, sys, time
from pathlib import Path
MY = Path(__file__).resolve().parent
stage = int(sys.argv[1])
dump = MY / 'shots' / f'stage{stage}.ram'
if len(sys.argv) > 2 and sys.argv[2] == '1':
    from sboot import *
    start(stage, ws=True); time.sleep(2); call('pause')
    call('dump_ram', path=str(dump))
    call('continue')
ram = dump.read_bytes()
w32 = lambda a: struct.unpack_from('<I', ram, a & 0x1FFFFF)[0]
LO = 0x801DB1B8
HI = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x801E5E40
kind = ram[w32(0x8008B768) & 0x1FFFFF]                 # g_StageObject (relinked 8008A2C8 + 14A0) -> kind
TABLES = (0x80052F10, 0x80052F44, 0x80052F78, 0x80055F98, 0x8004F280, 0x80052E50, 0x80052E80, 0x80052EB0, 0x80052EE0)
entries = {w32(t + 4 * kind) for t in TABLES[:4]}
other = {t + 4 * k for t in TABLES for k in range(13) if k != kind}
ptrs, calls = set(), set()
for a in range(0x80010000, 0x80200000, 4):
    if LO <= a < HI:
        continue
    v = w32(a)
    if LO <= v < HI and v % 4 == 0 and a not in other:
        ptrs.add(v)
    if v >> 26 in (2, 3):
        t = (a & 0xF0000000) | ((v & 0x3FFFFFF) << 2)
        if LO <= t < HI:
            calls.add((a, t))
for a in range(LO, HI, 4):                             # pointer words inside the overlay (switch tables, callbacks)
    v = w32(a)
    if LO <= v < HI and v % 4 == 0:
        ptrs.add(v)
seen = set()
work = list(entries | ptrs | {t for _, t in calls})
while work:
    pc = work.pop()
    while LO <= pc < HI and pc not in seen:
        seen.add(pc)
        i = w32(pc); op = i >> 26
        if op in (2, 3):
            t = (pc & 0xF0000000) | ((i & 0x3FFFFFF) << 2)
            seen.add(pc + 4); work.append(t)
            if op == 2:
                break
            pc += 8; continue
        if op in (4, 5, 6, 7, 20, 21, 22, 23) or op == 1:
            t = pc + 4 + ((i & 0xFFFF) - (0x10000 if i & 0x8000 else 0)) * 4
            work.append(t); seen.add(pc + 4)
            if op == 4 and (i >> 16) & 0x3FF == 0:     # beq zero,zero = b
                break
            pc += 8; continue
        if op == 0 and i & 0x3F in (8, 9) and (i & 0x3F == 8):   # jr (jalr continues)
            seen.add(pc + 4); break
        pc += 4
dead, a = [], LO
while a < HI:
    if a not in seen:
        b = a
        while b < HI and b not in seen:
            b += 4
        if b - a >= 32:
            dead.append((a, b))
        a = b
    else:
        a += 4
print('kind', kind, 'entries', [hex(e) for e in sorted(entries)], 'pointer targets', len(ptrs),
      'outside calls', sorted((hex(a), hex(t)) for a, t in calls))
tot = 0
for a, b in dead:
    nz = sum(1 for x in range(a, b, 4) if w32(x))
    prologue = (w32(a) >> 16) == 0x27BD
    tot += b - a
    print(f'{a:08X}-{b:08X} {b - a:5d} bytes  nonzero words {nz:4d}  first {w32(a):08X} {w32(a+4):08X}  prologue={prologue}')
print('total', tot)
