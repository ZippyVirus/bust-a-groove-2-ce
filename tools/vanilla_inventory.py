"""Inventory original USA BAG2 code and match existing decompilation evidence.

Usage: python tools/vanilla_inventory.py prepare|analyze|report
Reads extracted/ only. Analysis uses disposable ProgramDB objects in a separate
headless project, never the live Studio project. Reports are repository artifacts.
"""
import argparse
import collections
import csv
import hashlib
import json
import os
import re
import struct
import subprocess
from pathlib import Path

import ce_ghidra

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/vanilla_inventory_20261102'
REPORT = ROOT / 'notes/vanilla_inventory_20261102'


def sha(b):
    return hashlib.sha256(b).hexdigest()


def read_json(p):
    return json.loads(p.read_text(encoding='utf-8-sig'))


def definitions(text):
    # Function bodies only, not declarations, calls or macros. Address association
    # still requires an independent annotation or exported function index.
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S)
    text = re.sub(r'"(?:\\.|[^"\\])*"', '""', text)
    return set(re.findall(r'\b([A-Za-z_]\w*)\s*\([^();{}]*\)\s*\{', text)) - {
        'if', 'for', 'while', 'switch', 'sizeof'}


def evidence():
    known = collections.defaultdict(lambda: collections.defaultdict(lambda: {
        'names': set(), 'annotations': set(), 'raw': set(), 'readable': set(),
        'confidence': set(), 'build_enabled': set()}))
    defs = collections.defaultdict(list)
    for p in (ROOT / 'decomp').rglob('*.c'):
        rel = p.relative_to(ROOT).as_posix()
        if '/raw/' in rel or '/tools/' in rel:
            continue
        for name in definitions(p.read_text(encoding='utf-8', errors='replace')):
            defs[name].append(rel)
    for p in (ROOT / 'decomp').rglob('*annotations*.json'):
        if '/raw/' in p.as_posix():
            continue
        obj = read_json(p)
        for s in obj.get('sections', []):
            for f in s.get('functions', []):
                if f.get('entry'):
                    item = known[s['component']][int(f['entry'], 16)]
                    item['names'].add(f['name'])
                    item['annotations'].add(p.relative_to(ROOT).as_posix())
                    item['confidence'].add(f.get('confidence', 'Unspecified'))
        for f in obj.get('externals', []):
            if f.get('address'):
                item = known[f.get('component', 'Main Executable')][int(f['address'], 16)]
                item['names'].add(f['name'])
                item['annotations'].add(p.relative_to(ROOT).as_posix())
                item['confidence'].add(f.get('confidence', 'Unspecified'))
    for p in (ROOT / 'decomp').rglob('_index.csv'):
        for row in csv.DictReader(p.open(encoding='utf-8-sig')):
            if row.get('status', 'ok') != 'ok':
                continue
            addr = int(row['entry'], 16)
            component = row.get('component')
            if not component:
                if 0x80010000 <= addr < 0x8005E800:
                    component = 'Main Executable'
                else:
                    # Other external overlays need their own explicit component mapping.
                    continue
            item = known[component][addr]
            item['names'].add(row['name'])
            # Confirm the export's actual C file still exists.
            cp = next(iter(p.parent.glob(row['entry'].upper() + '*.c')), None)
            if cp is None:
                cp = next(iter(p.parent.glob(row['entry'].lower() + '*.c')), None)
            if cp:
                item['raw'].add(cp.relative_to(ROOT).as_posix())
    # Options uses JSON exports instead of CSV.
    for p in (ROOT / 'decomp').rglob('_index.json'):
        if '/raw/' not in p.as_posix():
            continue
        obj = read_json(p)
        component = obj.get('program', {}).get('name') if isinstance(obj, dict) else None
        if not component:
            continue
        for cp in p.parent.glob('*.c'):
            if not re.fullmatch(r'[0-9a-fA-F]{8}', cp.stem):
                continue
            text = cp.read_text(encoding='utf-8', errors='replace')
            if 'DECOMPILE FAILED' in text:
                continue
            item = known[component][int(cp.stem, 16)]
            item['raw'].add(cp.relative_to(ROOT).as_posix())
            item['names'].update(definitions(text))
    # Earlier research exports outside decomp/. Only address-named original
    # resident dumps with the matching FUN_<address> body are unambiguous here.
    # Never read the retired local-model draft archive.
    for cp in (ROOT / 'notes').rglob('*.c'):
        if any(part in {'qwen_out','qwen_queue','qwen_test','local_llm'} for part in cp.parts):
            continue
        if not re.fullmatch(r'[0-9a-fA-F]{8}', cp.stem):
            continue
        addr = int(cp.stem,16)
        if not 0x80010000 <= addr < 0x8005E800:
            continue
        text = cp.read_text(encoding='utf-8', errors='replace')
        names = definitions(text)
        if not any(n.lower() == 'fun_' + cp.stem.lower() for n in names):
            continue
        item = known['Main Executable'][addr]
        item['raw'].add(cp.relative_to(ROOT).as_posix()); item['names'].update(names)
    # Record configured whole-function replacement roots, not every compiled helper.
    import ast
    tree = ast.parse((ROOT / 'tools/ce_c_functions.py').read_text(encoding='utf-8'))
    roots = {}
    for node in tree.body:
        if isinstance(node, ast.Assign) and any(isinstance(t, ast.Name) and t.id in
                ('FUNCTIONS', 'IN_PLACE') for t in node.targets):
            roots.update(ast.literal_eval(node.value))
    for component, byaddr in known.items():
        for addr, item in byaddr.items():
            for name in item['names']:
                item['readable'].update(defs.get(name, []))
                loc = roots.get(name)
                if loc is not None and (loc[0] if isinstance(loc, tuple) else loc) == addr:
                    item['build_enabled'].add(name)
    return {c: {str(a): {k: sorted(v) for k, v in e.items()} for a, e in rows.items()}
            for c, rows in known.items()}


def prepare():
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'binaries').mkdir(exist_ok=True)
    exe_path = ROOT / 'extracted/USA/SLUS_011.59'
    arc_path = ROOT / 'extracted/USA/BUST2.BIN'
    exe, arc = exe_path.read_bytes(), arc_path.read_bytes()
    ev = evidence()
    workspace = read_json(ROOT / 'BAG2_build/generated/ghidra/workspace.json')
    mapped = {tuple(c['locator'].get('path', [c['locator'].get('entry')])): c
              for c in workspace['components'] if c['locator']['kind'] == 'overlay'}
    mods = []
    def add(name, category, base, body, path):
        uid = 'main' if path is None else 'dbi_' + '_'.join(map(str, path))
        bp = WORK / 'binaries' / (uid + '.bin'); bp.write_bytes(body)
        seeds = [f'{int(a):08X}' for a, e in ev.get(name, {}).items()
                 if any(not n.startswith('CE_') for n in e['names'])]
        if path is None:
            seeds += [f'{struct.unpack_from("<I", exe, 0x10)[0]:08X}']
        mods.append(dict(id=uid, name=name, category=category, base=f'{base:08X}',
                         path=path, bytes=len(body), sha256=sha(body), binary=str(bp), seeds=seeds))
    base, size = struct.unpack_from('<II', exe, 0x18)
    assert len(exe[0x800:0x800+size]) == size
    add('Main Executable', 'Resident executable (includes SDK)', base, exe[0x800:0x800+size], None)
    top = {2: 'Title and Options', 3: 'Stage Play', 4: 'Game Flow', 5: 'Character Select', 6: 'Mode 1'}
    for path in ce_ghidra.code_paths(arc):
        off, n = ce_ghidra.span(arc, dict(kind='overlay', path=path))
        if len(path) == 1 and path[0] in top:
            name, category, b = top[path[0]], 'Top-level overlay', 0x8008F6C0
        else:
            name, folder, b, _ = ce_ghidra.overlay_identity(path, exe, {'experiments': []})
            category = folder.split('/')[0]
        if tuple(path) in mapped:
            assert int(mapped[tuple(path)]['base'], 16) == b, (path, 'base disagreement')
        add(name, category, b, arc[off:off+n], path)
    (WORK / 'modules.json').write_text(json.dumps(mods, indent=2), encoding='utf-8')
    (WORK / 'evidence.json').write_text(json.dumps(ev, indent=2), encoding='utf-8')
    (WORK / 'inputs.json').write_text(json.dumps({
        'exe_sha256': sha(exe), 'archive_sha256': sha(arc),
        'workspace_sha256': sha((ROOT / 'BAG2_build/generated/ghidra/workspace.json').read_bytes())}, indent=2), encoding='utf-8')
    # Same bytes at different addresses are still distinct analysis units.
    unique = list({(m['sha256'], m['base']): m for m in reversed(mods)}.values())
    (WORK / 'unique_modules.json').write_text(json.dumps(unique, indent=2), encoding='utf-8')
    print(f'{len(mods)} vanilla modules; {len(unique)} unique payload/base pairs')


def analyze():
    (WORK / 'project').mkdir(exist_ok=True)
    runtime = WORK / 'runtime'
    runtime.mkdir(exist_ok=True)
    env = os.environ.copy()
    # Keep launcher preferences, Java compiler caches and logs task-owned too.
    env['APPDATA'] = str(runtime)
    env['LOCALAPPDATA'] = str(runtime)
    env['JAVA_TOOL_OPTIONS'] = f'-Duser.home="{runtime}"'
    unique = read_json(WORK / 'unique_modules.json')
    engine = sha((ROOT / 'tools/vanilla_inventory/VanillaInventory.java').read_bytes())
    for m in unique:
        m['analysis_key'] = sha(json.dumps([m['sha256'],m['base'],sorted(m['seeds']),engine],sort_keys=True).encode())
    (WORK / 'unique_modules.json').write_text(json.dumps(unique,indent=2),encoding='utf-8')
    cmd = [str(ROOT / 'ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat'),
           str(WORK / 'project'), 'VanillaInventory', '-noanalysis',
           '-scriptPath', str(ROOT / 'tools/vanilla_inventory'), '-preScript',
           'VanillaInventory.java', str(WORK / 'unique_modules.json'), str(WORK / 'analysis')]
    with (WORK / 'headless.log').open('w', encoding='utf-8') as log:
        result = subprocess.run(cmd, stdout=log, stderr=subprocess.STDOUT, env=env, stdin=subprocess.DEVNULL)
    print('Headless exit:', result.returncode, 'log:', WORK / 'headless.log')
    if result.returncode:
        raise SystemExit(result.returncode)


def union_size(ranges):
    end, size = -1, 0
    for lo, hi in sorted(ranges):
        size += max(0, hi - max(lo, end))
        end = max(end, hi)
    return size


def report():
    REPORT.mkdir(parents=True, exist_ok=True)
    mods = read_json(WORK / 'modules.json')
    unique = read_json(WORK / 'unique_modules.json')
    # Refresh evidence, since extraction and analysis do not modify sources.
    ev = evidence()
    groups = collections.defaultdict(list)
    for m in mods:
        groups[(m['sha256'], m['base'])].append(m)
    details, summaries, unmatched = [], [], []
    metrics = ('readable', 'raw', 'annotations', 'build_enabled')
    for m in unique:
        analysis = read_json(WORK / 'analysis' / (m['id'] + '.json'))
        clones = groups[(m['sha256'], m['base'])]
        lookup = {}
        for clone in clones:
            for a, record in ev.get(clone['name'], {}).items():
                dest = lookup.setdefault(int(a), collections.defaultdict(set))
                for k, v in record.items(): dest[k].update(v)
        funcs = []
        entries = {int(f['entry'], 16) for f in analysis['functions']}
        for a, record in lookup.items():
            base = int(m['base'],16)
            if base <= a < base + m['bytes'] and a not in entries and (record['raw'] or record['readable']):
                unmatched.append(dict(module=m['name'], entry=f'{a:08X}', evidence={k:sorted(v) for k,v in record.items()}))
        for f in analysis['functions']:
            a = int(f['entry'], 16)
            record = {k: sorted(v) for k, v in lookup.get(a, {}).items()}
            item = dict(module_id=m['id'], module=m['name'], entry=f['entry'],
                        detected_name=f['name'], instruction_bytes=f['instruction_bytes'],
                        ranges=f['ranges'], evidence=record)
            funcs.append(item); details.append(item)
        row = dict(id=m['id'], name=m['name'], category=m['category'],
                   base=m['base'], sha256=m['sha256'], stored_bytes=m['bytes'],
                   copies=len(clones), aliases=[dict(name=c['name'], path=c['path']) for c in clones],
                   functions=len(funcs), code_bytes=union_size([r for f in funcs for r in f['ranges']]),
                   decoded_bytes=analysis['all_instruction_bytes'])
        for metric in metrics:
            eligible = [f for f in funcs if f['evidence'].get(metric)]
            row[metric + '_functions'] = len(eligible)
            row[metric + '_bytes'] = union_size([r for f in eligible for r in f['ranges']])
        summaries.append(row)
    fields = ['functions','code_bytes','decoded_bytes'] + [k+'_'+s for k in metrics for s in ['functions','bytes']]
    totals = {mode: {field: sum(r[field]*(r['copies'] if mode=='stored_copies' else 1)
                              for r in summaries) for field in fields}
              for mode in ['unique_modules', 'stored_copies']}
    for t in totals.values():
        for metric in metrics:
            t[metric+'_byte_percent'] = 100*t[metric+'_bytes']/t['code_bytes']
            t[metric+'_function_percent'] = 100*t[metric+'_functions']/t['functions']
    source_files = sorted({p for f in details for k in ('readable','annotations','raw')
                           for p in f['evidence'].get(k, [])})
    source_hashes = {p:sha((ROOT/p).read_bytes()) for p in source_files}
    data = dict(date='2026-11-02', region='USA (SLUS_011.59)',
                inputs=read_json(WORK/'inputs.json'), modules=len(mods), unique_modules=len(unique),
                tool_sha256={p:sha((ROOT/p).read_bytes()) for p in
                    ['tools/vanilla_inventory.py','tools/vanilla_inventory/VanillaInventory.java']},
                definitions={
                    'denominator':'Union of instruction bytes inside automatically recovered functions in original USA modules; heuristic inventory, not proven exhaustive.',
                    'readable':'Exact component/entry match to an annotation or export name with an existing non-raw decomp C function body. May include CE-adapted representations; not proof of equivalence.',
                    'raw':'Existing successful raw C export matched to exact component/entry; no new decompilation generated by this inventory.',
                    'annotations':'An existing annotation record at this original function entry; role confidence does not certify full decompilation.',
                    'build_enabled':'Existing ce_c_functions.py explicit replacement root at the vanilla entry; configuration only, not a successful build or byte match.',
                    'deduplication':'Exact SHA-256 of whole original module payload plus original load base; no semantic or per-function deduplication.'},
                totals=totals, module_inventory=summaries, functions=details,
                unmatched_existing_evidence=unmatched, source_sha256=source_hashes)
    (REPORT/'inventory.json').write_text(json.dumps(data,indent=2),encoding='utf-8')
    csv_fields = ['id','name','category','base','copies','stored_bytes']+fields+['sha256']
    with (REPORT/'modules.csv').open('w',newline='',encoding='utf-8') as out:
        w=csv.DictWriter(out,fieldnames=csv_fields,extrasaction='ignore');w.writeheader();w.writerows(summaries)
    with (REPORT/'functions.csv').open('w',newline='',encoding='utf-8') as out:
        w=csv.writer(out);w.writerow(['module_id','module','entry','instruction_bytes','readable','raw','annotated','build_enabled','names','source_files'])
        for f in details:
            e=f['evidence'];w.writerow([f['module_id'],f['module'],f['entry'],f['instruction_bytes'],
                *[bool(e.get(k)) for k in metrics],'; '.join(e.get('names',[])),'; '.join(e.get('readable',[]))])
    t=totals['unique_modules']; stored=totals['stored_copies']
    lines=['# Vanilla BAG2 decompilation inventory', '', 'USA disc, 2026-11-02. Offline analysis of untouched `extracted/USA` inputs.', '',
           f"**Readable C representations cover {t['readable_byte_percent']:.2f}% of recovered unique-module function instruction bytes, or {t['readable_functions']:,}/{t['functions']:,} recovered functions ({t['readable_function_percent']:.2f}%).**", '',
           'This is an evidence-linked estimate, not a claim of fully verified or recompilable source. Existing C can describe modified CE behavior at an original entry. No game code was changed, no disc was built, and no runtime equivalence was tested.', '',
           '## Overall coverage', '', '| Measure | Unique modules: functions | Unique modules: code bytes | Stored copies: code bytes |', '|---|---:|---:|---:|',
           f"| Recovered vanilla code | {t['functions']:,} | {t['code_bytes']:,} | {stored['code_bytes']:,} |"]
    for k,label in [('readable','Readable C representation'),('raw','Existing raw decompiler export'),('annotations','Annotation record'),('build_enabled','Configured C replacement root')]:
        lines.append(f"| {label} | {t[k+'_functions']:,} ({t[k+'_function_percent']:.2f}%) | {t[k+'_bytes']:,} ({t[k+'_byte_percent']:.2f}%) | {stored[k+'_bytes']:,} ({stored[k+'_byte_percent']:.2f}%) |")
    lines += ['', 'These rows overlap and must not be added together.', '', '## Original code inventory', '',
              f"Found {len(mods)-1} DBI overlays recursively in original BUST2.BIN, plus the resident executable: **{len(mods)} stored components, {len(unique)} unique payload/load-base pairs**.", '',
              '| Group | Unique modules | Stored modules | Recovered functions | Recovered code bytes | Readable bytes | Readable coverage |', '|---|---:|---:|---:|---:|---:|---:|']
    cats=collections.defaultdict(list)
    for r in summaries: cats[r['category']].append(r)
    for cat, rows in sorted(cats.items()):
        n=sum(r['code_bytes'] for r in rows); yes=sum(r['readable_bytes'] for r in rows)
        lines.append(f"| {cat} | {len(rows)} | {sum(r['copies'] for r in rows)} | {sum(r['functions'] for r in rows):,} | {n:,} | {yes:,} | {100*yes/n if n else 0:.2f}% |")
    lines += ['', '## Main systems', '', '| Component | Recovered functions | Readable functions | Readable code bytes | Existing raw exports |', '|---|---:|---:|---:|---:|']
    for r in summaries:
        if r['category'] in ('Top-level overlay','Resident executable (includes SDK)'):
            lines.append(f"| {r['name']} | {r['functions']} | {r['readable_functions']} | {100*r['readable_bytes']/r['code_bytes'] if r['code_bytes'] else 0:.2f}% | {r['raw_functions']} |")
    lines += ['', '## Method and limits', '',
              '- Original USA executable payload and every recursively discovered uncompressed DBI overlay are inventoried. The existing scanner checks compressed BPE entries and refuses to silently skip compressed DBI code.',
              '- Load addresses come from original loader tables using the existing ce_ghidra overlay identity code. Top-level overlays use the documented shared overlay base. CE workspace paths are used only to cross-check addresses, not as code inputs.',
              '- Each unique payload/base pair is analyzed in a disposable headless Ghidra ProgramDB. Seeds are aligned negative stack-frame prologues, known non-CE function entries and the executable entry point. Ghidra auto-analysis and intra-module call recovery provide function bodies. Only actual instruction bytes are counted, excluding embedded data in function address ranges.',
              '- Automatic function recovery is heuristic. It can miss pointer-only leaf routines or assembly entries, split functions, or misidentify data. No exact whole-game percentage can be certified from automatic recovery alone. Per-function addresses and evidence are provided for audit.',
              '- SDK/library routines in the main executable are included. No guessed address cutoff is used to claim an exact game-only/library split.',
              '- Exact duplicate modules are collapsed at identical load addresses. Similar functions across different modules, relocations, and region variants are not semantically deduplicated.',
              '- Readable coverage requires an actual C function body plus an independent component/address/name association. Declarations alone, names alone, comments, raw dumps, context packs, new CE packages and BAG1 ports do not qualify as readable vanilla code. A readable body may still be partial or CE-adapted.',
              '- New CE symbol aliases at original entries can attach additional evidence to that entry; they never create an extra denominator function. Original bytes determine all counted ranges.',
              '- Confirmed/Likely/Unknown annotation labels concern role confidence. They do not establish full instruction equivalence. This inventory does not manufacture a verified-source percentage.',
              '- Raw coverage means existing successful exports. The inventory itself does not decompile functions, so it cannot inflate this metric by creating fresh raw C.',
              '- Raw exports were searched in indexed decomp/raw directories and unambiguous address-named resident dumps in notes/. Retired Qwen drafts were excluded without reading them. Other unindexed research excerpts may remain outside these measured categories.',
              '- Build-enabled counts come from the current explicit ce_c_functions replacement root dictionaries. They are not evidence of a successful current build, matching original machine code, or runtime correctness.',
              f'- {len(unmatched)} existing evidence entries inside original payloads did not match a recovered function entry. These are excluded from percentages and listed in inventory.json; some may be fragments, dead code or CE additions in padding.',
              '- Source/evidence files and original inputs have SHA-256 hashes in inventory.json. Work was performed while other clients could edit independent project sources; the report is a snapshot, not a frozen project release.', '',
              '## Files and reproduction', '',
              '- `modules.csv`: all unique modules, aliases/copies and coverage totals.',
              '- `functions.csv`: every recovered function with readable/raw/annotation/replacement flags.',
              '- `inventory.json`: instruction ranges, source evidence, original hashes, aliases and unmatched entries.',
              '- Tool: `tools/vanilla_inventory.py` and `tools/vanilla_inventory/VanillaInventory.java`.', '',
              '```powershell', 'python tools/vanilla_inventory.py prepare', 'python tools/vanilla_inventory.py analyze', 'python tools/vanilla_inventory.py report', '```', '',
              'Intermediate original payload copies, isolated analysis results and headless logs live under `BAG2_build/generated/vanilla_inventory_20261102`. The inventory does not modify Studio programs, exported edits, original inputs, candidate or memory card.', '']
    (REPORT/'REPORT.md').write_text('\n'.join(lines),encoding='utf-8')
    print(json.dumps(totals,indent=2))
    print('Report:',REPORT/'REPORT.md')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['prepare', 'analyze', 'report'])
    args = parser.parse_args()
    if args.action == 'prepare': prepare()
    elif args.action == 'analyze': analyze()
    else: report()
