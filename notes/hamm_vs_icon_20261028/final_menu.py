from pathlib import Path
exec(Path('notes/rivals_roster_20261028/runtime.py').read_text().split('boot();tap')[0])
HERE=ROOT/'notes/hamm_vs_icon_20261028'
rivals();shot('final_menu')
card=call('get_memory_card_info',slot=0)
filename=next(x['filename'] for x in card['files'] if '01159' in x['filename'])
file=call('read_memory_card_file',slot=0,filename=filename)
block=Path(file['output_path']).read_bytes()[0x200:0x294]
ram=raw(0x800548cc,148)
for a,b in ((0x17,0x41),(0x45,0x48),(0x91,0x94)):assert ram[a:b]==block[a:b]
import hashlib
card_hash=hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
assert card_hash==(HERE/'card_before.sha256').read_text().strip()
(HERE/'final_status.json').write_text(json.dumps(dict(disc=call('get_disc_info'),status=call('get_status',detail='full'),card_unchanged=True,settings_reloaded_from_card=True,tools=log),indent=2))
print('Latest candidate on Rivals; original pool, controls, unlocks and card preserved.',flush=True)
