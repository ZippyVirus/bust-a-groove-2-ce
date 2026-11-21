"""WIDESCREEN on, Debug Stage Select match per stage id: shots after 8 and 16 s; reports the stage record kind/count."""
import sys, time
from sboot import *
for stage in [int(x) for x in sys.argv[2:]]:
    start(stage, ws=True); call('set_speed', speed=1)
    for k, wait_s in enumerate((8, 8)):
        time.sleep(wait_s)
        shot(f'{sys.argv[1]}_{stage}_{k}', MY / 'shots')
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    print(stage, 'kind', rt(sp, 1)[0], 'objects', rt(sp + 1, 1)[0], 'beat', read(0x8005F7C0, 2), flush=True)
