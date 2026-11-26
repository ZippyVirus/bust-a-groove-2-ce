"""Bursts of HUD screenshots with P1's meter held at two full circles (NEW CE 2026-11-22, the glow round). Test-only
RAM writes, recorded in the output: CE_Combat[0].meter = capacity and MatchSide[0].attack_stock = 2 before every shot. P2 is the character at
CPU 40; P1 is a human that presses nothing.

    python notes/combat_rebalance_20261117/runtime/glow_shots.py TAG [OBJ] [--status S LEVEL]
--status gives P1 that status from P2's module first (as interfere_shots.py), e.g. 6 1 with OBJ 1 (Strike's trap).
Writes runtime/glow_<tag>_<n>.png and glow_<tag>.json.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
CAP = json.loads((HERE.parents[2] / 'tools/combat/combat_tuning.json').read_text())['meter']['capacity'] * 256


def main(tag, obj, status):
    T.harness_match(0, obj, [None, 40])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    rec = dict(tag=tag, obj=obj, status=status, ram_writes=f'CE_Combat[0].meter = {CAP}, MatchSide[0].attack_stock = 2 (two circles)', shots=[])
    for k in range(24):
        drv.call('write_memory', address=hex(T.COMBAT), data=CAP.to_bytes(2, 'little').hex())
        drv.write(0x8005FC18 + 0x1B, b'')      # MatchSide[0].attack_stock: two full circles (synced on awards)
        if status and k % 6 == 0:
            b = T.COMBAT
            drv.call('write_memory', address=hex(b + 10), data=bytes([status[0], status[1], 4, 0, 1]).hex())
            drv.call('write_memory', address=hex(b + 8), data='0200')
        rec['shots'].append(drv.shot(f'glow_{tag}_{k}', HERE).name)
        time.sleep(.12)
    (HERE / f'glow_{tag}.json').write_text(json.dumps(rec, indent=1))
    print(json.dumps(rec, indent=1))


if __name__ == '__main__':
    a = sys.argv[1:]
    status = None
    if '--status' in a:
        i = a.index('--status')
        status = (int(a[i + 1]), int(a[i + 2]))
        del a[i:i + 3]
    main(a[0], int(a[1]) if len(a) > 1 else 7, status)
