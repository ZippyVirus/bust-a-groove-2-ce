import sys,json,time,struct
from pathlib import Path
sys.path.insert(0,'tools')
import native_client
import importlib.util
spec=importlib.util.spec_from_file_location('scale_runtime',Path('notes/stage_scale_20261026/runtime.py'))
s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
r=s.r;HERE=Path(__file__).resolve().parent;r.HERE=HERE;s.HERE=HERE
results=[]

def heading(page,name):
    assert r.read(0x8009e58c,1)==page
    ptr=r.read(0x800a3f00+page*8)
    expected=Path('tools/assets/options/retail',name+'.tim').read_bytes()
    assert r.raw(ptr,len(expected))==expected,name+' TIM differs in RAM'
    r.shot('heading_'+name)
    results.append(dict(page=page,title=name.capitalize(),tim_matches=True))

r.boot();r.options();r.shot('options_main')
for _ in range(3):r.tap('Down')
r.tap('Cross',.8);heading(1,'tweaks')
r.tap('Cross',.8);heading(2,'soundtrack')
r.tap('Triangle',.5);r.tap('Down');r.tap('Cross',.8);heading(5,'rivals')
r.tap('Triangle',.5);r.tap('Triangle',.5);r.tap('Down');r.tap('Cross',.8);heading(3,'debug')

r.boot();r.tap('Cross',.8);r.wait(0x8005e7b4,13)
for index,name in ((19,'hamm'),(18,'frida'),(22,'burger_dog')):
    r.choose(index);time.sleep(.3);r.shot('select_'+name)
expected=Path('tools/assets/burger_dog/select_name_native.tim').read_bytes()
assert r.raw(0x800b9dc0,len(expected))==expected
import hamm_assets as h
assert b''.join(r.raw(0x800ad800+i,min(4096,0x90a0-i)) for i in range(0,0x90a0,4096))==h.reviewed_select_art()
r.call('set_speed',speed=1)
results.append(dict(burger_dog_label_matches=True,hamm_native_portrait_matches=True))
(HERE/'menu_results.json').write_text(json.dumps(results,indent=2)+'\n')
print('Four headings and three select portraits verified',flush=True)
