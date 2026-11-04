"""Read/export verification under shared ghidra lock, without applying new bytes."""
from studio_import import *
edits=ROOT/'patches/ghidra/edits.json'
before=edits.read_bytes()
request('select_program',True,project='BAG2CE_Studio',path='/CE Workspace/Main Executable')
info=request('program_info')
assert info['project_path']=='/CE Workspace/Main Executable',info
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
after=edits.read_bytes()
assert json.loads(before)==json.loads(after),'Live export changed; preserved for explicit review'
report=dict(endpoint='http://127.0.0.1:8080/',project='BAG2CE_Studio',
    unchanged=True,sha256=hashlib.sha256(after).hexdigest(),components=len(json.loads(after)['components']))
(Path(__file__).parent/'final_studio_verified.json').write_text(json.dumps(report,indent=2)+'\n')
print(report,flush=True)
