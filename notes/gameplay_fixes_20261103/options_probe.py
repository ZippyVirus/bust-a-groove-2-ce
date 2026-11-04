"""Real menu checks, no card save: effective defaults and Pinky widescreen."""
import hashlib,json,os,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_blue'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/'options_blue';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=2);options();options_row(2);shot('vibration',OUT)
options_row(3);tap('Cross',1);assert read(0x8009E58C,1)==1
options_row(2);tap('Cross',1);assert read(0x8009E58C,1)==6
shot('remap_p1',OUT);tap('Right',.5);shot('remap_p2',OUT)
tap('Triangle',1);assert read(0x8009E58C,1)==1
options_row(3);was_on=bool(rt(0x8005495D,1)[0]&0x80)
tap('Cross',.8);shot('widescreen_popup',OUT)
if not was_on:tap('Up',.3)
tap('Cross',.6)
flag=rt(0x8005495D,1)[0];assert flag&0x80,flag
shot('widescreen_on',OUT);tap('Triangle',1)
options_row(4);tap('Cross',.8);assert read(0x8009E58C,1)==3
cpu_level(0,90);cpu_level(1,90);options_row(0);tap('Cross',1)
wait(STATE,13);choose(7)
for _ in range(10):
    if read(0x80096CBC)==3:break
    tap('Cross',.8)
for _ in range(18):
    if read(0x80096F56,1)==16:break
    tap('Right',.35)
assert read(0x80096F56,1)==16
tap('Cross',.3);wait(STATE,15,60)
time.sleep(10);call('pause');shot('pinky_widescreen',OUT)
call('dump_vram',path=str(OUT/'pinky_vram.png'),format='png')
call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'pinky.ram'))
report=dict(endpoint=drv.URL,cue=str(drv.CUE),widescreen_flag=flag,
    effective_profiles=rt(0x8005490B,2).hex(),p2_profile=rt(0x8005495E,2).hex(),
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before,
    settings=call('get_settings'),gpu=call('get_gpu_state',aspect='all'))
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
