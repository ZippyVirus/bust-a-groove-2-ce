from pathlib import Path
exec(Path('notes/controller_remapping_20261028/runtime.py').read_text().split('boot();options();')[0])
HERE=ROOT/'notes/controller_remap_players_20261028'
sys.path.insert(0,str(HERE))
from transport import ReliableMCP
NativeMCP=ReliableMCP
symbols=json.loads((ROOT/'BAG2_build/generated/controller_remapping/symbols.json').read_text())['menu']
def remap():
 boot();options();call('set_speed',speed=1)
 for _ in range(3):tap('Down',.15)
 tap('Cross',1);assert read(0x8009e58c,1)==1
 shot('tweaks')
 for _ in range(2):tap('Down',.15)
 tap('Cross',1);assert read(0x8009e58c,1)==6
def state():
 return dict(player=read(symbols['player']),draft=raw(symbols['draft'],4).hex(),
     active_p1=raw(0x8005490B,2).hex(),active_p2=raw(0x8005495E,2).hex(),
     version=read(0x8005495D,1),status=read(symbols['status']),row=read(0x80191AD5,1))
def row(n):
 for _ in range(8):
  current=read(0x80191AD5,1)
  if current==n:return
  tap('Down',.15)
 raise RuntimeError(('row',n,state()))
def apply():
 row(6);tap('Cross',3)
 end=time.monotonic()+15
 while read(symbols['saving']) and time.monotonic()<end:time.sleep(.2)
 result=state();assert result['status']==1,result
 return result
remap();shot('remap_p1');before=state();print('initial',before,flush=True)
(HERE/'initial_state.json').write_text(json.dumps(before,indent=2))
row(1);tap('Cross',1);shot('dropdown');print('popup',state(),flush=True)
if sys.argv[-1]=='preview':
 (HERE/'preview_tools.json').write_text(json.dumps(log,indent=2));sys.exit()
tap('Down',.2);tap('Cross',.3) # UNUSED -> JAMMER for P1 L1.
row(0);tap('Right',.3);shot('remap_p2');row(1);tap('Cross',1)
for _ in range(3):tap('Down',.2) # UNUSED -> UP for P2 L1.
tap('Cross',.3);shot('p2_unsaved');staged=state()
assert staged['active_p1']==before['active_p1'] and staged['version']==before['version'],(before,staged)
saved=apply();shot('applied');print('saved',saved,flush=True)
remap();reloaded=state();print('cold reload',reloaded,flush=True)
assert reloaded['active_p1']==saved['active_p1'] and reloaded['active_p2']==saved['active_p2'],(saved,reloaded)
assert reloaded['version']==2
shot('reloaded_p1');tap('Right',.3);shot('reloaded_p2')
# Restore original defaults through the menu, without replacing the card.
if before['draft']=='00000000':
 row(5);tap('Cross',.3);row(0);tap('Left',.3);row(5);tap('Cross',.3)
 restored=apply();assert restored['active_p1']=='0000' and restored['active_p2']=='0000',restored
 shot('defaults_saved')
else:restored=None
(HERE/'runtime.json').write_text(json.dumps(dict(before=before,staged=staged,saved=saved,reloaded=reloaded,restored=restored,tools=log),indent=2))
print('Independent profiles persisted across cold boot.',flush=True)
