"""Screenshots of the P4 group C interference (NEW CE 2026-11-22), and of Gravity's row since it moved into Pander's
module (--status 3). Test-only RAM writes, recorded in the output: the probe gives P1 (a human that presses nothing)
the status of P2's module (status 8, or --status, the given level, 4 commands, owner P2) once the match dances, as a
landed hit would, and takes a burst of screenshots of the row while it shows (a burst catches the false 4th-beat
pulses, which last 8 ticks). P2 is the character at CPU 40. Uses the match harness's setup (trap_probe).

    python notes/combat_rebalance_20261117/runtime/interfere_shots.py OBJ LEVEL [LEVEL ...] [--status 3]
Writes runtime/jam_shot_<obj>_<level>_<n>.png and jam_shots_<obj>.json.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
STATUS = 8


def give(level):
    b = T.COMBAT
    # status, level, 4 commands, budget 0, purify 0, owner 1, fx = P2's module (2), kd 0
    drv.call('write_memory', address=hex(b + 10), data=bytes([STATUS, level, 4, 0, 1]).hex())
    drv.call('write_memory', address=hex(b + 4), data='0000')
    drv.call('write_memory', address=hex(b + 8), data='0200')
    drv.call('write_memory', address=hex(b + 2), data='c800')    # groove points 200: long commands (Phase 3)


def showing(v):
    return v['status'] == STATUS and (STATUS != 8 or v['purify'] & 2)


def main(obj, levels):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    rec = dict(obj=obj, status=STATUS, characters=[drv.rt(drv.read(0x80060E30 + 8 * s) + 4, 1)[0] for s in (0, 1)],
               shots=[], ram_writes=f'CE_Combat[0] status {STATUS} / level / 4 commands / owner P2 / fx 2, progress 200 '
                                    '(test-only)', log=[])
    for level in levels:
        give(level)
        n, end = 0, time.monotonic() + 60
        while time.monotonic() < end and n < 12:
            v = T.side_state(drv.rt(T.COMBAT, 32), 0)
            cid = drv.read(0x8005FC18 + 2, 2)
            if showing(v) and cid:
                for _ in range(6):                        # a burst: the pulses last 8 ticks
                    rec['shots'].append(str(drv.shot(f'jam_shot_{obj}_{level}_{n}', HERE).name))
                    rec['log'].append(dict(level=level, command=cid, state=v))
                    n += 1
                    time.sleep(.09)
                time.sleep(1.0)
            elif v['status'] != STATUS and n:
                break
            time.sleep(.05)
    (HERE / f'jam_shots_{obj}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps({k: rec[k] for k in ('obj', 'status', 'characters', 'shots')}, indent=1))


if __name__ == '__main__':
    args = sys.argv[1:]
    if '--status' in args:
        i = args.index('--status')
        STATUS = int(args[i + 1])
        del args[i:i + 2]
    main(int(args[0]), [int(a) for a in args[1:]])
