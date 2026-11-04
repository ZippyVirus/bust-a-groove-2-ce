"""Real Kitty attack; capture raised hold, then a labelled RAM-only height experiment."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
STAGE=int(sys.argv[1]) if len(sys.argv)>1 else 16
OUT=Path(__file__).parent/f'claw_hold_stage_{STAGE}';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1);debug_stage(STAGE,obj=7,p2_cpu=0);wait(STATE,15,60)
rows=[];seen=set();end=time.monotonic()+60
while time.monotonic()<end and state() in (15,19,23):
    c=rt(0x801D2974,0x48);b=raw(0x8005FC18,100)
    phase,y=struct.unpack_from('<h',c,0x40)[0],struct.unpack_from('<h',c,10)[0]
    row=dict(clock=read(0x8008A354),claw_phase=phase,claw_y=y,claw_active=c[0x44])
    rows.append(row)
    if c[0x44] and phase==6 and y >= (7000 if 'retail_height' in seen else 3000):
        call('pause')
        name='diagnostic_7000' if 'retail_height' in seen else 'retail_height'
        row['eye']=raw(0x8005E538,12).hex();row['target']=raw(0x8005E4A8,12).hex()
        row['actors']=[]
        for side in (0,1):
            a=read(0x80060E30+side*8)
            row['actors'].append(dict(pointer=a,current=rt(a+0x810,12).hex(),
                permanent=rt(a+0x14B8,12).hex(),spawn=rt(a+0x1524,12).hex()))
        shot(name,OUT);(OUT/f'{name}.json').write_text(json.dumps(row,indent=2)+'\n')
        seen.add(name)
        if name=='diagnostic_7000':break
        # Diagnostic only: these exact native P1/normal instructions cap the hold.
        # This is not a changed-disc validation and cannot survive a cold boot.
        for site,old,new in ((0x801CE700,0x28420BB9,0x28421B59),(0x801CE70C,0x24020BB8,0x24021B58)):
            assert int.from_bytes(rt(site,4),'little')==old
            call('write_memory',address=hex(site),data=struct.pack('<I',new).hex())
        call('continue')
    if not b[44] and b[27] and read(0x8005E7BC)==3 and read(0x8005FB4A,1)==3:
        call('press_button',button='R1',slot=0,duration_frames=3)
        time.sleep(.06);call('release_button',button='R1',slot=0)
    time.sleep(.06)
call('pause')
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
report=dict(endpoint=drv.URL,cue=str(drv.CUE),screens=sorted(seen),
    diagnostic_ram_code_only=True,memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
