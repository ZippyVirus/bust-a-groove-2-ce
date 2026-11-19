"""Screenshot of the VS stage select (Debug Stage Select, both sides CPU) for the SOUNDTRACK-on-stage-select layout
(2026-11-19). NEW CE driver. Leaves the screen on the stage select; prints the select state.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python stage_shot.py
"""
import sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
import arcade_rt as A
from arcade_rt import read, tap, shot, boot, wait, options

boot(speed=3)
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
A.drv.cpu_level(0, 80)
A.drv.cpu_level(1, 80)
A.drv.options_row(1)
tap('Cross', 1)
wait(A.STATE, 13)
time.sleep(1)
for _ in range(10):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .8)
time.sleep(1.5)
print('select state', read(0x80096CBC), 'ring slot', read(0x80096F56, 1))
shot('stage_select_vs', ME / 'shots')
