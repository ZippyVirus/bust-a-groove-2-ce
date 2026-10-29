import sys,time,json
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 boot=call('boot_game',path=str(Path('BAG2_build/BAG2CE_USA.cue').resolve()),fast_boot=True)
 call('set_speed',speed=1)
 time.sleep(8)
 result={'boot':boot,'status':call('get_status',detail='full'),'card':call('get_memory_card_info',slot=0)}
 call('take_screenshot',path=str(Path('notes/debug_single_stage/published_boot.png').resolve()))
 Path('notes/debug_single_stage/published_boot.json').write_text(json.dumps(result,indent=2))
 assert result['status']['game_path']==str(Path('BAG2_build/BAG2CE_USA.cue').resolve())
 assert result['card']['path']==str(Path('BAG2_build/memorycards/BAG2CE.mcd').resolve())
 assert any(f['filename']=='BASLUS-01159' for f in result['card']['files'])
 print('Published cold boot and persistent card verified.')
