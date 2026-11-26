"""Scope the native-character-id work (notes/NATIVE_CHARACTER_IDS.txt).

Read-only. Works on the current candidate (BAG2_build/candidate/files) and the
Studio manifest's module list, so CE additions are included. Writes
notes/native_ids/scope.json and prints a summary:

  - every code module at its load address (exe + all mapped DBI/packed code)
  - every reference into each character-indexed table, by module
  - size-arithmetic idioms (x*18, x*19, x*36, ...) per module
  - which RAM ranges between the executable image and the overlay area are
    referenced at all (static reference map; runtime use is measured separately)
  - CE changes to the executable: in-place edits vs. code in reused areas

    python tools/roster_scope.py
"""
import collections, csv, json, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import ce_ghidra as g

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'notes/native_ids'
CAND = ROOT / 'BAG2_build/candidate/files'
EXE_BASE = 0x80010000
LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x22, 0x26}
STORES = {0x28, 0x29, 0x2B, 0x2A, 0x2E}
OVERLAY = {'o3': 'Stage Play', 'o4': 'Game Flow', 'o5': 'Character Select', 'o6': 'Mode 1', 'o2': 'Title and Options'}
MULTS = {9, 18, 19, 36, 38, 72, 76, 0x90, 0x98, 0x4C, 0x48}


def modules():
    m = json.loads(g.MANIFEST.read_text())
    files = {name: (CAND / name).read_bytes() for name in ('SLUS_011.59', 'BUST2.BIN')}
    out = []
    import game_flow_extension as gfx
    for c in gfx.components(m['components'], files['BUST2.BIN']):
        data = files[c['file']]
        if c['locator']['kind'] == 'packed':
            body = g.read_packed(data, c['locator'])
        else:
            off, size = g.span(data, c['locator'])
            body = data[off:off + size]
        out.append((c['name'], int(c['base'], 16), bytes(body)))
    return out


def references(base, body):
    """(site, target, kind): lui pairs (linear, reset at control transfers), jal/j, pointer words."""
    refs = []
    lui = {}
    for off in range(0, len(body) - 3, 4):
        w = struct.unpack_from('<I', body, off)[0]
        site = base + off
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if 0x80000000 <= w < 0x80200000:
            refs.append((site, w, 'word'))
        if op in (2, 3):
            refs.append((site, 0x80000000 | (w & 0x3FFFFFF) << 2, 'jal' if op == 3 else 'j'))
        if op == 0x0F:
            lui[rt] = (imm << 16, site)
            continue
        if rs in lui and (op in LOADS or op in STORES or op in (0x09, 0x0D)) and site - lui[rs][1] < 0x100:
            v = (lui[rs][0] | imm) if op == 0x0D else (lui[rs][0] + simm) & 0xFFFFFFFF
            refs.append((site, v, 'pair'))
        # a register written by something else no longer holds the lui value
        dest = rt if op in (0x09, 0x0D, 0x0C, 0x0A, 0x0B) or op in LOADS else ((w >> 11) & 31 if op == 0 else None)
        if dest in lui and not (op == 0x09 and rs == dest):
            lui.pop(dest, None)
    return refs


def multiplies(base, body):
    """Sites computing x*K for K in MULTS with shift/add/sub chains (as notes/frida_port_research/roster/mulscan.py)."""
    n = len(body) // 4
    W = [struct.unpack_from('<I', body, 4 * i)[0] for i in range(n)]
    found = []
    for i in range(n):
        w = W[i]
        if w >> 26 or w & 0x3F:
            continue
        rd = (w >> 11) & 31; rt = (w >> 16) & 31; sa = (w >> 6) & 31
        if not (rd and rt and sa):
            continue
        mul = {rd: 1 << sa, rt: 1}; best = None
        for j in range(i + 1, min(n, i + 10)):
            x = W[j]
            if x >> 26:
                continue
            f = x & 0x3F; rs_ = (x >> 21) & 31; rt_ = (x >> 16) & 31; rd_ = (x >> 11) & 31; sa_ = (x >> 6) & 31
            if f == 0 and rt_ in mul: mul[rd_] = mul[rt_] << sa_
            elif f == 0x21 and rs_ in mul and rt_ in mul: mul[rd_] = mul[rs_] + mul[rt_]
            elif f == 0x23 and rs_ in mul and rt_ in mul: mul[rd_] = mul[rs_] - mul[rt_]
            else:
                mul.pop(rd_, None); continue
            if mul.get(rd_) in MULTS and j - i >= 1:
                best = (base + 4 * j, mul[rd_])
        if best:
            found.append((base + 4 * i, best[0], best[1]))
    # one per end site
    return sorted({e: (s, e, k) for s, e, k in found}.values())


def tables():
    rows = []
    with open(ROOT / 'notes/frida_port_research/roster/roster_tables.csv', newline='') as f:
        for r in csv.DictReader(f):
            a = int(r['address'].split('/')[0], 16)
            if r['bytes'] == 'v':          # mis-quoted row: o5 icon UVs {u,v,w,h}[18]
                r = dict(r, bytes='72', layout='[18] {u,v,w,h}', what='grid icon UVs')
            size = int(str(r['bytes']).split('(')[0].split('/')[0])
            rows.append(dict(where=r['where'], address=a, size=size, layout=r['layout'], what=r['what']))
    # CE relocations of retail tables (build_frida_slot / Frida costume work)
    rows.append(dict(where='exe(CE)', address=0x8003B8BC, size=288, layout='[4 cost][2 side][18] u16',
                     what='model+anim entry (relocated 80056850, 4 costumes)'))
    return rows


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    mods = modules()
    allrefs = {name: references(base, body) for name, base, body in mods}
    result = dict(modules=[dict(name=n, base=f'{b:08X}', size=len(d)) for n, b, d in mods])

    # character tables and their readers
    tbl = []
    for t in tables():
        lo, hi = t['address'], t['address'] + t['size']
        readers = collections.defaultdict(list)
        only = OVERLAY.get(t['where'][:2])     # code-module tables: same addresses in every module
        for name, refs in allrefs.items():
            if only and name != only:
                continue
            for site, v, kind in refs:
                if lo <= v < hi and kind != 'jal':
                    readers[name].append(f'{site:08X}:{kind}')
        tbl.append(dict(t, address=f"{t['address']:08X}", readers=dict(readers),
                        reader_count=sum(len(v) for v in readers.values())))
    result['tables'] = tbl

    # size arithmetic
    mults = {}
    for name, base, body in mods:
        sites = multiplies(base, body)
        if sites:
            mults[name] = [f'{s:08X}..{e:08X} x{k}' for s, e, k in sites]
    result['multiplies'] = mults

    # global RAM referenced between the executable image and the first overlay
    exe = next(d for n, b, d in mods if n == 'Main Executable')
    img_end = EXE_BASE + len(exe)
    lo, hi = img_end - 0x10, 0x8008F6C0
    targets = collections.Counter()
    for refs in allrefs.values():
        for site, v, kind in refs:
            if lo <= v < hi and kind in ('pair', 'word'):
                targets[v] += 1
    addrs = sorted(targets)
    gaps = [(a, b) for a, b in zip(addrs, addrs[1:]) if b - a >= 0x800]
    result['globals'] = dict(image_end=f'{img_end:08X}', lowest=f'{addrs[0]:08X}', highest=f'{addrs[-1]:08X}',
                             distinct_targets=len(addrs),
                             unreferenced_gaps=[dict(start=f'{a:08X}', next_ref=f'{b:08X}', bytes=b - a) for a, b in gaps])

    # CE changes to the executable versus retail
    retail = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
    runs = []; i = 0
    while i < len(exe):
        if exe[i] != retail[i]:
            j = i
            while j < len(exe) and (exe[j] != retail[j] or exe[j:j + 8] != retail[j:j + 8]):
                j += 1
            runs.append((EXE_BASE + i, j - i)); i = j
        else:
            i += 1
    result['exe_changes'] = dict(regions=len(runs), bytes=sum(n for a, n in runs),
                                 large_regions=[f'{a:08X}+{n}' for a, n in runs if n >= 64])
    (OUT / 'scope.json').write_text(json.dumps(result, indent=1) + '\n')

    print(f"{len(mods)} code modules")
    print(f"{len(tbl)} character tables, {sum(t['reader_count'] for t in tbl)} references")
    by = collections.Counter()
    for t in tbl:
        for name, r in t['readers'].items():
            by[name] += len(r)
    print('references by module:', dict(by.most_common(12)))
    print('size-arithmetic sites:', {k: len(v) for k, v in mults.items() if len(v)}, 'total', sum(map(len, mults.values())))
    gl = result['globals']
    print('globals', gl['lowest'], '..', gl['highest'], 'targets', gl['distinct_targets'],
          'gaps>=2KB', [(x['start'], x['bytes']) for x in gl['unreferenced_gaps']])
    print('exe CE changes', result['exe_changes']['regions'], 'regions', result['exe_changes']['bytes'], 'bytes;',
          len(result['exe_changes']['large_regions']), 'regions >= 64 bytes')


if __name__ == '__main__':
    main()
