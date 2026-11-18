"""Robo-Z final-fight pool entries (NEW CE test driver, 2026-11-17).

Cold boot, real pad input on DuckStation MCP (own instance, port 2421). Options > TWEAKS > RIVALS:
RANDOM SELECT on, CHARACTER POOL: Robo-Z's cell, Gold on by default, the last Robo-Z cannot be
removed, Robo-Z (1G) added with R1, Gold removed. Back to the title, ONE PLAYER: the refill on the
first select frame puts the chosen Robo-Z on the boss nodes 7/12/15 only.

    set FIX_IMAGE=robo-z-pool-20261117; python pool_rt.py
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent; ROOT = HERE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2421/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'robo-z-pool-20261117'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv
from drv import boot, options, rivals, pool, choose, tap, read, rt, call, shot, wait, options_row
SH = HERE / 'shots'; SH.mkdir(exist_ok=True)
SAVE = 0x800548CC                    # expanded save (linked address; read raw)
ROUTE = 0x800526AC                   # g_RouteTable (Studio address; drv.read relinks)
ROUTE_INDEX = 0x8005FB50
OUT = {}


def save():
    return rt(SAVE, 148)


def poolmask():
    """select_pool.c pool_load (2026-11-17 layout) from the live save block."""
    s = save(); v = s[0x91]
    raw = s[0x45] | s[0x46] << 8 | (s[0x47] & 0xC0) << 10
    m = (raw & ~64) | (raw & 64) << 12
    if v & 3 == 3:
        m |= (v & 0x20) << 20 | (v & 12) << 17 | (v & 16) << 18 | (v & 0x40) << 15 | (s[0x3A] & 0x3F) << 26
    else:
        m &= ~(1 << 11)
    m ^= 0x7BF
    m = (m & ~(1 << 6 | 1 << 11)) | (m >> 11 & 1) << 24
    if v & 3 != 3 or not s[0x3A] & 0x40 or not m & (1 << 11 | 1 << 31):
        m |= 1 << 11
    return m


def robo(m):
    return dict(gold=bool(m >> 11 & 1), first_groove=bool(m >> 31 & 1))


def step(name, **extra):
    m = poolmask()
    OUT[name] = dict(pool=hex(m), **robo(m), byte3a=hex(save()[0x3A]), **extra)
    print(name, OUT[name], flush=True)
    shot(name, SH)


boot()
options(); call('set_speed', speed=1); rivals()
tweak = rt(SAVE + 0x47, 1)[0]
if not tweak & 0x10:
    options_row(0)
    for key in ('Right', 'Cross', 'Left'):
        tap(key, .5)
        if rt(SAVE + 0x47, 1)[0] & 0x10:
            break
OUT['random_select'] = bool(rt(SAVE + 0x47, 1)[0] & 0x10)
pool()
OUT['unlocked'] = hex(read(0x80096CCC))
step('pool_open')
choose(11)
step('cursor_gold', cursor=drv.cursor())
tap('Cross', .6)                       # Gold is the only Robo-Z: refused
step('remove_last_gold_refused')
tap('R1', .6)                          # the editor's entries: 01 Gold, 02 Robo-Z (1G)
step('cursor_first_groove')
tap('Cross', .6)
step('added_first_groove')
tap('L1', .6)
tap('Cross', .6)
step('removed_gold')
tap('R1', .6)
tap('Cross', .6)                       # the last Robo-Z again: refused
step('remove_last_first_groove_refused')
tap('Triangle', 2.0)
OUT['left_editor_state'] = read(0x8005E7B4)
# back to the title, then ONE PLAYER
for _ in range(12):
    if read(0x8005E7B4) == 7:
        break
    tap('Triangle', 1.0)
wait(0x8005E7B4, 7, 30); time.sleep(1)
tap('Cross', 1.5)
for _ in range(12):
    if read(0x8005E7B4) == 13:
        break
    tap('Cross', 1.2)
wait(0x8005E7B4, 13, 20); time.sleep(2)
index = read(ROUTE_INDEX, 1)
row = drv.raw(ROUTE + index * 17, 17)
OUT['route_index'] = index
OUT['route_row'] = list(row)
OUT['final_nodes'] = [row[7], row[12], row[15]]
OUT['robo_elsewhere'] = [n for n in range(17) if n not in (7, 12, 15, 16) and row[n] in (11, 38)]
shot('one_player_select', SH)
print(json.dumps(OUT, indent=1))
(HERE / 'pool_rt.json').write_text(json.dumps(OUT, indent=1))
