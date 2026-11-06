"""Apply scoped analysis files under the ghidra lock and verify no byte changes."""
import json
from studio_import import *
edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
for name in ('timing_display','kitty','main_executable','frida_stage'):
 source=ROOT/'decomp'/name/'annotations.json'
 if name=='kitty':
  # Retain GUI consumers for every program while the script applies and releases
  # its own consumer; otherwise a previously unopened unsaved program can close.
  for section in json.loads(source.read_text())['sections']:
   request('select_program',True,project='BAG2CE_Studio',path=section['program'])
 if name=='main_executable':
  payload=json.loads(source.read_text())
  payload['types_header']=str(ROOT/'decomp/game_flow/readable/bag2_game_flow_types.h')
  payload['types_category']='/BAG2CE_GameFlow'
  payload['sections']=[dict(component='Main Executable',program='/CE Workspace/Main Executable',
     functions=[],flow_overrides=[],comments=[],labels=[])]
  source=Path(__file__).parent/'studio_reads/main_analysis_payload.json'
  source.write_text(json.dumps(payload,indent=2)+'\n')
 if name=='timing_display':
  # Native HUD function ranges still cover some compiled entries. Retain the
  # original ranges/analysis and add exact compiler entry labels and comments.
  payload=json.loads(source.read_text())
  payload['types_header']=str((source.parent/payload['types_header']).resolve())
  for section in payload['sections']:
   for f in section['functions']:
    section['labels'].append(dict(at=f['entry'],name=f['name'],confidence=f['confidence'],comment=f['comment'],evidence=f['evidence']))
    section['comments'].append(dict(at=f['entry'],text=f['name']+' [new CE compiled C] '+f['comment']))
   section['functions']=[]
  source=Path(__file__).parent/'studio_reads/timing_entry_labels.json'
  source.write_text(json.dumps(payload,indent=2)+'\n')
 print(script('BAG2CE_ApplyAnnotations.java',[str(source),'studio']),flush=True)
for path in ('/CE Workspace/Game Flow','/CE Workspace/Main Executable',
 '/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P1',
 '/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 1 - P2',
 '/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 2 - P1',
 '/CE Workspace/Characters/Kitty-N/Kitty-N - Costume 2 - P2',
 '/CE Workspace/Stages/Frida - Stage','/CE Workspace/Stages/Hamm - Stage'):
 # Resolve stage paths from the manifest; avoid assuming the folder name.
 if '/Stages/' in path:
  import ce_ghidra
  manifest=json.loads(ce_ghidra.MANIFEST.read_text())
  path=next(c['project_path'] for c in manifest['components'] if c['name']==path.split('/')[-1])
 save(path)
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Analysis changed exported bytes: review preserved export'
