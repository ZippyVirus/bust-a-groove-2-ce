"""Exercise existing no-op importer and profile guard without building or modifying inputs."""
import json
import sys
import tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
import bag2_model_edit as E
import ce_ghidra as C

b=Path(E.BIN).read_bytes()
results=[]
with tempfile.TemporaryDirectory(prefix='bag2_limits_') as td:
    for e in E.RUNTIME:
        log=[]
        try:
            path=str(Path(td)/f'{e}.glb')
            E.export(E.Costume(b,e),path)
            cos,ent,tims=E.import_costume(b,e,path,log)
            results.append(dict(entry=e,ok=True,byte_identical=ent==cos.entry,texture_changes=len(tims),log=log))
        except (Exception,SystemExit) as ex:
            results.append(dict(entry=e,ok=False,error=str(ex),log=log))
try:
    C.validate_profile(['community'],['195=example.glb'])
    guard=dict(ok=True)
except Exception as ex:
    guard=dict(ok=False,error=str(ex))
out=dict(noop_imports=results,studio_costume_guard=guard)
(Path(__file__).resolve().parent/'importer_probe.json').write_text(json.dumps(out,indent=2)+'\n')
print(json.dumps(out,indent=2))
