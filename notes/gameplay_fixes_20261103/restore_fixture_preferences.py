"""Restore only fixture-changed rival settings, using native SAVE DATA; preserve progression."""
import os,sys,json,hashlib,struct,time
import runtime_http;runtime_http.install()
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/os.environ.get('RESTORE_PROBE_NAME','fixture_preferences_restored');OUT.mkdir(exist_ok=True)
evidence=json.loads((Path(__file__).parent/os.environ.get('PREFERENCE_FIXTURE','kitty_story_hang/card_delta.json')).read_text())
original=bytes.fromhex(evidence['original_settings'])
fixture=bytes.fromhex(evidence['fixture_settings'])
evidence.setdefault('fixture_changed_offsets',[i for i,(a,b) in enumerate(zip(original,fixture)) if a!=b])
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=CARD.read_bytes()
boot(speed=2)
base=R.linked(0x8004F650,drv.EXE);live=rt(base,148)
changes=[]
for i in evidence['fixture_changed_offsets']:
    assert live[i] in (original[i],fixture[i]),(hex(i),live[i],original[i],fixture[i])
    if live[i]!=original[i]:
        call('write_memory',address=hex(base+i),data=original[i:i+1].hex())
        changes.append(i)
options();options_row(1);tap('Cross',1.5)
assert read(0x80191AD5,1)==1
tap('Cross',1.5);shot('prompt',OUT);tap('Up',.4);shot('yes',OUT);tap('Cross',1)
time.sleep(6);shot('done',OUT);tap('Cross',1.5);tap('Triangle',1)
boot(speed=2)
after=CARD.read_bytes();loaded=rt(base,148)
for i in evidence['fixture_changed_offsets']:assert loaded[i]==original[i],(i,loaded[i],original[i])
for start in (0x2200,0x2300):
    record=after[start:start+256]
    assert not __import__('functools').reduce(int.__xor__,struct.unpack('<64I',record))
    for i in evidence['fixture_changed_offsets']:assert record[i]==original[i]
    assert record[0x44]==before[start+0x44], 'Campaign clear flag must be preserved'
call('pause');shot('reloaded',OUT)
report=dict(endpoint=drv.URL,cue=str(drv.CUE),restored_offsets=changes,
    before_sha256=hashlib.sha256(before).hexdigest(),after_sha256=hashlib.sha256(after).hexdigest(),
    native_save_and_cold_reload_passed=True,campaign_clear_preserved=True,
    differences_from_before=[i for i,(a,b) in enumerate(zip(before,after)) if a!=b])
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
