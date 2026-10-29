"""Final candidate loading regressions. All starts are cold boots."""
from pathlib import Path
exec(Path('notes/options_popup_20261027/runtime.py').read_text().split('boot();options();')[0])
# Translate the relinked BSS for the explicitly controlled conditional VS test.
old_call=call
def call(tool,**args):
 if tool=='write_memory':
  address=int(args['address'],16)
  if 0x8005e2e0<=address<0x8008d2f8:args['address']=hex(address+0x14a0)
 return old_call(tool,**args)
def loaded(label):
 rows=[];end=time.monotonic()+45
 while time.monotonic()<end:
  row=sample();rows.append(row)
  if row['state'] in (15,19) and row['phase']==1 and row['clock']>750:
   shot(label)
   result=dict(label=label,packed=raw(0x8008a318,2).hex(),rows=rows)
   (HERE/(label+'.json')).write_text(json.dumps(result,indent=2)+'\n')
   print(label,row,flush=True);return
  time.sleep(.15)
 raise RuntimeError((label,'loading timeout',rows[-1]))
for index,label,conditional in ((0,'heat_campaign',False),(18,'frida_campaign',False),(19,'hamm_conditional_vs',True)):
 boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
 choose(index)
 if conditional:call('breakpoint',action='add',type='execute',address='0x8002d8d8')
 tap('Cross',.3);tap('Cross',.1)
 if conditional:
  end=time.monotonic()+20
  while call('get_status')['state']!='paused':
   if time.monotonic()>end:raise RuntimeError('conditional VS breakpoint timeout')
   time.sleep(.1)
  call('write_memory',address='0x8005e6a4',data='0200')
  call('breakpoint',action='clear');call('continue')
 loaded(label)
boot();options()
for _ in range(4):tap('Down')
tap('Cross',.8);tap('Cross',.8);wait(0x8005e7b4,13);time.sleep(1)
choose(0);tap('Cross');tap('Cross')
# Sequential debug opponent is selected using controller 1.
old_tap=tap
def choose_tap(button,wait=.35,slot=0):return old_tap(button,wait,0)
tap=choose_tap
choose(8,side=1);tap=old_tap
tap('Cross');tap('Cross',.8)
wait(0x80096cbc,3);stage(0);tap('Cross',.1);loaded('debug_stage_select')
boot();options();call('set_speed',speed=1)
(HERE/'loading_tools.json').write_text(json.dumps(log,indent=2)+'\n')
print('Candidate left on Options',flush=True)
client.close()
