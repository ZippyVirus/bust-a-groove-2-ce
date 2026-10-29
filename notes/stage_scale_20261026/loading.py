"""Separate ordinary ONE PLAYER and conditional VS regressions."""
import importlib.util,time,json,sys
from pathlib import Path
spec=importlib.util.spec_from_file_location('scale_survey',Path(__file__).with_name('runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
r=s.r;HERE=s.HERE

def watch(label):
    rows=[];seen=set();end=time.monotonic()+45
    while time.monotonic()<end:
        row=r.sample();rows.append(row)
        if row['state'] in (15,19) and row['phase']==0:
            step=r.read(0x8008a2dd,1)
            if 4<=step<=9 and step not in seen:
                r.shot(label+'_loading_'+str(step));seen.add(step)
        if row['state'] in (15,19) and row['phase']==1 and row['clock']>750:
            r.call('pause');a=s.actors();r.shot(label+'_gameplay');r.call('continue')
            result=dict(label=label,sample=row,packed=r.raw(0x8008a318,2).hex(),actors=a,
                loading_steps=sorted(seen),rows=rows)
            (HERE/(label+'.json')).write_text(json.dumps(result,indent=2)+'\n')
            print(label,row,flush=True);return
        time.sleep(.12)
    raise RuntimeError((label,'load timeout',rows[-1]))

for index,name in ((0,'heat'),(18,'frida'),(19,'hamm')):
    r.boot();r.tap('Cross',1);r.wait(0x8005e7b4,13)
    r.choose(index);r.tap('Cross',.3);r.tap('Cross',.1);watch(name+'_campaign')

for index,name in ((18,'frida'),(19,'hamm')):
    r.boot();r.tap('Cross',1);r.wait(0x8005e7b4,13);r.choose(index)
    r.call('breakpoint',action='add',type='execute',address='0x8002D8D8')
    r.tap('Cross',.3);r.tap('Cross',.1)
    end=time.monotonic()+20
    while r.call('get_status')['state']!='paused':
        if time.monotonic()>end:raise RuntimeError('conditional VS breakpoint timeout')
        time.sleep(.1)
    r.call('write_memory',address='0x8005e6a4',data='0200')
    r.call('breakpoint',action='clear');r.call('continue');watch(name+'_conditional_vs')
r.call('set_speed',speed=1)
