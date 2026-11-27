"""Fever close-up targets (RECIPES.md 5b): BAG2 head / chest node y vs the hip height, on a running match.
Reads each dancer: hip +0x1538, standing y +0x1528, node array *(actor+0x28), head index +0x80A, chest +0x80B,
node translation y at +0x44 (stride 0xB0). Writes node_sign.json."""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT / 'notes/combat_rebalance_20261117/runtime'))
import trap_probe as T
drv = T.drv
out = []
T.harness_match(0, 7, [100, 100]); drv.call('set_speed', speed=1); T.wait_dancing(); time.sleep(3)
for k in range(5):
    for s in (0, 1):
        actor = drv.read(0x80060E30 + 8 * s, 4)
        a = lambda o, n=4, sg=True: int.from_bytes(drv.rt(actor + o, n), 'little', signed=sg)
        nodes = a(0x28, 4, False)
        head, chest = a(0x80A, 1, False), a(0x80B, 1, False)
        ny = lambda i: int.from_bytes(drv.rt(nodes + i * 0xB0 + 0x44, 4), 'little', signed=True)
        out.append(dict(side=s, hip=a(0x1538), stand=a(0x1528), head=head, chest=chest, head_y=ny(head), chest_y=ny(chest),
                        pos_y=a(0x814)))
    time.sleep(1.5)
(HERE / 'node_sign.json').write_text(json.dumps(out, indent=1))
for r in out[:4]: print(r)
