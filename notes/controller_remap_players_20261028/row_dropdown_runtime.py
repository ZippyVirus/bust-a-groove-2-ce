from pathlib import Path
exec(Path('notes/controller_remap_players_20261028/runtime.py').read_text().split("remap();shot('remap_p1')")[0])
import hashlib
HERE=ROOT/'notes/controller_remap_players_20261028/row_dropdown'
HERE.mkdir(exist_ok=True)
card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd';digest=hashlib.sha256(card.read_bytes()).hexdigest()
remap();before=state();positions=[]
for r,label,y in ((1,'l1',52),(2,'l2',70),(3,'r1',88),(4,'r2',106)):
 row(r);tap('Cross',.9)
 rect=[read(a) for a in (0x80191ABC,0x80191AC0,0x80191AC4,0x80191AC8)]
 assert rect==[228,y,240,56],(label,rect)
 positions.append(dict(label=label,rect=rect));shot(label+'_open')
 original=read(symbols['choice']);tap('Right',.2);tap('Left',.2)
 assert read(symbols['choice'])==original
 tap('Triangle',.3)
# Check the lowest dropdown during expansion as well as fully open.
call('pause');call('press_button',button='Cross',slot=0);growth=[]
for i in range(22):
 call('frame_step')
 if i==2:call('release_button',button='Cross',slot=0)
 growth.append([read(0x80191AC0),read(0x80191AC4),read(0x80191AC8)])
 if i==6:shot('r2_opening')
assert any(0<w<240 for y,w,h in growth) and growth[-1]==[106,240,56],growth
assert all(y+h+16<182 for y,w,h in growth)
call('continue');tap('Triangle',.3);row(5);shot('reset_selected')
row(0);tap('Right',.3);row(4);tap('Cross',.9);shot('p2_r2_open');tap('Triangle',.3)
row(0);tap('Left',.3);shot('final_menu')
assert state()['draft']==before['draft']
assert hashlib.sha256(card.read_bytes()).hexdigest()==digest
(HERE/'runtime.json').write_text(json.dumps(dict(positions=positions,growth=growth,before=before,final=state(),card_sha256=digest,tools=log),indent=2))
print('All four dropdown positions and animation checked; Reset stays visible; card unchanged.',flush=True)
