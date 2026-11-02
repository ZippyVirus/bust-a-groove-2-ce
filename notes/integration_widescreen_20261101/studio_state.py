"""Under the ghidra lock: export live Studio to a side file and report how it differs from the committed export. Restores the file."""
import json, sys, time, urllib.request
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
from hamm_studio import request
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
path = ROOT/'patches/ghidra/edits.json'
keep = path.read_bytes()
try:
    started = request('project_action', project='BAG2CE_Studio', action='script', script_path=str(ROOT/'ghidra/scripts/BAG2CE_ExportEdits.java'), arguments='[]')
    while True:
        with http.open('http://127.0.0.1:8080/project_job', timeout=30) as r: job = json.load(r)
        job = job.get('data', job)
        if job.get('state') == 'complete': break
        if job.get('state') in ('failed', 'error', 'cancelled'): raise RuntimeError(job)
        time.sleep(.25)
    live = json.loads(path.read_bytes())
finally:
    path.write_bytes(keep)
a = {c['name']: c for c in json.loads(keep)['components']}
b = {c['name']: c for c in live['components']}
for n in a:
    if a[n] != b[n]:
        A = {(c['offset'], c['new']) for c in a[n]['changes']}; B = {(c['offset'], c['new']) for c in b[n]['changes']}
        print(n, 'runs committed', len(A), 'live', len(B), 'added', sorted((hex(o), len(x)//2) for o, x in B-A)[:6], 'removed', sorted((hex(o), len(x)//2) for o, x in A-B)[:6])
print('compared', len(a), 'components')
