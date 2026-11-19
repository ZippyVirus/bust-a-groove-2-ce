"""Runtime check after merging candidate-20261110 1b448ef (SOUNDTRACK follow-ups) into the arcade songs (2026-11-19).

    set DUCKSTATION_MCP_URL=http://127.0.0.1:2491/mcp
    set BAG2CE_CANDIDATE=<build folder>
    python notes/arcade_songs_20261118/runtime/merge_rt.py select

select: Options > SOUND OPTION > SOUNDTRACK on a cold boot. For Heat, Comet, Robo-Z and Hiro: open the list, read every
entry's default bar (Cross opens the bar: st.value = weight << 8; Cross closes it; nothing moved, so no weight is written),
expect 100 for the originals and 25 for the arcade songs (user decision 2026-11-19); on the last (Korean) entry Square
plays it (after the candidate's confirm-sound delay), the hint shows STOP, Square again stops it (select music 13 again),
Triangle closes the list. Then the Korean title block in select VRAM is compared with the build's block.
Results append to merge_rt.json beside this file; screenshots in shots/.
"""
import json, sys, time
from pathlib import Path
ME = Path(__file__).resolve().parent
sys.path.insert(0, str(ME))
sys.path.insert(0, str(ME.parents[1] / 'soundtrack_menu_20261118/runtime'))
sys.path.insert(0, str(ME.parents[2] / 'tools'))
import arcade_rt as A
from arcade_rt import read, tap, call, shot, boot
import st

# (select object, name, [(track, expected default weight)])
LISTS = ((0, 'heat', [(0, 100), (209, 25), (218, 25)]),
         (2, 'comet', [(2, 100), (18, 100), (214, 25), (207, 25)]),
         (11, 'roboz', [(11, 100), (205, 25), (217, 25)]),
         (8, 'hiro', [(8, 100), (180, 25)]))


def list_rows(path):
    """Game-line centres of the list's title rows (cyan ink bands inside the card) and the card colour, from a screenshot
    (2026-11-19: recorded to compare with earlier images; the card deep violet again)."""
    import numpy as np
    from PIL import Image
    for _ in range(20):
        if path.exists() and path.stat().st_size:
            break
        time.sleep(.2)
    time.sleep(.2)
    img = np.asarray(Image.open(path).convert('RGB')).astype(int)
    lit_r = np.flatnonzero(img.sum(axis=(1, 2)) > 0); lit_c = np.flatnonzero(img.sum(axis=(0, 2)) > 0)
    top, left = lit_r[0], lit_c[0]
    sy, sx = (lit_r[-1] - top + 1) / 224, (lit_c[-1] - left + 1) / 512   # the shot shows 224 lines (NTSC overscan crop)
    top -= int(8 * sy)                                                     # line 0 lies 8 lines above the first shown
    x0, x1 = left + int(156 * sx), left + int(370 * sx)                 # the card's columns (screen x 156..370)
    area = img[top:lit_r[-1], x0:x1]
    cyan = (area[:, :, 1] > 90) & (area[:, :, 2] > 90) & (area[:, :, 0] < 70) & (area[:, :, 1] - area[:, :, 0] > 60)
    count = cyan.sum(axis=1)
    bands, cur = [], []
    for y, c in enumerate(count):
        if c >= 2:
            cur.append((y, c))
        elif cur:
            bands.append(cur); cur = []
    if cur:
        bands.append(cur)
    centres = [round((b[0][0] + b[-1][0]) / 2 / sy, 1) for b in bands if len(b) > 4 * sy]   # ink box centres
    card = img[top + int(178 * sy), left + int(170 * sx)].tolist()       # a card pixel below the rows (card y 72..188)
    return centres, card


LISTS_BY = [(n, e) for _, n, e in LISTS]


def bar_weight():
    tap('Cross', .9)                               # open the bar
    s = st.st_state()
    tap('Cross', .9)                               # close it (value unchanged: nothing written)
    return s['ui'], s['value'] >> 8


def select_case():
    import select_soundtrack as SS
    places, (rect, block) = SS.korean_layout()
    boot(speed=3)
    st.to_sound_options(0)
    st.open_soundtrack()
    tail0 = bytes(st.song_ram())
    out = dict(case='select', image=str(A.drv.CUE), lists={})
    for obj, name, entries in LISTS:
        A.drv.choose(obj)
        time.sleep(.8)
        tap('Cross', 1.2)                          # open the list
        r = dict(open_ui=st.st_state()['ui'], weights=[])
        for k, (track, want) in enumerate(entries):
            if k:
                tap('Down', .6)
            ui, w = bar_weight()
            r['weights'].append(dict(track=track, bar_ui=ui, weight=w, want=want))
        p = shot(f'merge_{name}_list', ME / 'shots')
        r['row_centres'], r['card_rgb'] = list_rows(Path(p))
        r['row_steps'] = [round(b - a, 1) for a, b in zip(r['row_centres'], r['row_centres'][1:])]
        tap('Square', 1.5)                         # play the focused (last) entry
        r['playing'] = read(A.XA_PLAYING, 2, signed=True)
        r['preview'] = st.st_state()['preview']
        shot(f'merge_{name}_stop_hint', ME / 'shots')
        tap('Square', 1.5)                         # again on that song: stop (select music again)
        r['after_stop'] = read(A.XA_PLAYING, 2, signed=True)
        shot(f'merge_{name}_play_hint', ME / 'shots')
        tap('Triangle', 1.5)                       # Triangle closes the list
        for _ in range(6):
            if st.st_state()['ui'] == 0:
                break
            time.sleep(.3)
        r['closed_ui'] = st.st_state()['ui']
        r['want_track'] = entries[-1][0]
        out['lists'][name] = r
    out['tail_unchanged'] = bytes(st.song_ram()) == tail0
    for obj in range(24):                          # browse every cell, then read the Korean block back
        try:
            A.drv.choose(obj)
        except Exception as e:
            out.setdefault('skipped', []).append((obj, str(e)[:60]))
    from PIL import Image
    import numpy as np
    x, y, w, h = rect
    r = call('read_vram_region', x=x, y=y, width=w, height=h)
    img = np.asarray(Image.open(r['output_path']).convert('RGBA'))
    words = np.frombuffer(block, '<u2').reshape(h, w)
    ink = img[:, :, :3].sum(axis=2) > 0
    out['vram_matches_block'] = bool((ink == ((words & 0x7FFF) != 0)).all())
    ok = all(e['weight'] == e['want'] and e['bar_ui'] == 3 for l in out['lists'].values() for e in l['weights'])
    ok &= all(l['playing'] == l['want_track'] and l['after_stop'] == 13 and l['closed_ui'] == 0
              for l in out['lists'].values())
    out['pass'] = bool(ok and out['tail_unchanged'] and out['vram_matches_block'])
    return out


if __name__ == '__main__':
    path = ME / 'merge_rt.json'
    log = json.loads(path.read_text()) if path.exists() else []
    for name in sys.argv[1:]:
        r = select_case()
        print(json.dumps(r, ensure_ascii=True))
        log.append(r)
        path.write_text(json.dumps(log, indent=1) + '\n', newline='\n')
