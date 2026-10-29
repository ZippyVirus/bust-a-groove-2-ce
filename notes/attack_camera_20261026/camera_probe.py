"""Capture native attack-camera ownership, eye/target and both dancer anchors."""
import importlib.util,json,time,sys,struct
from pathlib import Path
spec=importlib.util.spec_from_file_location('scale_runtime',Path('notes/stage_scale_20261026/runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
HERE=Path(__file__).resolve().parent;s.HERE=HERE;s.r.HERE=HERE;r=s.r

def camera():
    b=r.raw(0x8005e300,0x280)
    def val(a,n=4,signed=True):return int.from_bytes(b[a-0x8005e300:a-0x8005e300+n],'little',signed=signed)
    def vec(a):return [val(a+i*4) for i in range(3)]
    return dict(owner=val(0x8005e525,1,False),hold=val(0x8005e44e,1),mode=val(0x8005e520),
        submode=val(0x8005e4b8),eye=vec(0x8005e538),target=vec(0x8005e4a8),
        goal_eye=vec(0x8005e3c8),goal_target=vec(0x8005e3d8))

if __name__=='__main__':
    mode=sys.argv[1];stage=int(sys.argv[2]);p1=int(sys.argv[3]) if len(sys.argv)>3 else 0
    s.match(p1,8,stage);r.call('set_speed',speed=1)
    rows=[];shots=set();r.tap('R1',.02);end=time.monotonic()+8
    while time.monotonic()<end:
        c=camera();c['actors']=s.actors();rows.append(c)
        if c['owner'] and c['hold']>5 and 'attack' not in shots:
            r.call('pause');r.shot(f'{mode}_{stage}_{p1}_attack');r.call('continue');shots.add('attack')
        time.sleep(.025)
    (HERE/f'{mode}_{stage}_{p1}.json').write_text(json.dumps(rows,indent=2)+'\n')
    print('Attack frames',sum(bool(x['owner']) for x in rows),'owners',sorted({x['owner'] for x in rows}),flush=True)
