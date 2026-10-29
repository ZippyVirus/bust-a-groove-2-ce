from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
import hashlib
HERE=ROOT/'notes/controller_remap_players_20261028/no_unsaved'
HERE.mkdir(exist_ok=True)
card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
before_hash=hashlib.sha256(card.read_bytes()).hexdigest()
remap();before=state()
row(1);tap('Cross',1);tap('Down',.2);tap('Cross',.3)
staged=state();assert staged['draft']!=before['draft']
assert staged['active_p1']==before['active_p1']
row(5);shot('changed_mapping_reset_row')
tap('Triangle',1);tap('Cross',1)
assert state()['draft']==before['draft']
shot('final_menu')
assert hashlib.sha256(card.read_bytes()).hexdigest()==before_hash
(HERE/'runtime.json').write_text(json.dumps(dict(before=before,staged=staged,final=state(),card_sha256=before_hash,tools=log),indent=2))
print('Changed draft displayed without UNSAVED; exit discarded it; card unchanged.',flush=True)
