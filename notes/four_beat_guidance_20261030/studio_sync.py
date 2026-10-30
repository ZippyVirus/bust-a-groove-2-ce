"""Serialized canonical Studio transaction. Run under multi_llm's ghidra lock."""
import json,sys,time,urllib.request,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'tools'))
import timing_display as T
from hamm_studio import request

ROOT=T.ROOT
OUT=ROOT/'notes/four_beat_guidance_20261030'
def job():
    with urllib.request.build_opener(urllib.request.ProxyHandler({})).open('http://127.0.0.1:8080/project_job',timeout=40) as r:
        result=json.load(r)
        return result.get('data',result)

def script(name,args=()):
    r=request('project_action',project='BAG2CE_Studio',action='script',
              script_path=str(ROOT/'ghidra/scripts'/name),arguments=json.dumps(list(args)))
    print(name,r,flush=True)
    end=time.monotonic()+120
    while True:
        state=job()
        if state.get('state') in ('complete','completed','failed','cancelled','error'):
            print(state,flush=True)
            if state['state'] not in ('complete','completed'):raise RuntimeError(state)
            return state
        if time.monotonic()>end:raise RuntimeError(('Studio script timeout',state))
        time.sleep(.25)

def save():
    for attempt in range(24):
        try:
            return request('save_program',project='BAG2CE_Studio',path='/CE Workspace/Game Flow')
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt==23:raise
            time.sleep(.5)

request('select_program',project='BAG2CE_Studio',path='/CE Workspace/Game Flow')
script('BAG2CE_ExportEdits.java')
snapshot=ROOT/'BAG2_build/generated/four_beat_guidance/studio_before.json'
snapshot.parent.mkdir(exist_ok=True)
if not snapshot.exists():snapshot.write_bytes((ROOT/'patches/ghidra/edits.json').read_bytes())
before=snapshot.read_bytes()
plan=T.make()
for changes in plan.changes.values():
    print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/Game Flow',
        changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])),flush=True)
save()
T.RECEIPT.write_bytes((T.WORK/'imported.next.json').read_bytes())
T.record_annotations(json.loads(T.RECEIPT.read_text()))
script('BAG2CE_TimingFunctionLabels.java',[str(T.SOURCE.parent/'annotations.json')])
script('BAG2CE_ApplyAnnotations.java',[str(T.SOURCE.parent/'annotations.json'),'studio',str(OUT/'ghidra_annotations.txt')])
script('BAG2CE_TimingDataLabels.java',[str(T.SOURCE.parent/'annotations.json')])
save()
script('BAG2CE_ExportEdits.java')
after=(ROOT/'patches/ghidra/edits.json').read_bytes()
a={c['name']:c for c in json.loads(before)['components']}
b={c['name']:c for c in json.loads(after)['components']}
changed=[n for n in a.keys()|b.keys() if a.get(n)!=b.get(n)]
assert changed==['Game Flow'],changed
assert T.verify_import()
(OUT/'studio_transaction.json').write_text(json.dumps(dict(instance='http://127.0.0.1:8080/',
    project='BAG2CE_Studio',program='/CE Workspace/Game Flow',changed_components=changed,
    before_sha256=hashlib.sha256(before).hexdigest(),after_sha256=hashlib.sha256(after).hexdigest(),
    elf_sha256=json.loads(T.RECEIPT.read_text())['elf_sha256']),indent=2)+'\n')
print('Guarded import/export verified; all other components preserved.',flush=True)
