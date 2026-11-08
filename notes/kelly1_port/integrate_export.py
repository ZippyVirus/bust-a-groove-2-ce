"""Integration helper (2026-11-07): export canonical Studio into this worktree and compare with HEAD's edits.json.
Run under the Studio lock:  python tools/multi_llm.py run --resource ghidra -- python notes/kelly1_port/integrate_export.py [compare|plain]"""
import json
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
os.environ.setdefault('BAG2CE_SCRIPT_ROOT', 'C:/Bust a Groove 2 CE')   # only the primary's ghidra/scripts is registered
sys.path.insert(0, str(ROOT/'tools'))
import ce_c

ce_c.run_studio_script('BAG2CE_ExportEdits.java', [str(ROOT)])
if (sys.argv[1:] or ['compare'])[0] == 'compare':
    head = json.loads(subprocess.check_output(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=ROOT))
    live = json.loads((ROOT/'patches/ghidra/edits.json').read_text(encoding='utf-8'))
    comp = lambda d: {c['name']: c['changes'] for c in d['components']}
    h, l = comp(head), comp(live)
    diff = sorted(n for n in set(h) | set(l) if h.get(n) != l.get(n))
    print('components where live Studio differs from HEAD:', diff)
