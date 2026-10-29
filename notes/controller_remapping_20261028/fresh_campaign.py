from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
boot();print('fresh cfg',raw(0x8005490B,2).hex(),flush=True);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0);tap('Cross',.3);tap('Cross',.2)
end=time.monotonic()+30
while time.monotonic()<end:
 s=sample()
 if s['state']==15 and s['phase']==1:print('LOADED',s,flush=True);break
 time.sleep(.3)
else:print('STALLED',s,flush=True)
(HERE/'fresh_campaign.json').write_text(json.dumps(log,indent=2))
