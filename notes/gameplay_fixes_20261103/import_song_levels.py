"""Guarded native volume routing/data import, serialized through ghidra lock."""
from studio_import import *
import json
from hamm_studio import Plan
edits=ROOT/'patches/ghidra/edits.json';before=json.loads(edits.read_text())
(Path(__file__).parent/'studio_reads'/('before_song_levels_'+hashlib.sha256(edits.read_bytes()).hexdigest()[:12]+'.json')).write_bytes(edits.read_bytes())
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
assert json.loads(edits.read_text())==before,'Concurrent Studio edit: review preserved export'
print(script('BAG2CE_CompileC.java',[str(ROOT),'sync']),flush=True)
p=Plan()
for track,level in ((24,185),(29,240)):
 address=0x80048E70+track;old=p.get('Main Executable',address,1)
 assert old in (bytes((165,)),bytes((level,))),f'independent volume edit at {address:08X}: {old.hex()}'
 p.put('Main Executable',address,bytes((level,)),f'Port song{track} level from measured source RMS',False)
apply_plan(p);save('/CE Workspace/Main Executable')
print(script('BAG2CE_ExportEdits.java',[str(ROOT)]),flush=True)
(Path(__file__).parent/'song_levels_import.json').write_text(json.dumps(dict(endpoint='http://127.0.0.1:8080/',
 levels={'Strike':251,'Heat':185,'Frida':240,'Pinky':255,'Hamm':255,'Gas-O':165},
 comments='Hamm additionally uses reviewed level-limited ADPCM asset; other source payloads unchanged.'),indent=2)+'\n')
