"""Restore the independent campaign icon-height lookup to the native table."""
import sys,json
sys.path.insert(0,'tools')
from hamm_studio import Plan,request
p=Plan();name='Main Executable';site=0x80034868
old=p.get(name,site,8)
assert old==bytes.fromhex('0380023c37da4224'),old.hex()
p.put(name,site,bytes.fromhex('0580023cff694224'),
      'Campaign icon height reads native MapIconRects+3, not retired relocated code')
changes=[{k:v for k,v in c.items() if k!='reason'} for c in p.changes[name]]
print(request('patch_bytes',project='BAG2CE_Studio',path='/CE Workspace/Main Executable',changes=json.dumps(changes)))
print(request('save_program',project='BAG2CE_Studio',path='/CE Workspace/Main Executable'))
