"""Runtime check of the Korean arcade songs (step 8, 2026-11-19) on a cold-booted build (own DuckStation, real pad input).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp
    set BAG2CE_CANDIDATE=<build folder>
    python notes/arcade_songs_20261118/runtime/kr_rt.py CASE...

Cases:
  kr_<stage>        Debug Stage Select, both sides CPU 80, the stage's Korean song forced by its weight byte (every other
                    entry of the group 0x80|0): XA track, the chart Chart_Load took, the slot record and a burst of intro
                    screenshots. kr_heat_full / kr_pander_full also play to the end of the match.
  practice_hiro     Title > PRACTICE as Hiro on Hiro's stage, all Korean entries forced at the title: the g_StageId path of
                    the stage slot (no Debug Stage Select marker).
  select            Options > SOUND OPTION > SOUNDTRACK: open the lists of Bi-O, Pander, Robo-Z, Hiro and Comet (screens),
                    then check the select-only Korean title block in VRAM after browsing every cell.
Results append to kr_rt.json beside this file; screenshots in shots/.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ME.parents[2] / 'tools'))
import arcade_rt as A
from arcade_rt import read, rt, tap, call, shot, boot, wait

SONG_RAM = A.SONG_RAM
# stage: (ring slot, every registry slot of its group, the Korean entry's slot, Korean track)
STAGES = {'heat': (0, (16, 17, 35), 35, 218), 'strike': (5, (25, 26), 26, 178), 'comet': (2, (0, 1, 22, 36), 36, 207),
          'tsutomu': (11, (27, 28), 28, 215), 'kelly': (14, (2, 3, 23, 37), 37, 196), 'shorty': (3, (4, 5, 24, 38), 38, 213),
          'pander': (19, (29, 30), 30, 211), 'kitty': (9, (6, 7, 39), 39, 194), 'hiro': (12, (31, 32), 32, 180),
          'bio': (16, (18, 19, 40), 40, 204), 'capoeira': (7, (33, 34), 34, 212), 'roboz': (17, (20, 21, 41), 41, 217)}
SLOT_ENTRY_TRACK = None


def slot_record():
    """The stage slot's song_titles entry as the built Game Flow has it (symbol from the timing HUD receipt)."""
    import song_title as S
    import timing_display as T
    rec = json.loads(T.RECEIPT.read_text())['symbols']['song_titles']
    _, _, _, (recs, _) = S.title_blocks()
    at = rec + 6 * (len(recs) + S.slot_pad(len(recs)))
    return list(A.drv.raw(at, 6))


def force(weights):
    for s, v in weights.items():
        A.poke(s, v)


def burst(name, n=10, gap=.55):
    for i in range(n):
        shot(f'{name}_{i}', ME / 'shots')
        time.sleep(gap)


def kr_case(stage, full=False):
    ring, slots, want_slot, track = STAGES[stage]
    weights = {s: 0x80 | (100 if s == want_slot else 0) for s in slots}
    boot(speed=3)
    A.start_match(ring, weights)
    got = A.song_started()
    r = dict(case=f'kr_{stage}' + ('_full' if full else ''), image=str(A.drv.CUE), track=got, want=track,
             chart_sections=hex(read(A.SECTIONS)), first_beat=read(A.FIRST_BEAT, 2, signed=True),
             beats=read(A.BEATS, 2, signed=True), slot=slot_record())
    burst(r['case'])
    if full:
        trace, end = [], time.monotonic() + 200
        while time.monotonic() < end:
            b, phase, xa = read(A.BEAT_INDEX, 2, signed=True), read(A.FLOW_PHASE, 4), read(A.XA_PLAYING, 2, signed=True)
            trace.append((b, phase, xa))
            if phase != 1 and len(trace) > 3:
                break
            time.sleep(5)
        r['trace'] = trace
        r['max_beat'] = max(t[0] for t in trace)
    return r


def practice_hiro():
    boot(speed=3)
    time.sleep(1)
    force({s: 0x80 | (100 if s == STAGES[k][2] else 0) for k in STAGES for s in STAGES[k][1]})
    A.drv.practice(8, STAGES['hiro'][0])
    got = A.song_started()
    r = dict(case='practice_hiro', image=str(A.drv.CUE), track=got, want=STAGES['hiro'][3],
             chart_sections=hex(read(A.SECTIONS)), first_beat=read(A.FIRST_BEAT, 2, signed=True),
             beats=read(A.BEATS, 2, signed=True), slot=slot_record(), marker=read(0x8002ED49, 1),
             stage_id=read(0x8005FB56, 2, signed=True))
    burst('practice_hiro')
    return r


def campaign():
    """Title > ONE PLAYER GAME as Kelly, every Korean entry forced at the title: the first route match goes through
    g_StageId (the Debug Stage Select marker is 0) for the slot."""
    boot(speed=3)
    time.sleep(1)
    force({s: 0x80 | (100 if s == STAGES[k][2] else 0) for k in STAGES for s in STAGES[k][1]})
    tap('Cross', 1.5); wait(A.STATE, 13); time.sleep(1.5)
    A.drv.choose(4)
    tap('Cross', 2.5); tap('Cross', 2.5)
    got = A.song_started()
    stage = read(0x8005FB56, 2, signed=True)
    r = dict(case='campaign', image=str(A.drv.CUE), track=got, stage_id=stage, marker=read(0x8002ED49, 1),
             chart_sections=hex(read(A.SECTIONS)), first_beat=read(A.FIRST_BEAT, 2, signed=True),
             beats=read(A.BEATS, 2, signed=True), slot=slot_record())
    burst('campaign')
    return r


def select_case():
    sys.path.insert(0, str(ME.parents[1] / 'soundtrack_menu_20261118/runtime'))
    import st
    import select_soundtrack as SS
    places, (rect, block) = SS.korean_layout()
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    out = dict(case='select', image=str(A.drv.CUE), lists={})
    # (object, name, entries in its list, Korean track): the Korean entry is the last of each group's list
    for obj, name, count, track in ((9, 'bio', 3, 204), (11, 'roboz', 3, 217), (8, 'hiro', 2, 180), (2, 'comet', 4, 207),
                                    (7, 'kitty', 3, 194)):   # Pander's cell is locked on the test card
        A.drv.choose(obj)
        time.sleep(.8)
        tap('Cross', 1.2)                              # open the list
        for _ in range(count - 1):
            tap('Down', .5)
        shot(f'select_{name}', ME / 'shots')
        tap('Triangle', 2.5)                           # Triangle PLAY: the focused entry's own recording
        played = read(A.XA_PLAYING, 2, signed=True)
        tap('Square', 1.5)                             # Square STOP
        out['lists'][name] = dict(state=st.st_state(), preview_track=played, want=track)
        for _ in range(4):                             # Circle closes the list; never press it on the grid
            if st.st_state()['ui'] == 0:
                break
            tap('Circle', 1.0)
        time.sleep(.6)
    for obj in range(24):                              # browse every cell, then read the block back
        try:
            A.drv.choose(obj)
        except Exception as e:                         # locked cells are skipped by choose()'s path search
            out.setdefault('skipped', []).append((obj, str(e)[:60]))
    from PIL import Image
    import numpy as np
    x, y, w, h = rect
    r = call('read_vram_region', x=x, y=y, width=w, height=h)
    img = np.asarray(Image.open(r['output_path']).convert('RGBA'))
    words = np.frombuffer(block, '<u2').reshape(h, w)
    ink = img[:, :, :3].sum(axis=2) > 0                # a word's colour bits are non-zero <=> its texels carry ink
    out['vram_png'] = r['output_path']
    out['vram_block_words_with_ink'] = int(((words & 0x7FFF) != 0).sum())
    out['vram_matches_block'] = bool((ink == ((words & 0x7FFF) != 0)).all())
    return out


if __name__ == '__main__':
    out = ME / 'kr_rt.json'
    log = json.loads(out.read_text()) if out.exists() else []
    for name in sys.argv[1:]:
        if name == 'select':
            r = select_case()
        elif name == 'practice_hiro':
            r = practice_hiro()
        elif name == 'campaign':
            r = campaign()
        else:
            full = name.endswith('_full')
            r = kr_case(name[3:].replace('_full', ''), full)
        print(json.dumps({k: v for k, v in r.items() if k != 'trace'}, ensure_ascii=True))
        log.append(r)
        out.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
