"""Matrix: Sound Options rows, SOUNDTRACK launch and return, TWEAKS rows (cold boot)."""
import json, sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa

R = {}
boot()
to_sound_options(0)
snap('opt_sound_rows')
log(R, 'sound_page', submenu=read(SUBMENU, 1), row=read(SOUND_ROW, 1), xa=read(XA, 2, signed=True))
# rows 0..4 reachable; row 2 Left/Right do nothing (no BGM TEST)
for n in range(5):
    sound_row(n)
sound_row(2)
before = read(0x80191B1C, 2)
tap('Right', .4); tap('Left', .4); tap('Right', .4)
log(R, 'row2_left_right', bgm_index_before=before, after=read(0x80191B1C, 2), xa=read(XA, 2, signed=True))
snap('opt_row2_focus')
open_soundtrack()
time.sleep(1)
snap('st_select_open')
log(R, 'launched', state=read(STATE, 4), marker=read(MARKER, 1), card=card().hex(), xa=read(XA, 2, signed=True),
    song_ram=song_ram().hex())
tap('Triangle', 1.5)
for _ in range(20):
    if read(STATE, 4) == 21:
        break
    time.sleep(.5)
time.sleep(2)
snap('opt_after_return')
log(R, 'returned', state=read(STATE, 4), marker=read(MARKER, 1), submenu=read(SUBMENU, 1), row=read(SOUND_ROW, 1),
    main_row=read(MAIN_ROW, 1))
json.dump(R, open(st.ME / 'rt_options.json', 'w'), indent=1)
