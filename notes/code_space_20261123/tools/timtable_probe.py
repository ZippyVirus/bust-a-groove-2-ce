"""Where TimTable_DecompressUpload's buffer sits and how far a scene load fills it (private emulator, MCP 2460).

python timtable_probe.py CUE OUT.json [STAGE P1 P2]

Breaks at exe 800302EC (TimTable_DecompressUpload's call of TimTable_LoadCore, a1 = its sp+0x10 buffer) through
VS select and one VS scene load; records each (table, buffer) pair. Read-only on the disc.
"""
import json, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()
cue, out = sys.argv[1], Path(sys.argv[2])
stage, p1, p2 = (int(x) for x in (sys.argv[3:6] or (0, 0, 7)))
EXE = (Path(cue).parent / 'files/SLUS_011.59').read_bytes()
c = NativeMCP('http://127.0.0.1:2460/mcp', timeout=60).__enter__()
def call(n, **a):
    r = c.call(n, a)
    if r.get('isError'):
        raise RuntimeError(r)
    return json.loads(r['content'][0]['text'])
def val(addr, n=4, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data']), 'little')
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)
seen = {}
def drain(limit):
    t = time.monotonic() + limit
    while time.monotonic() < t:
        if call('get_status')['state'] == 'paused':
            r = call('read_registers', group='gpr')
            k = f"table {r['a0']} buffer {r['a1']} sp {r['sp']}"
            seen[k] = seen.get(k, 0) + 1
            call('continue')
        else:
            time.sleep(.05)
try:
    if call('get_status')['state'] != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=cue, fast_boot=True); call('breakpoint', action='clear'); call('set_speed', speed=3)
    for _ in range(80):
        if val(0x8005E7B4) == 7:
            break
        tap('Start', wait=.4)
    time.sleep(1.5)
    call('breakpoint', action='add', type='execute', address='0x800302EC')
    tap('Down'); tap('Cross', wait=.5); drain(10)
    for side in (0, 1):
        tap('Cross', slot=side, wait=.5); tap('Cross', slot=side, wait=.6)
    drain(3)
    tap('Cross', wait=.5); drain(25)
finally:
    try:
        call('breakpoint', action='clear')
        if call('get_status')['state'] == 'paused':
            call('continue')
    except Exception:
        pass
out.write_text(json.dumps(dict(stage=stage, p1=p1, p2=p2, calls=seen), indent=1) + '\n')
print(json.dumps(seen, indent=1))
