"""Cold boot the image, ONE PLAYER, first character, confirm, and wait for the first campaign match
(state 15) with beats advancing. Output campaign_boot.json and a screenshot."""
import json, os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[1]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2381/mcp')
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa
import drv
boot(speed=2); one_player(); time.sleep(1)
tap('Cross', 1.0); tap('Cross', 1.5)
end = time.monotonic() + 120; seen = []
while time.monotonic() < end:
    st = read(STATE); seen.append(st)
    if st == 15 and read(0x8005F7C0, 2) > 4:
        break
    time.sleep(.5)
b0 = read(0x8005F7C0, 2); time.sleep(4); b1 = read(0x8005F7C0, 2)
p = shot("campaign_boot", MINE / "shots")
res = dict(image=str(drv.CUE), states=sorted(set(seen)), state=read(STATE), beats=[b0, b1], ok=read(STATE) == 15 and b1 > b0)
(MINE / "campaign_boot.json").write_text(json.dumps(res, indent=1) + '\n'); print(res)
call('set_speed', speed=1)
