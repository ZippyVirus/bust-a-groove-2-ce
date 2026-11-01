"""Save the updated compiler symbols in canonical Studio under its shared lock."""
import json
from pathlib import Path
import sys
import time
import urllib.request
ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
from hamm_studio import request
http = urllib.request.build_opener(urllib.request.ProxyHandler({}))

def run(script, arguments):
    started = request('project_action',project='BAG2CE_Studio',action='script',
                      script_path=str(ROOT/'ghidra/scripts'/script),arguments=json.dumps(arguments))
    deadline = time.monotonic()+180
    while True:
        with http.open('http://127.0.0.1:8080/project_job',timeout=30) as response:job=json.load(response)
        job=job.get('data',job)
        assert not started.get('id') or job.get('id')==started['id']
        if job.get('state')=='complete':return job
        if job.get('state') in ('failed','error','cancelled') or time.monotonic()>deadline:raise RuntimeError(job)
        time.sleep(.25)

before = json.loads((ROOT/'patches/ghidra/edits.json').read_text())
run('BAG2CE_ApplyAnnotations.java',[str(ROOT/'decomp/timing_display/annotations.json'),'studio',str(OUT/'ghidra_annotations.txt')])
for path in ['/CE Workspace/Game Flow','/CE Workspace/Main Executable']:
    for attempt in range(8):
        try:
            print(request('save_program',project='BAG2CE_Studio',path=path))
            break
        except RuntimeError as error:
            if 'PROGRAM_BUSY' not in str(error) or attempt==7:raise
            time.sleep(.5)
run('BAG2CE_ExportEdits.java',[])
assert json.loads((ROOT/'patches/ghidra/edits.json').read_text())==before,'Analysis changed bytes'
print('Timing annotations saved; canonical export unchanged')
