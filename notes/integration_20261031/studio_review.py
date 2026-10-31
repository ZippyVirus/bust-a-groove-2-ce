"""Re-export canonical Studio under the shared ghidra lock, preserving every edit."""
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

path = ROOT / 'patches/ghidra/edits.json'
before = path.read_bytes()
original = subprocess.check_output(['git', 'show', 'HEAD:patches/ghidra/edits.json'], cwd=ROOT)
(OUT / 'studio_before.json').write_bytes(before)
result = request('project_action', project='BAG2CE_Studio', action='script',
                 script_path=str(ROOT / 'ghidra/scripts/BAG2CE_ExportEdits.java'), arguments='[]')
expected_id = result.get('id')
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
deadline = time.monotonic() + 180
while True:
    with http.open('http://127.0.0.1:8080/project_job', timeout=30) as response:
        job = json.load(response)
    job = job.get('data', job)
    if expected_id and job.get('id') != expected_id:
        raise RuntimeError('Canonical Studio job changed')
    if job.get('state') == 'complete':
        break
    if job.get('state') in ('failed', 'error', 'cancelled') or time.monotonic() > deadline:
        raise RuntimeError(job)
    time.sleep(.25)
after = path.read_bytes()
assert json.loads(before) == json.loads(after), 'Live Studio differs from supplied export; review required'
assert timing_display.verify_import()
ce_c.require_synced()

def byte_map(component):
    return {change['offset'] + i: (old, new)
            for change in component['changes']
            for i, (old, new) in enumerate(zip(bytes.fromhex(change['old']), bytes.fromhex(change['new'])))}

old = {c['name']: c for c in json.loads(original)['components']}
new = {c['name']: c for c in json.loads(after)['components']}
assert old.keys() == new.keys()
delta = []
for name in old:
    assert old[name]['baseline_sha256'] == new[name]['baseline_sha256'], name
    assert old[name]['locator'] == new[name]['locator'], name
    a, b = byte_map(old[name]), byte_map(new[name])
    changed = sorted(k for k in a.keys() | b.keys() if a.get(k) != b.get(k))
    if changed:
        delta.append(dict(component=name, changed_bytes=len(changed),
                          first_offset=hex(changed[0]), last_offset=hex(changed[-1])))
assert old['Game Flow'] == new['Game Flow'], 'Guidance bytes changed'
report = dict(instance='http://127.0.0.1:8080/', pid=35124, project='BAG2CE_Studio',
              action='Canonical export, baseline/locator and C/timing receipt verification',
              live_export_matches_disk=True, baseline_changes=0,
              original_sha256=hashlib.sha256(original).hexdigest(),
              export_sha256=hashlib.sha256(after).hexdigest(), delta=delta,
              guidance_component_unchanged=True, c_inputs_synced=True, job=job)
(OUT / 'studio_review.json').write_text(json.dumps(report, indent=2) + '\n')
print(json.dumps({k:v for k,v in report.items() if k != 'job'}, indent=2))
