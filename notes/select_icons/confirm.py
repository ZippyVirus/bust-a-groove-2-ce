from runtime import *
from pathlib import Path
call('press_button',button='Down');time.sleep(1.2);call('release_button',button='Down');time.sleep(.4)
assert read(0x80096f16,1)==23
for i in range(2):
 call('press_button',button='Cross');time.sleep(.12);call('release_button',button='Cross');time.sleep(1.5)
 print('confirm',i,'state',read(0x8005e7b4),'character',read(0x8005fb90),'costume',read(0x8005fb58,1),flush=True)
time.sleep(8)
report={'state':read(0x8005e7b4),'character':read(0x8005fb90),'costume':read(0x8005fb58,1),'packed':read(0x8008a318,2),'status':call('get_status',detail='full')}
assert report['character']==0 and report['costume']==0
Path('notes/select_icons/confirmation.json').write_text(json.dumps(report,indent=2)+'\n')
call('take_screenshot',path=r'C:\Bust a Groove 2 CE\notes\select_icons\heat_confirmation.png')
print(json.dumps(report),flush=True)
