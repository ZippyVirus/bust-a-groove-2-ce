"""(Copy for the 2026-11-18 Frida id 19 / Hamm id 20 check, image hamm-frida-ids-20261118; from the 2026-11-17 parry audit copy.) Parry reflect, live: a ported attacker's countered attack comes back (decomp/ports/port_reflect.h).

Task-owned DuckStation (MCP port 2397, private card copy), the isolated image BAG2_build/tests/port-parry-reflect,
cold boots, real pad input for the menus, no save states. Options > DEBUG: both CPU levels 100, STAGE SELECT:
P1 = the port (select object + R1 variant presses, tools/select_variants.json), P2 = a native rival.

Steering (test harness only, RAM, never on disc): the native CPU (Game Flow 8009AFB4.., match_update_frame.c D6b)
starts an attack only when (rand() & 0x1F) == 0 in a "both" section, and answers an incoming attack with a counter
attempt only sometimes. During the match both sides' CPU level (MatchSide +0x30) is 255, so every incoming attack
is answered with a counter attempt (0x6E), which succeeds when the CPU's timing roll is perfect (about 54% at 255)
and is otherwise a hit; the 1-in-32 attack roll's branch at 8009B224 (bnez v0) is NOPed (guarded by its retail
word); the port's stock +0x1B is kept at 2 and the rival's at 0 (from Burger Dog on; Hamm's first run kept
both at 2), so the port attacks in every "both" bar it is free and the rival only defends. The effect code under test,
the judgement and the counter rules are untouched. Every poll logs MatchSide (attack_state +0x2C, attack_power +0x26, hit_flag_a +0x2D),
both dancers' clips (+0x154C; 0xAC = the counter clip) and the port's PortPair in its P1 overlay
(pair_addr.json: armed, source side, target side, seen). A reflect (side 0's attack_state 1 -> 2) is shot four
times across the next bar.

    python reflect_rt.py "Hamm" [matches]       # port names as in pair_addr.json
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('REFLECT_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT1 / 'BAG2_build/tests/hamm-frida-ids-20261118')
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403  (drv: boot, tap, read, raw, rt, write, call, choose, shot ...)
import drv

PORT = sys.argv[1]
MATCHES = int(sys.argv[2]) if len(sys.argv) > 2 else 3        # -1: re-score saved results
SELECT_CELL = {'Heat (BAG1)': (0, 2), 'Strike (BAG1)': (1, 2), 'Kelly (BAG1)': (4, 2), 'Shorty (BAG1)': (5, 2), 'Hiro (BAG1)': (8, 2), 'Kitty-N (BAG1)': (7, 2),
               'Capoeira (BAG1)': (10, 2), 'Robo-Z (BAG1)': (11, 2),
               'Frida': (18, 0), 'Hamm': (19, 0), 'Pinky': (20, 0), 'Gas-O': (21, 0), 'Burger Dog': (22, 0)}
OPPONENT = 2                 # Comet, costume 1 (a native rival with the native reflect)
PKG = 0x800CB200
MATCH_SIDE = 0x8005FC18
COUNTER_CLIP = 77                     # state 0xAC's clip slot (exe 80052BF8 + 0xAC - 100, built image)
ATTACK_ROLL, ATTACK_ROLL_WORD = 0x8009B224, bytes.fromhex('23004014')   # Game Flow: bnez v0 (rand & 0x1F)
PAIR = int(json.loads((HERE1 / 'pair_addr.json').read_text())[PORT]['801CC510'], 16)   # P1 overlay
OUT = HERE1 / 'runtime'
SHOTS = OUT / 'shots'
SHOTS.mkdir(parents=True, exist_ok=True)
TAG = PORT.replace(' ', '').replace('(', '').replace(')', '').lower()
RESULTS = {'port': PORT, 'image': str(drv.CUE), 'endpoint': drv.URL, 'pair_address': f'{PAIR:08X}',
           'matches': [], 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def save(name):
    p = shot(f'{TAG}_{name}', SHOTS)
    return p.name


def pkg_state():
    magic, frame, label, fam, var, st = struct.unpack('<6I', rt(PKG, 24))
    s = rt(st, 20)
    return dict(family=list(s[2:4]), variant=list(s[4:6]))


def start_match():
    boot(speed=2)
    drv.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    drv.cpu_level(0, 100)
    drv.cpu_level(1, 100)
    drv.options_row(0)
    tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    obj, presses = SELECT_CELL[PORT]
    choose(obj)
    for _ in range(presses):
        tap('R1', .5)
    st = pkg_state()
    check(f'select: P1 is {PORT} (object {obj}, variant {presses})',
          st['family'][0] == obj and st['variant'][0] == presses, state=st)
    tap('Cross', .8); tap('Cross', .8)
    for _ in range(30):
        if cursor(1) == OPPONENT:
            break
        tap('Right', .3)
    tap('Cross', .8); tap('Cross', 1.5)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    end = time.monotonic() + 90
    while not (read(STATE) in (15, 19) and read(0x8005E7B8) == 1):
        if time.monotonic() > end:
            raise RuntimeError('match did not start')
        time.sleep(.25)
    call('set_speed', speed=1)


def sample():
    side = raw(MATCH_SIDE, 0x64)
    a0, a1 = read(0x80060E30, 4), read(0x80060E38, 4)
    clip = lambda a: struct.unpack('<H', rt(a + 0x154C, 2))[0] if 0x80000000 <= a < 0x80200000 else None
    pair = list(rt(PAIR, 4))
    s = lambda k: dict(attack_state=side[k * 0x32 + 0x2C], power=struct.unpack_from('<h', side, k * 0x32 + 0x26)[0],
                       hit=side[k * 0x32 + 0x2D], recover=struct.unpack_from('<h', side, k * 0x32 + 0x22)[0],
                       stock=side[k * 0x32 + 0x1B])
    return dict(t=round(time.monotonic() - T0, 2), beat=read(0x8005F7C0, 2), p1=s(0), p2=s(1),
                clip=[clip(a0), clip(a1)], pair=dict(armed=pair[0], src=pair[1], dst=pair[2], seen=pair[3]))


def watch(n):
    """One match: log every change until it ends; screenshots are scheduled, so sampling never stops."""
    global T0
    T0 = time.monotonic()
    log, events, last, due = [], [], None, []
    while time.monotonic() - T0 < 420:
        if read(STATE) not in (15, 19):
            break
        write(MATCH_SIDE + 0x30, bytes([255])); write(MATCH_SIDE + 0x32 + 0x30, bytes([255]))
        if rt(ATTACK_ROLL, 4) == ATTACK_ROLL_WORD:
            call('write_memory', address=hex(ATTACK_ROLL), data='00000000')
            RESULTS.setdefault('steering', []).append(dict(t=round(time.monotonic() - T0, 2),
                                                           patched=f'{ATTACK_ROLL:08X}'))
        side = raw(MATCH_SIDE, 0x64)
        if side[0x1B] < 2:                               # the port always has an attack in stock
            write(MATCH_SIDE + 0x1B, bytes([2]))
        if side[0x32 + 0x1B]:                            # the rival only defends (counters / dodges)
            write(MATCH_SIDE + 0x32 + 0x1B, bytes([0]))
        x = sample()
        now = time.monotonic()
        while due and due[0][0] <= now:
            _, ev, name = due.pop(0)
            ev['shots'].append(dict(t=round(now - T0, 2), file=save(name), sample=x))
        key = (x['p1']['attack_state'], x['p1']['power'], x['p1']['hit'], x['p2']['attack_state'], x['p2']['power'],
               x['p2']['hit'], tuple(x['pair'].values()))
        if key != last:
            log.append(x)
            print(n, x, flush=True)
            prev = log[-2] if len(log) > 1 else None
            kind = None
            if prev and prev['p1']['attack_state'] == 1 and x['p1']['attack_state'] == 2:
                kind, delays = 'reflect', (0.2, 0.6, 1.0, 1.4, 1.8)
            elif prev and prev['p1']['attack_state'] == 2 and x['p1']['attack_state'] == 2 and                     x['p1']['power'] > prev['p1']['power']:
                kind, delays = 'recounter', (0.2, 0.8, 1.4, 1.8)
            elif prev and prev['p1']['attack_state'] == 2 and x['p1']['attack_state'] == 0:
                kind, delays = 'resolved after reflect', (0.1, 0.6)
            elif prev and prev['p1']['attack_state'] == 0 and x['p1']['attack_state'] == 1:
                kind, delays = 'launch', ()
            if kind:
                ev = dict(kind=kind, prev=prev, at=x, shots=[])
                events.append(ev)
                for i, d in enumerate(delays):
                    due.append((now + d, ev, f'm{n}_{kind.split()[0]}{len(events) - 1}_{i}'))
                due.sort(key=lambda q: q[0])
        last = key
        time.sleep(.03)
    return log, events


def main():
    if MATCHES < 0:                       # eval: re-score the saved results without running
        RESULTS.update(json.loads((OUT / f'{TAG}_results.json').read_text()))
        RESULTS['checks'] = []
        return evaluate()
    for n in range(MATCHES):
        start_match()
        log, events = watch(n)
        RESULTS['matches'].append(dict(log=log, events=events))
        (OUT / f'{TAG}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
        evs = [e for m in RESULTS['matches'] for e in m['events']]
        if any(e['kind'] == 'recounter' for e in evs) and any(e['kind'] == 'resolved after reflect' and
                                                              e['at']['p1']['hit'] for e in evs):
            break
    evaluate()


def evaluate():
    evs = [e for m in RESULTS['matches'] for e in m['events']]
    refl = [e for e in evs if e['kind'] == 'reflect']
    rec = [e for e in evs if e['kind'] == 'recounter']
    check('a countered attack of the port was seen (side 0 attack_state 1 -> 2)', bool(refl), count=len(refl))
    check('on the reflect the pair swapped: source = the parrier (1), target = the port (0)',
          bool(refl) and all(e['at']['pair']['src'] == 1 and e['at']['pair']['dst'] == 0 and e['at']['pair']['armed']
                             for e in refl), pairs=[e['at']['pair'] for e in refl])
    # Game Flow requests state 0xAC for the parrier; the state table (80052BF8 + 0xAC - 100) plays clip slot 77
    check('the parrier played the counter (state 0xAC = clip slot 77)',
          bool(refl) and all(e['at']['clip'][1] == COUNTER_CLIP or any(s['sample']['clip'][1] == COUNTER_CLIP
                                                                        for s in e['shots']) for e in refl))
    if rec:
        # power odd = flying to the rival again (Game Flow D6a); the pair alternates with it
        check('every re-counter swapped the pair to match the flight (odd power: port -> rival)',
              all((e['at']['pair']['src'], e['at']['pair']['dst']) == ((0, 1) if e['at']['p1']['power'] & 1 else (1, 0))
                  for e in rec), pairs=[(e['at']['p1']['power'], e['at']['pair']) for e in rec])
    else:
        check('re-counter seen', False, note='not seen in these matches')
    back = [e for e in evs if e['kind'] == 'resolved after reflect' and e['at']['p1']['hit']]
    check('a reflected attack landed on the port (side 0 hit_flag_a after a reflect)', bool(back), count=len(back))
    (OUT / f'{TAG}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


if __name__ == '__main__':
    main()
