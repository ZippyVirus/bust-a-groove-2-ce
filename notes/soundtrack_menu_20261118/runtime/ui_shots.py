"""SOUNDTRACK panel screenshots on a built image (cold boot, real input, normal speed for the timed shots):
grid hover on a one-song entry (nothing) and on Comet / Kelly (dim list preview), open, cursor down, bar opening
(room, draw-in, note jump, labels), bar moved, close. argv[1] = shot prefix; contact sheet <prefix>_sheet.png."""
import sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa
from PIL import Image

P = sys.argv[1] if len(sys.argv) > 1 else 'ui'
names = []


def s(tag):
    names.append(snap(f'{P}_{len(names):02d}_{tag}'))


def hold(button, seconds):
    call('press_button', button=button, slot=0, duration_frames=int(seconds * 60))
    time.sleep(seconds + .1)
    call('release_button', button=button, slot=0)
    time.sleep(.3)


boot()
to_sound_options(0)
open_soundtrack()
import os
if os.environ.get('HOTLOAD') == '1':                 # visual iteration only: this checkout's package over the loaded one
    sys.path.insert(0, str(st.ROOT / 'tools'))
    import select_soundtrack as SS
    parts = SS.compile_package(work=st.ROOT / 'BAG2_build/generated/select_soundtrack/preview')
    call('pause')
    for a, data in parts:
        call('write_memory', address=hex(a), data=data.hex())
    call('continue')
call('set_speed', speed=1)
choose(0); time.sleep(.5); s('hover_heat_nothing')
choose(2); time.sleep(.5); s('hover_comet_dim')
choose(4); time.sleep(.5); s('hover_kelly_dim')
choose(2); time.sleep(.3)
tap('Cross', .05); s('opening')
time.sleep(.8); s('list')
tap('Down', .6); s('down_jp')
tap('Cross', .02); s('bar_room')
time.sleep(.12); s('bar_drawing')
time.sleep(.5); s('bar_note_labels')
hold('Left', 1.0); s('bar_moved')
tap('Triangle', .6); s('back_to_list')
tap('Triangle', 1.5); s('list_playing_hint')
print('preview track', read(XA, 2, signed=True))
tap('Square', 1.0); print('after stop', read(XA, 2, signed=True))
tap('Circle', 1.0); s('closed_grid')
choose(5); tap('Cross', 1.0); time.sleep(3.0); s('shorty_marquee_left_shadow')
time.sleep(1.0); s('shorty_marquee_later')
tap('Circle', 1.0)
crops = [Image.open(n).crop((420, 420, 760, 990)) for n in names]
w, h = crops[0].size
rows = (len(crops) + 5) // 6
sheet = Image.new('RGB', (w * 6 + 50, h * rows + 10 * (rows - 1)), (40, 40, 40))
for i, c in enumerate(crops):
    sheet.paste(c, ((i % 6) * (w + 10), (i // 6) * (h + 10)))
sheet.save(st.SHOTS / f'{P}_sheet.png')
print(len(names))
