"""Robo-Z (1G) + Kitty claw park integration into canonical Studio (2026-11-14; copied from notes/candidate_20261114_capoeira1/integrate.py). Run from the candidate worktree, under the lock:

    python tools/multi_llm.py run --resource ghidra -- <python> notes/candidate_20261114_robo1/integrate.py check|apply|restore

check: export live Studio into this checkout and list the components that differ from HEAD's edits.json (the merged
       plan: the candidate export), then restore HEAD's file.
apply: timing_display.py --apply (track 198 title), robo1_studio.py --apply (Robo-Z Gold stage INIT debug dispatch,
       Clip_RootOffset, track 198 duration), the Kitty claw park height (kitty_claw_visibility.PORTED_PARK_Y in the
       four Kitty overlays, guarded by the 7000 version), export, keep only OWN components from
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
OWN = {'Game Flow', 'Main Executable', 'Robo-Z Gold'}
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


def claw_apply():
    """Guarded: each Kitty overlay's hold block must be the 7000 version before it becomes PORTED_PARK_Y's."""
    sys.path.insert(0, str(WT / 'tools'))
    import kitty_claw_visibility as claw
    import hamm_studio as hs
    import time
    p = hs.Plan()
    for name in claw.VARIANTS:
        new = claw.patches(name)
        keep = claw.PORTED_PARK_Y
        claw.PORTED_PARK_Y = 7000
        old = claw.patches(name)
        claw.PORTED_PARK_Y = keep
        for address, data in new.items():
            have = p.get(name, address, len(data))
            if have == data:
                continue
            assert have == old[address], (name, hex(address), 'not the 7000 claw block')
            p.put(name, address, data, 'Kitty claw parks at PORTED_PARK_Y on ported stages', True)
    for name, changes in p.changes.items():
        OWN.add(name)
        path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
        print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                               changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
        for attempt in range(40):
            try:
                print(hs.request('save_program', project='BAG2CE_Studio', path=path))
                break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                    raise
                time.sleep(0.5)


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
        subprocess.run([py, 'tools/robo1_studio.py', '--apply'], cwd=WT, check=True)
        claw_apply()
        new = export()
    else:
        OWN |= {'Character Select', 'Select Extension', 'CE Select Assets and Hooks', 'CE Options Menus',
                'CE Options Pages', 'Title and Options', 'Stage Play'}
        sys.path.insert(0, str(WT / 'tools'))
        import kitty_claw_visibility as claw
        OWN |= set(claw.VARIANTS)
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
