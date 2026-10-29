from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
boot();options()
for _ in range(4):tap('Down',.15)
tap('Cross',.8);assert read(0x8009e58c,1)==3;tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
rows=[]
for i in range(10):
 phase=read(0x80096cbc);rows.append(dict(phase=phase,p1=read(0x80096f16,1),p2=read(0x80096f36,1)))
 if phase==3:break
 tap('Cross',.8)
else:raise RuntimeError(('Debug selection did not reach stage picker',rows))
stage(0);tap('Cross',.2)
end=time.monotonic()+40
while time.monotonic()<end:
 s=sample()
 if s['state']==15 and s['phase']==1 and s['clock']>750:break
 time.sleep(.2)
else:raise RuntimeError(('Debug load',s,rows))
shot('debug_stage_select')
(HERE/'debug_stage_select.json').write_text(json.dumps(dict(selection=rows,sample=s,tools=log),indent=2))
print('Debug Stage Select gameplay reached',s,flush=True)
