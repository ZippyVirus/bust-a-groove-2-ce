from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
HERE=ROOT/'notes/rivals_roster_20261028'
def choose(index,side=0):
 from collections import deque
 grid=[[0,2,5,1],[3,10,9,8],[7,4,11,6],[12,13,16,14],[15,17,18,19],[20,21,22,23]]
 positions={v:(rr,cc) for rr,row_ in enumerate(grid) for cc,v in enumerate(row_)}
 unlocked=read(0x80096ccc)
 for attempt in range(24):
  current=read(0x80096f16+side*32,1)
  if current==index:
   time.sleep(.6);return
  queue=deque([(current,[])]);seen={current};path=None
  while queue:
   v,route=queue.popleft()
   if v==index:path=route;break
   rr,cc=positions[v]
   for key,dr,dc in (('Up',-1,0),('Down',1,0),('Left',0,-1),('Right',0,1)):
    nr,nc=rr+dr,cc+dc
    while 0<=nr<6 and 0<=nc<4:
     target=grid[nr][nc]
     if unlocked>>target&1:
      if target not in seen:seen.add(target);queue.append((target,route+[key]))
      break
     nr+=dr;nc+=dc
  if not path:raise RuntimeError(('No grid path',current,index,hex(unlocked)))
  tap(path[0],.3,side)
 raise RuntimeError(('cursor failed',current,index))

def rivals():
 boot();options();call('set_speed',speed=1)
 for _ in range(3):tap('Down',.15)
 tap('Cross',.8);tap('Down',.15);tap('Cross',.8)
 assert read(0x8009e58c,1)==5

def setting(n,on):
 row(n);tap('Cross',.8)
 current=bool(raw(0x80054913,1)[0] & (16 if n==1 else 32))
 if current!=on:tap('Down',.2)
 tap('Cross',.8)
 assert bool(raw(0x80054913,1)[0] & (16 if n==1 else 32))==on

def pool():
 row(3);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
 assert read(0x8002ed48,1)==4

def poolmask():
 save=raw(0x800548cc,148);v=save[0x91]
 rawmask=save[0x45]|save[0x46]<<8|(save[0x47]&192)<<10
 m=(rawmask&~64)|((rawmask&64)<<12)
 if v&3==3:m|=(v&32)<<1|(v&12)<<17|(v&16)<<18
 else:m&=~(1<<11)
 return m^0x7bf

boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
normal=read(0x80096ccc);shot('normal_roster');print('normal',hex(normal),flush=True)
rivals();initial=raw(0x800548cc,148);(HERE/'initial_save_ram.bin').write_bytes(initial);shot('rivals_initial')
setting(1,False);shot('random_off');row(2);tap('Cross',1);shot('repeat_popup');tap('Triangle',.5)
setting(1,True);setting(2,True);shot('random_repeat_on');pool()
mask=read(0x80096ccc);assert mask==normal,(hex(mask),hex(normal))
original=poolmask();print('pool',hex(mask),'selected',hex(original),flush=True)
for target in (19,20,22):
 choose(target);shot('pool_'+str(target));tap('Cross',.4)
 assert bool(poolmask()&1<<target)!=bool(original&1<<target)
toggled=poolmask();tap('Triangle',3);wait(0x8005e7b4,21);time.sleep(1)
assert read(0x8009e58c,1)==5 and read(0x80191ad5,1)==3
shot('returned_to_pool_row');tap('Triangle',.5);tap('Triangle',.5)
# Ordinary options exit writes toggles just as sound options do.
tap('Triangle',3)
rivals();assert raw(0x80054913,1)[0]&48==48
pool();assert poolmask()==toggled,(hex(poolmask()),hex(toggled))
for target in (19,20,22):choose(target);tap('Cross',.35)
assert poolmask()==original
tap('Triangle',3);wait(0x8005e7b4,21);time.sleep(1)
setting(1,bool(initial[0x47]&16));setting(2,bool(initial[0x47]&32))
tap('Triangle',.5);tap('Triangle',.5);tap('Triangle',3)
(HERE/'menu_runtime.json').write_text(json.dumps(dict(normal_mask=hex(normal),pool_mask=hex(mask),original_pool=hex(original),toggled_pool=hex(toggled),initial_tweak=initial[0x47],tools=log),indent=2))
print('Roster parity, port toggles, cold reload and settings restoration passed.',flush=True)
