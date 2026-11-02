"""Finish the interrupted WIDESCREEN menu import: Menus was patched live, its save hit PROGRAM_BUSY, Pages was not patched.
Plans from the committed export, applies only what is missing, and verifies the export byte for byte. Run under the ghidra lock."""
import hashlib, json, sys, time, urllib.request
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]; OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT/'tools'))
from hamm_studio import request
import ce_c, ce_ghidra as g, widescreen
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
path = ROOT/'patches/ghidra/edits.json'

def script(name, args):
    started = request('project_action', project='BAG2CE_Studio', action='script', script_path=str(ROOT/'ghidra/scripts'/name), arguments=json.dumps(args))
    deadline = time.monotonic()+180
    while True:
        with http.open('http://127.0.0.1:8080/project_job', timeout=30) as r: job = json.load(r)
        job = job.get('data', job)
        assert not started.get('id') or job.get('id') == started['id'], job
        if job.get('state') == 'complete': return job
        if job.get('state') in ('failed', 'error', 'cancelled') or time.monotonic() > deadline: raise RuntimeError(job)
        time.sleep(.25)

def save(p):
    for attempt in range(40):
        try:
            print(p, request('save_program', project='BAG2CE_Studio', path=p)); return
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt == 39: raise
            time.sleep(.5)

before = path.read_bytes()
tested = json.loads(widescreen.MENU_RECEIPT.read_text())
plan, receipt = widescreen.plan_menu()
assert receipt['allocation'] == tested['allocation'] and receipt['previous'] == tested['previous'], 'differs from tested bytes'
assert set(plan.changes) == {'CE Options Menus', 'CE Options Pages'}, list(plan.changes)
paths = {c['name']: c['project_path'] for c in plan.m['components']}
print(request('patch_bytes', project='BAG2CE_Studio', path=paths['CE Options Pages'],
              changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in plan.changes['CE Options Pages']])))
save(paths['CE Options Pages']); save(paths['CE Options Menus'])
widescreen.MENU_RECEIPT.write_text(json.dumps(receipt, indent=2)+'\n')
script('BAG2CE_ExportEdits.java', [])
after = path.read_bytes()
a = {c['name']: c for c in json.loads(before)['components']}; b = {c['name']: c for c in json.loads(after)['components']}
changed = sorted(n for n in a if a[n] != b[n])
assert changed == ['CE Options Menus', 'CE Options Pages'], changed
for n in a:
    assert a[n]['baseline_sha256'] == b[n]['baseline_sha256'] and a[n]['locator'] == b[n]['locator'], n
# The live export, applied to the baseline, must equal the plan's bytes exactly.
for c in plan.m['components']:
    if c['name'] in changed:
        d = bytearray(Path(c['baseline']).read_bytes())
        for q in b[c['name']]['changes']:
            o = q['offset']; n = bytes.fromhex(q['new']); assert d[o:o+len(q['old'])//2] == bytes.fromhex(q['old']); d[o:o+len(n)] = n
        assert bytes(d) == bytes(plan.data[c['name']][1]), c['name']
ce_c.require_synced(); widescreen.receipt()
script('BAG2CE_ApplyAnnotations.java', [str(ROOT/'decomp/main_executable/annotations.json'), 'studio', str(OUT/'ghidra_annotations.txt')])
save('/CE Workspace/Main Executable')
script('BAG2CE_ExportEdits.java', [])
assert json.loads(path.read_bytes()) == json.loads(after), 'Annotations changed bytes'
report = dict(endpoint='http://127.0.0.1:8080/', project='BAG2CE_Studio', before_sha256=hashlib.sha256(before).hexdigest(),
              after_sha256=hashlib.sha256(path.read_bytes()).hexdigest(), changed_components=changed, export_equals_plan=True,
              menu_bytes_match_tested=True, chain_matches_tested=True, annotations_changed_bytes=False,
              note='First attempt patched Menus then hit PROGRAM_BUSY on save; this script finished it.')
(OUT/'studio_review.json').write_text(json.dumps(report, indent=2)+'\n')
print(json.dumps(report, indent=2))
