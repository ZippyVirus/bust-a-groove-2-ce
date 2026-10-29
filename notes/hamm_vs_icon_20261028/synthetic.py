from pathlib import Path
exec(Path('notes/hamm_vs_icon_20261028/runtime.py').read_text().split('for player,pool_object')[0])
boot();diagnostic_pool(1<<19);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0)
tap('Cross',.3);tap('Cross',.1)
end=time.monotonic()+35
while time.monotonic()<end:
 if read(0x8005e7b4)==15 and read(0x8005e7b8)==0 and 4<=read(0x8008a2dd,1)<=10:
  call('pause');break
 time.sleep(.08)
else:raise RuntimeError('loading timeout')
route=0x800526ac+17*read(0x8005fb50,1)
call('write_memory',address=hex(route),data=bytes(list(range(13))+[19,20,20,20]).hex())
write_old(0x8005fb78,bytes([1])*17);write_old(0x8005fb61,b'\x08')
def hold_frame():
 write_old(0x8008a2dd,b'\x0c');write_old(0x8008a2fc,b'\x02');write_old(0x8008a2ec,bytes(4))
 call('frame_step');assert read(0x8005e7b8)==0
for _ in range(3):hold_frame()
shot('all_icons_and_connectors')
write_old(0x8005fb78,bytes([2])*17)
for _ in range(3):hold_frame()
shot('hidden_question_marks')
(HERE/'synthetic_render.json').write_text(json.dumps(dict(loader_held_at_12=True,voice_gate_held_at_2=True,status=call('get_status'),tools=log),indent=2))
print('Diagnostic loader hold completed; synthetic capture updated.',flush=True)
