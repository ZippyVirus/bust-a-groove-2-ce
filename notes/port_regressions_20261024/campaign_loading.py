"""Actual ONE PLAYER route-map smoke checks, no memory writes/save states."""
from pathlib import Path
__file__=str(Path('notes/port_regressions_20261024/runtime.py').resolve())
exec(open(__file__).read().split('command=sys.argv[1]')[0])
for label,index in [('heat',0),('frida',18),('hamm',19)]:
    boot();call('set_speed',speed=1);shot('campaign_'+label+'_title')
    tap('Cross',1);wait(0x8005e7b4,13);time.sleep(.5)
    choose(index);tap('Cross');tap('Cross',.1)
    end=time.monotonic()+45;captured=False;rows=[]
    while time.monotonic()<end:
        row=sample();rows.append(row)
        if row['state']==15 and row['phase']==0:
            loader=read(0x8008a2dd,1)
            if 4<=loader<=10 and not captured:
                shot('campaign_'+label+'_map');captured=True
                print(label,'map',row,'loader',loader,flush=True)
        if row['state']==15 and row['phase']==1 and row['clock']>700:
            shot('campaign_'+label+'_gameplay');break
        time.sleep(.15)
    else:raise RuntimeError(label+' did not reach gameplay')
    assert captured,label+' no map capture'
    assert rows[-1]['game_type']==1
    (HERE/('campaign_'+label+'_watch.json')).write_text(json.dumps(rows,indent=2)+'\n')
call('set_speed',speed=1);call('breakpoint',action='clear')
(HERE/'campaign_loading_tools.json').write_text(json.dumps(log,indent=2)+'\n')
