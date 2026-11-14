"""Remove the removed ending-theme Studio plan (studio_edits_removed.json: 42 Main Executable XA length/level
table runs, the Stage Play swap code and its call site) from patches/ghidra/edits.json, byte by byte, back to the
plan's 'old' bytes. Checks first that every planned 'new' byte is what edits.json holds. Run from the repo root:
    python notes/ending_theme_removal_20261113/revert_studio_edits.py
The live BAG2CE_Studio program must be brought to the same state separately (see HANDOFF.md)."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EDITS = ROOT / 'patches/ghidra/edits.json'
PLAN = Path(__file__).with_name('studio_edits_removed.json')
WORKSPACE = ROOT / 'BAG2_build/generated/ghidra/workspace.json'

raw = EDITS.read_bytes().decode()
doc = json.loads(raw)
plan = json.loads(PLAN.read_text())
ws = {c['name']: c for c in json.loads(WORKSPACE.read_text())['components']}
comps = {c['name']: c for c in doc['components']}

reverted = 0
for name in sorted({e['component'] for e in plan}):
    comp, base = comps[name], int(ws[name]['base'], 16)
    baseline = Path(ws[name]['baseline']).read_bytes()
    cur = {}                                        # offset -> (old byte, new byte), in change order
    for ch in comp['changes']:
        for k, (o, n) in enumerate(zip(bytes.fromhex(ch['old']), bytes.fromhex(ch['new']))):
            cur[ch['offset'] + k] = (o, n)
    for e in plan:
        if e['component'] != name:
            continue
        a = int(e['address'], 16) - base
        for k, (o, n) in enumerate(zip(bytes.fromhex(e['old']), bytes.fromhex(e['new']))):
            have = cur.get(a + k, (baseline[a + k], baseline[a + k]))[1]
            if have != n:
                raise SystemExit(f'{name} {a + base + k:08X}: edits.json holds {have:02X}, plan expects {n:02X}')
            if o == baseline[a + k]:
                cur.pop(a + k, None)
            else:
                cur[a + k] = (baseline[a + k], o)
            reverted += 1
    changes, run = [], None
    for off in sorted(cur):
        o, n = cur[off]
        if run is not None and off == run['offset'] + len(run['old']) // 2:
            run['old'] += f'{o:02x}'; run['new'] += f'{n:02x}'
        else:
            run = dict(offset=off, old=f'{o:02x}', new=f'{n:02x}')
            changes.append(run)
    print(f'{name}: {len(comp["changes"])} runs -> {len(changes)}')
    comp['changes'] = changes
EDITS.write_bytes((json.dumps(doc, indent=2) + '\r\n').encode())
print('bytes reverted', reverted)
