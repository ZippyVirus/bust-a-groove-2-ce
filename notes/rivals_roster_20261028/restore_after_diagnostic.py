from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
rivals();setting(1,True);pool()
# Restore only the three reserved cleared flags touched by the failed codec.
backup=(ROOT/'notes/controller_remap_players_20261028/saved_file.bin').read_bytes()[0x235:0x238]
assert backup==bytes(3)
call('write_memory',address='0x80054901',data=backup.hex())
for target in range(24):
 if (poolmask()^0x7f7bf)>>target&1:
  choose(target);tap('Cross',.8)
assert poolmask()==0x7f7bf,hex(poolmask())
tap('Triangle',3);wait(0x8005e7b4,21);time.sleep(1)
setting(2,False);setting(1,True)
tap('Triangle',.8);tap('Triangle',.8);tap('Triangle',3)
(HERE/'reserved_restore.json').write_text(json.dumps(dict(restored_from='notes/controller_remap_players_20261028/saved_file.bin +0x235',address='80054901',bytes=backup.hex(),tools=log),indent=2))
print('Original pool and toggles restored on corrected candidate.',flush=True)
