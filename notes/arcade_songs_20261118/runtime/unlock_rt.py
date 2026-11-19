"""Unlock masks of the main 1P select and the SOUNDTRACK select on one card (2026-11-19; user: Pander must be selectable
in SOUNDTRACK, and SOUNDTRACK / CHARACTER POOL must follow the main select's unlocks). NEW CE test driver.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python unlock_rt.py [one|soundtrack]
Cold boots, real pad input, private card; reads g_SelectScreen (80096CBC) +0x10 unlocked / +0x14 selectable and the save
unlock bytes (+0x17..+0x1E). Results in unlock_rt.json, screenshots in shots/.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
from css import *            # noqa: F401,F403
import drv

SELECT = 0x80096CBC


def masks():
    b = drv.rt(SELECT, 0x18)
    save = drv.rt(0x800548CC, 0x94)
    return dict(unlocked=hex(int.from_bytes(b[0x10:0x14], 'little')), selectable=hex(int.from_bytes(b[0x14:0x18], 'little')),
                save_unlocks=save[0x17:0x1F].hex(), game_type=drv.read(0x8005E7C0, 1) if hasattr(drv, 'read') else None)


def pander_list(r):
    """SOUNDTRACK: Pander's cell, his list (Enka 1 US 100, the Korean song 25), Square plays 211, Square stops."""
    import st
    drv.choose(6); time.sleep(.8)
    tap('Cross', 1.2)
    s = st.st_state(); r['pander_list_ui'] = s['ui']
    weights = []
    for k in range(2):
        if k:
            tap('Down', .6)
        tap('Cross', .9); weights.append(st.st_state()['value'] >> 8); tap('Cross', .9)
    r['pander_weights'] = weights
    drv.shot('unlock_pander_list', ME / 'shots')
    tap('Square', 1.5); r['pander_preview'] = drv.read(0x8008A350, 2, signed=True)
    tap('Square', 1.5); r['pander_after_stop'] = drv.read(0x8008A350, 2, signed=True)
    tap('Triangle', 1.5); r['pander_closed_ui'] = st.st_state()['ui']


def case(name):
    drv.boot(speed=2)
    if name == 'one':
        one_player(); time.sleep(1.5)
    elif name == 'pool':
        options()
        drv.options_row(3); tap('Cross', 1.2)       # TWEAKS
        drv.options_row(0); tap('Cross', 1.2)       # RIVALS
        drv.options_row(3); tap('Cross', 1); drv.wait(0x8005E7B4, 13); time.sleep(1.5)
    else:
        import st
        st.to_sound_options(0); st.open_soundtrack(); time.sleep(1)
    r = dict(case=name, image=str(drv.CUE), marker=drv.read(0x8002ED48, 1), **masks())
    drv.shot(f'unlock_{name}', ME / 'shots')
    if name == 'soundtrack':
        pander_list(r)
    return r


if __name__ == '__main__':
    path = ME / 'unlock_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for n in sys.argv[1:] or ['one', 'soundtrack']:
        r = case(n)
        print(json.dumps(r), flush=True)
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
