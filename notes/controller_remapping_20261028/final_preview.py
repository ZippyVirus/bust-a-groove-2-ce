from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text())
tap('Triangle',.2)
call('pause');call('press_button',button='Cross',slot=0)
rows=[]
for i in range(22):
 call('frame_step')
 if i==2:call('release_button',button='Cross',slot=0)
 rows.append(dict(frame=i,w=read(0x80191ac4),h=read(0x80191ac8)))
 if i in (3,7,13):shot('opening_'+str(i))
assert any(0<r['w']<240 for r in rows),rows
assert (rows[-1]['w'],rows[-1]['h'])==(240,110),rows[-1]
shot('final_dropdown');call('continue');call('set_speed',speed=1)
assert raw(0x8005490B,2)==bytes(2)
assert raw(0x8004EF88,68)==(ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800+0x800526AC-0x80010000:0x800+0x800526AC-0x80010000+68]
(HERE/'growth.json').write_text(json.dumps(rows,indent=2));(HERE/'final_tools.json').write_text(json.dumps(log,indent=2))
print('Native dropdown growth:',[(r['w'],r['h']) for r in rows]);print('Candidate left on remapping; default settings; route backup verified',flush=True)
