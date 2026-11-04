"""Real first campaign match from the RAM-only Pinky pool, trace both actors."""
import os,runpy,sys
from pathlib import Path
PROBE_DIR=Path(__file__).resolve().parent
os.environ['CAMERA_PROBE_NAME']='pinky_campaign_result'
os.environ['CAMERA_SECONDS']='150'
runpy.run_path(str(PROBE_DIR/'pinky_campaign_map_probe.py'),run_name='__main__')
sys.path.insert(0,str(PROBE_DIR.parents[1]/'notes/gaso_port/runtime'))
from drv import *
write(0x800527FC,bytes((30,0)))
print('RAM-only existing DEBUG CPU override P1=30 P2=0; ordinary campaign route',flush=True)
runpy.run_path(str(PROBE_DIR/'camera_probe.py'),run_name='__main__')
