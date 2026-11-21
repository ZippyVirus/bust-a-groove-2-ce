"""VERSUS stage select with the SOUNDTRACK song list (2026-11-19, user). NEW CE driver: cold boot, Title > VS, real pad
input on both controllers.

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp & set BAG2CE_CANDIDATE=<build> & python vs_songs_rt.py CASE

Cases:
  list    the ring (Select hint on stages with songs, none elsewhere), Select on Comet's stage opens the box (opening
          frames captured), Square previews the focused song, Circle closes the box with no choice, Circle on the ring
          steps back to the dancers (never a confirm); then Select again, Down, Cross: the stage is decided and the match
          plays the chosen song.
  random  Cross on RANDOM: a random stage and a song of that stage's list (no box: RANDOM has no list).
Results append to vs_songs_rt.json; screenshots in shots/.
"""
import json, struct, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
ROOT = ME.parents[2]
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ROOT / 'notes/soundtrack_menu_20261118/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot, wait
import st
import select_soundtrack as SS

SCREEN, CURSOR, CURSOR2 = 0x80096CBC, 0x80096EFC, 0x80096F3C
XA, GAME_TYPE, STATE = 0x8008A350, 0x8005E6A4, 0x8005E7B4
LISTS = {s: [e['track'] for e in g['entries']] for s, g in SS.stage_lists()}
SHOTS = ME / 'shots'


def screen():
    b = A.drv.rt(SCREEN, 0x28)
    c = A.drv.rt(CURSOR2, 0x20)
    return dict(state=struct.unpack_from('<i', b, 0)[0], exiting=b[0x25], ring=c[0x1A],
                stage=struct.unpack_from('<b', c, 0x1D)[0], cstate=struct.unpack_from('<b', c, 0x1E)[0],
                p1=A.drv.rt(CURSOR + 0x1E, 1)[0], p2=A.drv.rt(CURSOR + 0x3E, 1)[0])


def package():
    s = st.st_state()
    return dict(ui=s['ui'], focus=s['focus'], preview=s['preview'], open=A.drv.rt(st.PKG + 13, 1)[0],
                song_ram=A.drv.rt(A.SONG_RAM, 4).hex())


def to_stage_select():
    boot(speed=3)
    tap('Down', .4); tap('Cross', 1.5)                    # Title > VS
    wait(STATE, 13, 20)
    time.sleep(1.5)
    assert read(GAME_TYPE) == 2, read(GAME_TYPE)
    for side in (0, 1):                                   # each player: dancer, then the difficulty box
        tap('Cross', .8, side)
        tap('Cross', .8, side)
    for _ in range(30):
        if screen()['state'] == 3:
            break
        time.sleep(.3)
    time.sleep(1.2)
    return screen()


def to_stage(want, limit=40):
    for _ in range(limit):
        if screen()['stage'] == want:
            return True
        tap('Right', .45)
    return False


def song_started(seconds=90):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        t = read(XA, 2, signed=True)
        if t not in (-1, 12, 13, 14, 15):
            return t
        time.sleep(.3)
    return None


def case_list():
    out = dict(case='list', image=str(A.drv.CUE))
    out['entry'] = to_stage_select()
    out['entry_pkg'] = package()
    shot('vs_ring_entry', SHOTS)
    # a ring slot without a list (an added stage with one song), if any: no hint there
    seen = []
    for _ in range(40):
        s = screen()
        if seen and s['ring'] == seen[0][0]:
            break
        seen.append((s['ring'], s['stage']))
        if s['stage'] not in LISTS and 'no_list_stage' not in out and 0 <= s['stage'] < 31:
            out['no_list_stage'] = s['stage']
            shot('vs_ring_no_list', SHOTS)
            tap('Select', .8)
            out['no_list_after_select'] = package()
        tap('Right', .45)
    out['ring_walk'] = seen
    # Comet's stage: Select opens the box
    assert to_stage(2)
    shot('vs_ring_comet', SHOTS)
    tap('Select', 0.0)
    for k in range(4):
        shot(f'vs_open_{k}', SHOTS)
        time.sleep(.05)
    time.sleep(1.0)
    out['comet_open'] = dict(**package(), **screen())
    shot('vs_comet_list', SHOTS)
    tap('Down', .6)
    tap('Square', 1.8)
    out['preview'] = dict(xa=read(XA, 2, signed=True), want=LISTS[2][1], **package())
    shot('vs_comet_preview', SHOTS)
    tap('Circle', .2)                                     # closes the box, no choice
    for k in range(3):
        shot(f'vs_close_{k}', SHOTS)
        time.sleep(.05)
    time.sleep(1.2)
    out['after_circle_in_list'] = dict(**package(), **screen(), xa=read(XA, 2, signed=True))
    tap('Circle', 1.5)                                    # on the ring: back to the dancers
    out['after_circle_on_ring'] = screen()
    shot('vs_circle_back', SHOTS)
    # back to the stage select, choose the second song of Comet's stage
    for side in (0, 1):
        if screen()['state'] != 3:
            for _ in range(2):
                if A.drv.rt(CURSOR + 0x1E + 0x20 * side, 1)[0] != 3:
                    tap('Cross', .8, side)
    for _ in range(30):
        if screen()['state'] == 3:
            break
        tap('Cross', .6, 0)
    time.sleep(1.2)
    out['returned'] = screen()
    assert to_stage(2)
    tap('Select', 1.5)
    tap('Down', .6)
    tap('Cross', .6)
    out['chosen'] = dict(**package(), **screen())
    shot('vs_chosen', SHOTS)
    track = song_started()
    out['match_song'] = dict(xa=track, want=LISTS[2][1], song_ram=A.drv.rt(A.SONG_RAM, 4).hex())
    time.sleep(2.5)
    shot('vs_match_intro', SHOTS)
    return out


def case_random():
    out = dict(case='random', image=str(A.drv.CUE))
    to_stage_select()
    last = len(SS.port_registry_ring()) - 1               # RANDOM: the ring's last slot
    for _ in range(40):
        if screen()['ring'] == last:
            break
        tap('Right', .45)
    out['random_slot'] = screen()
    out['random_stage_ids'] = []
    for _ in range(6):                                    # what the cursor's stage id does on RANDOM
        out['random_stage_ids'].append(screen()['stage'])
        time.sleep(.25)
    shot('vs_ring_random', SHOTS)
    tap('Select', .8)
    out['random_after_select'] = package()
    shot('vs_ring_random_after_select', SHOTS)
    if out['random_after_select']['ui']:
        tap('Circle', 1.2)                                # a list opened: close it before deciding
    tap('Cross', .6)
    out['decided'] = screen()
    track = song_started()
    out['match'] = dict(xa=track, song_ram=A.drv.rt(A.SONG_RAM, 4).hex(),
                        lists_with_track=[s for s, t in LISTS.items() if track in t])
    time.sleep(2.5)
    shot('vs_random_intro', SHOTS)
    return out


if __name__ == '__main__':
    path = ME / 'vs_songs_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for name in sys.argv[1:]:
        r = {'list': case_list, 'random': case_random}[name]()
        print(json.dumps(r))
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
