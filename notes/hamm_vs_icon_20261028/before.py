from pathlib import Path
exec(Path('notes/rivals_roster_20261028/loading.py').read_text().split('for obj,native')[0])
HERE=ROOT/'notes/hamm_vs_icon_20261028'
boot();diagnostic_pool(1<<19);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0)
tap('Cross',.3);tap('Cross',.1)
end=time.monotonic()+35
while time.monotonic()<end:
 if read(0x8005e7b4)==15 and read(0x8005e7b8)==0 and read(0x8008a2dd,1)>=4:
  call('pause');call('frame_step');shot('before_hamm');print('captured question mark loading',raw(0x800526ac,17).hex(),flush=True);break
 time.sleep(.08)
else:raise RuntimeError('loading capture timeout')
(HERE/'before.json').write_text(json.dumps(dict(status=call('get_status'),tools=log),indent=2))
