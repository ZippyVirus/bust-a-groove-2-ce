from runtime import *
from pathlib import Path
from collections import deque
import hashlib,struct
out=Path(__file__).resolve().parent
sys.path.insert(0,'tools')
import select_icons as icons

def raw(a,n):return bytes.fromhex(call('read_memory',address=hex(a),size=n)['data'])
def portrait_hash():
 p=call('read_vram_region',x=512,y=0,width=76,height=240,format='raw')['output_path']
 return hashlib.sha256(Path(p).read_bytes()).hexdigest()

def route(start,goal,graph):
 q=deque([(start,[])])
 seen={start}
 while q:
  cur,steps=q.popleft()
  if cur==goal:return steps
  for button,n in zip(('Up','Down','Left','Right'),graph[cur]):
   if n and n-1 not in seen:
    seen.add(n-1);q.append((n-1,steps+[(button,n-1)]))
 raise AssertionError(('Unreachable',goal))

assert read(0x8005e7b4)==13
buf=raw(icons.GROUP+12,icons.COUNT*28)
graph=[list(buf[n*28+20:n*28+24]) for n in range(icons.COUNT)]
for n in range(icons.COUNT):
 uv=tuple(buf[n*28+12:n*28+16]);s=icons.SPRITES[n]-1
 assert uv==(s//7*44,s%7*28,44,28),(n,uv)
 assert struct.unpack_from('<H',buf,n*28+16)[0]==15
 if n < icons.ACTIVE:
  assert route(0,n,graph) is not None
  assert all(v <= icons.ACTIVE for v in graph[n])
 else:
  assert not (read(0x80096ccc) >> n) & 1
heat=portrait_hash()
report={'mask':hex(read(0x80096ccc)),'card':call('get_memory_card_info'),'heat_hash':heat,'targets':[]}
for target in range(18,24):
 for _ in range(30):
  cur=read(0x80096f16,1)
  if cur==target:break
  button,expected=route(cur,target,graph)[0]
  call('pause')
  call('press_button',button=button)
  for f in range(8):
   call('frame_step')
   if read(0x80096f16,1)!=cur:break
  call('release_button',button=button)
  call('frame_step')
  actual=read(0x80096f16,1)
  call('continue')
  time.sleep(.2)
  if actual not in (cur,expected):raise AssertionError((button,cur,expected,actual))
 else:raise AssertionError('Navigation timeout')
 time.sleep(.6)
 h=portrait_hash()
 assert (h==heat)==(target!=18),(target,h)
 call('take_screenshot',path=str(out/f'position_{target+1}.png'))
 report['targets'].append({'position':target+1,'object':target,'sprite':icons.SPRITES[target],'portrait_sha256':h})
 print('verified position',target+1,flush=True)
report['status']=call('get_status',detail='full')
(out/'runtime_validation.json').write_text(json.dumps(report,indent=2)+'\n')
