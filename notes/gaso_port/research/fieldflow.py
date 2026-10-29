"""CFG-based field finder for Gas-O's stage body (replaces the linear objscan for the FIELDS table).

Tags flow through registers along the control-flow graph (delay slots included, calls clobber
caller-saved registers, joins take the union):
  obj        = BAG1 stage object (lw 0x79D4 from 800979D4)
  obj+N      = pointer loaded from obj+N  (N = 0x0C nodes, 0x14 matrices, 0x18 positions, 0x1C scales)
  obj+N[]    = that pointer plus an index
  ctab       = BAG1 character table 80069390 (+ index), char = an actor pointer loaded from it
Every load/store/addiu whose base register carries a tag is listed with its immediate.
Run: python notes/gaso_port/research/fieldflow.py  (writes fieldflow.txt)"""
import struct, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import build_frida_model as f
import frida_reloc as reloc

OLD, CODE, END = 0x801E17B0, 0x801E1808, 0x801E5388
ENTRIES = [0x801E22C8, 0x801E41E0, 0x801E296C, 0x801E29E4, 0x801E29EC, 0x801E2A44, 0x801E2C5C,
           0x801E2ED0, 0x801E2F48, 0x801E2FA4, 0x801E3128, 0x801E3178, 0x801E31E8, 0x801E37FC,
           0x801E3AF8, 0x801E3F30]
CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def body():
    d = f.kids((f.BAG1/'STAGEE/ST_GAS.DFS').read_bytes())[0]
    return d[12:12+struct.unpack_from('<I', d, 4)[0]]


def s16(v): return v-0x10000 if v & 0x8000 else v


def transfer(st, w, pc, out):
    op, rs, rt, rd, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0xFFFF
    st = dict(st)
    get = lambda r: st.get(r, frozenset())
    if op in (32, 33, 34, 35, 36, 37, 38, 40, 41, 43) or op == 9:       # loads, stores, addiu
        for t in get(rs):
            out.add((pc, {9: 'addiu', 32: 'lb', 33: 'lh', 35: 'lw', 36: 'lbu', 37: 'lhu', 40: 'sb', 41: 'sh', 43: 'sw'}.get(op, op), s16(imm), t))
    new = None
    if op == 35 and imm == 0x79D4: new = frozenset({'obj'})
    elif op == 35 and s16(imm) == -0x6C70: new = frozenset({'char'})
    elif op == 9 and s16(imm) == -0x6C70: new = frozenset({'ctab'})
    elif op == 35:
        new = frozenset({('obj+%#x' % s16(imm)) if t == 'obj' else ('char' if t == 'ctab' else
                         (t.rstrip('[]')+'+%#x' % s16(imm) if t.startswith('obj+0xc') and t.count('+') < 3 else None))
                         for t in get(rs)}) - {None}
    elif op == 9 and get(rs):
        new = frozenset({t+'~%#x' % s16(imm) if s16(imm) else t for t in get(rs)})
    elif op == 0 and (w & 63) in (33, 37) and (get(rs) or get(rt)):   # addu / or (move)
        new = frozenset({t if (w & 63) == 37 and rt == 0 else (t if t.endswith('[]') or t in ('ctab',) else t+'[]')
                         for t in get(rs) | get(rt)})
    wr = reloc.writes(w)
    if wr:
        if new: st[wr] = new
        else: st.pop(wr, None)
    return st


def analyse():
    b = body(); word = lambda a: struct.unpack_from('<I', b, a-OLD)[0]
    out = set(); seen = {}
    work = [(e, {}) for e in ENTRIES]
    while work:
        pc, st = work.pop()
        key = (pc, tuple(sorted((k, tuple(sorted(map(str, v)))) for k, v in st.items())))
        if key in seen: continue
        seen[key] = 1
        if not CODE <= pc < END: continue
        w = word(pc)
        kind, target = reloc.branch_info(w, pc)
        if kind is None:
            work.append((pc+4, transfer(st, w, pc, out))); continue
        st1 = transfer(st, w, pc, out)          # branch's own write (jal ra)
        slot = transfer(st1, word(pc+4), pc+4, out)
        if kind == 'call':
            after = {k: v for k, v in slot.items() if k not in CALLER_SAVED}
            work.append((pc+8, after))
            if target and CODE <= target < END: work.append((target, {}))
        elif kind == 'b':
            work.append((pc+8, slot)); work.append((target, slot))
        elif kind == 'j':
            work.append((target, slot))
    return sorted(out, key=lambda x: (x[0], str(x[3])))


if __name__ == '__main__':
    rows = analyse()
    lines = [f'{pc:08X} {op:5} {imm:#7x} {tag}' for pc, op, imm, tag in rows]
    (Path(__file__).parent/'fieldflow.txt').write_text('\n'.join(lines)+'\n')
    from collections import Counter
    print(Counter((t if '[' not in t else t, imm) for _, _, imm, t in rows).most_common())
