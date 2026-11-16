"""Tsutomu's attack against Shorty (1G), live (tools/victim_framing.py).

Task-owned DuckStation (MCP port 2399, private card copy), cold boot, real pad input for the menus, no save states.
Options > DEBUG: both CPU levels 100, STAGE SELECT: P1 = Shorty (1G) (object 5 + two R1 presses; the roster slot 25),
P2 = Tsutomu (object 3, his P2 overlay at 801D3B64).

Steering (test harness only, RAM): both sides' CPU level 255, the CPU's 1-in-32 attack roll (Game Flow 8009B224) NOPed
(guarded by its retail word), Tsutomu's stock +0x1B kept at 2 and Shorty's at 0, so Tsutomu attacks in every "both"
bar he is free and Shorty only defends. The overlay code under test is untouched.

On every launch of Tsutomu's attack (side 1 attack_state 0 -> 1) the script reads his P2 camera record (eye 801D7C10:
+8 z, +0x10 = 3h, +0x18 = 4h, +0x22 = 3h; target 801D7C40), the victim's id (actor +4) and, in a fixed image,
g_FramingH (801D7FD8), and takes screenshots across the attack.

    python tsutomu_rt.py <label> <image dir> [matches]
"""
import json, os, struct, sys, time
from pathlib import Path
HERE1 = Path(__file__).resolve().parent
ROOT1 = HERE1.parents[1]
LABEL = sys.argv[1]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('TSU_MCP_URL', 'http://127.0.0.1:2399/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(Path(sys.argv[2]).resolve())
MATCHES = int(sys.argv[3]) if len(sys.argv) > 3 else 1
sys.path.insert(0, str(ROOT1 / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv

PKG = 0x800CB200
MATCH_SIDE = 0x8005FC18
ATTACK_ROLL, ATTACK_ROLL_WORD = 0x8009B224, bytes.fromhex('23004014')
EYE, TARGET, FLAGS, FRAMING_H = 0x801D7C10, 0x801D7C40, 0x801D7BF8, 0x801D7FD8
SHORTY1, TSUTOMU = (5, 2), 3      # select objects (drv.GRID): Tsutomu = row 1, column 0
OUT = HERE1 / 'runtime'
SHOTS = OUT / 'shots'
SHOTS.mkdir(parents=True, exist_ok=True)
RESULTS = {'label': LABEL, 'image': str(drv.CUE), 'endpoint': drv.URL, 'launches': [], 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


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
    obj, presses = SHORTY1
    choose(obj)
    for _ in range(presses):
        tap('R1', .5)
    st = pkg_state()
    check('select: P1 is Shorty (1G)', st['family'][0] == obj and st['variant'][0] == presses, state=st)
    tap('Cross', .8); tap('Cross', .8)
    # P1's pad drives the P2 cursor here; it starts on P1's cell and stops at the edges (no wrap)
    for _ in range(30):
        cur = cursor(1)
        if cur == TSUTOMU:
            break
        r, c = next((r, c) for r, row in enumerate(drv.GRID) for c, v in enumerate(row) if v == cur)
        tap('Down' if r < 1 else 'Up' if r > 1 else 'Left', .3)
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
    p2 = raw(0x8008A318, 2)[1]
    check('P2 is Tsutomu (packed id 3)', p2 & 0x1F == 3, packed=p2)
    if p2 & 0x1F != 3:
        raise RuntimeError('wrong P2')


def camera():
    eye, tgt = rt(EYE, 0x30), rt(TARGET, 0x30)
    a0, a1 = read(0x80060E30, 4), read(0x80060E38, 4)
    return dict(eye_z=struct.unpack_from('<i', eye, 8)[0], eye_3h=struct.unpack_from('<i', eye, 0x10)[0],
                eye_4h=struct.unpack_from('<i', eye, 0x18)[0], eye_swing=struct.unpack_from('<h', eye, 0x22)[0],
                target_z=struct.unpack_from('<i', tgt, 8)[0], flags=list(rt(FLAGS - 0x2, 6)),
                framing_h=struct.unpack('<h', rt(FRAMING_H, 2))[0],
                ids=[rt(a0 + 4, 1)[0], rt(a1 + 4, 1)[0]], victim_z=struct.unpack('<i', rt(a0 + 0x818, 4))[0])


def watch(n):
    t0 = time.monotonic()
    last, due = None, []
    while time.monotonic() - t0 < 300:
        if read(STATE) not in (15, 19):
            break
        write(MATCH_SIDE + 0x30, bytes([255])); write(MATCH_SIDE + 0x32 + 0x30, bytes([255]))
        if rt(ATTACK_ROLL, 4) == ATTACK_ROLL_WORD:
            call('write_memory', address=hex(ATTACK_ROLL), data='00000000')
        side = raw(MATCH_SIDE, 0x64)
        if side[0x32 + 0x1B] < 2:
            write(MATCH_SIDE + 0x32 + 0x1B, bytes([2]))
        if side[0x1B]:
            write(MATCH_SIDE + 0x1B, bytes([0]))
        state = side[0x32 + 0x2C]
        now = time.monotonic()
        while due and due[0][0] <= now:
            _, ev, name = due.pop(0)
            ev['shots'].append(dict(t=round(now - t0, 2), file=shot(name, SHOTS).name, camera=camera()))
        if last == 0 and state == 1:
            time.sleep(.05)
            ev = dict(t=round(now - t0, 2), match=n, camera=camera(), shots=[])
            RESULTS['launches'].append(ev)
            print('launch', ev['camera'], flush=True)
            k = len(RESULTS['launches']) - 1
            for i, d in enumerate((0.3, 0.8, 1.3, 1.8)):
                due.append((now + d, ev, f'{LABEL}_m{n}_a{k}_{i}'))
        last = state
        if len(RESULTS['launches']) >= 5 and not due:
            break
        time.sleep(.03)


def main():
    for n in range(MATCHES):
        start_match()
        watch(n)
        (OUT / f'{LABEL}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
        if RESULTS['launches']:
            break
    L = RESULTS['launches']
    check('Tsutomu launched an attack on Shorty (1G)', bool(L), count=len(L))
    check('the victim is the roster slot (P1 actor id 25)', bool(L) and all(e['camera']['ids'][0] == 25 for e in L),
          ids=[e['camera']['ids'] for e in L])
    # The record keeps the last attack's values, so every sample (launch + shots) is checked. Allowed h: 380 (BAG2
    # Shorty's row, Shorty (1G)'s template) or 300 (Tsutomu's own row: a countered attack framed on him); 0 = not yet set.
    samples = [e['camera'] for e in L] + [s['camera'] for e in L for s in e['shots']]
    seen = sorted({(c['eye_3h'], c['eye_4h']) for c in samples})
    ok = {(0, 0), (1140, 1520), (900, 1200)}
    check('every framing seen is h = 380 (3h 1140, 4h 1520) on Shorty (1G) or h = 300 on Tsutomu',
          (1140, 1520) in seen and set(seen) <= ok, seen=seen)
    (OUT / f'{LABEL}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


if __name__ == '__main__':
    main()
