"""First look: Debug Stage Select match on Hamm's stage (stage id from argv, default 14), screenshots."""
import sys, time
from sboot import *
stage = int(sys.argv[1]) if len(sys.argv) > 1 else 14
start(stage, ws=False)
call('set_speed', speed=1)
for k in range(6):
    time.sleep(4)
    shot(f'first_{stage}_{k}', MY / 'shots')
    sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
    hdr = rt(sp, 2)
    print(k, 'stage rec', hex(sp), 'kind', hdr[0], 'objects', hdr[1], 'vis', ''.join(str(b) for b in rt(int.from_bytes(rt(sp + 0xC, 4), 'little'), hdr[1])), flush=True)
