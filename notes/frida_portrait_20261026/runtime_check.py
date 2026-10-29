"""Frida portrait comparison and required loading smoke checks on candidate."""
import sys,time,json
from pathlib import Path
sys.path.insert(0,'notes/select_updates_20261025')
import runtime as r
HERE=Path(__file__).resolve().parent;r.HERE=HERE
# Current candidate relinks resident BSS; old symbol addresses in the reused
# harness must be translated, while overlay-local addresses remain unchanged.
sys.path.insert(0,'tools')
import relayout
original_call=r.call
def translated_call(tool,**args):
    if tool in ('read_memory','write_memory') and 'address' in args:
        address=int(args['address'],0) if isinstance(args['address'],str) else args['address']
        if relayout.SHIFT_LO <= address < relayout.DIRCACHE:
            args['address']=hex(address+relayout.SHIFT)
    return original_call(tool,**args)
r.call=translated_call
mode=sys.argv[1]
def loading(name,vs=False):
    end=time.monotonic()+45;rows=[];captured=set()
    while time.monotonic()<end:
        row=r.sample();rows.append(row)
        if row['state'] in (15,19) and row['phase']==0:
            step=r.read(0x8008a2dd,1)
            if 4<=step<=10 and step not in captured:
                r.shot(name+'_loading_'+str(step));captured.add(step)
        if vs and row['phase']==1:
            r.shot(name+'_post_loading');break
        if row['state'] in (15,19) and row['phase']==1 and row['track']>=0 and row['beat']>4:
            row['packed']=r.raw(0x8008a318,2).hex()
            row['stage_callback']=hex(r.read(0x80052f44))
            r.shot(name+'_gameplay');print(row,flush=True);break
        time.sleep(.12)
    else:raise RuntimeError(name+' loading timeout')
    (HERE/(name+'_watch.json')).write_text(json.dumps(rows,indent=2)+'\n')
r.boot()
if mode=='campaign':
    r.tap('Cross',1);r.wait(0x8005e7b4,13)
    for name,index in [('heat',0),('comet',2),('frida',18),('burger_dog',22)]:
        r.choose(index);time.sleep(.35);r.shot(name+'_select')
    r.choose(18);r.tap('Cross');r.tap('Cross',.1);loading('frida_campaign')
elif mode=='debug':
    r.options()
    for _ in range(4):r.tap('Down')
    r.tap('Cross',1);r.tap('Cross',1);r.wait(0x8005e7b4,13)
    r.choose(18);r.tap('Circle');r.tap('Cross');time.sleep(1);r.stage(13)
    r.shot('frida_debug_stage');r.tap('Cross');loading('frida_debug')
elif mode=='conditional_vs':
    r.tap('Cross',1);r.wait(0x8005e7b4,13);r.choose(18)
    r.call('breakpoint',action='add',type='execute',address='0x8002D8D8')
    r.tap('Cross');r.tap('Cross')
    end=time.monotonic()+20
    while r.call('get_status')['state']!='paused':
        if time.monotonic()>end:raise RuntimeError('VS wrapper breakpoint timeout')
        time.sleep(.1)
    r.call('write_memory',address='0x8005e6a4',data='0200')
    r.call('breakpoint',action='clear');r.call('continue');loading('frida_conditional_vs',vs=True)
elif mode=='final':
    r.tap('Cross',1);r.wait(0x8005e7b4,13);r.choose(18);time.sleep(.35);r.shot('final_select')
r.call('set_speed',speed=1)
(HERE/(mode+'_tools.json')).write_text(json.dumps(r.log,indent=2)+'\n')
