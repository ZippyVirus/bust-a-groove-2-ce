"""Observe the already running survey through its result and automatic return."""
import sys,time,json
from pathlib import Path
sys.path.insert(0,str(Path('notes/attack_camera_20261026').resolve()))
import camera_probe as t
HERE=Path(__file__).resolve().parent;r=t.r;r.HERE=HERE
label=sys.argv[1];rows=[];result=False;end=time.monotonic()+50
r.call('set_speed',speed=4)
while time.monotonic()<end:
    row=r.sample();rows.append(row)
    if row['state']==15 and row['winner'] and not result:r.shot(label+'_result');result=True
    if row['state']==21:break
    time.sleep(.1)
else:raise RuntimeError(('return timeout',rows[-1]))
assert result,'result not observed'
(HERE/(label+'_return.json')).write_text(json.dumps(dict(result_seen=result,automatic_return=True,rows=rows),indent=2)+'\n')
r.call('set_speed',speed=1);print(label,'result and return passed',flush=True)
