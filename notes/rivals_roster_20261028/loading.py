from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
results=[]
def diagnostic_pool(mask,repeat=False):
 # Temporary settings in RAM only. Each next cold boot reloads the real card.
 rawmask=mask^0x7bf;rawmask=(rawmask&~64)|((mask>>12)&64)
 tweak=(raw(0x80054913,1)[0]&15)|16|(32 if repeat else 0)|((rawmask>>10)&192)
 flag=(raw(0x8005495d,1)[0]&192)|3|((mask>>17)&12)|((mask>>18)&16)|((mask>>1)&32)
 call('write_memory',address='0x80054911',data=bytes([rawmask&255,(rawmask>>8)&255,tweak]).hex())
 call('write_memory',address='0x8005495d',data=bytes([flag]).hex())

def loaded(label,conditional=False):
 rows=[];end=time.monotonic()+50
 while time.monotonic()<end:
  s=sample();rows.append(s)
  if s['state'] in (15,19) and s['phase']==1 and (s['clock']>750 or conditional):
   s['ids']=list(struct.unpack('<2I',raw(0x8005fb90,8)));s['packed']=raw(0x8008a318,2).hex()
   shot(label);(HERE/(label+'.json')).write_text(json.dumps(dict(sample=s,rows=rows),indent=2))
   print(label,s,flush=True);results.append(dict(label=label,**s));return s
  time.sleep(.2)
 raise RuntimeError((label,rows[-1]))

for obj,native in ((19,20),(20,21),(22,20)):
 boot();diagnostic_pool(1<<obj);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0)
 routes=list(raw(0x800526ac+read(0x8005fb50,1)*17,17))
 assert {v for i,v in enumerate(routes) if i not in (7,12,15,16)}=={native},routes
 tap('Cross',.8);tap('Cross',.3)
 s=loaded('pool_cpu_'+str(obj))
 expected_id=21 if obj==20 else 0
 expected_packed=21 if obj==20 else 0x80
 assert s['ids']==[0,expected_id],s
 assert bytes.fromhex(s['packed'])[1]==expected_packed,s

for repeat in (False,True):
 boot();diagnostic_pool((1<<5)|(1<<12),repeat);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
 routes=list(raw(0x800526ac+read(0x8005fb50,1)*17,17))
 for path in (0x000ff,0x01c1f,0x01f07,0x1e307):
  opponents={v for i,v in enumerate(routes) if path>>i&1 and i not in (7,12,15,16)}
  assert len(opponents)==(2 if repeat else 1),(repeat,routes,opponents)
 results.append(dict(label='repeat_'+str(repeat),routes=routes))
 print('repeat',repeat,routes,flush=True)

for index,label,conditional in ((18,'frida_campaign',False),(19,'hamm_conditional_vs',True)):
 boot();call('write_memory',address='0x80054913',data=bytes([raw(0x80054913,1)[0]&~16]).hex())
 tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(index)
 if conditional:call('breakpoint',action='add',type='execute',address='0x8002d8d8')
 tap('Cross',.8);tap('Cross',.3)
 if conditional:
  end=time.monotonic()+20
  while call('get_status')['state']!='paused':
   if time.monotonic()>end:raise RuntimeError('conditional VS breakpoint timeout')
   time.sleep(.1)
  call('write_memory',address=hex(0x8005e6a4+0x14a0),data='0200')
  call('breakpoint',action='clear');call('continue')
 loaded(label,conditional)
boot();options()
for _ in range(4):tap('Down',.15)
tap('Cross',.8);assert read(0x8009e58c,1)==3
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
for _ in range(10):
 if read(0x80096cbc)==3:break
 tap('Cross',.8)
else:raise RuntimeError('Debug picker did not reach stage selection')
stage(0);tap('Cross',.3);loaded('debug_stage_select')
rivals();shot('final_rivals')
card=call('get_memory_card_info',slot=0)
filename=next(x['filename'] for x in card['files'] if '01159' in x['filename'])
file=call('read_memory_card_file',slot=0,filename=filename)
data=Path(file['output_path']).read_bytes();(HERE/'saved_file.bin').write_bytes(data)
records=[]
for at in (0x200,0x300):
 block=data[at:at+0x100];checksum=0
 for word in struct.unpack('<64I',block):checksum^=word
 assert checksum==0
 assert block[0x35:0x38]==bytes(3)
 initial=(HERE/'initial_save_ram.bin').read_bytes()
 assert block[0x45:0x48]==initial[0x45:0x48],(block[0x45:0x48].hex(),initial[0x45:0x48].hex())
 assert block[0x91]==initial[0x91],(block[0x91],initial[0x91])
 assert block[0x3f:0x41]==initial[0x3f:0x41] and block[0x92:0x94]==initial[0x92:0x94]
 records.append(dict(offset=at,version=block[0x91],pool_bytes=block[0x45:0x48].hex(),checksum_valid=True))
(HERE/'loading_results.json').write_text(json.dumps(dict(results=results,records=records,status=call('get_status',detail='full'),tools=log),indent=2))
print('Candidate left on Rivals. Campaign, clone setting, conditional VS, Debug and card checks passed.',flush=True)
