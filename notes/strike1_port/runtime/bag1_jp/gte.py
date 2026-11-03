import json,sys,time
from b1jp import *
call('pause'); time.sleep(.3)
g=call('get_gte_registers')
print(json.dumps(g)[:2500])
(HERE/sys.argv[1]).write_text(json.dumps(g,indent=0))
print('light ptr', hex(read(0x80069368)), raw(read(0x80069368),0x98).hex())
call('continue')
