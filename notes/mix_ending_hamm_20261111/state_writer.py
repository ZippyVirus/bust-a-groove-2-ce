"""Who writes Hamm's BAG1 director state (shadow of 80061408 = 801DEBDC) at the solo -> duo switch?
Task DuckStation, cold boot, DEBUG > STAGE SELECT Hamm (ring slot 17), both CPU 80. From beat 126 (end
of the second solo) a write breakpoint logs pc/ra/value of every store until beat 131."""
import json, os, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[1]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2381/mcp')
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from drv import *            # noqa
ADDR = int(os.environ.get('WATCH', '0x801DEBDC'), 16)
SLOT = int(os.environ.get('SLOT', '17'))
FROM, UNTIL = int(os.environ.get('FROM', '126')), int(os.environ.get('UNTIL', '131'))
boot()
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
cpu_level(0, 80); cpu_level(1, 80)
options_row(0)
tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1)
for _ in range(10):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .8)
for _ in range(40):
    if read(0x80096F56, 1) == SLOT:
        break
    tap('Right', .35)
tap('Cross', .3)
wait(0x8005E7B4, 15, 90)
while read(0x8005F7C0, 2) < FROM:
    time.sleep(.05)
call('breakpoint', action='add', type='write', address=hex(ADDR))
hits = []
end = time.monotonic() + 60
while time.monotonic() < end:
    st = call('get_status')
    if st.get('state') != 'running':
        st = call('get_cpu_execution_state')
        r = call('read_registers', group='gpr')
        regs = r.get('registers', r)
        h = dict(pc=regs.get('pc'), ra=regs.get('ra'), beat=read(0x8005F7C0, 2), turn=read(0x8005FB4A, 1),
                 value=read(ADDR, 4, True), raw=st)
        hits.append(h); print(h, flush=True)
        call('continue')
        if len(hits) > 40:
            break
    elif read(0x8005F7C0, 2) >= UNTIL:
        break
    time.sleep(.01)
call('breakpoint', action='clear')
call('continue')
(OUT / 'state_writer.json').write_text(json.dumps(hits, indent=1, default=str) + '\n')
print('hits', len(hits))
