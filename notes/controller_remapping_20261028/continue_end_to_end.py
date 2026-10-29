from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
assert raw(0x8005490B,2)==bytes.fromhex('a432')
end=time.monotonic()+30
while time.monotonic()<end:
 state=read(0x8005e7b4)
 if state==13:break
 if state in (10,11):tap('Start',.4)
 elif state==7:
  if read(0x80191c48):time.sleep(.2);continue
  row=read(0x80191c40)
  if row:tap('Up',.2)
  else:tap('Cross',.5)
 elif state==21:tap('Triangle',1)
 else:time.sleep(.2)
else:raise RuntimeError(('could not enter select',state))
time.sleep(1);choose(0);tap('Cross',.4);tap('Cross',.3)
end=time.monotonic()+35
while time.monotonic()<end:
 s=sample()
 if s['state']==15 and s['phase']==1 and s['clock']>750:break
 time.sleep(.2)
else:raise RuntimeError(('Options-return campaign load',s))
shot('mapped_campaign')
source=Path('notes/controller_remapping_20261028/live_input.py').read_text();source=source[source.index('results=[]'):]
source='\n'.join(line for line in source.splitlines() if "call('write_memory'" not in line)
exec(source)
(HERE/'end_to_end.json').write_text(json.dumps(dict(sample=s,tools=log),indent=2))
print('UI-configured remapping reached campaign; all four physical buttons mapped correctly',flush=True)
