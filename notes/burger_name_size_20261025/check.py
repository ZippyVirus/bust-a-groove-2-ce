"""Cold-boot name-size comparison and ordinary campaign load."""
import sys,time,json
from pathlib import Path
sys.path.insert(0,'notes/select_updates_20261025')
import runtime as r
HERE=Path(__file__).resolve().parent;r.HERE=HERE
r.boot();r.tap('Cross',1);r.wait(0x8005e7b4,13)
for name,index in [('hustle_kong',17),('burger_dog',22)]:
    r.choose(index);time.sleep(.35);r.shot(name)
r.tap('Cross');r.tap('Cross',.1)
end=time.monotonic()+45;rows=[];captured=False
while time.monotonic()<end:
    row=r.sample();rows.append(row)
    if row['state']==15 and row['phase']==0 and r.read(0x8008a2dd,1)>=4 and not captured:
        r.shot('campaign_loading');captured=True
    if row['state']==15 and row['phase']==1 and row['track']>=0 and row['beat']>4:
        r.shot('campaign_gameplay');print(row,flush=True);break
    time.sleep(.12)
else:raise RuntimeError('Campaign did not reach gameplay')
r.call('set_speed',speed=1)
(HERE/'watch.json').write_text(json.dumps(rows,indent=2)+'\n')
(HERE/'tools.json').write_text(json.dumps(r.log,indent=2)+'\n')
