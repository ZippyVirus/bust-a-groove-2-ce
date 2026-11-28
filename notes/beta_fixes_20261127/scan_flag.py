"""Every access to one overlay byte (lui 0x801D/0x801E + offset) in a dancer overlay component, with context.

usage: scan_flag.py ROW ADDRESS [ROW ADDRESS ...]     e.g. scan_flag.py 93 801D2936
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hamm_studio as hs                                    # noqa: E402
import stage11_view as sv                                   # noqa: E402

p = hs.Plan()
rows = sv.components(p)
args = sys.argv[1:]
for i in range(0, len(args), 2):
    row, target = int(args[i]), int(args[i + 1], 16)
    name = rows[row]
    c = next(c for c in p.m['components'] if c['name'] == name)
    base, size = int(c['base'], 16), c['size']
    data = p.get(name, base, size)
    code = sv.Code(base, data)
    print(f'== row {row} {name} {target:08X}')
    his = {}
    for o in range(0, size - 3, 4):
        a = base + o
        w = code.w(a)
        op = w >> 26
        if op == 0x0F:
            his[sv.rt(w)] = sv.imm(w) << 16
        elif op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x09) and sv.rs(w) in his:
            off = sv.imm(w) - 0x10000 if sv.imm(w) & 0x8000 else sv.imm(w)
            ea = (his[sv.rs(w)] + off) & 0xFFFFFFFF
            if ea == target:
                kind = {0x28: 'sb', 0x29: 'sh', 0x2B: 'sw', 0x09: 'addiu'}.get(op, 'load')
                print(f'  {a:08X} {w:08X} {kind} r{sv.rt(w)}')
        if op == 0 and (w & 0x3F) in (8, 9):
            his = {}
