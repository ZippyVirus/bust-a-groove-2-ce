"""Ordinary ONE PLAYER campaign smoke test on the parry-reflect test image (docs/PORTING_BAG1.md s9): cold boot,
ONE PLAYER, pick a ported character (default Hamm, select object 19), confirm, and wait for the first campaign match
(game state 15) with beats advancing; a screenshot. Task-owned DuckStation (port 2397), private card copy.

    python campaign_rt.py [object] [R1 presses]
"""
import json, os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[1]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('REFLECT_MCP_URL', 'http://127.0.0.1:2397/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/port-parry-reflect'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv

obj = int(sys.argv[1]) if len(sys.argv) > 1 else 19
presses = int(sys.argv[2]) if len(sys.argv) > 2 else 0
boot(speed=2); one_player(); time.sleep(1)
choose(obj)
for _ in range(presses):
    tap('R1', .5)
packed = raw(PACKED, 2).hex()
tap('Cross', 1.0); tap('Cross', 1.5)
end = time.monotonic() + 150; seen = []
while time.monotonic() < end:
    st = read(STATE); seen.append(st)
    if st == 15 and read(0x8005F7C0, 2) > 4:
        break
    if st in (13, 26, 27, 28):          # select / map screens: confirm onwards
        tap('Cross', 1.0)
    time.sleep(.5)
b0 = read(0x8005F7C0, 2); time.sleep(4); b1 = read(0x8005F7C0, 2)
shots = MINE / 'runtime' / 'shots'; shots.mkdir(parents=True, exist_ok=True)
p = shot(f'campaign_obj{obj}', shots)
res = dict(image=str(drv.CUE), endpoint=drv.URL, object=obj, presses=presses, packed_at_select=packed,
           states=sorted(set(seen)), state=read(STATE), beats=[b0, b1], shot=p.name,
           ok=read(STATE) == 15 and b1 > b0)
(MINE / 'runtime' / f'campaign_obj{obj}.json').write_text(json.dumps(res, indent=1) + '\n')
print(res)
call('set_speed', speed=1)
