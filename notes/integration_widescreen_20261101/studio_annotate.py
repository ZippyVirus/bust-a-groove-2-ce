"""Apply the shared Main Executable names (widescreen's new routines) through a parent file; names only. Under the ghidra lock."""
import hashlib, json, sys, time, urllib.request
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]; OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT/'tools'))
from hamm_studio import request
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))
path = ROOT/'patches/ghidra/edits.json'
def script(name, args):
    started = request('project_action', project='BAG2CE_Studio', action='script', script_path=str(ROOT/'ghidra/scripts'/name), arguments=json.dumps(args))
    deadline = time.monotonic()+420
    while True:
        with http.open('http://127.0.0.1:8080/project_job', timeout=30) as r: job = json.load(r)
        job = job.get('data', job)
        assert not started.get('id') or job.get('id') == started['id'], job
        if job.get('state') == 'complete': return job
        if job.get('state') in ('failed', 'error', 'cancelled') or time.monotonic() > deadline: raise RuntimeError(job)
        time.sleep(.5)
def save(p):
    for attempt in range(40):
        try: print(p, request('save_program', project='BAG2CE_Studio', path=p)); return
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt == 39: raise
            time.sleep(.5)
before = path.read_bytes()
parent = ROOT/sys.argv[1]
script('BAG2CE_ApplyAnnotations.java', [str(parent), 'studio', str(OUT/'ghidra_annotations.txt')])
doc = json.loads(parent.read_text(encoding='utf-8'))
for p in sorted({s['program'] for s in doc['sections']} | {'/CE Workspace/Main Executable'}): save(p)
script('BAG2CE_ExportEdits.java', [])
assert json.loads(path.read_bytes()) == json.loads(before), 'Annotations changed bytes'
review = json.loads((OUT/'studio_review.json').read_text()) if (OUT/'studio_review.json').exists() else {}
review.update(annotations_parent=sys.argv[1], annotations_changed_bytes=False, after_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
(OUT/'studio_review.json').write_text(json.dumps(review, indent=2)+'\n')
print('annotations applied; export unchanged')
