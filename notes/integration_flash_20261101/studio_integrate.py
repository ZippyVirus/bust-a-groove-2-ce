"""Guarded canonical import of the completed fill task, preserving CSS and other edits.

Run under tools/multi_llm.py run --resource ghidra.
"""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import time
import urllib.request

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / 'tools'))
from hamm_studio import request
import ce_c
import timing_display

http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
path = ROOT / 'patches/ghidra/edits.json'
before = path.read_bytes()
(OUT / 'studio_before.json').write_bytes(before)

def export():
    result = request('project_action', project='BAG2CE_Studio', action='script',
                     script_path=str(ROOT / 'ghidra/scripts/BAG2CE_ExportEdits.java'), arguments='[]')
    deadline = time.monotonic() + 180
    while True:
        with http.open('http://127.0.0.1:8080/project_job', timeout=30) as response:
            job = json.load(response)
        job = job.get('data', job)
        assert not result.get('id') or job.get('id') == result['id'], job
        if job.get('state') == 'complete':
            return job
        if job.get('state') in ('failed', 'error', 'cancelled') or time.monotonic() > deadline:
            raise RuntimeError(job)
        time.sleep(.25)

export()
assert json.loads(before) == json.loads(path.read_bytes()), 'Live Studio differs from committed canonical export'
ce_c.require_synced()
subprocess.run([sys.executable, str(ROOT / 'tools/timing_display.py'), '--apply'], cwd=ROOT, check=True)
job = export()
after = path.read_bytes()
a = {c['name']: c for c in json.loads(before)['components']}
b = {c['name']: c for c in json.loads(after)['components']}
assert a.keys() == b.keys()
changed = [n for n in a if a[n] != b[n]]
assert changed == ['Game Flow'], changed
incoming = json.loads(subprocess.check_output(['git', 'show', '5f69391:patches/ghidra/edits.json'], cwd=ROOT))
expected = next(c for c in incoming['components'] if c['name'] == 'Game Flow')
assert b['Game Flow'] == expected, 'Canonical Game Flow differs from reviewed task delta'
for n in a:
    assert a[n]['baseline_sha256'] == b[n]['baseline_sha256'], n
    assert a[n]['locator'] == b[n]['locator'], n
assert timing_display.verify_import()
ce_c.require_synced()
report = dict(endpoint='http://127.0.0.1:8080/', project='BAG2CE_Studio', pid=35124,
              before_sha256=hashlib.sha256(before).hexdigest(), after_sha256=hashlib.sha256(after).hexdigest(),
              changed_components=changed, other_components_preserved=True, incoming_game_flow_matches=True,
              c_inputs_synced=True, timing_inputs_synced=True)
(OUT / 'studio_review.json').write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps(report, indent=2))
