"""Cold boot and use real R1 input to observe native Kitty claw and hint states."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_blue')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
STAGE=int(sys.argv[1]) if len(sys.argv)>1 else 16
OUT=Path(__file__).parent/f'attack_{drv.CUE.parent.name}_stage_{STAGE}';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1);debug_stage(STAGE,obj=7,p2_cpu=0)
wait(STATE,15,60)
print('Match loaded',STAGE,flush=True)
rows=[];seen=set();end=time.monotonic()+float(os.environ.get('ATTACK_SECONDS','35'))
while time.monotonic()<end and state() in (15,19,23):
    b=raw(0x8005FC18,100);claw=rt(0x801D2974,0x50)
    stage=read(0x8008A2C8);stage_data=rt(stage,12)
    row=dict(beat=read(0x8005F7C0,2,signed=True),clock=read(0x8008A354,signed=True),
        phase=read(0x8005E7BC),turn=read(0x8005FB4A,1),sides=[b[:50].hex(),b[50:].hex()],
        claw=claw.hex(),stage=stage_data.hex(),prop=read(0x80060E20))
    rows.append(row)
    active=claw[0x44]
    if active:
        key=struct.unpack_from('<h',claw,0x40)[0]
        if key not in seen:
            call('pause');shot(f'claw_phase_{key}',OUT)
            actors=[]
            for side in (0,1):
                a=read(0x80060E30+side*8)
                actors.append(dict(pointer=a,current=rt(a+0x810,12).hex(),permanent=rt(a+0x14B8,12).hex(),spawn=rt(a+0x1524,12).hex()))
            row['actors']=actors
            (OUT/f'claw_phase_{key}.json').write_text(json.dumps(row,indent=2)+'\n')
            seen.add(key);call('continue')
    if not b[44] and b[27] and row['phase']==3 and row['turn']==3:
        call('press_button',button='R1',slot=0,duration_frames=3)
        time.sleep(.06)
        call('release_button',button='R1',slot=0)
    time.sleep(.12)
call('release_button',button='R1',slot=0);call('pause');shot('end',OUT)
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
report=dict(endpoint=drv.URL,cue=str(drv.CUE),stages=STAGE,claw_phases=sorted(seen),samples=len(rows),
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
