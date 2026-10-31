"""Gas-O's stage preview on the Debug Stage Select ring (slot 15): screenshot only, no match.

    DUCKSTATION_MCP_URL=... BAG2CE_CANDIDATE=... python preview_check.py
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from drv import *

OUT = HERE/'fixes'
OUT.mkdir(exist_ok=True)
boot()
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8); assert read(0x8009E58C, 1) == 3
options_row(0)
tap('Cross', 1); wait(0x8005E7B4, 13); time.sleep(1)
choose(21)
for _ in range(10):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .8)
for _ in range(18):
    if read(0x80096F56, 1) == 15:
        break
    tap('Right', .35)
assert read(0x80096F56, 1) == 15
time.sleep(1.5)
print(shot('stage_preview_gaso', OUT))
call('shutdown_system', save_resume_state=False)
