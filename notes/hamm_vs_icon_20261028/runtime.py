from pathlib import Path
exec(Path('notes/rivals_roster_20261028/loading.py').read_text().split('for obj,native')[0])
HERE=ROOT/'notes/hamm_vs_icon_20261028'
results=[]
def write_old(address,data):
 if 0x8005e2e0<=address<0x8008d2f8:address+=0x14a0
 return call('write_memory',address=hex(address),data=data.hex())
def capture_map(label,synthetic=False):
 end=time.monotonic()+35
 while time.monotonic()<end:
  if read(0x8005e7b4)==15 and read(0x8005e7b8)==0 and 4<=read(0x8008a2dd,1)<=10:
   call('pause');call('frame_step');shot(label+'_map')
   assert raw(0x8005624b,1)==bytes([200])
   print(label,'map captured',raw(0x8008a318,2).hex(),flush=True)
   if synthetic:
    route=0x800526ac+17*read(0x8005fb50,1)
    old_row=raw(route,17);old_visible=raw(0x8005fb78,17);old_count=raw(0x8005fb61,1)
    call('write_memory',address=hex(route),data=bytes(list(range(13))+[19,20,20,20]).hex())
    write_old(0x8005fb78,bytes([1])*17);write_old(0x8005fb61,b'\x08')
    call('frame_step');call('frame_step');shot('all_icons_and_connectors')
    write_old(0x8005fb78,bytes([2])*17)
    call('frame_step');call('frame_step');shot('hidden_question_marks')
    call('write_memory',address=hex(route),data=old_row.hex())
    write_old(0x8005fb78,old_visible);write_old(0x8005fb61,old_count)
   call('continue');return
  time.sleep(.08)
 raise RuntimeError(('loading capture timeout',label,sample()))
for player,pool_object,label,alternate in ((0,19,'heat_vs_hamm',False),(19,18,'hamm_alt_vs_frida',True),(18,19,'frida_vs_hamm',False),(20,2,'pinky_vs_comet',False)):
 boot();diagnostic_pool(1<<pool_object);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(player)
 tap('Circle' if alternate else 'Cross',.3);tap('Cross',.1)
 capture_map(label,label=='heat_vs_hamm');loaded(label)
# Required conditional VS and Debug loading checks reuse the established probes.
for index,label,conditional in ((19,'hamm_conditional_vs',True),):
 boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(index)
 call('breakpoint',action='add',type='execute',address='0x8002d8d8')
 tap('Cross',.8);tap('Cross',.3)
 end=time.monotonic()+20
 while call('get_status')['state']!='paused':
  if time.monotonic()>end:raise RuntimeError('conditional VS breakpoint timeout')
  time.sleep(.1)
 write_old(0x8005e6a4,b'\x02\x00');call('breakpoint',action='clear');call('continue')
 loaded(label,True)
boot();options()
for _ in range(4):tap('Down',.15)
tap('Cross',.8);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
for _ in range(10):
 if read(0x80096cbc)==3:break
 tap('Cross',.8)
else:raise RuntimeError('Debug stage picker timeout')
stage(13);tap('Cross',.3);loaded('debug_hamm_stage')
# Final view shows the fixed icon in an ordinary Heat versus Hamm loading screen.
boot();diagnostic_pool(1<<19);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0)
tap('Cross',.3);tap('Cross',.1);capture_map('final_hamm')
call('pause')
import hashlib
card_hash=hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
assert card_hash==(HERE/'card_before.sha256').read_text().strip()
(HERE/'runtime.json').write_text(json.dumps(dict(results=results,card_unchanged=True,card_sha256=card_hash,disc=call('get_disc_info'),status=call('get_status',detail='full'),tools=log),indent=2))
print('Cold-boot map captures, loading regressions and unchanged card verified; final candidate paused on Hamm map.',flush=True)
