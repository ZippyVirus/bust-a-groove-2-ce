"""Inspect later-route rendering through explicit temporary RAM test setup."""
import sys,time,json
from pathlib import Path
sys.path.insert(0,'notes/select_updates_20261025')
import runtime as r
HERE=Path(__file__).resolve().parent;r.HERE=HERE
r.boot();r.tap('Cross',1);r.wait(0x8005e7b4,13);r.choose(11)
r.call('breakpoint',action='add',type='execute',address='0x800345C4')
r.tap('Cross');r.tap('Cross')
end=time.monotonic()+20
while r.call('get_status')['state']!='paused':
    if time.monotonic()>end:raise RuntimeError('map breakpoint timeout')
    time.sleep(.1)
print('original flags',r.raw(0x8005fb78,17).hex(),'routes',r.raw(0x800526ac,68).hex(),flush=True)
# Exercise each route node plus connector variants. Only RAM is changed.
r.call('write_memory',address='0x8005fb78',data='01'*17)
r.call('write_memory',address='0x8005fb61',data='08')
r.call('breakpoint',action='clear')
# Hold the draw entry on the next rendered frame, after current commands submit.
r.call('frame_step');r.call('frame_step')
r.shot('full_route_before')
(HERE/'full_route_tools.json').write_text(json.dumps(r.log,indent=2)+'\n')
