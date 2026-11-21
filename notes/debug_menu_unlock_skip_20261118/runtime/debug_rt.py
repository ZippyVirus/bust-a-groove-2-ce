"""Options > DEBUG paging / UNLOCK ALL / STAGE SKIP runtime checks (NEW CE test driver, 2026-11-18).

Cold boots of the isolated test image in this task's own DuckStation (MCP 2462, empty private card), real pad
input, no save states, no RAM writes. Results in debug_rt.json, screenshots in shots/.

    set FIX_IMAGE=debug-menu-20261118 & python debug_rt.py [case ...]
"""
import json, os, sys, time
from pathlib import Path
MINE = Path(__file__).resolve().parent
ROOT = MINE.parents[2]
os.environ.setdefault('DUCKSTATION_MCP_URL', 'http://127.0.0.1:2462/mcp')
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests' / os.environ.get('FIX_IMAGE', 'debug-menu-20261118'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
SH = MINE / 'shots'; SH.mkdir(exist_ok=True)
OUT = MINE / 'debug_rt.json'
RESULTS = json.loads(OUT.read_text()) if OUT.exists() else {}

PAGE_STATE, ROW, MARKER = 0x8009E58C, 0x80191AD5, 0x8002ED48
DEBUG_RAM = 0x800527FC                   # CPU P1, CPU P2, STAGE SKIP (Studio = linked: vacated VsNames slot)
SKIP_ENABLED = 0x801CC4D4                # g_StageSkipEnabled (Game Flow BSS)
PHASE, ROUTE_NODE, CLEARED_COUNT = 0x8005E7B8, 0x8005FC7C, 0x8005FB61
BODY_PAGE = 0x800A603C                   # debug_page.c static `page` (decomp/options/debug_page_import.json)


def save_bytes():
    ptr = 0x800548CC                     # linked g_Save (the Options pointer word 800A37E0 reads this in Options)
    b = drv.rt(ptr, 0x94)
    return dict(ptr=hex(ptr), unlocks=b[0x17:0x1F].hex(), cleared=b[0x1F:0x3F].hex(), routes=b[0x41:0x45].hex(),
                tweaks=b[0x45:0x48].hex())


def page():
    return dict(state=read(STATE), page=read(PAGE_STATE, 1), popup=read(PAGE_STATE + 1, 1),
                choice=read(PAGE_STATE + 3, 1), row=read(ROW, 1), body_page=drv.rt(BODY_PAGE, 1)[0],
                ram=raw(DEBUG_RAM, 3).hex())


def debug_page():
    """Title > OPTIONS > DEBUG (main row 4)."""
    drv.options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', 1.0)
    assert read(PAGE_STATE, 1) == 3, page()


def to_page(n):
    drv.options_row(0)
    if drv.rt(BODY_PAGE, 1)[0] != n:
        tap('Cross', .4)                 # arm
        tap('Right', .4)
        tap('Cross', .4)                 # disarm
    assert drv.rt(BODY_PAGE, 1)[0] == n, page()


def case_layout():
    boot(speed=2)
    debug_page()
    out = dict(enter=page(), shots=[shot('p1_enter', SH).name])
    tap('Cross', .4)                     # arm PAGE
    out['armed'] = page(); out['shots'].append(shot('p1_armed', SH).name)
    tap('Right', .5)
    out['page2'] = page(); out['shots'].append(shot('p2_armed', SH).name)
    tap('Down', .4)                      # disarms, row 1
    out['page2_row1'] = page(); out['shots'].append(shot('p2_row1', SH).name)
    tap('Up', .3); tap('Up', .4)         # wraps to row 2 (STAGE SKIP)
    out['page2_wrap'] = page()
    tap('Triangle', 1.0)                 # leaves DEBUG
    out['back'] = page()
    return out


def case_unlock():
    boot(speed=2)
    out = dict(before=save_bytes())
    debug_page(); to_page(1); drv.options_row(1)
    out['shots'] = [shot('unlock_before', SH).name]
    tap('Cross', .8)
    out['after'] = save_bytes(); out['page'] = page()
    out['shots'].append(shot('unlock_done', SH).name)
    tap('Triangle', 1.0); tap('Triangle', 1.5)
    out['title_state'] = read(STATE)
    out['shots'].append(shot('unlock_title', SH).name)
    one_player()
    time.sleep(1.5)
    out['shots'].append(shot('unlock_select', SH).name)
    return out


def skip_match(enable):
    boot(speed=2)
    out = {}
    if enable:
        debug_page(); to_page(1); drv.options_row(2)
        tap('Cross', 1.0)                # open the box (OFF highlighted)
        out['box'] = page(); out['shots'] = [shot('skip_box', SH).name]
        tap('Up', .4)                    # ON
        out['box_on'] = page(); out['shots'].append(shot('skip_box_on', SH).name)
        tap('Cross', .8)
        out['stored'] = page(); out['shots'].append(shot('skip_on', SH).name)
        tap('Triangle', 1.0); tap('Triangle', 1.5)
    one_player()
    choose(0); tap('Cross', 1.0); tap('Cross', 1.0)
    end = time.monotonic() + 120
    while not (read(STATE) == 15 and read(PHASE) == 1):
        if time.monotonic() > end:
            raise RuntimeError('match did not start')
        tap('Cross', .5)                 # map / VS screens
    drv.call('set_speed', speed=1)
    time.sleep(6)
    out['in_match'] = dict(enabled=read(SKIP_ENABLED, 1), node=read(ROUTE_NODE, 1), count=read(CLEARED_COUNT, 1),
                           ram=raw(DEBUG_RAM, 3).hex())
    drv.call('press_button', button='L2', slot=0, duration_frames=40)
    time.sleep(.2)
    tap('Start', .3)
    drv.call('release_button', button='L2', slot=0)
    time.sleep(1.0)
    out['after_skip'] = dict(state=read(STATE), phase=read(PHASE), node=read(ROUTE_NODE, 1),
                             count=read(CLEARED_COUNT, 1), paused=read(0x8005FC07, 1))
    out.setdefault('shots', []).append(shot(f'skip_{int(enable)}_after', SH).name)
    time.sleep(6)
    out['later'] = dict(state=read(STATE), phase=read(PHASE), node=read(ROUTE_NODE, 1), count=read(CLEARED_COUNT, 1))
    out['shots'].append(shot(f'skip_{int(enable)}_later', SH).name)
    return out


def case_skip_off():
    return skip_match(False)


def case_skip_on():
    return skip_match(True)


def case_page1():
    """CPU LEVEL steps on rows 3/4, Cross there launches nothing; STAGE SELECT (row 1) and ENDING VIEWER (row 2)."""
    boot(speed=2)
    debug_page()
    out = {}
    drv.cpu_level(0, 80)
    tap('Cross', .8)
    out['cpu80_cross'] = page()
    drv.cpu_level(1, 40)
    out['cpu'] = page(); out['shots'] = [shot('p1_cpu', SH).name]
    drv.options_row(2)
    tap('Cross', 1.5)
    out['ending_viewer'] = dict(state=read(STATE), marker=read(MARKER, 1))
    wait(STATE, 13, 20); time.sleep(1)
    out['shots'].append(shot('ending_viewer_select', SH).name)
    boot(speed=2)
    debug_page()
    drv.options_row(1)
    tap('Cross', 2.0)
    wait(STATE, 13, 20); time.sleep(1)
    out['stage_select'] = dict(state=read(STATE), marker=read(MARKER, 1))
    out['shots'].append(shot('stage_select', SH).name)
    return out


CASES = dict(layout=case_layout, unlock=case_unlock, skip_off=case_skip_off, skip_on=case_skip_on,
             page1=case_page1)

if __name__ == '__main__':
    for name in sys.argv[1:] or list(CASES):
        try:
            RESULTS[name] = CASES[name]()
        except Exception as e:                     # record and continue with the next case
            RESULTS[name] = dict(error=repr(e))
        print(name, json.dumps(RESULTS[name]), flush=True)
        OUT.write_text(json.dumps(RESULTS, indent=1) + '\n', newline='\n')
