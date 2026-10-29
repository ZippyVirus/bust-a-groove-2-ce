"""Reproduce campaign map icons from a cold boot, no old save states."""
import sys,json,time
from pathlib import Path
sys.path.insert(0,'notes/select_updates_20261025')
import runtime as r
HERE=Path(__file__).resolve().parent
r.HERE=HERE
index=int(sys.argv[1]) if len(sys.argv)>1 else 11
r.boot();r.tap('Cross',1);r.wait(0x8005e7b4,13);r.choose(index)
r.tap('Cross');r.tap('Cross',.1)
end=time.monotonic()+45;captured=set();rows=[]
while time.monotonic()<end:
    row=r.sample();rows.append(row)
    if row['state']==15 and row['phase']==0:
        loader=r.read(0x8008a2dd,1)
        if loader>=4 and loader not in captured:
            r.shot(f'obj{index}_loader{loader}')
            captured.add(loader)
            print('capture',index,loader,'cleared',r.read(0x8005fb61,1),flush=True)
    if row['state']==15 and row['phase']==1 and row['beat']>4:
        r.shot(f'obj{index}_gameplay');break
    time.sleep(.12)
(HERE/f'obj{index}_watch.json').write_text(json.dumps(rows,indent=2)+'\n')
(HERE/f'obj{index}_tools.json').write_text(json.dumps(r.log,indent=2)+'\n')
r.call('set_speed',speed=1)
