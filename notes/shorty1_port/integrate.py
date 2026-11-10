"""Integration of Shorty (1G) into canonical Studio (2026-11-10). Run under the Studio lock from this worktree:

    python tools/multi_llm.py run --resource ghidra -- python notes/shorty1_port/integrate.py export|apply

export: export canonical Studio into this checkout's patches/ghidra/edits.json and compare it, component by
        component, with the lamp-bonus branch's export (git show <ref>:patches/ghidra/edits.json, default
        claude/project-thread-akjlqt) and with the merged file kept in build/edits_merged.json.
apply:  export (Studio's current bytes become the plan's base), `shorty1_studio.py --apply`, export again, and compare
        the result with build/edits_merged.json (the offline plan merged with the lamp-bonus export).
"""
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
os.environ.setdefault('BAG2CE_SCRIPT_ROOT', 'C:/Bust a Groove 2 CE')   # only the primary's ghidra/scripts is registered
sys.path.insert(0, str(ROOT / 'tools'))
import ce_c

EDITS = ROOT / 'patches/ghidra/edits.json'
MERGED = ROOT / 'notes/shorty1_port/build/edits_merged.json'
LAMP_REF = os.environ.get('LAMP_REF', 'claude/project-thread-akjlqt')


def comp(d):
    return {c['name']: c['changes'] for c in d['components']}


def flat(changes):
    """offset -> new byte for a component (ranges split, so equal results compare equal whatever the grouping)."""
    out = {}
    for c in changes:
        for i, b in enumerate(bytes.fromhex(c['new'])):
            out[c['offset'] + i] = b
    return out


def differ(a, b):
    a, b = comp(a), comp(b)
    return sorted(n for n in set(a) | set(b) if flat(a.get(n, [])) != flat(b.get(n, [])))


def export():
    ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
    return json.loads(EDITS.read_text(encoding='utf-8'))


mode = sys.argv[1]
merged = json.loads(MERGED.read_text(encoding='utf-8'))
lamp = json.loads(subprocess.check_output(['git', 'show', f'{LAMP_REF}:patches/ghidra/edits.json'], cwd=ROOT))
live = export()
print('live Studio v the lamp-bonus export: components that differ:', differ(live, lamp))
print('live Studio v the merged file      : components that differ:', differ(live, merged))
if mode == 'apply':
    if differ(live, lamp):
        raise SystemExit('Studio is not at the lamp-bonus export: stop and look before applying')
    subprocess.run([sys.executable, str(ROOT / 'tools/shorty1_studio.py'), '--apply'], cwd=ROOT, check=True)
    after = export()
    print('after --apply v the merged file    : components that differ:', differ(after, merged))
    print('after --apply v before             : components changed:', differ(after, live))
