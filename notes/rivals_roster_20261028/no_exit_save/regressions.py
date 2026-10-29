from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
HERE=ROOT/'notes/rivals_roster_20261028/no_exit_save'
def loaded(label,conditional=False):
 rows=[];end=time.monotonic()+45
 while time.monotonic()<end:
  s=sample();rows.append(s)
  if s['state'] in (15,19) and s['phase']==1 and (s['clock']>750 or conditional):
   shot(label);(HERE/(label+'.json')).write_text(json.dumps(dict(sample=s,rows=rows),indent=2))
   print(label,s,flush=True);return
  time.sleep(.2)
 raise RuntimeError((label,rows[-1]))
for index,label,conditional in ((0,'heat_campaign',False),(19,'hamm_conditional_vs',True)):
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

rivals();shot('final_rivals')
import hashlib
card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
assert hashlib.sha256(card.read_bytes()).hexdigest()==(HERE/'card_before.sha256').read_text().strip()
(HERE/'regressions.json').write_text(json.dumps(dict(card_unchanged=True,status=call('get_status',detail='full'),tools=log),indent=2))
print('Campaign, conditional VS and Debug Stage Select loading passed. Card unchanged; candidate on Rivals.',flush=True)
