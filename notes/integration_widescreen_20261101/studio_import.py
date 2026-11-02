"""Guarded canonical import of the WIDESCREEN Options row. Run under tools/multi_llm.py run --resource ghidra."""
import hashlib, json, subprocess, sys, time, urllib.request
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]; OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT/'tools'))
from hamm_studio import request
import ce_c, widescreen
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
path = ROOT/'patches/ghidra/edits.json'

def script(name, args):
    started = request('project_action', project='BAG2CE_Studio', action='script',
                      script_path=str(ROOT/'ghidra/scripts'/name), arguments=json.dumps(args))
    deadline = time.monotonic()+180
    while True:
        with http.open('http://127.0.0.1:8080/project_job', timeout=30) as r:
            job = json.load(r)
        job = job.get('data', job)
        assert not started.get('id') or job.get('id') == started['id'], job
        if job.get('state') == 'complete':
            return job
        if job.get('state') in ('failed', 'error', 'cancelled') or time.monotonic() > deadline:
            raise RuntimeError(job)
        time.sleep(.25)

before = path.read_bytes()
tested = json.loads(widescreen.MENU_RECEIPT.read_text())
script('BAG2CE_ExportEdits.java', [])
assert json.loads(before) == json.loads(path.read_bytes()), 'Live Studio differs from the committed export'
ce_c.require_synced()
subprocess.run([sys.executable, str(ROOT/'tools/widescreen.py'), 'menu', '--apply'], cwd=ROOT, check=True)
script('BAG2CE_ExportEdits.java', [])
after = path.read_bytes()
a = {c['name']: c for c in json.loads(before)['components']}
b = {c['name']: c for c in json.loads(after)['components']}
assert a.keys() == b.keys()
changed = sorted(n for n in a if a[n] != b[n])
assert set(changed) <= {'CE Options Menus', 'CE Options Pages'} and 'CE Options Menus' in changed, changed
for n in a:
    assert a[n]['baseline_sha256'] == b[n]['baseline_sha256'] and a[n]['locator'] == b[n]['locator'], n
now = json.loads(widescreen.MENU_RECEIPT.read_text())
assert now['allocation'] == tested['allocation'], 'Menu bytes differ from what the widescreen client tested'
assert now['previous'] == tested['previous'], 'Chain head differs from what the widescreen client tested'
ce_c.require_synced(); widescreen.receipt()
script('BAG2CE_ApplyAnnotations.java', [str(ROOT/'decomp/main_executable/annotations.json'), 'studio', str(OUT/'ghidra_annotations.txt')])
for p in ['/CE Workspace/Main Executable']:
    for attempt in range(8):
        try:
            print(request('save_program', project='BAG2CE_Studio', path=p)); break
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt == 7: raise
            time.sleep(.5)
script('BAG2CE_ExportEdits.java', [])
assert json.loads(path.read_bytes()) == json.loads(after), 'Annotations changed bytes'
report = dict(endpoint='http://127.0.0.1:8080/', project='BAG2CE_Studio', before_sha256=hashlib.sha256(before).hexdigest(),
              after_sha256=hashlib.sha256(path.read_bytes()).hexdigest(), changed_components=changed,
              menu_bytes_match_tested=True, chain_matches_tested=True, annotations_changed_bytes=False)
(OUT/'studio_review.json').write_text(json.dumps(report, indent=2)+'\n')
print(json.dumps(report, indent=2))
