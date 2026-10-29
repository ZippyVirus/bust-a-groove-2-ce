from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
assert read(0x8005e7b4)==7
print('config before campaign',raw(0x8005490B,2).hex(),flush=True)
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0);tap('Cross',.3);tap('Cross',.2)
end=time.monotonic()+45
while time.monotonic()<end:
 s=sample()
 if s['state']==15 and s['phase']==1 and s['clock']>750:break
 time.sleep(.2)
else:raise RuntimeError(('campaign did not load',s))
shot('ordinary_campaign')
results=[]
for button,expected in [('L1',0x1000),('L2',0x40),('R1',8),('R2',2)]:
 call('press_button',button=button,slot=0);time.sleep(.15)
 n=read(0x800606f8);entry=raw(0x8005fdb8+n*8,6);source=raw(0x80060700,6)
 call('release_button',button=button,slot=0);time.sleep(.15)
 held=int.from_bytes(entry[:2],'little');assert held&expected,(button,source.hex(),entry.hex(),n)
 results.append(dict(button=button,expected=expected,source=source.hex(),history=entry.hex(),index=n))
print('live input mappings passed',results,flush=True)
(HERE/'gameplay.json').write_text(json.dumps(dict(sample=s,inputs=results,tools=log),indent=2))
