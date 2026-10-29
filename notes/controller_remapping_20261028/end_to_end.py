from pathlib import Path
exec(Path('notes/controller_remapping_20261028/validate.py').read_text())
tap('Triangle',2);wait(0x8005e7b4,7)
print('menu-set cfg before campaign',raw(0x8005490B,2).hex(),flush=True)
tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0);tap('Cross',.3);tap('Cross',.2)
end=time.monotonic()+35
while time.monotonic()<end:
 s=sample()
 if s['state']==15 and s['phase']==1 and s['clock']>750:break
 time.sleep(.2)
else:raise RuntimeError(('Options-return campaign load',s))
shot('mapped_campaign')
source=Path('notes/controller_remapping_20261028/live_input.py').read_text()
source=source[source.index('results=[]'):]
source='\n'.join(line for line in source.splitlines() if "call('write_memory'" not in line)
exec(source)
assert raw(0x8005490B,2)==bytes.fromhex('a432')
(HERE/'end_to_end.json').write_text(json.dumps(dict(sample=s,tools=log),indent=2))
print('UI-selected remappings reached campaign and all four physical buttons mapped correctly',flush=True)
