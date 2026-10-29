"""Move Burger Dog label off the native name-sheet pixel rectangle in Studio."""
import sys,json,time
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
import burger_select as b
from frida_extasm import ExtAssembler
p=Plan();name='CE Select Assets and Hooks';base,data=p.data[name]
site=data.find(bytes.fromhex('1e000924'),b.SETUP-base,b.IDENTITY-base)
assert site>=0
p.put(name,base+site,bytes.fromhex('1f000924'),'Label page 31 at x960 y256')
p.put(name,b.LABEL+12,bytes.fromhex('c0030001'),'Safe label upload rectangle',False)
path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
for c in p.changes.get(name,[]):
    for attempt in range(5):
        try:
            print(request('patch_bytes',project='BAG2CE_Studio',path=path,
                          changes=json.dumps([{k:v for k,v in c.items() if k!='reason'}])));break
        except RuntimeError as error:
            if 'PROGRAM_BUSY' not in str(error) or attempt==4:raise
            time.sleep(.5)
print(request('save_program',project='BAG2CE_Studio',path=path))
