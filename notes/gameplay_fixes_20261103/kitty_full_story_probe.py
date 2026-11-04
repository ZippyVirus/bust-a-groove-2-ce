"""Real 1P Kitty campaign, controlled pool/CPU parameters, no route/score/state writes."""
import os,runpy,sys,json
from pathlib import Path
PROBE_DIR=Path(__file__).resolve().parent
import runtime_http;runtime_http.install()
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
os.environ['CAMPAIGN_CPU_FIXTURE']='1'
runpy.run_path(str(PROBE_DIR/'pinky_campaign_map_probe.py'),run_name='__main__')
sys.path.insert(0,str(PROBE_DIR.parents[1]/'notes/gaso_port/runtime'))
import drv
assert drv.state()==15
drv.write(0x800527FC,bytes((100,0)))
print('Existing DEBUG CPU override fixture P1=100 P2=0. Native campaign progression, no route/score writes.',flush=True)
os.environ.setdefault('CAMERA_PROBE_NAME','kitty_full_story')
os.environ.setdefault('CAMERA_SECONDS','480')
os.environ['RESTORE_STORY_POOL']='1'
os.environ['ALLOW_ENDING']='1'
os.environ['CAPTURE_RESULTS']='1'
os.environ['UV_AUDIT']='1'
runpy.run_path(str(PROBE_DIR/'camera_probe.py'),run_name='__main__')
