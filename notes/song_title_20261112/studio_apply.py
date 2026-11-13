"""Import timing_display (song title) into live Studio, export into this worktree, and restore
components this branch does not own (the live Studio carries other sessions' unmerged edits).
Run under the lock:  python tools/multi_llm.py run --resource ghidra -- <python> <this file>"""
import json, subprocess, sys
from pathlib import Path
WT = Path(__file__).resolve().parents[2]
PRIMARY = Path(r'C:\Bust a Groove 2 CE')
OWN = {'Game Flow', 'Main Executable'}
EDITS = WT/'patches/ghidra/edits.json'

subprocess.run([sys.executable, 'tools/timing_display.py', '--apply'], cwd=WT, check=True)
sys.path.insert(0, str(PRIMARY/'tools'))
import ce_c
print(ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(WT)]))

head = json.loads(subprocess.run(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=WT,
                                 capture_output=True, check=True).stdout)
new = json.loads(EDITS.read_text())
old = {c['name']: c for c in head['components']}
out, restored = [], []
for c in new['components']:
    if c['name'] not in OWN and c['name'] in old and c != old[c['name']]:
        c = old[c['name']]; restored.append(c['name'])
    out.append(c)
names = {c['name'] for c in new['components']}
for c in head['components']:              # components only HEAD has
    if c['name'] not in names:
        out.append(c); restored.append(c['name'] + ' (re-added)')
new['components'] = out
EDITS.write_text(json.dumps(new, indent=2) + '\n')
print('restored', restored)
sys.path.insert(0, str(WT/'tools'))
import timing_display
print('verify_import', timing_display.verify_import())
