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


boot();options();shot('options_native_final')
for i in range(3):tap('Down',.3)
tap('Cross',1);assert read(0x8009e58c,1)==1;shot('tweaks_final')
tap('Cross',1);assert read(0x8009e58c,1)==2;shot('soundtrack_final')
tap('Triangle',1);tap('Down');tap('Cross',1);assert read(0x8009e58c,1)==5;shot('rivals_final')
tap('Triangle',1);tap('Triangle',1);tap('Down');tap('Cross',1);assert read(0x8009e58c,1)==3;shot('debug_final')
print('Four headings captured',flush=True)
call('set_speed',speed=1)
print('Final outline candidate left on Debug menu',flush=True)
(HERE/'outline_menu_tools.json').write_text(json.dumps(log,indent=2)+'\n')
