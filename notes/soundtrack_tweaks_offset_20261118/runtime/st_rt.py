"""TWEAKS > SOUNDTRACK native rows: JP bit in the Tweaks byte, XA theme, card round trip (NEW CE test driver, 2026-11-18).

Task-owned DuckStation C:/workspace/ds_soundtrack_offset_20261118 (MCP 2474, private card that starts empty), image
BAG2_build/tests/soundtrack-offset-20261118. Cold boots, real pad input, no save states, no RAM writes.

    python st_rt.py set      # boot, COMET -> JP (g_Save+0x47 bit 3, +0x37 untouched), MEMORY CARD > SAVE DATA > YES
    python st_rt.py check    # cold boot: card loaded bit, then DEBUG STAGE SELECT on Comet's stage: XA track 18 plays
    python st_rt.py us       # cold boot: COMET -> US (RAM only), same match: XA track 2 plays (control)
Results <mode>_results.json, screenshots shots/.
"""
import json, os, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = 'http://127.0.0.1:2474/mcp'
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/soundtrack-offset-20261118')
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
from css import *            # noqa: F401,F403
import drv
HERE = Path(__file__).resolve().parent     # css/drv export their own HERE

MODE = sys.argv[1]
SHOTS = HERE / 'shots'; SHOTS.mkdir(exist_ok=True)
SAVE = 0x800548CC                       # linked g_Save (expanded 0x94 layout)
PAGE_STATE, ROW, TRACK = 0x8009E58C, 0x80191AD5, 0x8008A350
COMET_STAGE, COMET_BIT, US_TRACK, JP_TRACK = 2, 0x08, 2, 18
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'endpoint': drv.URL, 'checks': []}


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info, flush=True)


def snap(name):
    p = shot(f'{MODE}_{name}', SHOTS); RESULTS.setdefault('shots', []).append(p.name)


def finish():
    (HERE / f'{MODE}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n', newline='\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def save_bytes():
    b = rt(SAVE, 0x94)
    return dict(plus37=b[0x37], plus47=b[0x47], plus3b=b[0x3B], cleared=b[0x1F:0x3F].hex(), version=b[0x91])


def soundtrack_comet(jp):
    options()
    for _ in range(3):
        tap('Down', .15)
    tap('Cross', .8); drv.options_row(0); tap('Cross', .8); time.sleep(.6)
    check('SOUNDTRACK page', read(PAGE_STATE, 1) == 2, page=read(PAGE_STATE, 1))
    drv.options_row(2)                                   # COMET
    tap('Cross', 1.0)
    snap('box_open')
    tap('Down' if jp else 'Up', .5); tap('Cross', 1.0)
    snap('comet_jp' if jp else 'comet_us')
    for _ in range(4):
        if read(PAGE_STATE, 1) == 0:
            break
        tap('Triangle', 1.2)


def comet_match():
    """DEBUG > STAGE SELECT (58b40b9 rows: STAGE SELECT row 0), cursor character, Comet's stage; samples the XA track."""
    drv.options_row(4); tap('Cross', .8)
    check('DEBUG page', read(PAGE_STATE, 1) == 3, page=read(PAGE_STATE, 1))
    drv.options_row(0); tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    for _ in range(10):
        if read(SELECT) == 3:
            break
        tap('Cross', .8)
    for _ in range(30):
        if read(0x80096F59, 1) == COMET_STAGE:
            break
        tap('Right', .35)
    check("stage ring on Comet's stage", read(0x80096F59, 1) == COMET_STAGE, stage=read(0x80096F59, 1))
    snap('stage')
    tap('Cross', .3)
    tracks, end = [], time.monotonic() + 90
    while time.monotonic() < end:
        t = read(TRACK, 2, True)
        if not tracks or tracks[-1] != t:
            tracks.append(t); print('track', t, flush=True)
        if t in (US_TRACK, JP_TRACK) and len(tracks) > 1:
            time.sleep(6); break
        time.sleep(.25)
    snap('match')
    return tracks


if MODE == 'set':
    boot(speed=2)
    before = save_bytes(); RESULTS['before'] = before
    soundtrack_comet(True)
    after = save_bytes(); RESULTS['after'] = after
    check('COMET JP sets g_Save+0x47 bit 3', after['plus47'] == before['plus47'] | COMET_BIT, before=before['plus47'], after=after['plus47'])
    check('cleared[24] (+0x37) untouched', after['plus37'] == before['plus37'], before=before['plus37'], after=after['plus37'])
    check('nothing else in cleared[] changed', after['cleared'] == before['cleared'])
    drv.options_row(1); tap('Cross', 1.0)                # MEMORY CARD
    snap('card_menu')
    tap('Cross', 1.5)                                    # SAVE DATA
    snap('save_prompt')
    tap('Up', .6); tap('Cross', 1.0)                     # YES
    time.sleep(8)
    snap('save_result')
    tap('Cross', 1.0)
    RESULTS['after_save'] = save_bytes()
    finish()
    call('shutdown_system', save_resume_state=False)
elif MODE in ('check', 'us'):
    boot(speed=2)
    time.sleep(1)                                        # card read before the title (boot waits for state 7)
    loaded = save_bytes(); RESULTS['loaded'] = loaded
    if MODE == 'check':
        check('card load: COMET JP bit at +0x47', loaded['plus47'] & COMET_BIT == COMET_BIT, value=loaded['plus47'])
        check('card load: cleared[24] still 0', loaded['plus37'] == 0, value=loaded['plus37'])
        options()
    else:
        soundtrack_comet(False)
        check('COMET US clears +0x47 bit 3', save_bytes()['plus47'] & COMET_BIT == 0, value=save_bytes()['plus47'])
    tracks = comet_match(); RESULTS['tracks'] = tracks
    want, other = (JP_TRACK, US_TRACK) if MODE == 'check' else (US_TRACK, JP_TRACK)
    check(f"Comet's stage plays XA track {want}", want in tracks and other not in tracks, tracks=tracks)
    finish()
    call('shutdown_system', save_resume_state=False)
