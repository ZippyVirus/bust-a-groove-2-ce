"""Cold-boot native and ported stages; observe actual BGM gain and SPU levels."""
import importlib.util,json
from pathlib import Path
spec=importlib.util.spec_from_file_location('scale_runtime',Path('notes/stage_scale_20261026/runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
s.HERE=Path(__file__).resolve().parent;s.r.HERE=s.HERE
rows=[]
for stage,name in ((0,'Heat'),(14,'Hamm'),(13,'Frida')):
    match=s.match(0,8,stage)
    row=dict(name=name,match=match,master=s.r.read(0x8008a332,1),
        applied_gain=s.r.read(0x8008a35c,1),scene_stage=s.r.read(0x8008a308,1),
        sound_mode=s.r.read(0x8005e6b8,1),spu=s.r.call('get_spu_state',detail='basic'))
    rows.append(row);(s.HERE/'runtime.json').write_text(json.dumps(rows,indent=2)+'\n')
    print(name,'master',row['master'],'gain',row['applied_gain'],flush=True)
s.r.call('set_speed',speed=1)
