import runpy,sys,time,json,struct
from pathlib import Path
sys.argv=['launch_validation.py','0','0']
runpy.run_path('notes/frida_port_research/launch_validation.py',run_name='__main__')
from duckstation_http import NativeMCP
with NativeMCP() as c:
 def call(n,**a):return json.loads(c.call(n,a)['content'][0]['text'])
 def val(a,n=4):return int.from_bytes(bytes.fromhex(call('read_memory',address=hex(a),size=n)['data']),'little',signed=True)
 call('breakpoint',action='clear');call('continue');time.sleep(6);call('pause')
 result={'status':call('get_status',detail='full'),'camera_call':hex(val(0x80013e18)&0xffffffff),'actors':[],'card':call('get_memory_card_info',slot=0)}
 for side in range(2):
  actor=val(0x80060e30+side*8)&0xffffffff
  result['actors'].append({'scale':val(actor+0x14e4),'base_scale':val(actor+0x1514),'anchor':val(actor+0x1524)})
 call('take_screenshot',path=str(Path('notes/frida_intro_fixes/native_stage.png').resolve()))
 Path('notes/frida_intro_fixes/native_stage.json').write_text(json.dumps(result,indent=2))
 assert result['camera_call']=='0xc005e94',result
 assert [a['base_scale'] for a in result['actors']]==[85,85],result
 print(json.dumps(result,ensure_ascii=True),flush=True)
