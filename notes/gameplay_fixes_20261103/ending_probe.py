"""Native Kitty ending viewer baseline, real menu selection and no save states."""
import hashlib,json,os,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_camera')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
ALT=int(sys.argv[1]) if len(sys.argv)>1 else 0
OUT=Path(__file__).parent/f'kitty_ending_{drv.CUE.parent.name}_{ALT}';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=float(os.environ.get('ENDING_SPEED','4')));options();options_row(4);tap('Cross',.8)
options_row(1);tap('Cross',1);wait(STATE,13);choose(7)
if ALT:tap('Circle',.4)
tap('Cross',.6);tap('Cross',.5)
rows=[];seen=set();end=time.monotonic()+float(os.environ.get('ENDING_SECONDS','160'))
while time.monotonic()<end:
    s=state();status=call('get_status')
    row=dict(state=s,frame=status.get('frame_number'),phase=read(0x8005E7B8),
        packed=raw(0x8008A318,2).hex(),ending_timer=int.from_bytes(rt(0x801C9EA0,4),'little'),
        camera_call=rt(0x80013E18,4).hex(),eye=raw(0x8005E538,12).hex(),target=raw(0x8005E4A8,12).hex(),actors=[])
    for side in (0,1):
        a=read(0x80060E30+side*8)
        if 0x80000000<=a<0x801FE000:
            row['actors'].append(dict(pointer=a,current=rt(a+0x810,12).hex(),
                permanent=rt(a+0x14B8,12).hex(),spawn=rt(a+0x1524,12).hex()))
    rows.append(row);print(row,flush=True)
    if s==27 or s not in seen:shot(f'{len(rows):03d}_state{s}',OUT)
    seen.add(s)
    if s in (6,7,20) and 27 in seen:break
    time.sleep(2)
call('pause');shot('end',OUT)
(OUT/'results.json').write_text(json.dumps(dict(endpoint=drv.URL,cue=str(drv.CUE),states=sorted(seen),
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before),indent=2)+'\n')
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
