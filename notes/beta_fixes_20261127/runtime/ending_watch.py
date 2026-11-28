"""DEBUG > ENDING VIEWER for one select object; after T seconds in the ending, take a screenshot, then put a write
breakpoint on ADDRESS (Studio address, translated by drv.write's relink map) and log the first N writers (pc, ra).

usage: ending_watch.py OBJECT SECONDS ADDRESS [--n 6] [--keys L1,...] [--tag x]
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent / 'endings'
HERE.mkdir(exist_ok=True)
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2741/mcp')
sys.path.insert(0, r'C:\Bust a Groove 2 CE\notes\gaso_port\runtime')
import drv  # noqa: E402

a = sys.argv[1:]
OBJ, SECONDS, ADDR = int(a[0]), float(a[1]), int(a[2], 16)
N = int(a[a.index('--n') + 1]) if '--n' in a else 6
TAG = a[a.index('--tag') + 1] if '--tag' in a else 'w'
OPT_ROW = 0x80191AD5


def say(*x):
    print(time.strftime('%H:%M:%S'), *x, flush=True)


def st():
    return drv.read(0x8005E7B4)


def wait_state(want, limit):
    end = time.monotonic() + limit
    while time.monotonic() < end:
        if st() in want:
            return
        time.sleep(.3)
    raise SystemExit(f'state {st()} not in {want}')


drv.boot(speed=3)
drv.tap('Up'); drv.tap('Cross', 1.5); wait_state({21}, 20)
for _ in range(12):
    if drv.rt(OPT_ROW, 1)[0] == 4:
        break
    drv.tap('Down', .6)
drv.tap('Cross', 1.5)
drv.tap('Down', .6)
drv.tap('Cross', 2); wait_state({13}, 30)
time.sleep(2)
if '--unlock' in a:
    drv.write(0x80096CCC, (0xFFFFFFFF).to_bytes(4, 'little')); time.sleep(.5); say('unlocked', hex(drv.read(0x80096CCC)))
drv.choose(OBJ)
for k in (a[a.index('--keys') + 1].split(',') if '--keys' in a else []):
    drv.tap(k, .6)
drv.shot(f'{TAG}_{OBJ}_select', HERE)
if '--early' in a:
    drv.call('breakpoint', action='add', type='write', address=hex(ADDR))
    drv.tap('Cross', 1.2); drv.tap('Cross', 0.2)
    hits = []
    for i in range(N):
        end = time.monotonic() + 20
        while time.monotonic() < end:
            if drv.call('wait_for_pause').get('status') == 'paused':
                break
            time.sleep(.05)
        r = drv.call('read_registers')
        hits.append({k: r[k] for k in ('pc', 'ra', 'a0', 'a1', 'a2', 'v0', 'v1', 's0', 's1')}); say('hit', hits[-1], 'state', st())
        drv.call('continue')
    drv.call('breakpoint', action='clear')
    raise SystemExit
drv.tap('Cross', 1.2); drv.tap('Cross', 1.2)
wait_state({27}, 60)
t0 = time.monotonic()
while time.monotonic() - t0 < SECONDS:
    time.sleep(.2)
if '--sample' in a:
    import struct
    rows = []
    for i in range(int(a[a.index('--sample') + 1])):
        p = struct.unpack('<I', drv.raw(0x80060E30, 4))[0]
        b = bytes.fromhex(drv.call('read_memory', address=hex(p + 0x14B8), size=0xA0)['data'])
        s = bytes.fromhex(drv.call('read_memory', address=hex(p + 0x810), size=12)['data'])
        row = dict(t=round(time.monotonic() - t0, 1), cur=struct.unpack_from('<3i', b, 0), anchor=struct.unpack_from('<3i', b, 0x1524 - 0x14B8), spawn=struct.unpack('<3i', s), w1544=b[0x1544 - 0x14B8:0x1550 - 0x14B8].hex(), pkt=hex(struct.unpack('<I', drv.raw(0x80052E10, 4))[0]), pkt_rt=hex(struct.unpack('<I', drv.rt(0x80052E10, 4))[0]), rec=drv.rt(0x801C99A8, 24).hex())
        rows.append(row); say(row)
        time.sleep(.5)
    (HERE / f'{TAG}_{OBJ}_samples.json').write_text(json.dumps(rows, indent=1))
    raise SystemExit
drv.call('pause')
drv.shot(f'{TAG}_{OBJ}_at{int(SECONDS)}', HERE)
linked = drv.R.linked(ADDR, drv.EXE)
say('packed char', drv.raw(0x8008A318, 2).hex(), 'watch', hex(ADDR), '->', hex(linked))
drv.call('breakpoint', action='add', type='execute' if '--exec' in a else 'write', address=hex(linked))
hits = []
for i in range(N):
    drv.call('continue')
    end = time.monotonic() + 8
    while time.monotonic() < end:
        if drv.call('wait_for_pause').get('status') == 'paused':
            break
        time.sleep(.02)
    r = drv.call('read_registers')
    hits.append({k: r[k] for k in ('pc', 'ra', 'sp', 'a0', 'a1', 'a2', 'a3', 'v0', 'v1', 's0', 's1')})
    say('hit', hits[-1])
drv.call('breakpoint', action='clear')
(HERE / f'{TAG}_{OBJ}.json').write_text(json.dumps(hits, indent=1))
drv.call('continue')
