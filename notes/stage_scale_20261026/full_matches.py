"""Observe both port stages through results and automatic mode return."""
import importlib.util,time,json,sys
from pathlib import Path
spec=importlib.util.spec_from_file_location('scale_survey',Path(__file__).with_name('runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
r=s.r;HERE=s.HERE
s.select_state_ready=True  # use only the hash-checked state from this build
for p1,p2,stage,name in ((18,8,13,'frida'),(19,9,14,'hamm')):
    start=s.match(p1,p2,stage);r.call('set_speed',speed=4)
    end=time.monotonic()+160;rows=[];result=False;scales=[];anchors=[]
    attacked=False
    while time.monotonic()<end:
        row=r.sample();rows.append(row)
        if row['state']==15 and row['phase']==1:
            a=s.actors();scales.append(a)
            for actor in a:
                if actor['id']==0 and actor['costume']>=2:
                    assert actor['anchor']==actor['spawn'],('imported permanent anchor drift',actor)
            anchors.append([dict(slot=x['slot'],clip=x['clip'],anchor=x['anchor'],spawn=x['spawn']) for x in a])
            if not attacked and row['clock']>1200:
                r.tap('R1',.1);attacked=True
        if row['winner'] in (1,2,3) and not result:
            r.shot(name+'_result');result=True
        if row['state']==21:break
        time.sleep(.2)
    else:raise RuntimeError((name,'result return timeout',rows[-1]))
    assert result,(name,'result banner not observed')
    data=dict(start=start,result_seen=result,automatic_return=True,attack_input_sent=attacked,
              rows=rows,actor_samples=scales,anchor_samples=anchors)
    (HERE/(name+'_full_match.json')).write_text(json.dumps(data,indent=2)+'\n')
    print(name,'result and automatic return passed',flush=True)
r.call('set_speed',speed=1)
