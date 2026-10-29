import sys,json,time
from pathlib import Path
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
p=Plan()
art=json.loads(Path('notes/port_cleanup_20261026/artwork_plan.json').read_text())
if '--portrait-only' in sys.argv:art=json.loads(Path('notes/port_cleanup_20261026/portrait_plan.json').read_text())
if '--burger-only' in sys.argv:art={}
if '--host-tail-only' in sys.argv:art=json.loads(Path('notes/port_cleanup_20261026/host_tail_plan.json').read_text())
burger=json.loads(Path('BAG2_build/generated/hamm/burger/plan.json').read_text())
plans=[(name,changes) for name,changes in art.items()]
if not any(x in sys.argv for x in ('--art-only','--portrait-only','--host-tail-only')):plans += [(name,part['changes']) for name,part in burger.items()]
for name,changes in plans:
    path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
    for change in changes:
        for offset in range(0,len(bytes.fromhex(change['new'])),2048):
            q=dict(change,address=f"{int(change['address'],16)+offset:08X}",
                old=change['old'][offset*2:(offset+2048)*2],new=change['new'][offset*2:(offset+2048)*2])
            q.pop('reason',None)
            for attempt in range(10):
                try:
                    result=request('patch_bytes',project='BAG2CE_Studio',path=path,changes=json.dumps([q]));break
                except RuntimeError as e:
                    if 'PROGRAM_BUSY' not in str(e) or attempt==9:raise
                    time.sleep(.5)
    for attempt in range(10):
        try:request('save_program',project='BAG2CE_Studio',path=path);break
        except RuntimeError as e:
            if 'PROGRAM_BUSY' not in str(e) or attempt==9:raise
            time.sleep(.5)
    print(name,'saved',flush=True)
