from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
HERE=ROOT/'notes/controller_remap_players_20261028/japanese_arrows'
import hashlib
remap();assert state()['player']==0;shot('p1')
tap('Right',.3);assert state()['player']==1;shot('p2')
tap('Left',.3);assert state()['player']==0
row(1);tap('Cross',1);shot('dropdown')
tap('Triangle',.3);row(0)
tap('Triangle',1);assert read(0x8009e58c,1)==1;shot('return_tweaks')
tap('Cross',1);assert read(0x8009e58c,1)==6;shot('final_menu')
digest=hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
assert digest==(HERE/'card_before.sha256').read_text().strip()
(HERE/'runtime.json').write_text(json.dumps(dict(state=state(),card_sha256=digest,status=call('get_status',detail='full'),tools=log),indent=2))
print('P1/P2 yellow selector arrows, dropdown and return navigation checked; card unchanged.',flush=True)
