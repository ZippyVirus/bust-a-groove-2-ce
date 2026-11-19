"""Matrix part 2 (cold boots, private card restored from its backup first): TWEAKS rows and the WIDESCREEN toggle (the
SOUNDTRACK panel in both modes), CHARACTER POOL editor, ENDING VIEWER entry, ordinary 1P select, Practice on Comet's
stage, 1P campaign first match, Kitty-N (1G) with each song forced. Results rt_matrix2.json, shots m2_*."""
import json, shutil, sys, time
from pathlib import Path
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa
import pick_rt

CARD = Path(r'C:\workspace\ds_soundtrack_menu_20261118\memcards\soundtrack_private.mcd')
BACKUP = Path(r'C:\Users\NinSe\AppData\Local\Temp\claude\dc100521c8a1db3d\432a1e9a-136c-44b4-b105-7fa8c67661f5'
              r'\scratchpad\soundtrack_private.orig.mcd')
SAVE = 0x800548CC
R = {}
only = set(sys.argv[1:])


def want(name):
    return not only or name in only


def ws():
    return rt(SAVE + 0x91, 1)[0] >> 7


def back_to_title():
    for _ in range(6):
        if read(STATE, 4) == 7:
            return
        tap('Triangle', 1.2)


if call('get_status').get('state') != 'shutdown':
    call('shutdown_system', save_resume_state=False)
shutil.copyfile(BACKUP, CARD)

if want('tweaks'):
    boot()
    options()
    options_row(3); tap('Cross', 1.2)
    snap('m2_tweaks_rows')
    log(R, 'tweaks', page=read(0x8009E58C, 1), ws_before=ws())
    options_row(2); tap('Cross', 1.0); snap('m2_ws_popup')
    tap('Down', .4); tap('Cross', 1.0)
    w1 = ws()
    if w1 == R['tweaks']['ws_before']:
        tap('Cross', 1.0); tap('Up', .4); tap('Cross', 1.0)
    log(R, 'ws_toggled', ws=ws())
    tap('Triangle', 1.2)                    # back to the main list
    options_row(0); tap('Cross', 1.2)       # SOUND OPTION
    open_soundtrack()
    choose(2); tap('Cross', 1.2); snap(f'm2_panel_ws{ws()}')
    tap('Cross', .8); snap(f'm2_bar_ws{ws()}')
    tap('Triangle', .6); tap('Triangle', 1.0); tap('Triangle', 2.0)
    time.sleep(3)
    log(R, 'panel_other_mode', ws=ws(), state=read(STATE, 4))

if want('pool'):
    boot()
    options()
    options_row(3); tap('Cross', 1.2)       # TWEAKS
    options_row(0); tap('Cross', 1.2)       # RIVALS (row 0 since 2026-11-18)
    log(R, 'rivals_page', page=read(0x8009E58C, 1))
    snap('m2_rivals_page')
    options_row(3); tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    log(R, 'pool_editor', marker=read(MARKER, 1), card=card().hex())
    choose(4); tap('R1', .6); snap('m2_pool_kelly_r1')
    log(R, 'pool_kelly_r1', card=card().hex())
    tap('Triangle', 2); time.sleep(3)
    log(R, 'pool_exit', state=read(STATE, 4))

if want('viewer'):
    boot()
    options()
    for _ in range(4):
        tap('Down', .15)
    tap('Cross', .8)
    options_row(2); tap('Cross', 1); wait(STATE, 13); time.sleep(1.5)
    snap('m2_ending_viewer_select')
    log(R, 'ending_viewer', marker=read(MARKER, 1), card=card().hex())

if want('select1p'):
    boot()
    tap('Cross', 1.5); wait(STATE, 13); time.sleep(1.5)     # title: ONE PLAYER GAME
    choose(4); snap('m2_1p_select_kelly')
    log(R, 'select_1p', marker=read(MARKER, 1), card=card().hex(), game_type=read(0x8005E6A4, 2))
    tap('R1', .6); snap('m2_1p_select_kelly_r1')
    tap('Cross', 2.5); tap('Cross', 2.5)
    end = time.monotonic() + 90
    while time.monotonic() < end and read(XA, 2, signed=True) in (-1, 13, 14, 15):
        time.sleep(.5)
    time.sleep(1.5)
    log(R, 'campaign_first', track=read(XA, 2, signed=True), stage=read(0x8005FB56, 1), song_ram=song_ram()[:8].hex())
    snap('m2_campaign_first')

if want('practice'):
    boot()
    tap('Down'); tap('Down'); tap('Cross', 1.5)            # title: PRACTICE
    wait(STATE, 13); time.sleep(1.5)
    log(R, 'practice_select', game_type=read(0x8005E6A4, 2))
    choose(2); tap('Cross', 2.5); tap('Cross', 2.5)
    for _ in range(30):                                     # the stage ring, as pick_rt.debug_match walks it
        if read(0x80096F56, 1) == 2:
            break
        tap('Right', .45)
    log(R, 'practice_ring', slot=read(0x80096F56, 1))
    tap('Cross', .3)
    end = time.monotonic() + 90
    while time.monotonic() < end and read(XA, 2, signed=True) in (-1, 13, 14, 15):
        time.sleep(.5)
    time.sleep(1.5)
    log(R, 'practice_comet', track=read(XA, 2, signed=True), song_ram=song_ram()[:8].hex())

if want('kitty'):
    for name, w in (('kitty1_us', {12: 0x80 | 100, 13: 0x80 | 0}), ('kitty1_jp', {12: 0x80 | 0, 13: 0x80 | 100})):
        boot()
        r = pick_rt.debug_match(10, w)
        snap(f'm2_{name}')
        log(R, name, **r)

json.dump(R, open(st.ME / f'rt_matrix2{"_" + "_".join(sorted(only)) if only else ""}.json', 'w'), indent=1)
