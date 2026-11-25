"""Start the match from the saved stage-select state and capture the intro: screenshot + TV rect per sample."""
import json, os, sys, time
from pathlib import Path
OUT = Path(__file__).resolve().parent / os.environ.get('STEP_OUT', 'fix')
OUT.mkdir(exist_ok=True)
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2511/mcp'
sys.path.insert(0, r'C:\Bust a Groove 2 CE\.claude\worktrees\interesting-driscoll-d84118\notes\gaso_port\runtime')
import drv

slot, count, gap, tag = int(sys.argv[1]), int(sys.argv[2]), float(sys.argv[3]), sys.argv[4]
drv.call('load_state', slot=slot)
time.sleep(.5)
drv.tap('Cross', .3)
t0 = time.monotonic()
log = []
while drv.state() == 13 and time.monotonic() - t0 < 30:
    time.sleep(.3)
for i in range(count):
    rect = drv.raw(0x801E4690, 10).hex()
    p = drv.shot(f'{tag}{i:02d}', OUT)
    log.append({'i': i, 't': round(time.monotonic() - t0, 1), 'rect_801E4690': rect, 'state': drv.state()})
    print(log[-1], flush=True)
    time.sleep(gap)
(OUT / f'{tag}_log.json').write_text(json.dumps(log, indent=1))
