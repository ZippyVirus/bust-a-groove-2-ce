"""Where is a dancer? (NEW CE 2026-11-22, user: the orb aura and the Rebel's Guard swirl stay on the dancer's starting
pad.) Cold boot, VERSUS, both sides CPU 100; once dancing, samples per side every ~0.5 s: the actor's position
(+0x810 x, +0x818 z), the foot (+0x80C) and chest (+0x80B) node translations (nodes *(+0x28), stride 0xB0, +0x40) and the
stage frame's translation (+0x14C4 MATRIX t). Tells whether the node translations already include the dancer's travel.

    python notes/combat_rebalance_20261117/runtime/dancer_pos_probe.py [P1_OBJ] [P2_OBJ] [--samples 40]
"""
import json, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv


def sample(s):
    a = drv.read(0x80060E30 + 8 * s)
    nodes = struct.unpack('<I', drv.rt(a + 0x28, 4))[0]
    foot, chest = drv.rt(a + 0x80C, 1)[0], drv.rt(a + 0x80B, 1)[0]
    node = lambda n: struct.unpack('<3i', drv.rt(nodes + n * 0xB0 + 0x40, 12))
    st = struct.unpack('<9h2x3i', drv.rt(a + 0x14C4, 32))
    return dict(pos=(struct.unpack('<i', drv.rt(a + 0x810, 4))[0], struct.unpack('<i', drv.rt(a + 0x818, 4))[0]),
                foot=node(foot), chest=node(chest), stage_t=st[9:])


def main(p1, p2, samples):
    T.harness_match(p1, p2, [100, 100])
    drv.call('set_speed', speed=1)
    T.wait_dancing()
    log = []
    for _ in range(samples):
        row = [sample(s) for s in (0, 1)]
        log.append(row)
        print(json.dumps(row), flush=True)
        time.sleep(.5)
    (HERE / f'dancer_pos_{p1}_{p2}.json').write_text(json.dumps(log, indent=1))


if __name__ == '__main__':
    a = sys.argv[1:]
    pos = [int(x) for x in a if x.isdigit()]
    main(pos[0] if pos else 0, pos[1] if len(pos) > 1 else 7, int(a[a.index('--samples') + 1]) if '--samples' in a else 40)
