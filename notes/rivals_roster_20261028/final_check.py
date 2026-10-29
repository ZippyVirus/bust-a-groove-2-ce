from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
# Repeat Rivals is new and defaults OFF. Save the restored setting via the
# existing pool autosave, then verify the actual card on another cold boot.
rivals();setting(1,True);setting(2,False);pool()
for target in range(24):
 if (poolmask()^0x7f7bf)>>target&1:choose(target);tap('Cross',.8)
choose(19);tap('Cross',.8);tap('Cross',.8)
assert poolmask()==0x7f7bf
tap('Triangle',3);wait(0x8005e7b4,21);time.sleep(1)
assert raw(0x80054913,1)[0]&48==16
rivals();assert raw(0x80054913,1)[0]&48==16
assert poolmask()==0x7f7bf
shot('final_rivals')
card=call('get_memory_card_info',slot=0)
filename=next(x['filename'] for x in card['files'] if '01159' in x['filename'])
file=call('read_memory_card_file',slot=0,filename=filename)
data=Path(file['output_path']).read_bytes();(HERE/'final_saved_file.bin').write_bytes(data)
initial=(HERE/'initial_save_ram.bin').read_bytes()
records=[]
for at in (0x200,0x300):
 block=data[at:at+0x100];checksum=0
 for word in struct.unpack('<64I',block):checksum^=word
 assert checksum==0
 assert block[0x17:0x3f]==initial[0x17:0x3f]
 assert block[0x3f:0x41]==initial[0x3f:0x41] and block[0x92:0x94]==initial[0x92:0x94]
 assert block[0x45:0x47]==initial[0x45:0x47]
 assert block[0x47]==initial[0x47]&~32
 assert block[0x91]==initial[0x91]
 records.append(dict(offset=at,tweak=block[0x47],version=block[0x91],checksum_valid=True))
(HERE/'final_check.json').write_text(json.dumps(dict(pool=hex(poolmask()),repeat_rivals=False,records=records,status=call('get_status',detail='full'),tools=log),indent=2))
print('Original pool and controls preserved; Repeat Rivals OFF persisted on both valid card records. Candidate left on Rivals.',flush=True)
