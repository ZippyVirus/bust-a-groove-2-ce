"""Columbo (1G)'s attack (the candy wave) and its parry reflect, live (NEW CE driver, 2026-11-25).

VERSUS on Shorty (1G)'s stage as columbo_vs.py (P1 Columbo (1G), P2 the CPU Comet), at speed 1. Steering (test harness
only, RAM, never on disc), as notes/robo_z_pool_20261117/runtime/reflect_rt.py: both sides' CPU level (MatchSide +0x30)
255, so every incoming attack is answered with a counter attempt; the native CPU's 1-in-32 attack roll (Game Flow
8009B224 bnez v0) NOPed (guarded by its retail word); Columbo's stock +0x1B kept at 2, the rival's at 0, so Columbo
attacks in every "both" bar and Comet only defends. Logs MatchSide (attack_state +0x2C, power +0x26, hit +0x2D) and
both clips; screenshots 0.4 / 0.9 / 1.4 s after every launch and reflect.

    python columbo_attack.py [seconds]
"""
import json, struct, sys, time
from pathlib import Path
sys.argv = [sys.argv[0], 'attack'] + sys.argv[1:]
import columbo_vs as V
from columbo_vs import read, rt, tap, call, drv, check, save, until, select_state

SECONDS = float(sys.argv[2]) if len(sys.argv) > 2 else 200
MATCH_SIDE = 0x8005FC18
ATTACK_ROLL, ATTACK_ROLL_WORD = 0x8009B224, bytes.fromhex('23004014')


def start():
    V.boot(speed=3)
    drv.write(0x800527FC, bytes([80]))
    tap('Down', .4); tap('Cross', 1.5)
    drv.wait(V.STATE, 13, 20); time.sleep(1.5)
    V.pick(V.COLUMBO, 2)
    tap('Cross', 1.0); tap('Cross', 1.5); time.sleep(1.0)
    tap('Cross', 1.0); tap('Cross', 1.0); tap('Cross', 2.5)
    until(lambda: select_state() == 3, 10)
    for _ in range(30):
        if read(0x80096F59, 1) == V.STAGE:
            break
        tap('Right', .4)
    tap('Cross', .3)
    until(lambda: read(V.STATE) in (15, 19), 90)
    call('set_speed', speed=1)


def side(k, s):
    return dict(attack_state=s[k * 0x32 + 0x2C], power=struct.unpack_from('<h', s, k * 0x32 + 0x26)[0],
                hit=s[k * 0x32 + 0x2D], stock=s[k * 0x32 + 0x1B])


def main():
    start()
    V.bound(0)
    t0 = time.monotonic(); log, events, due, last = [], [], [], None
    while time.monotonic() - t0 < SECONDS and read(V.STATE) in (15, 19):
        drv.write(MATCH_SIDE + 0x30, bytes([255])); drv.write(MATCH_SIDE + 0x32 + 0x30, bytes([255]))
        if rt(ATTACK_ROLL, 4) == ATTACK_ROLL_WORD:
            call('write_memory', address=hex(ATTACK_ROLL), data='00000000')
        s = drv.raw(MATCH_SIDE, 0x64)
        if s[0x1B] < 2:
            drv.write(MATCH_SIDE + 0x1B, bytes([2]))
        if s[0x32 + 0x1B]:
            drv.write(MATCH_SIDE + 0x32 + 0x1B, bytes([0]))
        a = [read(0x80060E30 + 8 * k, 4) for k in range(2)]
        clips = [struct.unpack('<H', rt(x + 0x154C, 2))[0] if 0x80000000 <= x < 0x80200000 else None for x in a]
        x = dict(t=round(time.monotonic() - t0, 2), beat=read(0x8005F7C0, 2), p1=side(0, s), p2=side(1, s), clips=clips)
        key = (x['p1']['attack_state'], x['p1']['hit'], x['p2']['attack_state'], x['p2']['hit'])
        now = time.monotonic()
        while due and due[0][0] <= now:
            due.pop(0)[1]();
        if key != last:
            log.append(x); print(x, flush=True)
            prev = log[-2] if len(log) > 1 else None
            kind = None
            if prev and prev['p1']['attack_state'] == 0 and x['p1']['attack_state'] == 1:
                kind = 'launch'
            elif prev and prev['p1']['attack_state'] == 1 and x['p1']['attack_state'] == 2:
                kind = 'reflect'
            if kind:
                n = len(events); events.append(dict(kind=kind, at=x))
                for i, d in enumerate((0.4, 0.9, 1.4)):
                    due.append((now + d, (lambda n=n, i=i, k=kind: save(f'{k}{n}_{i}'))))
                due.sort(key=lambda q: q[0])
        last = key
        time.sleep(.03)
    V.RES['attack_log'] = log; V.RES['events'] = [dict(kind=e['kind'], t=e['at']['t']) for e in events]
    check('Columbo launched attacks', any(e['kind'] == 'launch' for e in events), n=len(events))
    check('a countered attack came back (reflect)', any(e['kind'] == 'reflect' for e in events))
    check('his hits flagged on the victim', any(x['p2']['hit'] for x in log))
    (V.ME / 'attack_results.json').write_text(json.dumps(V.RES, indent=1) + '\n')
    bad = [c['name'] for c in V.RES['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad, flush=True)


if __name__ == '__main__':
    main()
