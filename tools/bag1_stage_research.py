"""Research helpers for any BAG1 USA stage overlay (STAGEE/ST_<stem>.DFS child 0, loaded at 801E17B0).

NEW CE port tool (2026-11-09, Shorty (1G)). Kelly's per-port scripts (notes/kelly1_port/research/
stage_inventory.py, stage_coverage.py, fieldflow.py, calls_map.py) generalised with the BAG1 stage id and the
code range as arguments, so the next port runs them instead of copying them. Kelly's own scripts and builder
are frozen and unchanged. Read-only: nothing here writes game data.

    python tools/bag1_stage_research.py inventory SYOW            # children (USA vs JP), DBI, entries, calls
    python tools/bag1_stage_research.py coverage SYOW [--code A --end A] [--entries A,B,..]
    python tools/bag1_stage_research.py fieldflow SYOW [--code A --end A] [--out FILE]
    python tools/bag1_stage_research.py calls SYOW                # byte evidence for every exe call
    python tools/bag1_stage_research.py args SYOW                 # stage-object accesses through a0..a3 / shifts

Stage id: the index of ST_<stem> in the BAG1 file-name table (stage list at 800594B8 + 336 words); DRAW and
INIT come from BAG1 USA tables 80056D7C[id] / 80058FC4[id]. Code range defaults: from the first word after a
leading table of in-body code pointers (Shorty's switch table at 801E17B4) to the last `jr ra` + 8.
"""
import argparse
import csv
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import frida_reloc as reloc
import frida_stage_ovl as ov

OLD = 0x801E17B0
BAG1_EXE = ROOT/'extracted/BAG1_USA/SCUS_942.63'
BAG2_EXE = ROOT/'extracted/USA/SLUS_011.59'
STEMS = ('HEAT', 'STRI', 'FRIE', 'HAM_', 'KERY', 'SYOW', 'PINK', 'KITY', 'HIRO', 'GAS_', 'KAPO', 'ROBO', 'PET_', 'SHOP')
DRAW_TABLE, INIT_TABLE = 0x80056D7C, 0x80058FC4
CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o+s] for o, s in (struct.unpack_from('<II', b, 8+8*i) for i in range(n))]


def exe_word(path, a):
    e = path.read_bytes()
    return struct.unpack_from('<I', e, a-0x80010000+0x800)[0]


class Stage:
    """One BAG1 USA stage body with its entries and code range."""

    def __init__(self, stem, code=None, end=None, entries=()):
        self.stem = stem.upper().ljust(4, '_')[:4]
        self.id = STEMS.index(self.stem)
        self.path = ROOT/f'extracted/BAG1_USA/STAGEE/ST_{stem.upper().rstrip("_")}.DFS'
        self.jp_path = ROOT/f'extracted/BAG1_JPN/STAGE/ST_{stem.upper().rstrip("_")}.DFS'
        self.kids = kids(self.path.read_bytes())
        d = self.kids[0]
        self.size, self.bss = struct.unpack_from('<II', d, 4)
        self.data = d[12:12+self.size]
        self.body = self.data+bytes(-self.size % 4+self.bss+8)
        self.draw = exe_word(BAG1_EXE, DRAW_TABLE+4*self.id)
        self.init = exe_word(BAG1_EXE, INIT_TABLE+4*self.id)
        self.table = []                       # leading in-body code pointers (a switch table)
        at = OLD+4
        while OLD <= (v := self.u32(at)) < OLD+self.size and v % 4 == 0:
            self.table.append(v); at += 4
        self.code = code or at
        last = max(a for a in range(OLD, OLD+self.size-3, 4) if self.u32(a) == 0x03E00008)
        self.end = end or last+8
        self.extra = tuple(entries)           # static tables elsewhere in the data (Kelly's 801E39E0)

    def u32(self, a):
        return struct.unpack_from('<I', self.body, a-OLD)[0]

    def mem(self):
        return ov.Mem(OLD, self.body)

    def indirect(self):
        return [pc for pc in range(self.code, self.end, 4)
                if (lambda w: w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31))(self.u32(pc))]

    def entries(self):
        """DRAW, INIT, the leading table and every in-code address formed by a lui pair (fixed point)."""
        entries = {self.draw, self.init, *self.table, *self.extra}
        while True:
            uses, reached, _ = reloc.analyse(self.mem(), sorted(entries), self.code, self.end)
            new = {a for k, pc, d, a, op in uses if k == 'pair' and self.code <= a < self.end} - entries
            if not new:
                return sorted(entries), uses, reached
            entries |= new

    def calls(self):
        out = {}
        for pc in range(self.code, self.end, 4):
            w = self.u32(pc)
            if w >> 26 in (2, 3):
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if not OLD <= t < OLD+self.size+self.bss:
                    out.setdefault(t, []).append(pc)
        return out


def inventory(s):
    print(f'ST_{s.stem}: BAG1 stage {s.id}, DRAW {s.draw:08X}, INIT {s.init:08X}, DBI {s.size} + bss {s.bss}, '
          f'data end {OLD+s.size:08X}, bss end {OLD+s.size+s.bss:08X}, code {s.code:08X}..{s.end:08X}')
    if s.jp_path.exists():
        jk = kids(s.jp_path.read_bytes())
        for i, (a, b) in enumerate(zip(s.kids, jk)):
            print(f'  child {i:2} {len(a):6} {len(b):6} {a[:4].hex()} {"same" if a == b else "DIFFERS"}')
    print('  leading table', [hex(a) for a in s.table])
    print('  indirect jumps', [hex(a) for a in s.indirect()])
    for t, sites in sorted(s.calls().items()):
        print(f'  exe call {t:08X} x{len(sites)} {[hex(x) for x in sites[:6]]}')


def coverage(s):
    entries, uses, reached = s.entries()
    print('entries', [hex(a) for a in entries])
    print('reached', len(reached), 'of', (s.end-s.code)//4)
    runs = []
    for a in sorted(set(range(s.code, s.end, 4))-set(reached)):
        if runs and runs[-1][1] == a:
            runs[-1][1] = a+4
        else:
            runs.append([a, a+4])
    for lo, hi in runs:
        print('unreached', hex(lo), hex(hi))
    refs = {}
    for k, pc, d, a, op in uses:
        if k != 'memoff' and 0x80010000 <= a < 0x80100000:
            refs.setdefault(a, []).append((k, pc))
    for a, lst in sorted(refs.items()):
        r = ov.remap(a)
        print(f'{a:08X} -> {r and hex(r)}  {len(lst)}x  ' + ' '.join(f'{p:08X}{k[0]}' for k, p in lst[:6]))


def _transfer(st, w, pc, out):
    op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    s16 = imm-0x10000 if imm & 0x8000 else imm
    st = dict(st)
    get = lambda r: st.get(r, frozenset())
    if op in (32, 33, 35, 36, 37, 40, 41, 43, 9):
        for t in get(rs):
            out.add((pc, {9: 'addiu', 32: 'lb', 33: 'lh', 35: 'lw', 36: 'lbu', 37: 'lhu', 40: 'sb', 41: 'sh',
                          43: 'sw'}[op], s16, t))
    new = None
    if op == 35 and imm == 0x79D4:
        new = frozenset({'obj'})
    elif op == 35 and s16 == -0x6C70:
        new = frozenset({'char'})
    elif op == 9 and s16 == -0x6C70:
        new = frozenset({'ctab'})
    elif op == 35:
        new = frozenset({('obj+%#x' % s16) if t == 'obj' else ('char' if t == 'ctab' else
                         (t.rstrip('[]')+'+%#x' % s16 if t.startswith('obj+0xc') and t.count('+') < 3 else None))
                         for t in get(rs)})-{None}
    elif op == 9 and get(rs):
        new = frozenset({t+'~%#x' % s16 if s16 else t for t in get(rs)})
    elif op == 0 and (w & 63) in (33, 37) and (get(rs) or get(rt)):
        move = rt == 0 or rs == 0                  # `move` (addu/or with zero): the same pointer, not an index
        new = frozenset({t if move else (t if t.endswith('[]') or t == 'ctab' else t+'[]')
                         for t in get(rs) | get(rt)})
    wr = reloc.writes(w)
    if wr:
        if new:
            st[wr] = new
        else:
            st.pop(wr, None)
    return st


def fieldflow(s, seeds=None):
    """Kelly's CFG tag flow (notes/kelly1_port/research/fieldflow.py) over this stage. seeds: {entry: {reg: tag}}
    adds argument-borne objects (e.g. {DRAW: {4: 'obj'}}, BAG2's stage callback passes the object in a0)."""
    entries, _, _ = s.entries()
    indirect = [e for e in entries if e not in (s.draw, s.init)]
    out = set(); seen = set()
    work = [(e, {r: frozenset({t}) for r, t in (seeds or {}).get(e, {}).items()}) for e in entries]
    while work:
        pc, st = work.pop()
        key = (pc, tuple(sorted((k, tuple(sorted(map(str, v)))) for k, v in st.items())))
        if key in seen:
            continue
        seen.add(key)
        if not s.code <= pc < s.end:
            continue
        w = s.u32(pc)
        kind, target = reloc.branch_info(w, pc)
        if kind is None:
            work.append((pc+4, _transfer(st, w, pc, out))); continue
        st1 = _transfer(st, w, pc, out)
        slot = _transfer(st1, s.u32(pc+4), pc+4, out)
        if kind == 'call':
            work.append((pc+8, {k: v for k, v in slot.items() if k not in CALLER_SAVED}))
            args = {r: v for r, v in slot.items() if r in (4, 5, 6, 7)}
            # arguments carry their tags into the callee (argument-borne objects); a jalr may reach any
            # table/pair entry, so tagged arguments go to all of them (conservative)
            for t in ([target] if target else (indirect if args else [])):
                if s.code <= t < s.end:
                    work.append((t, args))
        elif kind == 'b':
            work.append((pc+8, slot)); work.append((target, slot))
        elif kind == 'j':
            work.append((target, slot))
    return sorted(out, key=lambda x: (x[0], str(x[3])))


def arg_accesses(s):
    """Loads/stores through a0..a3 that are not stack/frame accesses, and sll by 8 (BAG1 node stride)."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32 | capstone.CS_MODE_LITTLE_ENDIAN)
    out = []
    for pc in range(s.code, s.end, 4):
        w = s.u32(pc)
        op, rs = w >> 26, (w >> 21) & 31
        if op in (32, 33, 35, 36, 37, 40, 41, 43) and rs in (4, 5, 6, 7):
            i = next(md.disasm(struct.pack('<I', w), pc))
            out.append((pc, f'{i.mnemonic} {i.op_str}'))
        if op == 0 and w & 63 == 0 and (w >> 6) & 31 == 8 and w:
            i = next(md.disasm(struct.pack('<I', w), pc))
            out.append((pc, f'{i.mnemonic} {i.op_str}'))
    return out


def funcmap():
    sizes = {}
    with open(ROOT/'notes/frida_port_research/overlays/funcmap_BAG1_BAG2.csv', encoding='utf-8') as fh:
        for r in csv.DictReader(fh):
            sizes[int(r['a_addr'], 16)] = (int(r['a_size']), r['b_addr'])
    return sizes


def _mask(words):
    out = []
    for w in words:
        op = w >> 26
        if op in (2, 3):
            w &= 0xFC000000
        elif op == 15 or op in (9, 13, 32, 33, 35, 36, 37, 40, 41, 43):
            w &= 0xFFFF0000
        out.append(w)
    return out


def func_length(e, a):
    o = a-0x80010000
    while struct.unpack_from('<I', e, o)[0] != 0x03E00008:
        o += 4
    return o+8-(a-0x80010000)


def twins(a, n=None):
    """(length, exact BAG2 matches, masked matches) for BAG1 exe routine a."""
    b1, b2 = BAG1_EXE.read_bytes()[0x800:], BAG2_EXE.read_bytes()[0x800:]
    n = n or (12 if a in (0x800500EC, 0x800500FC) else func_length(b1, a))
    pat = b1[a-0x80010000:a-0x80010000+n]
    w1 = _mask(struct.unpack(f'<{n//4}I', pat))
    exact = [0x80010000+i for i in range(0, len(b2)-n, 4) if b2[i:i+n] == pat]
    masked = [0x80010000+i for i in range(0, len(b2)-n, 4)
              if _mask([struct.unpack_from('<I', b2, i)[0]])[0] == w1[0]
              and _mask(struct.unpack_from(f'<{n//4}I', b2, i)) == w1]
    return n, exact, masked


def main(argv=None):
    p = argparse.ArgumentParser()
    p.add_argument('cmd', choices=('inventory', 'coverage', 'fieldflow', 'calls', 'args'))
    p.add_argument('stem')
    p.add_argument('--code', type=lambda x: int(x, 16))
    p.add_argument('--end', type=lambda x: int(x, 16))
    p.add_argument('--out')
    p.add_argument('--entries', type=lambda x: [int(v, 16) for v in x.split(',')], default=[],
                   help='extra entries, e.g. a static call table in the data: 801E286C,801E293C')
    a = p.parse_args(argv)
    s = Stage(a.stem, a.code, a.end, a.entries)
    if a.cmd == 'inventory':
        inventory(s)
    elif a.cmd == 'coverage':
        coverage(s)
    elif a.cmd == 'fieldflow':
        rows = fieldflow(s, {s.draw: {4: 'obj'}})
        lines = [f'{pc:08X} {op:5} {imm:#7x} {tag}' for pc, op, imm, tag in rows if not str(tag).startswith('ctab')]
        text = '\n'.join(lines)+'\n'
        if a.out:
            Path(a.out).write_text(text)
        print(text, end='')
    elif a.cmd == 'calls':
        fm = funcmap()
        for t in sorted(s.calls()):
            n, exact, masked = twins(t)
            print(f'{t:08X} len {n:4} funcmap {fm.get(t)} CALLS {ov.CALLS.get(t) and hex(ov.CALLS[t])} '
                  f'exact {[hex(x) for x in exact]} masked {[hex(x) for x in masked[:4]]}')
    elif a.cmd == 'args':
        for pc, t in arg_accesses(s):
            print(f'{pc:08X} {t}')


if __name__ == '__main__':
    main()
