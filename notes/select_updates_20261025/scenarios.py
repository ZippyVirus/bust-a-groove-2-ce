"""Cold-boot menu/loading checks using pad input and native DuckStation MCP."""
from runtime import *

def observe(name,limit=45):
    end=time.monotonic()+limit;rows=[];captured=set()
    while time.monotonic()<end:
        row=sample();rows.append(row)
        if row['state'] in (15,19) and row['phase']==0:
            loader=read(0x8008a2dd,1)
            if 4<=loader<=10 and loader not in captured:
                shot(name+'_loading_'+str(loader));captured.add(loader)
        if name.startswith('conditional_vs') and row['phase']==1:
            shot(name+'_post_loading')
            print(name,'Loader completed; inspect controller/intro screen, no gameplay claim',row,flush=True)
            (HERE/(name+'_watch.json')).write_text(json.dumps(rows,indent=2)+'\n')
            return
        if (row['state'] in (15,19) and row['phase']==1 and row['clock']>700
                and row['track']>=0 and row['beat']>0):
            shot(name+'_gameplay')
            packed=raw(0x8008A318,2)
            row['packed']=packed.hex();row['stage_callback']=hex(read(0x80052F44))
            print(name,row,flush=True)
            (HERE/(name+'_watch.json')).write_text(json.dumps(rows,indent=2)+'\n')
            return
        time.sleep(.12)
    raise RuntimeError(name+' did not reach gameplay')

mode=sys.argv[1]
if mode=='campaign':
    targets=[('heat',0),('frida',18),('hamm',19),('burger',22)]
    if len(sys.argv)>2:targets=[t for t in targets if t[0] in sys.argv[2:]]
    for name,index in targets:
        boot();tap('Cross',1);wait(0x8005e7b4,13);choose(index)
        tap('Cross');tap('Cross',.1);observe('campaign_'+name)
elif mode=='options':
    boot();options();shot('options_main')
    for _ in range(3):tap('Down')
    tap('Cross',1);assert read(0x8009e58c,1)==1;shot('options_tweaks')
    tap('Cross',1);assert read(0x8009e58c,1)==2;shot('options_soundtrack')
    tap('Triangle',1);tap('Down');tap('Cross',1)
    assert read(0x8009e58c,1)==5;shot('options_rivals')
    tap('Triangle',1);tap('Triangle',1);tap('Down');tap('Cross',1)
    assert read(0x8009e58c,1)==3;shot('options_debug')
elif mode=='debug':
    boot();options()
    for _ in range(4):tap('Down')
    tap('Cross',1);tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
    choose(22);tap('Circle');tap('Cross');time.sleep(1);stage(14)
    shot('debug_burger_stage');tap('Cross');observe('debug_burger')
elif mode=='vs':
    boot();tap('Down');tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
    choose(22);choose(18,1);shot('vs_burger_frida_select')
    tap('Cross');tap('Cross');tap('Cross',slot=1);tap('Cross',slot=1)
    time.sleep(1);tap('Cross');observe('vs_burger_frida')
elif mode=='conditional_vs':
    # Only one emulated controller is configured. Test the native loader's
    # actual VS branches by changing game type at its entry, after normal
    # title/character input. This does not establish two-controller UI behavior.
    boot();tap('Cross',1);wait(0x8005e7b4,13);time.sleep(1)
    choose(22);shot('burger_dog_final')
    # Stop before the wrapper captures/restores the real game type.
    call('breakpoint',action='add',type='execute',address='0x8002D8D8')
    tap('Cross');tap('Cross')
    end=time.monotonic()+20
    while call('get_status')['state']!='paused':
        if time.monotonic()>end:raise RuntimeError('VS loader entry timeout')
        time.sleep(.1)
    call('write_memory',address='0x8005e6a4',data='0200')
    call('breakpoint',action='clear');call('continue')
    observe('conditional_vs_burger')
call('set_speed',speed=1)
(HERE/(mode+'_tools.json')).write_text(json.dumps(log,indent=2)+'\n')
