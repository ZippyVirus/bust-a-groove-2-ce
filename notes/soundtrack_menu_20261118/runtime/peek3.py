import sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
for _ in range(2):
    print(st_state(), 'exiting', read(0x80096CE1, 1), 'state', read(0x80096CBC), 'marker', read(MARKER, 1))
    time.sleep(.3)
call('breakpoint', action='clear')
for addr in ('0x800E6700', '0x800E6834', '0x800E6914', '0x800E6A80'):
    call('breakpoint', action='clear')
    call('breakpoint', action='add', type='execute', address=addr)
    call('continue')
    try:
        r = call('wait_for_pause', timeout_ms=1500)
    except Exception as e:
        r = str(e)
    regs = call('read_registers')
    print(addr, 'hit' if isinstance(r, dict) and r.get('paused', True) else r, 'pc', regs.get('pc') if isinstance(regs, dict) else regs,
          't0', regs.get('t0') if isinstance(regs, dict) else '')
call('breakpoint', action='clear')
call('continue')
