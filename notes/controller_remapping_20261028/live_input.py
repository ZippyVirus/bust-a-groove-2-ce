from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
print(sample(),flush=True)
call('write_memory',address='0x8005490B',data='a432')
results=[]
for button,expected in [('L1',0x1000),('L2',0x40),('R1',8),('R2',2)]:
 call('press_button',button=button,slot=0);time.sleep(.15)
 n=read(0x800606f8);entry=raw(0x8005fdb8+n*8,6);source=raw(0x80060700,6)
 call('release_button',button=button,slot=0);time.sleep(.15)
 held=int.from_bytes(entry[:2],'little');assert held&expected,(button,source.hex(),entry.hex(),n)
 results.append(dict(button=button,expected=expected,source=source.hex(),history=entry.hex(),index=n))
print('live input passed',results,flush=True)
call('write_memory',address='0x8005490B',data='0000')
(HERE/'live_input.json').write_text(json.dumps(dict(inputs=results,tools=log),indent=2))
