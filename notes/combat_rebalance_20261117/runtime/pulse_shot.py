"""Frame-exact screenshots of the false 4th-beat pulse (NEW CE 2026-11-22, P4 group C). As interfere_shots.py
(test-only RAM writes: P1 gets P2's interference status), then the emulator is paused and stepped frame by frame
until the XA clock is 1 to 5 ticks past a pulse start (halfway between beats 3 and 4, and for the heavy also between
beats 2 and 3), where it takes a screenshot; also one on a real 4th beat for comparison.

    python notes/combat_rebalance_20261117/runtime/pulse_shot.py OBJ LEVEL [--shots 4]
Writes runtime/pulse_shot_<obj>_<level>_<n>.png and pulse_shots_<obj>_<level>.json.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
import interfere_shots as I
drv = T.drv
BEATS, BAR_BEAT, XA = 0x8005F7E0, 0x8005FB74, 0x8008A354


def main(obj, level, want):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    I.give(level)
    end = time.monotonic() + 60
    while time.monotonic() < end:
        v = T.side_state(drv.rt(T.COMBAT, 32), 0)
        if v['status'] == 8 and v['purify'] & 2 and drv.read(0x8005FC18 + 2, 2):
            break
        time.sleep(.05)
    drv.call('pause')
    rec = dict(obj=obj, level=level, ram_writes='CE_Combat[0] status 8 (test-only)', shots=[])
    n = real = 0
    for _ in range(3000):
        if n >= want and real:
            break
        drv.call('frame_step')
        bar = drv.read(BAR_BEAT, 2, True)
        b = [drv.read(BEATS + 2 * (bar + i), 2, True) for i in range(4)]
        clock = drv.read(XA, 4, True)
        st = T.side_state(drv.rt(T.COMBAT, 32), 0)
        if st['status'] != 8:
            break
        starts = [(b[2] + b[3]) // 2] + ([(b[1] + b[2]) // 2] if level == 2 else [])
        hit = next((t for t in starts if 1 <= clock - t <= 5), None)
        if hit is not None and n < want:
            name = drv.shot(f'pulse_shot_{obj}_{level}_{n}', HERE).name
            rec['shots'].append(dict(file=name, clock=clock, pulse=hit, beats=b, kind='false'))
            n += 1
        elif not real and 0 <= clock - b[3] <= 2:
            name = drv.shot(f'pulse_shot_{obj}_{level}_real', HERE).name
            rec['shots'].append(dict(file=name, clock=clock, beats=b, kind='real 4th beat'))
            real = 1
    drv.call('continue')
    (HERE / f'pulse_shots_{obj}_{level}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps(rec, indent=1))


if __name__ == '__main__':
    args = sys.argv[1:]
    want = 4
    if '--shots' in args:
        i = args.index('--shots')
        want = int(args[i + 1])
        del args[i:i + 2]
    main(int(args[0]), int(args[1]), want)
