"""Real ordinary1P Kitty campaign with saved rivals and DEBUG CPU parameters.
No temporary save preferences, route/score/state writes or old save states.
"""
import os,runpy,sys
from pathlib import Path
PROBE_DIR=Path(__file__).resolve().parent
import runtime_http;runtime_http.install()
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(PROBE_DIR.parents[1]/'notes/css_variants_20261101/runtime'))
from css import *
import drv
boot(speed=1);write(0x800527FC,bytes((100,0)))
one_player();choose(7);tap('Cross',.3);tap('Cross',.03)
wait(STATE,15,60);call('pause')
print('DEBUG CPU parameters100/0 set before native reset; original saved rival pool unchanged.',flush=True)
os.environ.setdefault('CAMERA_PROBE_NAME','kitty_full_story')
os.environ.setdefault('CAMERA_SECONDS','480')
os.environ.pop('RESTORE_STORY_POOL',None)
os.environ['ALLOW_ENDING']='1'
os.environ['CAPTURE_RESULTS']='1'
os.environ['UV_AUDIT']='1'
runpy.run_path(str(PROBE_DIR/'camera_probe.py'),run_name='__main__')
