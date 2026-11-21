"""Is RAM 800A7600..800A7F00 (after the Select Extension package, row 40 at 80098000 + 0xF574 = 800A7574, before CE Select
Assets at 800A8000) unused while the select runs? NEW CE probe (2026-11-19, a home for more SOUNDTRACK code): a canary
pattern is written at the select's start and read back at each step, for the VERSUS select (Debug Stage Select path
and its stage select, through the exit fade into the match load) and for the SOUNDTRACK screen. Writes ram_canary.json.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python ram_canary.py
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
import arcade_rt as A
from arcade_rt import read, tap, boot, wait, options

LO, HI = (int(sys.argv[1], 16), int(sys.argv[2], 16)) if len(sys.argv) > 2 else (0x800A7600, 0x800A7F00)   # 2026-11-19 round 5: wider
PATTERN = bytes((i * 37 + 11) & 0xFF for i in range(HI - LO))
pat = ME / 'canary.bin'
pat.write_bytes(PATTERN)


def plant():
    A.call('write_memory', address=hex(LO), data=PATTERN.hex())


def intact():
    got = A.drv.rt(LO, HI - LO)
    diff = [i for i in range(len(got)) if got[i] != PATTERN[i]]
    return dict(ok=not diff, changed=len(diff), first=hex(LO + diff[0]) if diff else None)


out = {}
# VERSUS through Debug Stage Select (VS presentation)
boot(speed=3)
options()
for _ in range(4):
    tap('Down', .15)
tap('Cross', .8)
A.drv.cpu_level(0, 80)
A.drv.cpu_level(1, 80)
A.drv.options_row(1)
tap('Cross', .6)
wait(A.STATE, 13)
time.sleep(.5)
plant()
out['vs_after_plant'] = intact()
for _ in range(10):
    if read(0x80096CBC) == 3:
        break
    tap('Cross', .8)
time.sleep(1.0)
out['vs_stage_select'] = intact()
for _ in range(6):
    tap('Right', .4)
out['vs_after_ring'] = intact()
tap('Cross', .2)
for k in range(12):
    time.sleep(.25)
    if read(A.STATE, 4) != 13:
        break
out['vs_at_exit'] = dict(state=read(A.STATE, 4), **intact())
# SOUNDTRACK screen
import st
boot(speed=3)
st.to_sound_options(0)
st.open_soundtrack()
time.sleep(.3)
plant()
time.sleep(2.0)
out['st_entered'] = intact()
tap('Cross', 1.2)
tap('Down', .5)
tap('Square', 2.0)
tap('Square', 1.5)
tap('Triangle', 1.0)
for _ in range(5):
    tap('Right', .4)
out['st_after_use'] = intact()
print(json.dumps(out))
(ME / (sys.argv[3] if len(sys.argv) > 3 else 'ram_canary.json')).write_text(json.dumps(out, indent=1) + '\n')
