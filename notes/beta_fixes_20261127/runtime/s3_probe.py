"""From save state SLOT: execute breakpoints after every call in the crowd runner code; report the first hit whose
s3 (the crowd object pointer) is outside the object array, with registers and the stack."""
import os, sys, time, json
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\tools')
import drv
from drv import call, read

SLOT = int(sys.argv[1])
BPS = [int(x, 16) for x in sys.argv[2].split(',')]
LO, HI = 0x801E5EAC, 0x801E5EAC + 12 * 0x48
CLOCK = 0x8008A354
call('load_state', slot=SLOT)
call('pause')
call('breakpoint', action='clear')
for b in BPS:
    call('breakpoint', action='add', type='execute', address=hex(b))
seen = {}
for n in range(4000):
    call('continue')
    end = time.monotonic() + 10
    st = None
    while time.monotonic() < end:
        st = call('wait_for_pause')
        if st.get('status') == 'paused':
            break
        time.sleep(.01)
    regs = call('read_registers')
    pc = int(regs['pc'], 16); s3 = int(regs['s3'], 16)
    seen[hex(pc)] = seen.get(hex(pc), 0) + 1
    if not (LO <= s3 < HI) and pc in BPS:
        print('BAD s3', hex(s3), 'at', hex(pc), 'hit', n, 'clock', read(CLOCK), flush=True)
        print(json.dumps({k: regs[k] for k in ('pc', 'ra', 'sp', 's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'v0', 'a0')}), flush=True)
        sp = int(regs['sp'], 16)
        print('stack', call('read_memory', address=hex(sp), size=0x80)['data'], flush=True)
        break
    if pc not in BPS:
        print('stopped elsewhere', hex(pc), regs.get('COP0_EPC'), flush=True)
        break
print('hits', seen, flush=True)
call('breakpoint', action='clear')
