"""Screenshots of the P4 group B transformations (NEW CE 2026-11-22). Test-only RAM writes, recorded in the output:
the probe gives P1 (a human that presses nothing) the transformation status of P2's module (status 7, the given
level, 4 commands, owner P2) once the match dances, as a landed hit would, and screenshots the row while a command is
transformed. P2 is the character at CPU 40. Use the match harness's setup (trap_probe).

    python notes/combat_rebalance_20261117/runtime/xform_shots.py OBJ LEVEL [LEVEL ...]
Writes runtime/xform_shot_<obj>_<level>_<n>.png and xform_shots_<obj>.json.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv


def give(level):
    b = T.COMBAT
    # status 7, level, 4 commands, budget 0, purify 0, owner 1, fx = P2's module (2), kd 0
    drv.call('write_memory', address=hex(b + 10), data=bytes([7, level, 4, 0, 1]).hex())
    drv.call('write_memory', address=hex(b + 4), data='0000')
    drv.call('write_memory', address=hex(b + 8), data='0200')
    drv.call('write_memory', address=hex(b + 2), data='c800')    # groove points 200: the top command level (Phase 3)


def main(obj, levels):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    rec = dict(obj=obj, characters=[drv.rt(drv.read(0x80060E30 + 8 * s) + 4, 1)[0] for s in (0, 1)], shots=[],
               ram_writes='CE_Combat[0] status 7 / level / 4 commands / owner P2 / fx 2, progress 200 (test-only)', log=[])
    for level in levels:
        give(level)
        n, end = 0, time.monotonic() + 60
        while time.monotonic() < end and n < 3:
            v = T.side_state(drv.rt(T.COMBAT, 32), 0)
            cid = drv.read(0x8005FC18 + 2, 2)
            if v['status'] == 7 and v['purify'] & 1 and cid:
                time.sleep(.4)                            # into the command, so a wobble has moved
                rec['shots'].append(str(drv.shot(f'xform_shot_{obj}_{level}_{n}', HERE).name))
                rec['log'].append(dict(level=level, command=cid, replaced=v['key'], state=v))
                n += 1
                time.sleep(1.2)
            time.sleep(.1)
    (HERE / f'xform_shots_{obj}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps(rec, indent=1))


if __name__ == '__main__':
    main(int(sys.argv[1]), [int(a) for a in sys.argv[2:]])
