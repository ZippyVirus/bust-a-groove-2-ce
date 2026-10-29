from pathlib import Path
exec(Path('notes/hamm_vs_icon_20261028/before.py').read_text().split('boot();diagnostic_pool')[0])
boot();diagnostic_pool(1<<19);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1);choose(0)
tap('Cross',.3);tap('Cross',.1)
end=time.monotonic()+40
while time.monotonic()<end:
 if read(0x8005e7b4)==15 and read(0x8005e7b8)==0 and read(0x8008a2dd,1)>=4:
  call('pause');call('frame_step');shot('after_hamm');print('origin',raw(0x8005624a,4).hex(),flush=True);break
 time.sleep(.08)
else:raise RuntimeError('loading capture timeout')
(HERE/'after_capture.json').write_text(json.dumps(dict(tools=log,status=call('get_status')),indent=2))
