"""Confirm/cancel round trips and native SOUND popup after loading tests."""
from pathlib import Path
exec(Path('notes/options_popup_20261027/runtime.py').read_text().split('boot();options();')[0])
boot();options();call('set_speed',speed=1)
tap('Cross',.9);shot('native_sound')
assert read(0x80191ab8,1)==1
call('pause');call('press_button',button='Cross',slot=0)
rows=[]
for i in range(18):
 frame()
 if i==2:call('release_button',button='Cross',slot=0)
 rows.append(dict(frame=i,w=read(0x80191ac4),h=read(0x80191ac8),state=read(0x80191ab9,1)))
 if i in (5,13):shot('native_sound_'+str(i))
call('continue')
assert any(0<r['w']<86 for r in rows),rows
assert rows[-1]['w']==86 and rows[-1]['h']==10,rows
tap('Cross');tap('Triangle',.9)
before=read(0x8004f687,1)
for _ in range(3):tap('Down')
tap('Cross',.8);tap('Cross',.8)
assert read(0x8009e58c,1)==2
tap('Cross');tap('Down');tap('Cross');assert read(0x8004f687,1)==(before^8)
tap('Cross');tap('Down');tap('Triangle');assert read(0x8004f687,1)==(before^8)
tap('Cross');tap('Down');tap('Cross');assert read(0x8004f687,1)==before
tap('Triangle',.8);tap('Down');tap('Cross',.8)
tap('Cross');tap('Down');tap('Cross');assert read(0x8004f687,1)==(before^16)
shot('random_select_enabled')
tap('Cross');tap('Down');tap('Cross');assert read(0x8004f687,1)==before
tap('Triangle',.8);tap('Triangle',.8)
assert read(0x8009e58c,1)==0
call('set_speed',speed=1);shot('final_options')
(HERE/'settings.json').write_text(json.dumps(dict(native_sound_growth=rows,before=before,
 after=read(0x8004f687,1),confirm_cancel_round_trips=True,
 emulator=call('get_status',detail='full'),card=call('get_memory_card_info',slot=0)),indent=2)+'\n')
(HERE/'settings_tools.json').write_text(json.dumps(log,indent=2)+'\n')
client.close();print('Native Sound growth and settings round trips passed',flush=True)
