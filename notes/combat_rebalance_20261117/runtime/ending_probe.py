"""Endings to the end, with crash detection (NEW CE 2026-11-25; user: "Panders ending crashes partway through, check to
make sure Robo Z's does not do the same").

Per character: cold boot of the harness disc (environment.json), launch the ending from the title with the DEBUG
ending viewer's writes (notes/ending_english_20261105/capture_endings.py: g_PlayerCharacter, costume 0, side 0,
next mode 3, next state 26, state 33), fast-forward, and sample every second: game state, the ending timer 801C9EA0,
COP0 (exception code, EPC) and CE_FxMod's word (the effect-module slot, a Game Flow pool address that is Stage Play
code during the ending). PASS: the ending leaves state 27 with no exception and the timer having advanced; FAIL: an
exception, or the timer stuck for 10 s inside state 27.

    python ending_probe.py CHAR [CHAR ...]          # e.g. 6 11 38 0
Writes runtime/ending_probe.json.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(ROOT / 'tools'))
import trap_probe as T
from relayout import linked
drv = T.drv
# Raw addresses: on the combat images relayout.linked() pointed these at the wrong words (2026-11-25: linked(state)
# read 0 at the title while 0x8005E7B4 read 7, the demo 11, VS loading 19).
STATE, NEXT, MODE, CHAR, COSTUME, SIDE = 0x8005E7B4, 0x80060CC0, 0x80060CC4, 0x8005FB90, 0x8005FB58, 0x8005FBB8
TITLE = 7
TIMER, FXMOD = 0x801C9EA0, T.SYM['CE_FxMod']


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def put(addr, value, size):
    drv.call('write_memory', address=hex(addr), data=value.to_bytes(size, 'little').hex())


def run(c):
    say('char', c, 'cold boot')
    drv.boot(speed=1)
    end = time.monotonic() + 120
    while drv.read(STATE, 4) != TITLE and time.monotonic() < end:
        time.sleep(0.2)
    say('title, launch the ending')
    drv.call('pause')
    put(CHAR, c, 4); put(COSTUME, 0, 1); put(SIDE, 0, 1); put(MODE, 3, 1); put(NEXT, 26, 4); put(STATE, 33, 4)
    drv.call('continue'); drv.call('set_speed', speed=4)
    samples, seen27, last_t, stuck, verdict = [], False, None, 0, None
    end = time.monotonic() + 240
    while time.monotonic() < end:
        st, t = drv.read(STATE, 4), drv.read(TIMER, 4, True)
        cop0 = drv.call('get_cop0_state')
        exc = cop0['cause']['Excode_name']
        samples.append(dict(state=st, timer=t, exc=exc, epc=cop0['EPC'], fxmod=hex(drv.read(FXMOD, 4))))
        if st == 27:
            seen27 = True
            stuck = stuck + 1 if t == last_t else 0
            last_t = t
        if exc not in ('INT', 'Int', 'Interrupt', 'Syscall') and seen27:
            verdict = f'FAIL exception {exc} at EPC {cop0["EPC"]}'
            break
        if stuck >= 10:
            verdict = f'FAIL timer stuck at {t} in state 27'
            break
        if seen27 and st != 27:
            verdict = f'PASS: left state 27 (now {st}) at timer {last_t}'
            break
        time.sleep(1)
    verdict = verdict or ('FAIL never reached state 27' if not seen27 else f'NO END in 240 s (timer {last_t})')
    say('char', c, verdict)
    drv.call('set_speed', speed=1)
    return dict(char=c, verdict=verdict, samples=samples[-6:], max_timer=max((s['timer'] for s in samples), default=0))


if __name__ == '__main__':
    out = [run(int(c)) for c in sys.argv[1:]]
    (HERE / 'ending_probe.json').write_text(json.dumps(out, indent=1))
    for o in out:
        say(o['char'], o['verdict'], 'max timer', o['max_timer'])
