import sys, time
from pathlib import Path
ME = Path('notes/arcade_songs_20261118/runtime').resolve()
sys.path.insert(0, str(ME)); sys.path.insert(0, str(ME.parents[1] / 'soundtrack_menu_20261118/runtime'))
import arcade_rt as A, st
A.boot(speed=3); st.to_sound_options(0); st.open_soundtrack()
A.drv.choose(9); time.sleep(.8)
print('before', st.st_state()['ui'], A.drv.cursor())
A.tap('Cross', 1.2); print('open', st.st_state()['ui'])
A.tap('Triangle', 1.0); print('after tri', st.st_state()['ui'], A.drv.cursor())
A.tap('Down', .6); print('after down', st.st_state()['ui'], A.drv.cursor())
A.tap('Down', .6); print('after down2', st.st_state()['ui'], A.drv.cursor())
A.shot('dbg_after', ME / 'shots')
