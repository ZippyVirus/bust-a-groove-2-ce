"""Matrix: the SOUNDTRACK select (cold boot): Sound Options launch, lighting, one-song entry, L1/R1 variants, list
open/close, preview start/stop, bar 0 / 100 / between, marquee (Shorty), tags (Comet, Kelly), Triangle at each state,
leave (save), return to Sound Options. Results: rt_select.json, screenshots in shots/ (prefix given as argv[1])."""
import json, sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa

P = sys.argv[1] if len(sys.argv) > 1 else 'sel'
R = {}
VARIANTS = 0x800CB200


def vstate(side=0):
    state = int.from_bytes(rt(VARIANTS + 20, 4), 'little')
    b = rt(state, 8)
    return dict(object=b[2 + side], variant=b[4 + side])


def ui():
    s = st_state()
    return dict(ui=s['ui'], focus=s['focus'], preview=s['preview'], value=s['value'], card=card().hex(),
                xa=read(XA, 2, signed=True))


def hold(button, seconds):
    call('press_button', button=button, slot=0, duration_frames=int(seconds * 60))
    time.sleep(seconds + .1)
    call('release_button', button=button, slot=0)
    time.sleep(.3)


boot()
to_sound_options(0)
open_soundtrack()
snap(f'{P}_grid')
log(R, 'grid', **ui(), song_ram=song_ram().hex())

choose(0)                                   # Heat: one song, dark, Cross does nothing
tap('Cross', 1)
log(R, 'heat_cross', **ui(), cursor=read(0x80096F16, 1))

choose(4)                                   # Kelly (BAG2)
snap(f'{P}_kelly_grid')
v0 = vstate()
tap('R1', .6); v1 = vstate(); snap(f'{P}_kelly_r1')
tap('R1', .6); v2 = vstate()
tap('R1', .6); v3 = vstate()
tap('R1', .6); v4 = vstate()
log(R, 'kelly_r1_cycle', states=[v0, v1, v2, v3, v4])
while vstate()['variant'] != 0:
    tap('R1', .6)

tap('Cross', .05)                           # open: OPENING (8 frames) -> LIST
time.sleep(.05); mid = ui(); snap(f'{P}_kelly_opening')
time.sleep(1); log(R, 'kelly_open', mid=mid, done=ui()); snap(f'{P}_kelly_list')
tap('Down', .4); a = ui(); tap('Down', .4); b = ui(); tap('Up', .4); c = ui()
log(R, 'kelly_up_down', after_down=a, after_down2=b, after_up=c)
tap('Square', 2.5); p1 = ui(); snap(f'{P}_kelly_preview')
tap('Square', 2.0); p2 = ui()
log(R, 'kelly_preview', playing=p1, stopped=p2)
tap('Cross', .8); snap(f'{P}_kelly_bar_open')
hold('Right', 3.0); r = dict(ui(), tail=song_ram()[4:12].hex()); snap(f'{P}_kelly_bar_100')
hold('Left', 1.0); m = dict(ui(), tail=song_ram()[4:12].hex()); snap(f'{P}_kelly_bar_mid')
hold('Left', 4.0); z = dict(ui(), tail=song_ram()[4:12].hex()); snap(f'{P}_kelly_bar_0')
log(R, 'kelly_bar', full=r, between=m, zero=z)
hold('Right', 0.5); mm = dict(ui(), tail=song_ram()[4:12].hex())
tap('Triangle', .8); log(R, 'kelly_bar_triangle', after_right=mm, back=ui())
tap('Triangle', 1.0); log(R, 'kelly_list_triangle', **ui()); snap(f'{P}_kelly_closed')

choose(5)                                   # Shorty: HAPPY HEART IN THE SUNSHINE marquee
tap('Cross', 1.2)
time.sleep(3.0); snap(f'{P}_shorty_marquee_a')
time.sleep(1.5); snap(f'{P}_shorty_marquee_b')
log(R, 'shorty_list', **ui(), marquee=st_state()['marquee'])
tap('Triangle', 1.0)

choose(2)                                   # Comet: same-title tags (MAGIC TOWER US / JP)
tap('Cross', 1.2); snap(f'{P}_comet_tags'); log(R, 'comet_list', **ui())
tap('Triangle', 1.0)

choose(10)                                  # Capoeira: BAG2 entry not offered; (1G) via R1
c0 = vstate(); tap('Cross', 1); cap = ui()
tap('R1', .6); c1 = vstate(); snap(f'{P}_capoeira_r1')
log(R, 'capoeira', before=c0, cross_on_bag2=cap, after_r1=c1)

snap(f'{P}_capoeira_list')
tap('Triangle', 1.2)                        # close the Capoeira (1G) list
tap('Triangle', 1.5)                        # leave the select (exit fade saves when a weight changed)
for _ in range(30):
    if read(STATE, 4) == 21:
        break
    time.sleep(.5)
time.sleep(2)
snap(f'{P}_back_in_sound_options')
log(R, 'returned', state=read(STATE, 4), marker=read(MARKER, 1), submenu=read(SUBMENU, 1), row=read(SOUND_ROW, 1),
    song_ram=song_ram().hex())
json.dump(R, open(st.ME / f'rt_select_{P}.json', 'w'), indent=1)
