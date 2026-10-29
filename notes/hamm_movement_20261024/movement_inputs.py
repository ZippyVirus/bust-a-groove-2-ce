"""Play genuine P1 commands up to a score target, then observe normal results.

No RAM, score, route or animation writes. Native breakpoints only synchronize
controller presses; stopping below Fever keeps this test on ordinary results.
"""
import sys,json,struct,time
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
OUT=Path('notes/hamm_movement_20261024')
BUTTONS={16:'Triangle',32:'Circle',64:'Cross',128:'Square',4096:'Up',8192:'Right',16384:'Down',32768:'Left',8:'R1',4:'L1',2:'R2',1:'L2'}
attacks='--attacks' in sys.argv
target=int(sys.argv[1]);name=sys.argv[2];rows=[]
with NativeMCP(timeout=60) as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
 def val(a,n=4):return int.from_bytes(raw(a,n),'little')
 def frames(n):
  for i in range(n):call('frame_step')
 def press(mask,n=2):
  buttons=[b for k,b in BUTTONS.items() if mask&k]
  for b in buttons:call('press_button',button=b,slot=0)
  frames(n)
  for b in buttons:call('release_button',button=b,slot=0)
  frames(2)
 def command():
  cid=val(0x8005FC1A,2);config=val(0x8005E6A6,1)
  table=val((0x8004EDCC if cid<50 else 0x8004F00C)+config*8)
  p=val(table+(cid if cid<50 else cid-50)*4);masks=[]
  for i in range(16):
   m=val(p+i*2,2)
   if not m:return cid,masks[::-1]
   masks.append(m)
  raise RuntimeError('unterminated command')
 call('set_speed',speed=2);call('breakpoint',action='clear')
 for b in BUTTONS.values():call('release_button',button=b,slot=0)
 call('breakpoint',action='add',type='execute',address='0x8009a38c')
 if call('get_status')['state']=='paused':call('continue')
 deadline=time.monotonic()+30;last=-1;attack_bar=-1
 while time.monotonic()<deadline:
  if call('get_status')['state']!='paused':time.sleep(.02);continue
  regs=call('read_registers')
  if int(regs['pc'],16)!=0x8009a38c:call('continue');continue
  beat=int(regs['v0'],16)&65535;call('step_into');frames(1)
  scores=struct.unpack('<2I',raw(0x8005fbe8,8));cid,masks=command()
  row=dict(beat=beat,clock=val(0x8008a354),scores=scores,cid=cid)
  row['actors']=[]
  for side in (0,1):
   actor=val(0x80060e30+side*8)
   row['actors'].append(dict(identity=raw(actor+4,3).hex(),anchor=struct.unpack('<3i',raw(actor+0x14b8,12)),spawn=struct.unpack('<3i',raw(actor+0x1524,12)),position=struct.unpack('<3i',raw(actor+0x810,12)),clip=val(actor+0x154c),frame=val(actor+0x1554)))
  rows.append(row)
  (OUT/(name+'_inputs.json')).write_text(json.dumps(rows,indent=2)+'\n')
  if beat%16==3:print(row,flush=True)
  if scores[0]>=target or beat>=val(0x8005fca2,2):break
  if beat%4==1:
   for m in masks[:-1]:press(m)
  if beat%4==0 and masks:
   if attacks and val(0x8005fb4a,1)==3 and val(0x8005fc33,1) and attack_bar!=beat//64:
    press(8,7);attack_bar=beat//64
   else:press(masks[-1],7)
  if beat==last:raise RuntimeError('beat did not advance')
  last=beat;call('continue');deadline=time.monotonic()+15
 call('breakpoint',action='clear');call('continue')
 (OUT/(name+'_inputs.json')).write_text(json.dumps(rows,indent=2)+'\n')
 print('Stopped input at',rows[-1],flush=True)
