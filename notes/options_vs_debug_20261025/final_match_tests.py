"""Real controller-1 selection/backtracking, followed by an arbitrary matchup."""
from pathlib import Path
__file__=str(Path('notes/port_regressions_20261024/runtime.py').resolve())
exec(open(__file__).read().split('command=sys.argv[1]')[0])
HERE=ROOT/'notes/options_vs_debug_20261025'
def pick(side,index):
 rows=[[0,2,5,1],[3,10,9,8],[7,4,11,6],[12,13,16,14],[15,17,18,19],[20,21,22,23]]
 gr,gc=next((r,c) for r,row in enumerate(rows) for c,v in enumerate(row) if v==index)
 for i in range(20):
  current=read(0x80096f16+side*32,1)
  if current==index:return
  r,c=next((r,c) for r,row in enumerate(rows) for c,v in enumerate(row) if v==current)
  tap('Down' if r<gr else 'Up' if r>gr else 'Right' if c<gc else 'Left')
 shot('selection_failed');raise RuntimeError(('selection failed',side,index,raw(0x80096efc,64).hex()))

client=NativeMCP();client.__enter__()
def call(tool,**args):
 r=client.call(tool,args)
 if r.get('isError'):raise RuntimeError(r)
 value=json.loads(r['content'][0]['text']);log.append(dict(tool=tool,args=args,result=value));return value
def tap(button,wait=.5,slot=0):
 call('press_button',button=button,slot=slot)
 time.sleep(.05)
 call('release_button',button=button,slot=slot)
 time.sleep(wait)

results=json.loads((HERE/'final_match_results.json').read_text())
for label,p1,p2,stage_slot,expected in [('heat_frida_heat',0,18,0,'0040'),('heat_mirror',0,0,0,'0020')]:
 boot();print('title',flush=True);options();print('options',flush=True)
 for i in range(4):tap('Down',.3)
 tap('Cross',1);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(2)
 pick(0,p1);tap('Cross');tap('Cross');pick(1,p2);tap('Cross');tap('Cross')
 wait(0x80096cbc,3);stage(stage_slot);shot(label+'_stage');tap('Cross',.1)
 end=time.monotonic()+45
 while time.monotonic()<end:
  r=sample()
  if r['state']==15 and r['phase']==1 and r['clock']>700:break
  time.sleep(.2)
 else:raise RuntimeError((label,'match timeout',r))
 packed=raw(0x8008a318,2).hex();assert packed==expected,(label,packed,r)
 assert r['game_type']==1,r
 shot(label+'_match');results.append(dict(label=label,packed=packed,sample=r))
 print(results[-1],flush=True)
 (HERE/'final_match_results.json').write_text(json.dumps(results,indent=2)+'\n')
 (HERE/'final_match_tools.json').write_text(json.dumps(log,indent=2)+'\n')
call('set_speed',speed=1)
