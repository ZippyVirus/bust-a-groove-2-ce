"""Visual iteration only (not evidence): cold boot, open SOUNDTRACK, pause, write this checkout's freshly compiled select
package parts over the loaded row-212 copy, continue, then screenshot lists and the bar."""
import sys, time
sys.path.insert(0, __import__('os').path.dirname(__file__))
import st
from st import *   # noqa
sys.path.insert(0, str(st.ROOT / 'tools'))
import select_soundtrack as SS

P = sys.argv[1] if len(sys.argv) > 1 else 'pv'


def hold(button, seconds):
    call('press_button', button=button, slot=0, duration_frames=int(seconds * 60))
    time.sleep(seconds + .1)
    call('release_button', button=button, slot=0)
    time.sleep(.3)


parts = SS.compile_package(work=st.ROOT / 'BAG2_build/generated/select_soundtrack/preview')   # not the build's WORK
boot()
to_sound_options(0)
open_soundtrack()
call('pause')
for a, data in parts:
    call('write_memory', address=hex(a), data=data.hex())
call('continue')
time.sleep(.5)
choose(2)
tap('Cross', 1.2); snap(f'{P}_1_comet_list')
tap('Down', 1); snap(f'{P}_2_comet_jp')
tap('Cross', 1.0); hold('Left', 1.2); snap(f'{P}_3_comet_bar')
tap('Cross', .6); tap('Triangle', 1)
choose(5)
tap('Cross', 1.2); snap(f'{P}_4_shorty_list')
time.sleep(3.5); snap(f'{P}_5_shorty_marquee')
tap('Triangle', 1)
choose(4)
tap('Cross', 1.2); snap(f'{P}_6_kelly_list')
tap('Cross', 1.0); snap(f'{P}_7_kelly_bar')
tap('Triangle', .6); tap('Triangle', 1)
