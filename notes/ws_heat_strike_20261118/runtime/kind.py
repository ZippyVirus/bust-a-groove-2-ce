"""kind.py <stage>: Debug Stage Select match on that stage, WIDESCREEN on; prints the stage record's kind byte."""
import sys, time
from sboot import *
st = int(sys.argv[1])
start(st, ws=True); time.sleep(3)
sp = int.from_bytes(raw(0x8008A2C8, 4), 'little')
print('stage', st, 'kind', rt(sp, 2).hex(), flush=True)
call('take_screenshot', path=str(MY / 'shots' / f'kind_{st}.png'))
