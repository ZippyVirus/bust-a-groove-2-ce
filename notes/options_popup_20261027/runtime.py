"""Cold boot and pad-only popup checks over native DuckStation MCP."""
from pathlib import Path
__file__=str(Path('notes/port_regressions_20261024/runtime.py').resolve())
exec(open(__file__).read().split('command=sys.argv[1]')[0])
HERE=ROOT/'notes/options_popup_20261027'
client=NativeMCP();client.__enter__()
def call(tool,**args):
 if tool=='read_memory':
  address=int(args['address'],16)
  if 0x8005e2e0<=address<0x8008d2f8:args['address']=hex(address+0x14a0)
 r=client.call(tool,args)
 if r.get('isError'):raise RuntimeError(r)
 value=json.loads(r['content'][0]['text']);log.append(dict(tool=tool,args=args,result=value));return value
def tap(button,wait=.35,slot=0):
 call('press_button',button=button,slot=slot,duration_frames=3)
 time.sleep(.07);call('release_button',button=button,slot=slot);time.sleep(wait)
def frame():call('frame_step')
def growth(label):
 call('pause');call('press_button',button='Cross',slot=0)
 rows=[]
 for i in range(18):
  frame()
  if i==2:call('release_button',button='Cross',slot=0)
  b=raw(0x80191ab8,0x48)
  row=dict(frame=i,native=b[1],row=b[0x1d],
   x=int.from_bytes(b[4:8],'little'),y=int.from_bytes(b[8:12],'little'),
   w=int.from_bytes(b[12:16],'little'),h=int.from_bytes(b[16:20],'little'),
   ce=read(0x8009e58d,1))
  rows.append(row)
  if i in (3,5,8,13):shot(label+f'_{i:02}')
 call('continue')
 assert any(0<r['w']<42 for r in rows),rows
 assert (rows[-1]['w'],rows[-1]['h'])==(42,10),rows
 print(label,[(r['w'],r['h']) for r in rows],flush=True)
 return rows
boot();options();call('set_speed',speed=1)
tap('Down');tap('Down')
results={'vibration':growth('vibration')}
tap('Cross');tap('Down');tap('Cross',.8);tap('Cross',.8)
assert read(0x8009e58c,1)==2
shot('soundtrack_top')
for name in ('comet','shorty','kitty','kelly'):
 results[name]=growth(name)
 tap('Triangle');assert read(0x8009e58d,1)==0
 tap('Down')
tap('Triangle',.8);tap('Down');tap('Cross',.8)
assert read(0x8009e58c,1)==5
results['random_select']=growth('random_select')
tap('Triangle')
results['random_select_reopen']=growth('random_select_reopen')
tap('Triangle');tap('Triangle',.8);tap('Triangle',.8)
assert read(0x8009e58c,1)==0
(HERE/'growth.json').write_text(json.dumps(results,indent=2)+'\n')
(HERE/'runtime_tools.json').write_text(json.dumps(log,indent=2)+'\n')
shot('native_options_after');client.close()

