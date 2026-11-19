"""Preview start, slowed down: does the panel vanish while the track starts? (user report 2026-11-18). Cold boot, real
input, emulation at a tenth of normal speed, screenshots and XA state in a burst after the play button."""
import sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa

BUTTON = sys.argv[1] if len(sys.argv) > 1 else 'Triangle'
boot()
to_sound_options(0)
open_soundtrack()
call('set_speed', speed=1)
choose(2); time.sleep(.3)
tap('Cross', 1.0)
call('set_speed', speed=0.1)
time.sleep(.5)
call('press_button', button=BUTTON, slot=0, duration_frames=2)
t0 = time.time()
for k in range(14):
    p = snap(f'vanish_{k:02d}')
    print(k, round(time.time() - t0, 2), 'xa', read(XA, 2, signed=True), 'clock', read(XA + 4, 4), 'ui', st_state()['ui'],
          'card', card().hex(), flush=True)
call('set_speed', speed=1)
