"""Controlled score leads, native game camera update, cold boot per stage."""
import sys,time,json,struct
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
import camera_probe as t
HERE=Path(__file__).resolve().parent;t.s.HERE=HERE;t.r.HERE=HERE;r=t.r
label=sys.argv[1];stage=int(sys.argv[2]);t.s.match(18 if stage==13 else 19,8 if stage==13 else 9,stage)
r.call('pause');rows=[];delta=0xae0 if stage==14 else 0
for name,p1,p2 in [('tie',0,0),('p2_lead',0,20000),('p1_lead',20000,0),('high_tie',20000,20000)]:
    r.call('write_memory',address='0x8005fbe8',data=struct.pack('<2I',p1,p2).hex())
    for _ in range(90):r.call('frame_step')
    row=t.camera();row.update(case=name,section=r.read(0x8005fb4a,1),scores=list(struct.unpack('<2I',r.raw(0x8005fbe8,8))),
        actors=t.s.actors(),director=r.read(0x801de0fc+delta),
        desired_eye=list(struct.unpack('<3i',r.raw(0x801de024+delta,12))),
        desired_target=list(struct.unpack('<3i',r.raw(0x801de034+delta,12))))
    r.shot(f'{label}_{stage}_{name}');rows.append(row);print(name,row['section'],row['eye'],row['target'],flush=True)
(HERE/f'{label}_{stage}.json').write_text(json.dumps(rows,indent=2)+'\n')
r.call('continue');r.call('set_speed',speed=1)
