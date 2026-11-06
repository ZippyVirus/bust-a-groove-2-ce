"""Function-level semantic comparison of Strike's JP and USA stage code (ST_STRI child 0).

The two DBI_ bodies are different compiles (JP loads at 801DCDF8 with JP exe addresses, USA at 801E17B0;
scheduling and address materialisation differ, see stage_region_diff.py). Per function (starts = DRAW,
INIT and every in-body jal target, in address order) this compares what the code *does*:
  - its callees in order (in-body -> function index, exe -> JP/USA address, paired positionally),
  - its exe data references (constant-propagated lui/lo addresses, frida_reloc) -> JP/USA pairs,
  - its in-body data references (literal data / bss, as offsets from the data / bss start),
  - the multiset of plain constants (li/ori/slti/sltiu/andi/shift amounts) and of load/store offsets
    whose base is not a constant address (struct fields).
Any function whose features differ is printed in full. The JP->USA exe pairs it learns are printed
and checked for consistency (one USA address per JP address). Call pairs are exact; data pairs are
positional (first use per function) and may sit at a different offset into the same object where the
two compiles form the base differently (e.g. JP 8004EE14 = JP sin table 8004E114 + 0xD00, USA uses the
table base 80051B74): read the differing functions side by side (STAGE.md section 1).
Run: python notes/strike1_port/research/stage_region_compare.py"""
import struct
import sys
from collections import Counter
from pathlib import Path
import importlib.util
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT/'tools'))
import frida_reloc as reloc
_spec = importlib.util.spec_from_file_location('strike1_stage_inventory', Path(__file__).resolve().parent/'stage_inventory.py')
inv = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(inv)   # by path: other ports have a stage_inventory too

R = {'usa': dict(base=0x801E17B0, draw=0x801E25DC, init=0x801E2810, end=0x801E286C),
     'jp': dict(base=0x801DCDF8, draw=0x801DDC60, init=0x801DDED8, end=0x801DDF3C)}


class Mem:
    def __init__(s, base, data): s.base, s.data = base, data
    def u32(s, a): return struct.unpack_from('<I', s.data, a-s.base)[0]


def region(name):
    r = dict(R[name]); b, size, bss = inv.body(name)
    r.update(body=b+bytes(-len(b) % 4+bss+8), size=size, bss=bss)
    base = r['base']; mem = Mem(base, r['body']); r['mem'] = mem
    uses, reached, _ = reloc.analyse(mem, [r['draw'], r['init']], base+4, r['end'])
    r['uses'], r['reached'] = uses, reached
    starts = {r['draw'], r['init'], base+4}
    for pc in range(base+4, r['end'], 4):
        w = mem.u32(pc)
        if w >> 26 == 3:
            t = 0x80000000 | (w & 0x3FFFFFF) << 2
            if base <= t < r['end']:
                starts.add(t)
    r['starts'] = sorted(starts)
    return r


def where(r, a):
    base = r['base']
    if base+4 <= a < r['end']:
        return 'code'
    if r['end'] <= a < base+r['size']:
        return f'D+{a-r["end"]:#x}'
    if base+r['size'] <= a < base+r['size']+r['bss']+8:
        return f'B+{a-base-r["size"]:#x}'
    return None


def show(c):
    if isinstance(c, str):
        return c
    if isinstance(c, int):
        return hex(c)
    return (c[0], hex(c[1]))


def features(r):
    fs = []
    starts = r['starts']+[r['end']]
    idx = {s: i for i, s in enumerate(r['starts'])}
    mem = r['mem']
    byfunc = {}
    for k, pc, d, a, op in r['uses']:
        if k == 'memoff':
            continue
        byfunc.setdefault(pc, []).append(a)
    for i in range(len(starts)-1):
        lo, hi = starts[i], starts[i+1]
        calls, exe, local, consts, fields = [], [], [], Counter(), Counter()
        constpc = set()
        for pc in range(lo, hi, 4):
            for a in byfunc.get(pc, []):
                constpc.add(pc)
                w = where(r, a)
                if w is None and 0x80010000 <= a < 0x80100000:
                    exe.append(a)
                elif w and w != 'code':
                    local.append(w)
                elif w == 'code':
                    local.append(f'code:{idx.get(a, hex(a))}')
        for pc in range(lo, hi, 4):
            w = mem.u32(pc); op = w >> 26; rs = (w >> 21) & 31; imm = w & 0xFFFF
            if op == 3:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                calls.append(f'f{idx[t]}' if t in idx else t)
            elif op == 2:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if not lo <= t < hi:
                    calls.append(f'j:f{idx.get(t, hex(t))}' if r['base'] <= t < r['end'] else ('j', t))
            elif op == 15 or pc in constpc:
                continue
            elif op in (9, 13) and rs == 0:
                consts[('li', reloc.s16(imm) if op == 9 else imm)] += 1
            elif op in (10, 11, 12):
                consts[({10: 'slti', 11: 'sltiu', 12: 'andi'}[op], reloc.s16(imm) if op != 12 else imm)] += 1
            elif op == 9 and rs != 29:
                consts[('addiu', reloc.s16(imm))] += 1
            elif op == 0 and w & 63 in (0, 2, 3) and w:
                consts[(('sll', 'x', 'srl', 'sra')[w & 63], (w >> 6) & 31)] += 1
            elif op in reloc.LOADS | reloc.STORES and rs not in (29, 1):
                fields[(op, reloc.s16(imm))] += 1
        fs.append(dict(start=lo, size=hi-lo, calls=calls, exe=exe, local=local, consts=consts, fields=fields))
    return fs


def main(verbose=True):
    U, J = region('usa'), region('jp')
    out = print if verbose else (lambda *a, **k: None)
    for n, r in (('usa', U), ('jp', J)):
        out(n, 'functions', len(r['starts']), 'reached', len(r['reached']), 'of', (r['end']-r['base']-4)//4)
    fu, fj = features(U), features(J)
    assert len(fu) == len(fj), (len(fu), len(fj))
    pairs = {}
    diffs = []
    for i, (a, b) in enumerate(zip(fu, fj)):
        cu, cj = a['calls'], b['calls']
        ok = len(cu) == len(cj)
        if ok:
            for x, y in zip(cu, cj):
                if isinstance(x, int) and isinstance(y, int):
                    pairs.setdefault(y, set()).add(x)
                elif isinstance(x, tuple) and isinstance(y, tuple):
                    pairs.setdefault(y[1], set()).add(x[1])
                elif x != y:
                    ok = False
        ue = list(dict.fromkeys(a['exe'])); je = list(dict.fromkeys(b['exe']))
        if len(ue) == len(je):
            for x, y in zip(ue, je):
                pairs.setdefault(y, set()).add(x)
        else:
            ok = False
        same = ok and Counter(a['local']) == Counter(b['local']) and a['consts'] == b['consts'] \
            and a['fields'] == b['fields'] and len(a['exe']) == len(b['exe'])
        out(f'f{i:2} usa {a["start"]:08X} {a["size"]:5}  jp {b["start"]:08X} {b["size"]:5}  {"same" if same else "DIFFERS"}')
        if not same:
            diffs.append(i)
            out('   calls usa', [show(c) for c in cu]); out('   calls jp ', [show(c) for c in cj])
            out('   exe usa', [hex(x) for x in a['exe']]); out('   exe jp ', [hex(x) for x in b['exe']])
            if Counter(a['local']) != Counter(b['local']):
                out('   local usa', sorted(a['local'])); out('   local jp ', sorted(b['local']))
            if a['consts'] != b['consts']:
                out('   consts usa-jp', dict(a['consts']-b['consts']), ' jp-usa', dict(b['consts']-a['consts']))
            if a['fields'] != b['fields']:
                out('   fields usa-jp', dict(a['fields']-b['fields']), ' jp-usa', dict(b['fields']-a['fields']))
    out('differing functions', diffs)
    out('JP -> USA exe pairs:')
    for j, u in sorted(pairs.items()):
        out(f'  {j:08X} -> {sorted(hex(x) for x in u)}' + ('  INCONSISTENT' if len(u) > 1 else ''))
    return fu, fj, pairs, diffs


if __name__ == '__main__':
    main()
