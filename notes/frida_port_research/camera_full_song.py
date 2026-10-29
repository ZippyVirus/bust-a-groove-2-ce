import sys,json,time,struct
from pathlib import Path
sys.path.insert(0,'tools')
import frida_stage_ovl
from duckstation_http import NativeMCP
base=int(frida_stage_ovl.build()[3]['camera']['state'],16)
out=Path('notes/frida_port_research');samples=[];shots=set()
with NativeMCP() as c:
 def call(n,**a):
  r=c.call(n,a)
  if r.get('isError'):raise RuntimeError(r)
  return json.loads(r['content'][0]['text'])
 def read(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
 start=time.monotonic()
 while time.monotonic()-start<165:
  state=int.from_bytes(read(0x8005e7b4,4),'little')
  if state!=15:
   print('left match',state,flush=True);break
  raw=read(0x8005fb40,180)
  beat=struct.unpack_from('<h',raw,0x9a)[0]
  cam=read(base,0x198)
  s={'beat':beat,'type':raw[10],'scores':struct.unpack_from('<2i',raw,0xa8),'mode':struct.unpack_from('<I',cam,0x158)[0],'position':struct.unpack_from('<3i',cam,0x168),'target':struct.unpack_from('<3i',cam,0xe8),'path':hex(struct.unpack_from('<I',cam,0xe0)[0]),'path_tick':struct.unpack_from('<I',cam,0xa8)[0]}
  samples.append(s)
  for mark in (8,60,68,84,110,164,180,196,240,260):
   if beat>=mark and mark not in shots:
    call('take_screenshot',path=str((out/f'camera_beat_{mark}.png').resolve()));shots.add(mark);print(s,flush=True)
  (out/'camera_full_song.json').write_text(json.dumps(samples,indent=1))
  time.sleep(.4)
 (out/'camera_runtime_status.json').write_text(json.dumps({'status':call('get_status',detail='full'),'card':call('get_memory_card_info',slot=0),'receipt':json.load(open('BAG2_build/candidate/BUILD.json')),'final_state':state,'last_sample':samples[-1] if samples else None},indent=2))
 print('recorded',len(samples),'samples',flush=True)
