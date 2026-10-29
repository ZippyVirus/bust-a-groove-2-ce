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
 raise RuntimeError('selection failed')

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


call('set_speed',speed=2)
end=time.monotonic()+200;rows=[];result=False
while time.monotonic()<end:
 r=sample();rows.append(r)
 if r['state']==15 and r['winner'] in (1,2,3) and not result:
  shot('debug_match_result_final');result=True
 if r['state']==21:break
 time.sleep(.4)
else:raise RuntimeError(('debug result return timed out',r))
(HERE/'debug_full_match_final.json').write_text(json.dumps(dict(result_seen=result,rows=rows),indent=2)+'\n')
print('Debug match returned to Options',r,flush=True)
boot();options();shot('options_native_final')
for i in range(3):tap('Down',.3)
tap('Cross',1);assert read(0x8009e58c,1)==1;shot('tweaks_final')
tap('Cross',1);assert read(0x8009e58c,1)==2;shot('soundtrack_final')
tap('Triangle',1);tap('Down');tap('Cross',1);assert read(0x8009e58c,1)==5;shot('rivals_final')
tap('Triangle',1);tap('Triangle',1);tap('Down');tap('Cross',1);assert read(0x8009e58c,1)==3;shot('debug_final')
print('Four headings captured',flush=True)
results=[]
for label,index in [('campaign_heat_final',0),('campaign_frida_final',18)]:
 boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(2)
 assert read(0x8005e6a4,2)==1
 pick(0,index);tap('Cross');tap('Cross',.1)
 end=time.monotonic()+45;captured=False
 while time.monotonic()<end:
  r=sample()
  if r['state']==15 and r['phase']==0 and 4<=read(0x8008a2dd,1)<=9 and not captured:
   shot(label+'_loading');captured=True
  if r['state']==15 and r['phase']==1 and r['clock']>700:break
  time.sleep(.15)
 else:raise RuntimeError((label,'campaign timeout',r))
 assert r['game_type']==1
 shot(label+'_gameplay');results.append(dict(label=label,packed=raw(0x8008a318,2).hex(),sample=r,loading_captured=captured))
 print(results[-1],flush=True)
 (HERE/'menus_campaign_results.json').write_text(json.dumps(results,indent=2)+'\n')
 (HERE/'menus_campaign_tools.json').write_text(json.dumps(log,indent=2)+'\n')
boot();options();call('set_speed',speed=1)
print('Candidate left on Options',flush=True)
