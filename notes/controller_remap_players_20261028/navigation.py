from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
assert read(0x8009e58c,1)==6
tap('Triangle',1);assert read(0x8009e58c,1)==1
shot('return_tweaks')
tap('Cross',1);assert read(0x8009e58c,1)==6
assert state()['draft']=='00000000'
shot('reenter_menu')
(HERE/'navigation.json').write_text(json.dumps(dict(state=state(),tools=log),indent=2))
print('Exit to Tweaks and reopen passed; candidate left on P1.',flush=True)
