"""Real-pad wraparound, labels and random coverage in DEBUG Stage Select."""
import importlib.util,time,json
from pathlib import Path
spec=importlib.util.spec_from_file_location('scale_survey',Path(__file__).with_name('runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
r=s.r;rows=[]
r.boot();r.options()
for _ in range(4):r.tap('Down',.15)
r.tap('Cross',.5);r.tap('Cross',.5);r.wait(0x8005e7b4,13)
r.choose(0);r.tap('Cross',.25);r.tap('Cross',.25)
# Initial CPU choice is irrelevant to ring ordering.
r.tap('Cross',.25);r.tap('Cross',.5);r.wait(0x80096cbc,3)
r.stage(0)
for label,key,index,stage in [('random','Left',14,None),('hamm','Left',13,14),
                             ('frida','Left',12,13),('hamm_right','Right',13,14),
                             ('random_right','Right',14,None),('heat','Right',0,0)]:
    r.tap(key,.3);actual=r.read(0x80096f56,1);sid=r.read(0x80096f59,1)
    assert actual==index,(label,actual,index)
    if stage is not None:assert sid==stage,(label,sid,stage)
    r.shot('order_'+label);rows.append(dict(label=label,index=actual,stage=sid))
r.tap('Left',.3);seen=set();end=time.monotonic()+8
while time.monotonic()<end:
    assert r.read(0x80096f56,1)==14
    seen.add(r.read(0x80096f59,1));time.sleep(.03)
assert 13 in seen and 14 in seen,seen
(s.HERE/'stage_order.json').write_text(json.dumps(dict(transitions=rows,random_stages=sorted(seen)),indent=2)+'\n')
print('Stage order and RANDOM sampling passed',rows,sorted(seen),flush=True)
r.call('set_speed',speed=1)
