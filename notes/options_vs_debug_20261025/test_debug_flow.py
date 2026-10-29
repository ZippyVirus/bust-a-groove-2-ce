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
pick(0,19);tap('Cross');tap('Cross');pick(1,0);tap('Cross');tap('Cross')
wait(0x80096cbc,3);shot('debug_stage_both')
tap('Triangle');wait(0x80096cbc,1);time.sleep(.5)
assert read(0x80096f1a,1)==1
shot('debug_stage_back_p1')
pick(0,18);tap('Cross');tap('Cross');pick(1,0);tap('Cross');tap('Cross')
wait(0x80096cbc,3);stage(14);shot('frida_heat_hamm_stage_pick');tap('Cross',.1)
end=time.monotonic()+40;captured=False
while time.monotonic()<end:
 r=sample()
 if r['state']==15 and r['phase']==0 and 4<=read(0x8008a2dd,1)<=10 and not captured:
  shot('frida_heat_hamm_loading');captured=True
 if r['state']==15 and r['phase']==1 and r['clock']>700:break
 time.sleep(.2)
else:raise RuntimeError('debug match did not start')
identities=raw(0x8008a318,2).hex();assert identities=='4000',identities
assert r['game_type']==1 and r['track']==27,r
shot('frida_heat_hamm_gameplay')
(HERE/'debug_flow_result.json').write_text(json.dumps(dict(sample=r,packed=identities,callback=hex(read(0x80052f10))),indent=2)+'\n')
(HERE/'debug_flow_tools.json').write_text(json.dumps(log,indent=2)+'\n')
print(r,identities)
