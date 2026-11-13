"""Who writes over the song-title RAM (8009F600 table, 8009F800 code) during a match load?
Write watchpoints on both, armed right after the DEBUG STAGE SELECT choice; each hit logs pc, ra,
the instruction and the written words, then continues. Writes -> who_clears.json."""
import json, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT.parents[1]/'gaso_port'/'runtime'))
from drv import *          # noqa

hits = []
boot(speed=1)
debug_stage(0, p1_cpu=80)
for a in ('0x8009F600', '0x8009F800', '0x8009FC00'):
    call('breakpoint', action='add', type='write', address=a)
end = time.monotonic() + 60
while time.monotonic() < end and len(hits) < 40:
    st = call('get_status').get('state')
    if st == 'paused':
        r = call('read_registers')
        pc = int(r['pc'], 16)
        h = dict(pc=r['pc'], ra=r['ra'], a0=r['a0'], a1=r['a1'], a2=r['a2'], sp=r['sp'],
                 insn=rt(pc, 4).hex(), f600=rt(0x8009F600, 8).hex(), f800=rt(0x8009F800, 8).hex(),
                 state=hex(read(0x8005E7B4)))
        hits.append(h); print(json.dumps(h), flush=True)
        call('continue')
    time.sleep(.05)
call('breakpoint', action='clear')
if call('get_status').get('state') == 'paused':
    call('continue')
time.sleep(15)
print('after', rt(0x8009F600, 16).hex(), rt(0x8009F800, 16).hex())
(OUT/'who_clears.json').write_text(json.dumps(hits, indent=1))
