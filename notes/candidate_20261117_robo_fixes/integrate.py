"""Robo-Z report fixes integration into canonical Studio (2026-11-17; from notes/candidate_20261117_robo_fixes/integrate.py).
Run from the candidate worktree, under the lock:

    python tools/multi_llm.py run --resource ghidra -- <python> notes/candidate_20261117_robo_fixes/integrate.py check|expect|apply

check:  export live Studio into this checkout, list the components that differ from HEAD's edits.json, restore HEAD's.
expect: (no Studio) robo1_studio.py --offline into a copy of HEAD's edits.json -> expected.json here, restore HEAD's.
apply:  stage_bonus_bridge.py --apply (Frida/Hamm bridge word), robo1_studio.py --apply (now with the two-giant edits: seats,
        frame wrapper, 7-word thunks, puff; stage11_two_giants.py), export; any component that changed but is not in expected.json's difference set is restored to
        HEAD (live Studio may carry other sessions' unmerged edits); the result must equal expected.json.
"""
import json
import os
import subprocess
import sys
from pathlib import Path

WT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
PRIMARY = Path(r'C:\Bust a Groove 2 CE')
os.environ.setdefault('BAG2CE_SCRIPT_ROOT', str(PRIMARY))
EDITS = WT / 'patches/ghidra/edits.json'
EXPECTED = HERE / 'expected.json'
sys.path.insert(0, str(PRIMARY / 'tools'))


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


def restore_head():
    subprocess.run(['git', 'checkout', '--', 'patches/ghidra/edits.json'], cwd=WT, check=True)


def export():
    import ce_c
    print(ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(WT)]))
    return json.loads(EDITS.read_text(encoding='utf-8'))


mode = sys.argv[1]
base = head()
py = sys.executable
if mode == 'check':
    live = export()
    rows = differ(live, base)
    for r in rows:
        print('live v HEAD differs:', r)
    print('live == HEAD' if not rows else f'{len(rows)} components differ')
    restore_head()
elif mode == 'expect':
    subprocess.run([py, 'tools/stage_bonus_bridge.py', '--offline'], cwd=WT, check=True)
    subprocess.run([py, 'tools/robo1_studio.py', '--offline'], cwd=WT, check=True)
    exp = json.loads(EDITS.read_text(encoding='utf-8'))
    EXPECTED.write_text(json.dumps(exp, indent=2) + '\n', encoding='utf-8')
    rows = differ(exp, base)
    print(len(rows), 'components in the plan;', sum(r[1] for r in rows), 'bytes')
    restore_head()
elif mode == 'apply':
    exp = json.loads(EXPECTED.read_text(encoding='utf-8'))
    mine = {r[0] for r in differ(exp, base)}
    if not os.environ.get('SKIP_BONUS'):          # 2026-11-17 rerun: the bridge word was already applied
        subprocess.run([py, 'tools/stage_bonus_bridge.py', '--apply'], cwd=WT, check=True)
    subprocess.run([py, 'tools/robo1_studio.py', '--apply'], cwd=WT, check=True)
    new = export()
    old = {c['name']: c for c in base['components']}
    out, restored = [], []
    for c in new['components']:
        if c['name'] not in mine and c['name'] in old and c != old[c['name']]:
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
    left = differ(new, exp)
    for r in left:
        print('after v expected differs:', r)
    print('export == expected' if not left else 'MISMATCH')
else:
    raise SystemExit(__doc__)
