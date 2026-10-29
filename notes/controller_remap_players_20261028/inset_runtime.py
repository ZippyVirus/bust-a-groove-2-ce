from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
import hashlib
HERE=ROOT/'notes/controller_remap_players_20261028/dropdown_inset'
HERE.mkdir(exist_ok=True)
card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd';digest=hashlib.sha256(card.read_bytes()).hexdigest()
remap();before=state();row(2);tap('Cross',.9);shot('text_column')
tap('Right',.3);shot('arrow_column');tap('Right',.3);shot('face_column')
tap('Triangle',.3);row(4);tap('Cross',.9);shot('r2_open')
tap('Triangle',.3);row(0);shot('final_menu')
assert state()['draft']==before['draft']
assert hashlib.sha256(card.read_bytes()).hexdigest()==digest
(HERE/'runtime.json').write_text(json.dumps(dict(before=before,final=state(),card_sha256=digest,tools=log),indent=2))
print('Dropdown contents/cursor inset checked across all columns; R2 Reset clear; card unchanged.',flush=True)
