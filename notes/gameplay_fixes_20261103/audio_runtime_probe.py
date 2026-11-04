"""Cold-boot Frida/Hamm/Heat stage picks and verify applied native XA levels."""
import os,sys,json,time,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/'audio_runtime';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest();rows=[]
for name,slot,track,level in (('frida',14,29,240),('hamm',15,27,255),('heat1',1,24,185)):
    boot(speed=2);debug_stage(slot,obj=7,p2_cpu=0);wait(STATE,15,60)
    end=time.monotonic()+30
    while time.monotonic()<end:
        if read(0x8008A350)==track and read(0x8008A35C,1)==level:break
        time.sleep(.1)
    row=dict(stage=name,slot=slot,track=read(0x8008A350),master=read(0x8008A332,1),
        applied=read(0x8008A35C,1),clock=read(0x8008A354),cue=str(drv.CUE))
    assert row['track']==track and row['applied']==level and row['master']==127,row
    call('set_speed',speed=1);shot(name,OUT)
    call('capture',action='start',path=str(OUT/f'{name}.mp4'))
    time.sleep(10);call('capture',action='stop')
    rows.append(row);print(row,flush=True)
call('pause')
report=dict(endpoint=drv.URL,levels=rows,disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
