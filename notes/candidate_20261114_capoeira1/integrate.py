"""Capoeira (1G) integration into canonical Studio (2026-11-14; copied from notes/candidate_20261113_kittyn1/integrate.py). Run from the candidate worktree, under the lock:

    python tools/multi_llm.py run --resource ghidra -- <python> notes/candidate_20261114_capoeira1/integrate.py check|apply

check: export live Studio into this checkout and list the components that differ from HEAD's edits.json (the merged
       plan: the candidate export), then restore HEAD's file.
apply: timing_display.py --apply (tracks 179/182 titles), capoeira1_studio.py --apply (durations, levels, SOUNDTRACK
       pages C with CAPOEIRA (1G)), export, keep only OWN components from
       the export, restore every other component to HEAD (live Studio carries other sessions' unmerged edits).
       ce_c.py build runs separately afterwards (it needs Studio and the lock itself).
"""
import json
import os
import subprocess
import sys
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
PRIMARY = Path(r'C:\Bust a Groove 2 CE')
os.environ.setdefault('BAG2CE_SCRIPT_ROOT', str(PRIMARY))
EDITS = WT / 'patches/ghidra/edits.json'
OWN = {'Game Flow', 'Main Executable', 'CE Options Menus'}
sys.path.insert(0, str(PRIMARY / 'tools'))
import ce_c  # noqa: E402


def comp(d):
    return {c['name']: c['changes'] for c in d['components']}


def flat(changes):
    out = {}
    for c in changes:
        for i, b in enumerate(bytes.fromhex(c['new'])):
            out[c['offset'] + i] = b
    return out


def differ(a, b):
    a, b = comp(a), comp(b)
    rows = []
    for n in sorted(set(a) | set(b)):
        fa, fb = flat(a.get(n, [])), flat(b.get(n, []))
        if fa != fb:
            keys = {k for k in set(fa) | set(fb) if fa.get(k) != fb.get(k)}
            rows.append((n, len(keys), hex(min(keys)), hex(max(keys))))
    return rows


def head():
    return json.loads(subprocess.run(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=WT,
                                     capture_output=True, check=True).stdout)


def export():
    print(ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(WT)]))
    return json.loads(EDITS.read_text(encoding='utf-8'))


mode = sys.argv[1]
base = head()
if mode == 'check':
    live = export()
    for r in differ(live, base):
        print('live v HEAD differs:', r)
    subprocess.run(['git', 'checkout', '--', 'patches/ghidra/edits.json'], cwd=WT, check=True)
elif mode in ('apply', 'restore'):
    # restore: after `ce_c.py build` (which exports the whole live Studio), keep OWN + the C-owned components.
    py = sys.executable
    if mode == 'apply':
        subprocess.run([py, 'tools/timing_display.py', '--apply'], cwd=WT, check=True)
        subprocess.run([py, 'tools/capoeira1_studio.py', '--apply'], cwd=WT, check=True)
        new = export()
    else:
        OWN |= {'Character Select', 'Select Extension', 'CE Select Assets and Hooks', 'CE Options Menus',
                'CE Options Pages', 'Title and Options', 'Stage Play'}
        new = json.loads(EDITS.read_text(encoding='utf-8'))
    old = {c['name']: c for c in base['components']}
    out, restored = [], []
    for c in new['components']:
        if c['name'] not in OWN and c['name'] in old and c != old[c['name']]:
            c = old[c['name']]
            restored.append(c['name'])
        out.append(c)
    names = {c['name'] for c in new['components']}
    for c in base['components']:
        if c['name'] not in names:
            out.append(c)
            restored.append(c['name'] + ' (re-added)')
    new['components'] = out
    EDITS.write_text(json.dumps(new, indent=2) + '\n', encoding='utf-8')
    print('restored', restored)
    for r in differ(new, base):
        print('after v HEAD differs:', r)
    sys.path.insert(0, str(WT / 'tools'))
    import timing_display
    print('verify_import', timing_display.verify_import())
else:
    raise SystemExit(__doc__)
