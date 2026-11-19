"""Follow-up changes, cold boot on a built image (BAG2CE_CANDIDATE), real pad input, no save states:
card colour, Square-only hint (PLAY / STOP), the confirm sound before the preview, how long the start holds the game
(frames with no XA track inside the start), Square again stops, no bar shake, dimmer RARELY / OFTEN, Triangle closes.
Results rt_followup.json; shots fu_*."""
import json, sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa

R = {}


def spu_on():
    s = call('get_spu_state')
    voices = s.get('voices', []) if isinstance(s, dict) else []
    return sum(1 for v in voices if isinstance(v, dict) and (v.get('adsr_volume') or v.get('envelope') or v.get('on')))


boot()
to_sound_options(0)
open_soundtrack()
call('set_speed', speed=1)
choose(2); time.sleep(.3)
tap('Cross', 1.0)
snap('fu_list_play_hint')
R['list'] = dict(st_state(), xa=read(XA, 2, signed=True))
# Square on the first song, frame by frame
call('pause')
s0 = call('get_spu_state')
R['spu_keys'] = list(s0.keys()) if isinstance(s0, dict) else str(type(s0))
call('press_button', button='Square', slot=0, duration_frames=2)
frames = []
for k in range(40):
    call('frame_step')
    f = dict(k=k, xa=read(XA, 2, signed=True), clock=read(XA + 4, 4), start_t=st_state()['start_t'],
             preview=st_state()['preview'])
    frames.append(f)
    if k in (1, 6, 14, 20, 30):
        snap(f'fu_step_{k:02d}')
call('continue')
R['frames'] = frames
R['no_track_frames'] = sum(1 for f in frames if f['xa'] == -1)
time.sleep(1.0)
snap('fu_playing_stop_hint')
R['playing'] = dict(xa=read(XA, 2, signed=True), **st_state())
tap('Square', 1.0)
R['stopped'] = dict(xa=read(XA, 2, signed=True), **st_state())
snap('fu_stopped_play_hint')
tap('Cross', .9)
snap('fu_bar')
call('press_button', button='Left', slot=0, duration_frames=50)
time.sleep(.3); snap('fu_bar_moving_a')
time.sleep(.15); snap('fu_bar_moving_b')
time.sleep(.6)
R['bar'] = st_state()
tap('Cross', .6)
tap('Triangle', 1.2)
R['closed'] = st_state()
snap('fu_closed')
(st.ME / 'rt_followup.json').write_text(json.dumps(R, indent=1) + '\n', newline='\n')
print(json.dumps({k: v for k, v in R.items() if k != 'frames'}, indent=0))
print('frames', [(f['k'], f['xa'], f['start_t']) for f in frames])
