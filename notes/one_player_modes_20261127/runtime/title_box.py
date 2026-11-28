"""Runtime check of the title MODE box (NEW CE 2026-11-27) on the task-owned DuckStation (default port 2350).

    python notes/one_player_modes_20261127/runtime/title_box.py CUE OUTDIR [--port 2350]

Cold boots CUE, waits for the title (global state 7), then: Cross on 1player game (box opens; frames 0..10 captured),
Down, Down (row changes), Triangle (box closes), Cross again (opens on the last row? no: the session byte is only set
on a choice), Up to FIRST GROOVE, Cross (chosen): reads 8002ED4A/4B and follows the state to the select (12/13).
"""
import json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP
from relayout import linked

args = sys.argv[1:]
port = int(args[args.index('--port') + 1]) if '--port' in args else 2350
cue, out = Path(args[0]).resolve(), Path(args[1]).resolve()
out.mkdir(parents=True, exist_ok=True)
STATE, GAMETYPE = linked(0x8005E7B4), linked(0x8005E6A4)
BOX = 0x8009996C + 0x1348 - 16
m = NativeMCP(f'http://127.0.0.1:{port}/mcp', timeout=60, task='1p-modes title box').__enter__()
log = []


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


def word(a):
    return int.from_bytes(mem(a, 4), 'little', signed=True)


def shot(name):
    call('take_screenshot', path=str(out / f'{name}.png').replace('\\', '/'))


def press(b, frames=3, wait=0.25):
    call('press_button', button=b, slot=0, duration_frames=frames)
    time.sleep(wait)


def note(what):
    box = mem(BOX, 6)
    d = dict(what=what, state=word(STATE), modes=mem(0x8002ED48, 4).hex(), box=box.hex(),
             game_type=int.from_bytes(mem(GAMETYPE, 2), 'little', signed=True))
    log.append(d)
    print(d)


st = call('get_status')
if st.get('state') in ('running', 'paused'):
    call('shutdown_system', save_resume_state=False)
call('boot_game', path=str(cue), fast_boot=True)
t0 = time.time()
# The title is state 7 (from the demo or a menu) or 9 (after the boot movie, 14 s timeout); substate 2 = the menu,
# g_TitleLogoSettle (80191CD4) 10 = the logo has settled.
while not (word(STATE) in (7, 9) and word(0x80191C3C) == 2 and word(0x80191CD4) == 10):
    if time.time() - t0 > 150:
        raise SystemExit('no title')
    time.sleep(0.1)
time.sleep(0.3)
note('title'); shot('00_title')
press('Cross', 3, 0.0)
for i in range(6):                    # the 8-frame open, about every 2 frames
    time.sleep(0.03); shot(f'01_open_{i}')
time.sleep(0.4)
note('open'); shot('02_open_full')
press('Down', 3, 0.4); note('down'); shot('03_down')
press('Down', 3, 0.4); note('down2'); shot('04_down2')
press('Down', 3, 0.4); note('down3 (wraps)'); shot('05_down3')
press('Triangle', 3, 0.5); note('closed'); shot('06_closed')
press('Cross', 3, 0.6); note('reopened'); shot('07_reopen')
press('Up', 3, 0.4); note('up'); shot('08_up')
press('Cross', 3, 0.5); note('chosen'); shot('09_chosen')
t0 = time.time()
while word(STATE) not in (12, 13) and time.time() - t0 < 30:
    time.sleep(0.2)
time.sleep(2.5)
note('after'); shot('10_select')
(out / 'title_box.json').write_text(json.dumps(log, indent=2))
