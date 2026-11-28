"""Final-link census: what the CE relink and its installers change in vanilla routines (NEW CE 2026-11-26).

tools/ce_census.py compares a build's prelink/ files (Studio layout) with retail. The disc's files are made from them
by tools/relayout.py apply(): the BSS relocation, the character-table and save-block moves, then installers that write
code and data (stage_ring, song_charts, victim_framing, native_tables, save_block, controller_remapping, added_stages,
bag1_fever, xa_track_map, bag1_soft_clamp, widescreen, archive_dir, roster, soundtrack_pick, ...). This tool replays
apply() on prelink/ with every installer wrapped, checks the replay equals the image's files/, and classifies every
word of every code module that differs between prelink and final:

  relocation    the word a pure relink produces (relink(tables=False)): the same instruction, a moved address;
  table address the word the table-aware relink produces where only the 16-bit immediate of a lui / addiu / ori /
                load / store changed (a character table or save block at its new home);
  table index   the table-aware relink's other edits (native_tables / save_block index arithmetic: row strides,
                capacities): a CE code change;
  rewrite       written by an installer (named) or after apply() (the build's later steps): a CE code change made at
                final link, which needs vanilla C plus a marked CE diff like any other.

Words are assigned to retail functions with the 2026-11-02 inventory (module names and aliases).

    python tools/final_link_census.py [IMAGE]     # writes notes/ce_census_20261126/final_link.json
"""
import collections
import functools
import json
import struct
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import relayout as RL  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
INV = ROOT / 'notes/vanilla_inventory_20261102/inventory.json'
OUT = ROOT / 'notes/ce_census_20261126/final_link.json'
DEFAULT = ROOT / 'BAG2_build/tests/candidate-20261126'   # candidate image C9F79E33 (5d9497bc), pinned 2026-11-27
EXE_BASE = 0x80010000
IMM_OPS = {0x0F, 0x09, 0x0D} | RL.LOADS | RL.STORES        # lui addiu ori, loads, stores

# (module, function) pairs apply() calls on mutable bytes; wrapped to record which bytes each one changes
INSTALLERS = [('stage_ring', 'install'), ('song_charts', 'patch_chart_load'), ('victim_framing', 'patch_readers'),
              ('victim_framing', 'patch_headers'), ('save_block', 'install'), ('native_tables', 'install_strings'),
              ('controller_remapping', 'install'), ('added_stages', 'install'), ('bag1_fever', 'install'),
              ('xa_track_map', 'install'), ('bag1_soft_clamp', 'install'), ('widescreen', 'install'),
              ('archive_dir', 'install_code'), ('roster', 'install'), ('soundtrack_pick', 'install'),
              ('song_charts', 'install')]


class Recorder:
    """Wraps installers; {installer: set of ('exe', address) or (module, address)} of the bytes each changed."""

    def __init__(self, bases):
        self.bases, self.touched = bases, collections.defaultdict(set)
        self.saved = []

    def wrap(self, mod, fn):
        import importlib
        m = importlib.import_module(mod)
        orig = getattr(m, fn)
        name = f'{mod}.{fn}'

        @functools.wraps(orig)
        def inner(*args, **kw):
            before = []
            for a in args:
                if isinstance(a, bytearray):
                    before.append(('exe', a, bytes(a)))
                elif isinstance(a, dict) and a and all(isinstance(v, (bytes, bytearray)) for v in a.values()):
                    before.append(('bodies', a, {k: bytes(v) for k, v in a.items()}))
            out = orig(*args, **kw)
            for kind, obj, old in before:
                if kind == 'exe':
                    new = bytes(obj)
                    for o in range(0x800, min(len(old), len(new)) - 3, 4):
                        if old[o:o + 4] != new[o:o + 4]:
                            self.touched[name].add(('Main Executable', EXE_BASE + o - 0x800))
                else:
                    for k, v in obj.items():
                        o0 = old.get(k)
                        if o0 is None or k not in self.bases:
                            continue
                        v = bytes(v)
                        for o in range(0, min(len(o0), len(v)) - 3, 4):
                            if o0[o:o + 4] != v[o:o + 4]:
                                self.touched[name].add((k, self.bases[k] + o))
            return out
        setattr(m, fn, inner)
        self.saved.append((m, fn, orig))

    def restore(self):
        for m, fn, orig in self.saved:
            setattr(m, fn, orig)


def functions():
    inv = json.loads(INV.read_text(encoding='utf-8-sig'))
    names = {}
    for m in inv['module_inventory']:
        for al in (m.get('aliases') or [dict(name=m['name'])]):
            names[al['name']] = m['id']
    names['Main Executable'] = 'main'
    fr = collections.defaultdict(list)
    for f in inv['functions']:
        for lo, hi in f['ranges']:
            fr[f['module_id']].append((lo, hi, int(f['entry'], 16), f['detected_name']))
    return names, fr


def main(image):
    image = Path(image)
    pre = {'SLUS_011.59': image / 'prelink/SLUS_011.59', 'BUST2.BIN': image / 'prelink/BUST2.BIN'}
    _, _, pmods = RL.load(pre)
    _, _, fmods = RL.load(image)                    # load() reads <dir>/files/
    bases = {n: b for n, b, _ in pmods}
    prog = RL.Program(pmods)
    flows = RL.all_flows(prog)
    pure, _ = RL.relink(prog, flows, tables=False)
    tables, _ = RL.relink(prog, flows, tables=True)
    rec = Recorder(bases)
    for mod, fn in INSTALLERS:
        rec.wrap(mod, fn)
    tmp = Path(tempfile.mkdtemp(prefix='final_link_'))
    try:
        RL.apply(pre, tmp)
    finally:
        rec.restore()
    replay_equal = {n: (tmp / 'files' / n).read_bytes() == (image / 'files' / n).read_bytes()
                    for n in ('SLUS_011.59', 'BUST2.BIN')}
    _, _, rmods = RL.load(tmp)
    replay = {n: d for n, _, d in rmods}
    owner = {}
    for inst, addrs in rec.touched.items():
        for k in addrs:
            owner.setdefault(k, []).append(inst)
    names, fr = functions()
    pre_b = {n: d for n, _, d in pmods}
    rows = collections.defaultdict(lambda: dict(relocation=0, table_move=0, rewrite=collections.Counter()))
    unassigned = collections.Counter()
    modules = []
    for n, base, fin in fmods:
        p = pre_b.get(n)
        if p is None:
            continue
        mid = names.get(n)
        counts = collections.Counter()
        size = min(len(p), len(fin))
        for o in range(0, size - size % 4, 4):
            if p[o:o + 4] == fin[o:o + 4]:
                continue
            a = base + o
            w = fin[o:o + 4]
            if pure.get(n, b'')[o:o + 4] == w:
                kind = 'relocation'
            elif tables.get(n, b'')[o:o + 4] == w:
                pw, fw = struct.unpack('<I', p[o:o + 4])[0], struct.unpack('<I', w)[0]
                imm_only = (pw ^ fw) & 0xFFFF0000 == 0 and (pw >> 26) in IMM_OPS
                kind = 'table_move' if imm_only else 'rewrite:native_tables/save_block index edit'
            else:
                by = owner.get((n, a)) or (['after relayout.apply (build steps)'] if replay.get(n, b'')[o:o + 4] != w
                                            else ['relayout.apply (inline)'])
                kind = 'rewrite:' + '+'.join(sorted(set(by)))
            counts[kind.split(':')[0]] += 1
            hit = [(e, dn) for lo, hi, e, dn in fr.get(mid, ()) if lo <= a < hi]
            if not hit:
                unassigned[(n, kind.split(':')[0])] += 1
                continue
            e, dn = hit[0]
            r = rows[(mid, n, e)]
            r['name'] = dn
            if kind == 'relocation':
                r['relocation'] += 1
            elif kind == 'table_move':
                r['table_move'] += 1
            else:
                r['rewrite'][kind.split(':', 1)[1]] += 1
        if counts:
            modules.append(dict(module=n, module_id=mid, **counts))
    out = []
    for (mid, n, e), r in sorted(rows.items(), key=lambda kv: (kv[0][0] or '', kv[0][2])):
        out.append(dict(module_id=mid, module=n, entry=f'{e:08X}', ghidra=r['name'], relocation=r['relocation'],
                        table_move=r['table_move'], rewrite=dict(r['rewrite'])))
    result = dict(image=str(image), replay_equals_files=replay_equal, modules=modules,
                  outside_functions=[dict(module=n, kind=k, words=c) for (n, k), c in sorted(unassigned.items())],
                  routines=out)
    OUT.write_bytes((json.dumps(result, indent=1) + '\n').encode())
    rw = [r for r in out if r['rewrite']]
    tm = [r for r in out if r['table_move'] and not r['rewrite']]
    print('replay equals files:', replay_equal)
    print(f'routines touched at final link: {len(out)}; with code rewrites {len(rw)}; table moves only {len(tm)}; '
          f'relocation only {len(out) - len(rw) - len(tm)}')
    by = collections.Counter(p for r in rw for p in r['rewrite'])
    print('rewrites by producer:', dict(by))
    return result


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else DEFAULT)
