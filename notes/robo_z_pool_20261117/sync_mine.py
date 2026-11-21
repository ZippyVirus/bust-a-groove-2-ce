"""C sync into the shared Studio, keeping only this task's components in the export (NEW CE task script, 2026-11-17).

Studio is shared with other sessions; their in-progress Studio edits (Game Flow, Main Executable on 2026-11-17)
must not enter this branch's patches/ghidra/edits.json. Run from the worktree root with BAG2CE_SCRIPT_ROOT set
to the primary checkout (whose ghidra/scripts are registered; byte-identical apart from line endings).
"""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from multi_llm import exclusive   # noqa: E402
import ce_c                       # noqa: E402

MINE = {'Character Select', 'Select Extension', 'CE Select Assets and Hooks'}
EDITS = ROOT / 'patches/ghidra/edits.json'

with exclusive(ce_c.ROOT, 'ghidra'):
    ce_c.run_studio(False)
txt = subprocess.check_output(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=ROOT).decode()
head = {c['name']: c for c in json.loads(txt)['components']}
new = json.loads(EDITS.read_text())
kept = []
for c in new['components']:
    if c['name'] not in MINE and head.get(c['name']) != c:
        kept.append(c['name'])
new['components'] = [c if c['name'] in MINE else head[c['name']] for c in new['components']]
out = json.dumps(new, indent=2 if '\n  "' in txt[:200] else None) + ('\n' if txt.endswith('\n') else '')
if '\r\n' in txt:
    out = out.replace('\n', '\r\n')
EDITS.write_bytes(out.encode())
print('restored to HEAD (other sessions\' Studio edits):', kept)
print('changed vs HEAD:', [c['name'] for c in new['components'] if head.get(c['name']) != c])
