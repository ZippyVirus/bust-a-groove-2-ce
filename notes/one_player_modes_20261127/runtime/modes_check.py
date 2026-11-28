"""Runtime check of the three one-player modes (NEW CE 2026-11-27) on the task-owned DuckStation (port 2350).

    python notes/one_player_modes_20261127/runtime/modes_check.py CUE OUTDIR [first|second|tengoku ...]

Per mode: cold boot, title MODE box, choose the mode, then in the character select:
- all modes: the select's unlocked mask (SECOND GROOVE: objects 18..23 locked), the route row vs its pristine copy;
- SECOND GROOVE: R1 three times on the first cell (Heat): BAG2 costume 1, never a 1st Groove id; then commit;
- FIRST GROOVE: commit, wait for the first match load: route nodes 0..7 (3 = 37, 7 = 38, six distinct 1G ids, not the
  player), the patched branch table, node 0's rival;
- TENGOKU MIX: the route row is refilled (differs from the pristine row).
"""
import json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP
from relayout import linked

cue, out = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
modes = sys.argv[3:] or ['second', 'tengoku', 'first']
out.mkdir(parents=True, exist_ok=True)
STATE, ROUTE_INDEX, ROUTE_NODE = linked(0x8005E7B4), linked(0x8005FB50), linked(0x8005FC7C)
PLAYER, COSTUME = linked(0x8005FB90), linked(0x8005FB58)
ROUTES, PRISTINE, BRANCHES = 0x800526AC, 0x8004F41C, 0x8009EC80
SCREEN = 0x80096CBC
m = NativeMCP('http://127.0.0.1:2350/mcp', timeout=60, task='1p-modes check').__enter__()


def call(n, **a):
    r = m.call(n, a)
    t = ''.join(c.get('text', '') for c in r.get('content', []))
    if r.get('isError'):
        raise RuntimeError(f'{n}: {t}')
    try:
        return json.loads(t)
    except ValueError:
        return t


def mem(a, n):
    return bytes.fromhex(call('read_memory', address=hex(a), size=n)['data'])


def word(a, n=4):
    return int.from_bytes(mem(a, n), 'little', signed=True)


def press(b, wait=0.35):
    call('press_button', button=b, slot=0, duration_frames=3)
    time.sleep(wait)


def wait_for(cond, limit, what):
    t0 = time.time()
    while not cond():
        if time.time() - t0 > limit:
            raise SystemExit('timeout: ' + what)
        time.sleep(0.1)


def boot_to_box(row):
    if call('get_status').get('state') in ('running', 'paused'):
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(cue), fast_boot=True)
    wait_for(lambda: word(STATE) in (7, 9) and word(0x80191C3C) == 2 and word(0x80191CD4) == 10, 150, 'title')
    time.sleep(0.3)
    press('Cross', 0.6)                     # opens on SECOND GROOVE (row 1)
    for _ in range(row - 1) if row > 1 else []:
        press('Down')
    if row == 0:
        press('Up')
    press('Cross', 0.3)
    wait_for(lambda: word(STATE) == 13, 60, 'select')
    time.sleep(2.5)


def route():
    idx = mem(ROUTE_INDEX, 1)[0]
    return idx, list(mem(ROUTES + idx * 17, 17)), list(mem(PRISTINE + idx * 17, 17))


results = {}
for mode in modes:
    row = {'first': 0, 'second': 1, 'tengoku': 2}[mode]
    boot_to_box(row)
    r = dict(mode_byte=mem(0x8002ED4A, 2).hex(), unlocked=hex(word(SCREEN + 0x10) & 0xFFFFFFFF))
    idx, cur, pristine = route()
    r.update(route_index=idx, route=cur, pristine=pristine, refilled=cur != pristine)
    call('take_screenshot', path=str(out / f'{mode}_select.png').replace('\\', '/'))
    if mode == 'second':
        for _ in range(3):
            press('R1', 0.5)
        call('take_screenshot', path=str(out / f'{mode}_r1x3.png').replace('\\', '/'))
        press('Cross', 0.8); press('Cross', 1.0)
        wait_for(lambda: word(STATE) in (14, 15), 60, 'game flow')
        r.update(player=word(PLAYER), costume=mem(COSTUME, 1)[0])
    if mode == 'first':
        press('Cross', 0.8); press('Cross', 1.0)
        wait_for(lambda: word(STATE) == 15, 60, 'game flow')
        time.sleep(6)
        idx, cur, pristine = route()
        r.update(after_route=cur, branches=mem(BRANCHES, 24).hex(), player=word(PLAYER),
                 rival=word(PLAYER + 4), node=mem(ROUTE_NODE, 1)[0])
        call('take_screenshot', path=str(out / f'{mode}_match.png').replace('\\', '/'))
    results[mode] = r
    print(mode, json.dumps(r), flush=True)
(out / 'modes_check.json').write_text(json.dumps(results, indent=2))
