from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
HERE=ROOT/'notes/controller_remap_players_20261028'
sys.path.insert(0,str(HERE))
from transport import ReliableMCP
NativeMCP=ReliableMCP
def loaded(label,conditional=False):
 rows=[];end=time.monotonic()+45
 while time.monotonic()<end:
  s=sample();rows.append(s)
  if s['state'] in (15,19) and s['phase']==1 and (s['clock']>750 or conditional):
   shot(label);(HERE/(label+'.json')).write_text(json.dumps(dict(sample=s,rows=rows),indent=2))
   print(label,s,flush=True);return
  time.sleep(.2)
 raise RuntimeError((label,rows[-1]))
for index,label,conditional in ((0,'heat_campaign',False),(18,'frida_campaign',False),(19,'hamm_conditional_vs',True)):
 boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(index)
 if conditional:call('breakpoint',action='add',type='execute',address='0x8002d8d8')
 tap('Cross',.3);tap('Cross',.1)
 if conditional:
  end=time.monotonic()+20
  while call('get_status')['state']!='paused':
   if time.monotonic()>end:raise RuntimeError('conditional VS breakpoint timeout')
   time.sleep(.1)
  # Controlled loader branch only; no saved settings or unlock bytes changed.
  call('write_memory',address=hex(0x8005e6a4+0x14a0),data='0200')
  call('breakpoint',action='clear');call('continue')
 loaded(label,conditional)
boot();options()
for _ in range(4):tap('Down',.15)
tap('Cross',.8);assert read(0x8009e58c,1)==3
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
for _ in range(10):
 if read(0x80096cbc)==3:break
 tap('Cross',.8)
else:raise RuntimeError('Debug picker did not reach stage selection')
stage(0);tap('Cross',.2);loaded('debug_stage_select')
boot();options();call('set_speed',speed=1)
for _ in range(3):tap('Down',.15)
tap('Cross',1)
for _ in range(2):tap('Down',.15)
tap('Cross',1);assert read(0x8009e58c,1)==6
shot('final_menu')
call('pause');call('press_button',button='Down',slot=0)
for i in range(4):call('frame_step')
call('release_button',button='Down',slot=0)
call('press_button',button='Cross',slot=0)
growth=[]
for i in range(30):
 call('frame_step')
 if i==2:call('release_button',button='Cross',slot=0)
 growth.append([read(0x80191AC4),read(0x80191AC8)])
 if i==6:shot('opening')
assert any(0<w<240 for w,h in growth),growth
assert growth[-1]==[240,110],growth
shot('final_dropdown');call('continue');tap('Triangle',.3);tap('Up',.3)
(HERE/'growth.json').write_text(json.dumps(growth,indent=2))
card=call('get_memory_card_info',slot=0)
filename=next(x['filename'] for x in card['files'] if '01159' in x['filename'])
file=call('read_memory_card_file',slot=0,filename=filename)
data=Path(file['output_path']).read_bytes();(HERE/'saved_file.bin').write_bytes(data)
records=[]
for at in (0x200,0x300):
 block=data[at:at+0x100];words=struct.unpack('<64I',block)
 checksum=0
 for w in words:checksum^=w
 assert checksum==0
 assert block[0x3F:0x41]==bytes(2) and block[0x91:0x94]==b'\x02\x00\x00'
 records.append(dict(offset=at,p1=block[0x3F:0x41].hex(),version=block[0x91],p2=block[0x92:0x94].hex(),checksum_valid=True))
(HERE/'regressions.json').write_text(json.dumps(dict(records=records,card=card,final_status=call('get_status',detail='full'),tools=log),indent=2))
print('Loading regressions and card record checks passed; candidate left on Controller Remap.',flush=True)
