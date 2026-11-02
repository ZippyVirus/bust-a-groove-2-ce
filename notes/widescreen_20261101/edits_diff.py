"""Byte ranges that differ between HEAD's patches/ghidra/edits.json and the working copy, per
component (applied on top of the Studio baselines). Usage: python edits_diff.py"""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import ce_ghidra as g  # noqa: E402

m = json.loads(g.MANIFEST.read_text())
docs = {'HEAD': json.loads(subprocess.check_output(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=ROOT)),
        'work': json.loads(g.EDITS.read_text())}
for c in m['components']:
    base = int(c['base'], 16)
    out = {}
    for k, doc in docs.items():
        b = bytearray(Path(c['baseline']).read_bytes())
        for x in doc['components']:
            if x['name'] == c['name']:
                for q in x['changes']:
                    n = bytes.fromhex(q['new'])
                    b[q['offset']:q['offset'] + len(n)] = n
        out[k] = b
    a, b = out['HEAD'], out['work']
    i, runs = 0, []
    while i < len(a):
        if a[i] != b[i]:
            j = i
            while j < len(a) and a[j] != b[j]:
                j += 1
            runs.append((base + i, j - i))
            i = j
        else:
            i += 1
    if runs:
        print(c['name'], [(f'{x:08X}', n) for x, n in runs][:20] if len(sys.argv) < 2 else [(f'{x:08X}', n) for x, n in runs if not 0x800A2000 <= x < 0x800A3F00], 'runs', len(runs))
