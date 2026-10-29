from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
HERE=ROOT/'notes/controller_remap_players_20261028/auto_exit'
HERE.mkdir(exist_ok=True)
def choose_value(target):
 tap('Cross',.8)
 for _ in range(12):
  if read(symbols['choice'])==target:break
  tap('Down',.15)
 else:raise RuntimeError(('choice',target))
 tap('Cross',.3)
def leave():
 tap('Triangle',1)
 end=time.monotonic()+20
 while read(0x8009e58c,1)!=1:
  if time.monotonic()>end:raise RuntimeError(('exit failed',state()))
  time.sleep(.2)
 return state()
def saved_file(label):
 result=call('read_memory_card_file',slot=0,filename='BASLUS-01159')
 data=Path(result['output_path']).read_bytes();(HERE/(label+'.bin')).write_bytes(data)
 return data
remap();before=state();original=bytes.fromhex(before['draft']);base_file=saved_file('before')
shot('menu_no_apply')
tap('Up',.3);assert read(0x80191AD5,1)==5
shot('reset_last_row');tap('Down',.3);assert read(0x80191AD5,1)==0
row(1);choose_value(2);row(0);tap('Right',.3);row(1);choose_value(4)
staged=state();shot('changed_p2')
assert staged['active_p1']==before['active_p1'] and staged['active_p2']==before['active_p2']
left=leave();assert left['active_p1']=='0200' and left['active_p2']=='0400',left
saved=saved_file('saved_on_exit')
for at in (0x200,0x300):
 block=saved[at:at+0x100];checksum=0
 for word in struct.unpack('<64I',block):checksum^=word
 assert checksum==0 and block[0x3F:0x41]==b'\x02\x00' and block[0x91:0x94]==b'\x02\x04\x00'
remap();reloaded=state();shot('reloaded_p1')
assert reloaded['draft']=='02000400',reloaded
tap('Right',.3);shot('reloaded_p2')
# Restore exactly the original per-player profiles through the same UI.
for player_index in range(2):
 row(0)
 if read(symbols['player'])!=player_index:tap('Right',.3)
 row(5);tap('Cross',.3)
 word=int.from_bytes(original[player_index*2:player_index*2+2],'little')
 for button in range(4):
  target=(word>>(button*4))&15
  if target:row(button+1);choose_value(target)
restored=leave();assert restored['active_p1']==original[:2].hex() and restored['active_p2']==original[2:].hex()
restored_file=saved_file('restored')
ignored={0x3F,0x40,0x91,0x92,0x93}
for at in (0x200,0x300):
 assert all(base_file[at+i]==restored_file[at+i] for i in range(0x94) if i not in ignored),'unrelated save field changed'
tap('Cross',1);assert read(0x8009e58c,1)==6
shot('final_menu')
unchanged_before=saved_file('before_unchanged_exit')
leave();unchanged_after=saved_file('after_unchanged_exit');assert unchanged_after==unchanged_before
tap('Cross',1)
(HERE/'runtime.json').write_text(json.dumps(dict(before=before,staged=staged,left=left,reloaded=reloaded,restored=restored,status=call('get_status',detail='full'),tools=log),indent=2))
print('Exit automatically saved independent P1/P2 profiles; cold boot restored them; original profiles restored via UI.',flush=True)
