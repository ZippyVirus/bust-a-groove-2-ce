"""Guarded canonical Studio import; invoke under the shared ghidra lock."""
import json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path[:0]=[str(ROOT/'tools'),str(ROOT/'notes/gameplay_fixes_20261103')]
import studio_import as S
S.ROOT=ROOT
from hamm_studio import Plan
from bag2font import children
import bag1_stage_presentation as P
import timing_display as T

edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
print(S.script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Live Studio changed; preserved export requires review'
old=children(children((ROOT/'BAG2_build/candidate/prelink/BUST2.BIN').read_bytes())[49])[0][12:]
code,symbols=P.hamm_camera();size=P.HAMM_CAMERA_END-P.HAMM_CAMERA_C
p=Plan();assert p.get('Hamm - Stage',P.HAMM_CAMERA_C,size)==old[P.HAMM_CAMERA_C-0x801DB1B8:P.HAMM_CAMERA_C-0x801DB1B8+size]
p.put('Hamm - Stage',P.HAMM_CAMERA_C,code+bytes(size-len(code)),
      'Shared zero-intro Neutral; reuse mapped framing/countdown helpers',True)
print(S.script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
S.apply_plan(p)
tp=T.make();S.apply_plan(tp)
T.RECEIPT.write_bytes((T.WORK/'imported.next.json').read_bytes())
T.record_annotations(json.loads(T.RECEIPT.read_text()))
for relative in ('decomp/frida_stage/annotations.json',):
    print(S.script('BAG2CE_ApplyAnnotations.java',[str(ROOT/relative),'studio']),flush=True)
print(S.script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
(Path(__file__).parent/'studio_import.json').write_text(json.dumps(dict(
    ghidra_endpoint='http://127.0.0.1:8080/',hamm_camera_bytes=len(code),symbols=symbols,
    changes=p.changes),indent=2)+'\n',encoding='utf-8')
