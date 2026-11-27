"""CE executable census against retail USA (NEW CE 2026-11-26; DECOMPILATION_ARCHITECTURE_PLAN.md section 11).

Compares a CE build's pre-relink files (BAG2_build/tests/<image>/prelink: SLUS_011.59 and BUST2.BIN in Studio/retail
address space) with extracted/USA, module by module, using the retail function boundaries of the 2026-11-02 census
(notes/vanilla_inventory_20261102/inventory.json: 56 unique modules, 3,251 entries, every stored copy as an alias):

- changed: retail functions with at least one changed instruction word in some copy (a CE edit inside the routine:
  a hook, a patched constant, a C body imported in place, a moved word);
- data: changed words outside every recovered function (tables, strings, caves, BSS growth);
- added: bytes a CE copy has past the retail payload's end (CE code / data appended to the module);
- callees: retail functions that changed or added CE code reaches by jal/j (routines CE code is built on);
- hooked (NEW 2026-11-26, user: "also routines and functions patched or hooked on to from the vanilla BAG2"): the
  retail jal/j target of every changed word whose retail word was a call or jump (the routine a CE hook took the
  call away from, or wraps), and every retail function address held by a changed data word, before or after the
  change (entries of the state, handler and character-overlay tables CE edited).

Every row is a routine some CE feature works inside of, on top of, or calls: the denominator for "each CE change has
vanilla C under it". Decompilation status is joined from the decomp/*/annotations.json entries and the C sources that
define or reconstruct each entry (decomp/**/*.c headers naming the address), and from the differential tests that
name it (tools/test_*.py). Rows CE added as new archive entries (ports, CE packages) are counted separately.

    python tools/ce_census.py BAG2_build/tests/candidate-20261126      # writes notes/ce_census_20261126/
"""
import collections
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bpe  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
INV = ROOT / 'notes/vanilla_inventory_20261102/inventory.json'
OUT = ROOT / 'notes/ce_census_20261126'
EXE_BASE = 0x80010000


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def resolve(archive, path):
    b = archive
    for i in path:
        if b[:4] == b'BPE_':
            b = bpe.decompress(b)
        b = kids(b)[i]
    if b[:4] == b'BPE_':
        b = bpe.decompress(b)
    return b


def dbi_code(b):
    if b[:4] != b'DBI_':
        raise ValueError('not a DBI payload')
    return b[12:]


def exe_code(b):
    size = struct.unpack_from('<I', b, 0x1C)[0]
    return b[0x800:0x800 + size]


def scan_calls(code, base, lo, hi):
    """jal/j targets of the words code[lo:hi] (offsets), as absolute addresses."""
    out = set()
    for o in range(lo - lo % 4, hi, 4):
        if o + 4 > len(code):
            break
        w = struct.unpack_from('<I', code, o)[0]
        if w >> 26 in (2, 3):
            out.add(((base + o) & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    return out


def evidence():
    """{address: {'names': set, 'c': set of files, 'tests': set, 'confidence': set}} from the decomp tree."""
    ev = collections.defaultdict(lambda: dict(names=set(), c=set(), tests=set(), confidence=set()))
    for p in ROOT.glob('decomp/*/annotations.json'):
        try:
            d = json.loads(p.read_text(encoding='utf-8-sig'))
        except Exception:
            continue

        def walk(n):
            if isinstance(n, dict):
                a = n.get('entry') or n.get('at') or n.get('address')   # main executable annotations use 'address'
                if isinstance(a, str) and re.fullmatch(r'[0-9A-Fa-f]{8}', a):
                    e = ev[int(a, 16)]
                    if n.get('name'):
                        e['names'].add(n['name'])
                    if n.get('confidence'):
                        e['confidence'].add(n['confidence'])
                for v in n.values():
                    walk(v)
            elif isinstance(n, list):
                for v in n:
                    walk(v)
        walk(d)
    addr = re.compile(r'\b(?:0x)?(80[0-9A-Fa-f]{6})\b')
    for p in ROOT.glob('decomp/**/*.c'):
        rel = p.relative_to(ROOT).as_posix()
        if '/raw/' in rel:
            continue
        head = p.read_text(encoding='utf-8', errors='replace')
        for m in addr.finditer(head):
            ev[int(m[1], 16)]['c'].add(rel)
    for p in ROOT.glob('tools/test_*.py'):
        t = p.read_text(encoding='utf-8', errors='replace')
        for m in addr.finditer(t):
            ev[int(m[1], 16)]['tests'].add(p.name)
    return ev


def proof_results():
    """{(module id, entry): {'retail': 'pass'|'fail', 'ce': ...}} from the proof runners' JSON outputs."""
    out = {}
    inv = json.loads(INV.read_text(encoding='utf-8-sig'))
    alias = {al['name']: m['id'] for m in inv['module_inventory'] for al in (m.get('aliases') or [dict(name=m['name'])])}
    for p in sorted(OUT.glob('proof_*.json')):
        d = json.loads(p.read_text(encoding='utf-8'))
        for row in d.get('overlay_routines', {}).values():   # per overlay copy routine (tools/prove_exe.py units)
            mid = alias.get(row['module'])
            if mid:
                for mode in ('retail', 'ce', 'final'):
                    if mode in row:
                        prev = out.setdefault((mid, row['entry']), {}).get(mode)
                        out[(mid, row['entry'])][mode] = 'fail' if 'fail' in (prev, row[mode]) else 'pass'
        if 'copies' in d:                    # per overlay copy (tools/prove_fx_setup.py): module name -> entry, modes
            for name, row in d['copies'].items():
                mid = alias.get(name)
                if mid:
                    for mode in ('retail', 'ce', 'final'):
                        if mode in row:
                            prev = out.setdefault((mid, row['setup']), {}).get(mode)
                            out[(mid, row['setup'])][mode] = 'fail' if 'fail' in (prev, row[mode]) else 'pass'
            continue
        mid = d.get('module_id', 'dbi_4')
        for mode in ('retail', 'ce', 'final'):
            for e, row in d.get(mode, {}).items():
                # prove_exe.py also runs native Game Flow routines (loaded next to the executable): their C lives
                # under decomp/game_flow/, so the row belongs to that module, not the executable
                m = 'dbi_4' if str(row.get('source', '')).replace('\\', '/').startswith('decomp/game_flow/') else mid
                prev = out.setdefault((m, e.upper()), {}).get(mode)
                out[(m, e.upper())][mode] = 'fail' if 'fail' in (prev, row['result']) else row['result']
    return out


def retail_references():
    """{address: set of modules} for every jal/j target and every word that equals an executable address, over the
    USA executable and every retail overlay (one copy per unique module). Function pointers built from lui/addiu pairs
    are not seen: a 'no reference' class below says "none found", not "none exists"."""
    inv = json.loads(INV.read_text(encoding='utf-8-sig'))
    refs = collections.defaultdict(set)

    def scan(code, base, name):
        for o in range(0, len(code) - 3, 4):
            w = struct.unpack_from('<I', code, o)[0]
            if w >> 26 in (2, 3):
                refs[((base + o) & 0xF0000000) | (w & 0x3FFFFFF) << 2].add(name)
            if 0x80010000 <= w < 0x80060000:
                refs[w].add(name + ' (word)')
    scan(exe_code((ROOT / 'extracted/USA/SLUS_011.59').read_bytes()), EXE_BASE, 'Main Executable')
    bust = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    for m in inv['module_inventory']:
        if m['id'] == 'main':
            continue
        al = (m.get('aliases') or [None])[0]
        if al and al.get('path'):
            try:
                scan(dbi_code(resolve(bust, al['path'])), int(m['base'], 16), m['name'])
            except Exception:
                pass
    return refs


def psyq_entries():
    import csv
    path = ROOT / 'decomp/main_executable/psyq_symbols_USA.csv'
    return {r['address'].upper().replace('0X', ''): r for r in csv.DictReader(path.open(encoding='utf-8'))}         if path.exists() else {}


def indirect_evidence():
    """({(module id, entry): unit} retail routines executed inside a unit that passed both references,
        {(module id, entry): harness row} the retail Game Flow harness evidence (proof_game_flow_retail_harness.json))."""
    inside, harness = {}, {}
    for p in sorted(OUT.glob('proof_*.json')):
        d = json.loads(p.read_text(encoding='utf-8'))
        mid = d.get('module_id', 'dbi_4')
        for e, row in d.get('retail_harness', {}).items():
            harness[(mid, e.upper())] = row
        for e, row in d.get('retail', {}).items():
            ce = d.get('ce', {}).get(e, {})
            if row.get('result') == 'pass' and ce.get('result') == 'pass':
                for r in row.get('reached') or ():
                    inside.setdefault((mid, r.upper()), row['unit'])
    return inside, harness


def main(image):
    image = Path(image)
    inv = json.loads(INV.read_text(encoding='utf-8-sig'))
    funcs = collections.defaultdict(list)
    for f in inv['functions']:
        for lo, hi in f['ranges']:
            funcs[f['module_id']].append((lo, hi, int(f['entry'], 16), f['detected_name']))
    retail_bin = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
    ce_bin = (image / 'prelink/BUST2.BIN').read_bytes()
    retail_exe = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    ce_exe = (image / 'prelink/SLUS_011.59').read_bytes()
    ev = evidence()
    proofs = proof_results()
    inside, harness = indirect_evidence()
    refs, sdk = retail_references(), psyq_entries()
    modules, rows = [], []
    all_entries = {}
    for m in inv['module_inventory']:
        for lo, hi, entry, name in funcs[m['id']]:
            all_entries[(m['id'], entry)] = name
    for m in inv['module_inventory']:
        base = int(m['base'], 16) if m['id'] != 'main' else EXE_BASE
        changed_words = collections.defaultdict(int)       # entry -> words changed (any copy)
        data_words, added, callees, copies = 0, 0, set(), []
        hooked = collections.defaultdict(set)              # retail entry -> how
        aliases = m.get('aliases') or [dict(name=m['name'], path=None)]
        for al in aliases:
            try:
                if m['id'] == 'main':
                    r, c = exe_code(retail_exe), exe_code(ce_exe)
                else:
                    r, c = dbi_code(resolve(retail_bin, al['path'])), dbi_code(resolve(ce_bin, al['path']))
            except Exception as e:
                copies.append(dict(path=al['path'], error=str(e)))
                continue
            n = min(len(r), len(c))
            diff = [o for o in range(0, n - n % 4, 4) if r[o:o + 4] != c[o:o + 4]]
            add = max(0, len(c) - len(r))
            added = max(added, add)
            copies.append(dict(path=al['path'], changed_words=len(diff), added=add))
            fl = funcs[m['id']]
            for o in diff:
                a = base + o
                hit = [e for lo, hi, e, _ in fl if lo <= a < hi]
                if hit:
                    for e in hit:
                        changed_words[e] += 1
                else:
                    data_words += 1
            # code CE wrote: changed words and the appended tail
            for o in diff:
                callees |= scan_calls(c, base, o, o + 4)
                for t in scan_calls(r, base, o, o + 4):     # the retail call/jump this word replaced
                    hooked[t].add('original call target of a CE-changed site in ' + m['name'])
                for word, when in ((r, 'retail'), (c, 'CE')):   # a function address in a changed data word
                    v = struct.unpack_from('<I', word, o)[0]
                    hooked[v].add(f'function pointer ({when} value) in a CE-changed word of ' + m['name'])
            if add:
                callees |= scan_calls(c, base, len(r) - len(r) % 4, len(c))
        if not changed_words and not data_words and not added:
            continue
        resident = {e: n for (mid, e), n in all_entries.items() if mid in ('main', m['id'])}
        called = sorted(t for t in callees if t in resident and t not in changed_words)
        for t in sorted(hooked):
            if t in resident and t not in changed_words:
                mid = 'main' if (('main', t) in all_entries) else m['id']
                for how in sorted(hooked[t]):
                    rows.append(dict(module='Main Executable' if mid == 'main' else m['name'], module_id=mid,
                                     entry=f'{t:08X}', ghidra=all_entries.get((mid, t)), how=how))
        modules.append(dict(id=m['id'], name=m['name'], copies=copies, functions_changed=len(changed_words),
                            data_words=data_words, added_bytes=added, callees=len(called)))
        for e, w in sorted(changed_words.items()):
            rows.append(dict(module=m['name'], module_id=m['id'], entry=f'{e:08X}',
                             ghidra=all_entries.get((m['id'], e)), how='changed', words=w))
        for e in called:
            mid = 'main' if (('main', e) in all_entries) else m['id']
            rows.append(dict(module='Main Executable' if mid == 'main' else m['name'], module_id=mid,
                             entry=f'{e:08X}', ghidra=all_entries.get((mid, e)), how=f'called by CE code in {m["name"]}'))
    # Final-link rewrites (tools/final_link_census.py, notes/ce_census_20261126/final_link.json, same image): CE code
    # changes the relink's installers and table moves make after prelink/, which the comparison above cannot see.
    fl = OUT / 'final_link.json'
    if fl.exists():
        fd = json.loads(fl.read_text(encoding='utf-8'))
        if Path(fd.get('image', '')).name == image.name:
            for r in fd['routines']:
                if r['rewrite'] and r['module_id']:
                    rows.append(dict(module=r['module'], module_id=r['module_id'], entry=r['entry'], ghidra=r['ghidra'],
                                     how='final-link rewrite: ' + ', '.join(f'{k} ({v} words)'
                                                                        for k, v in sorted(r['rewrite'].items())),
                                     words=sum(r['rewrite'].values())))
    # merge duplicate (module, entry) rows; join evidence
    merged = {}
    for r in rows:
        k = (r['module_id'], r['entry'])
        if k in merged:
            merged[k]['how'] = sorted(set(merged[k]['how']) | {r['how']})
            merged[k]['words'] = max(merged[k].get('words', 0), r.get('words', 0))
        else:
            merged[k] = dict(r, how=[r['how']])
    for (mid, e), r in merged.items():
        x = ev.get(int(e, 16), dict(names=set(), c=set(), tests=set(), confidence=set()))
        r['names'] = sorted(x['names'])
        r['confidence'] = sorted(x['confidence'])
        r['c_files'] = sorted(x['c'])
        r['tests'] = sorted(x['tests'])
        compiled = [f for f in r['c_files'] if '/match_judge/' in f or '/c_build/' in f or 'timing_display.c' in f
                    or '/main_executable/readable/' in f or '/readable/character_select/' in f]
        r['status'] = ('C + test' if r['tests'] and r['c_files'] else 'C, no test' if r['c_files']
                       else 'annotated only' if r['names'] else 'nothing')
        # Two-reference proofs (notes/ce_census_20261126/proof_*.json, tools/prove_*.py; 2026-11-26): stricter than
        # the address-mention match above. 'proven' = the shared C with BAG2CE 0 equals the USA bytes AND with
        # BAG2CE 1 equals the shipped CE image; 'vanilla proven' / 'CE proven' = one of the two.
        pr = proofs.get((r['module_id'], e))
        if pr:
            r['proof'] = pr
            ok = {k for k, v in pr.items() if v == 'pass'}
            if ok >= {'retail', 'ce'}:
                r['status'] = 'proven'
            elif 'retail' in ok:
                r['status'] = 'vanilla proven'
            elif 'ce' in ok:
                r['status'] = 'CE proven'
        # proven indirectly: executed by the retail side of a unit that passed both references (an absorbed helper
        # with no entry of its own in the CE pool), or unchanged in CE with the retail Game Flow harness's pass
        if r['status'] not in ('proven',):
            unit = inside.get((r['module_id'], e))
            hv = harness.get((r['module_id'], e))
            unchanged = not any(h == 'changed' or h.startswith('final-link rewrite') for h in r['how'])
            if unit:
                r['status'], r['proof_note'] = 'proven', f'executed inside the proven unit {unit} (both references)'
            elif hv and hv.get('result') == 'pass' and unchanged:
                r['status'] = 'proven'
                r['proof_note'] = ('retail Game Flow harness pass (claude/gameflow-decomp-20261125); CE bytes '
                                   'identical (no changed word; final link relocation only)')
            elif hv and hv.get('result') == 'pass' and r['status'] not in ('vanilla proven', 'CE proven'):
                r['status'], r['proof_note'] = 'vanilla proven', 'retail Game Flow harness pass; CE change not proven'
        # executable rows that need no vanilla C (2026-11-27): PsyQ SDK code CE leaves alone (a documented
        # dependency), and retail routines with no retail reference that CE overwrote (dead space reused for CE code,
        # which is accounted for by its own CE source). Signature list: decomp/main_executable/psyq_symbols_USA.csv.
        if r['module_id'] == 'main' and r['status'] not in ('proven', 'vanilla proven'):
            lib = sdk.get(e)
            changed = 'changed' in r['how'] or any(h.startswith('final-link rewrite') for h in r['how'])
            if lib and not changed:
                r['status'] = 'SDK'
                r['proof_note'] = f"PsyQ {lib['lib']} {lib['name']} (signature match), unchanged by CE: SDK dependency"
            elif changed and not refs.get(int(e, 16)):
                r['status'] = 'SDK space reused' if lib else 'retail space reused'
                r['proof_note'] = ('no retail call, jump or pointer word to this routine found in the executable or '
                                   'any overlay; CE overwrote it with its own code (needs a CE source owner)'
                                   + (f" (PsyQ {lib['lib']} {lib['name']})" if lib else ''))
        # the CE proofs run against prelink/: a routine the final link rewrites is not CE-proven by them
        if r['status'] == 'proven' and any(h.startswith('final-link rewrite') for h in r['how'])                 and (pr or {}).get('final') not in ('pass', 'n/a'):   # n/a: no routine there on the disc        # prove_exe.py --modes final covers the disc's code
            r['status'] = 'vanilla proven'
            r['open'] = 'CE proof covers prelink only; the final-link rewrite still needs a C diff and a final-image check'
    out = sorted(merged.values(), key=lambda r: (r['status'] != 'nothing', r['module'], r['entry']))
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'census.json').write_text(json.dumps(dict(image=str(image), modules=modules, routines=out), indent=1),
                                     encoding='utf-8', newline='\n')
    by = collections.Counter(r['status'] for r in out)
    print('modules touched', len(modules), '| routines', len(out), dict(by))
    for m in modules:
        print(f"  {m['name'][:34]:34s} changed fns {m['functions_changed']:4d}  data words {m['data_words']:6d}  "
              f"added {m['added_bytes']:7d}  callees {m['callees']:4d}")
    return out


if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'BAG2_build/tests/candidate-20261126')
