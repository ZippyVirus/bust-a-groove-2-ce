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



assert read(0x8009e58c,1)==3
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(2)
pick(0,0);tap('Cross');tap('Cross')
assert read(0x80096f1a,1)==3
pick(1,0);tap('Triangle')
assert read(0x80096f1a,1)==1
pick(0,2);assert read(0x80096f16,1)==2
shot('latest_p2_back_to_p1')
tap('Cross');tap('Cross');pick(1,0);tap('Cross');tap('Cross')
wait(0x80096cbc,3);tap('Triangle');wait(0x80096cbc,1);time.sleep(.5)
assert read(0x80096f1a,1)==1
pick(0,5);assert read(0x80096f16,1)==5
shot('latest_stage_back_to_p1')
call('set_speed',speed=1)
status=call('get_status',detail='full');card=call('get_memory_card_info',slot=0);cheats=call('get_cheat_status')
(HERE/'latest_backtracking_results.json').write_text(json.dumps(dict(status=status,card=card,cheats=cheats,p1=read(0x80096f16,1),p2=read(0x80096f36,1)),indent=2)+'\n')
(HERE/'latest_backtracking_tools.json').write_text(json.dumps(log,indent=2)+'\n')
print('Both Triangle paths restored P1 movement; latest candidate left on Debug character select',flush=True)
