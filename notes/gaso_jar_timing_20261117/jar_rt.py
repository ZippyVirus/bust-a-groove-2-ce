"""Gas-O's jar, live (2026-11-17): it waits over its target until the attack is judged a hit, for his own
attack and for a reflected one; it is sized for Bi-O.

Task-owned DuckStation (MCP port 2431, private card copy), the isolated image BAG2_build/tests/gaso-jar-timing,
cold boots, real pad input for the menus, no save states. Options > DEBUG: both CPU levels 100, STAGE SELECT:
P1 = Gas-O, P2 = Bi-O (costume 1).

Steering (test harness only, RAM, never on disc), as notes/port_parry_reflect_20261112/reflect_rt.py: Gas-O keeps
an attack in stock and the CPU's 1-in-32 attack roll (Game Flow 8009B224, guarded by its retail word) is NOPed, so
Gas-O attacks in every free "both" bar; Bi-O has no stock (only defends). Gas-O's MatchSide CPU level is 255. Bi-O's
is 255 in even matches (every response a counter attempt, ~54% perfect = reflect, otherwise a hit) and 120 in odd
ones (D6b: rand % 280 > 170 picks Dodge, so dodges happen too). The effect code, the judgement and the counter rules
are untouched.

Every poll logs MatchSide for both sides, both clips and Gas-O's effect state in his P1 overlay (bss G at 801D22C8,
layout of decomp/gaso/overlay/gaso_attack.c, checked against PortPair 801D2B36 in
notes/port_parry_reflect_20261112/pair_addr.json): jar[0] y/vy, landed[0], hit, active, pair.

    python jar_rt.py [matches]
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[1]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('JAR_MCP_URL', 'http://127.0.0.1:2431/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT1 / 'BAG2_build/tests/gaso-jar-timing'))
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv

MATCHES = int(sys.argv[1]) if len(sys.argv) > 1 else 3
GASO_OBJ, BIO = 21, 9
MATCH_SIDE = 0x8005FC18
ATTACK_ROLL, ATTACK_ROLL_WORD = 0x8009B224, bytes.fromhex('23004014')
G = 0x801D22C8                       # P1 overlay bss, gaso_attack.c G
JAR0_Y, JAR0_VY = G + 4, G + 12
HIT, PAIR, ACTIVE, LANDED = G + 2157, G + 2158, G + 2170, G + 2171
OUT = HERE1 / 'runtime'
SHOTS = OUT / 'shots'
SHOTS.mkdir(parents=True, exist_ok=True)
RESULTS = {'image': str(drv.CUE), 'endpoint': drv.URL, 'matches': [], 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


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
    choose(GASO_OBJ)
    tap('Cross', .8); tap('Cross', .8)
    # P1's pad drives the CPU rival's cursor here: the driver's grid walk on cursor 1, pressed on pad 0
    real_cursor = drv.cursor
    drv.cursor = lambda side=0: real_cursor(1)
    try:
        choose(BIO)
    finally:
        drv.cursor = real_cursor
    check('select: P2 cursor on Bi-O', cursor(1) == BIO, cursor=cursor(1))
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
    ids = [rt(a + 4, 1)[0] if 0x80000000 <= a < 0x80200000 else None for a in (a0, a1)]
    g = rt(G, 16)
    s = lambda k: dict(attack_state=side[k * 0x32 + 0x2C], power=struct.unpack_from('<h', side, k * 0x32 + 0x26)[0],
                       hit=side[k * 0x32 + 0x2D], recover=struct.unpack_from('<h', side, k * 0x32 + 0x22)[0])
    tail = rt(HIT, 16)
    return dict(t=round(time.monotonic() - T0, 2), beat=read(0x8005F7C0, 2), p1=s(0), p2=s(1),
                clip=[clip(a0), clip(a1)], ids=ids,
                jar=dict(y=struct.unpack_from('<i', g, 4)[0], vy=struct.unpack_from('<i', g, 12)[0],
                         hit=struct.unpack('b', tail[0:1])[0], src=tail[2], dst=tail[3], armed=tail[1],
                         active=tail[ACTIVE - HIT], landed=tail[LANDED - HIT]))


def watch(n):
    global T0
    T0 = time.monotonic()
    log, events, last, due = [], [], None, []
    rival = 255 if n % 2 == 0 else 120
    while time.monotonic() - T0 < 420:
        if read(STATE) not in (15, 19):
            break
        write(MATCH_SIDE + 0x30, bytes([255])); write(MATCH_SIDE + 0x32 + 0x30, bytes([rival]))
        if rt(ATTACK_ROLL, 4) == ATTACK_ROLL_WORD:
            call('write_memory', address=hex(ATTACK_ROLL), data='00000000')
        side = raw(MATCH_SIDE, 0x64)
        if side[0x1B] < 2:
            write(MATCH_SIDE + 0x1B, bytes([2]))
        if side[0x32 + 0x1B]:
            write(MATCH_SIDE + 0x32 + 0x1B, bytes([0]))
        x = sample()
        now = time.monotonic()
        while due and due[0][0] <= now:
            _, ev, name = due.pop(0)
            ev['shots'].append(dict(t=round(now - T0, 2), file=shot(name, SHOTS).name, sample=x))
        j = x['jar']
        key = (x['p1']['attack_state'], x['p1']['power'], x['p1']['hit'], x['p2']['attack_state'], x['p2']['hit'],
               j['hit'], j['active'], j['landed'], j['dst'], j['vy'] == 0)
        if key != last:
            log.append(x)
            print(n, x, flush=True)
            prev = log[-2] if len(log) > 1 else None
            kind = None
            if prev and prev['p1']['attack_state'] == 0 and x['p1']['attack_state'] == 1:
                kind, delays = 'launch', (1.0, 2.0)                     # jar over Bi-O before the judgement
            elif prev and prev['p1']['attack_state'] == 1 and x['p1']['attack_state'] == 2:
                kind, delays = 'reflect', (0.6, 1.2, 1.8)               # jar over Gas-O before his judgement
            elif prev and prev['jar']['landed'] == 0 and j['landed'] == 1:
                kind, delays = 'landed', (0.3, 0.9)
            elif prev and prev['jar']['active'] == 1 and j['active'] == 0 and not j['landed']:
                kind, delays = 'ended unlanded', (0.05,)
            if kind:
                ev = dict(kind=kind, prev=prev, at=x, shots=[])
                events.append(ev)
                for i, d in enumerate(delays):
                    due.append((now + d, ev, f'm{n}_{kind.split()[0]}{len(events) - 1}_{i}'))
                due.sort(key=lambda q: q[0])
        last = key
        time.sleep(.03)
    return log, events


def evaluate():
    logs = [x for m in RESULTS['matches'] for x in m['log']]
    evs = [e for m in RESULTS['matches'] for e in m['events']]
    landed = [e for e in evs if e['kind'] == 'landed']
    check('Bi-O is P2 in every match', all(x['ids'][1] == BIO for x in logs if x['ids'][1] is not None))
    check('jars landed', bool(landed), count=len(landed))
    # The jar lands only after the judgement found a hit (G.hit 2); hit_flag on the target side at that time.
    check('every landing came after a hit judgement (G.hit == 2, target hit_flag_a)',
          bool(landed) and all(e['at']['jar']['hit'] == 2 and
                               (e['at']['p2'] if e['at']['jar']['dst'] == 1 else e['at']['p1'])['hit'] for e in landed),
          landings=[(e['at']['jar']['hit'], e['at']['jar']['dst'], e['at']['p1']['hit'], e['at']['p2']['hit'])
                    for e in landed])
    waiting = [x for x in logs if x['jar']['active'] == 1 and x['jar']['hit'] == -1 and not x['jar']['landed']]
    check('while unjudged the jar waits (held at vy 0 over its target)',
          any(x['jar']['vy'] == 0 and x['jar']['y'] for x in waiting), samples=len(waiting))
    early = [x for x in logs if x['jar']['landed'] and x['jar']['hit'] in (-1, 0, 1, 3)]
    check('the jar never stood landed before a hit result', not early, samples=early[:3])
    unl = [e for e in evs if e['kind'] == 'ended unlanded']
    check('dodged/cancelled/reflected attacks ended without the jar landing', bool(unl), count=len(unl))
    refl = [e for e in evs if e['kind'] == 'reflect']
    check('reflect seen (Gas-O attack_state 1 -> 2), the jar retargeted Gas-O',
          bool(refl) and all(e['at']['jar']['dst'] == 0 for e in refl), count=len(refl))
    (OUT / 'jar_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def main():
    for n in range(MATCHES):
        start_match()
        log, events = watch(n)
        RESULTS['matches'].append(dict(rival_level=255 if n % 2 == 0 else 120, log=log, events=events))
        (OUT / 'jar_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    evaluate()


if __name__ == '__main__':
    main()
