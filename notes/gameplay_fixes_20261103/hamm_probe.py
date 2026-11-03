"""Cold-boot Kitty on Hamm, then trace the original camera through results."""
import os,runpy,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_camera')
os.environ.setdefault('CAMERA_PROBE_NAME','hamm_camera_hold')
os.environ['CAMERA_SECONDS']='130'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
boot(speed=2)
if os.environ.get('CAMERA_FAST_FIXTURE')=='1':
    debug_stage(15,obj=7)
    write(0x800527FC,bytes((60,0)))
    print('RAM-only existing DEBUG CPU override fixture: P1=60 P2=0',flush=True)
else:debug_stage(15,obj=7,p1_cpu=60,p2_cpu=0)
wait(STATE,15,60)
time.sleep(12);call('pause')
runpy.run_path(str(Path(__file__).with_name('camera_probe.py')),run_name='__main__')
