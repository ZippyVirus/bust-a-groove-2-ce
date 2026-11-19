"""Preview start, frame by frame (cold boot, real input): pause on the open list, press the play button, then step one
frame at a time with a screenshot, the XA track and the vsync delta of every frame. argv[1] button, argv[2] prefix."""
import sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa

BUTTON = sys.argv[1] if len(sys.argv) > 1 else 'Triangle'
P = sys.argv[2] if len(sys.argv) > 2 else 'step'
FRAMES = int(sys.argv[3]) if len(sys.argv) > 3 else 48
boot()
to_sound_options(0)
open_soundtrack()
call('set_speed', speed=1)
choose(2); time.sleep(.3)
tap('Cross', 1.0)
call('pause')
call('press_button', button=BUTTON, slot=0, duration_frames=2)
for k in range(FRAMES):
    call('frame_step')
    snap(f'{P}_{k:02d}')
    print(k, 'xa', read(XA, 2, signed=True), 'step', read(0x8006EE8C + 0x14A0, 4), 'parity', read(0x8005E7C8 + 0x14A0, 4),
          flush=True)
call('continue')
