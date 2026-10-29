from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
HERE=ROOT/'notes/rivals_roster_20261028/no_exit_save'
import hashlib
card_path=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
def card_hash():return hashlib.sha256(card_path.read_bytes()).hexdigest()
expected=(HERE/'card_before.sha256').read_text().strip()
assert card_hash()==expected
rivals();pool();original=poolmask();choose(19);tap('Cross',.7)
changed=poolmask();assert changed==original^(1<<19)
for address in ('0x800239cc','0x80023e3c'):
 call('breakpoint',action='add',type='execute',address=address)
tap('Triangle',2)
assert call('get_status')['state']!='paused','Pool exit hit a card save breakpoint'
wait(0x8005e7b4,21);time.sleep(1)
assert poolmask()==changed and card_hash()==expected
shot('returned_without_save');pool();assert poolmask()==changed
choose(19);tap('Cross',.7);assert poolmask()==original
tap('Triangle',2)
assert call('get_status')['state']!='paused'
wait(0x8005e7b4,21);assert card_hash()==expected
call('breakpoint',action='clear')
rivals();assert poolmask()==original and card_hash()==expected
shot('final_rivals')
(HERE/'runtime.json').write_text(json.dumps(dict(original_pool=hex(original),changed_pool=hex(changed),card_sha256=expected,no_save_breakpoints_hit=True,restored_original_pool=True,status=call('get_status',detail='full'),tools=log),indent=2))
print('Pool edits retained on reentry; no save calls; card unchanged; cold boot restored original pool.',flush=True)
