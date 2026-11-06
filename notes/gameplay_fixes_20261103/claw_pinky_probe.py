"""Kitty versus Pinky on Pinky's stage: real selection/attacks, full-hold captures."""
import os,sys,json,struct,time,hashlib
from pathlib import Path
from collections import deque
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/os.environ.get('CLAW_PROBE_NAME','claw_kitty_pinky');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1);options()
for _ in range(4):tap('Down',.15)
tap('Cross',.8);assert read(0x8009E58C,1)==3
cpu_level(1,0);options_row(0);tap('Cross',1);wait(STATE,13);time.sleep(1)
choose(7);tap('Cross',.4);tap('Cross',.4)
assert cursor_state(0)['state']==3,cursor_state(0)
positions={v:(r,c) for r,row in enumerate(GRID) for c,v in enumerate(row)}
for _ in range(24):
    cur=cursor(1)
    if cur==20:break
    q=deque([(cur,[])]);seen={cur};route=None
    while q:
        v,route=q.popleft()
        if v==20:break
        r,c=positions[v]
        for key,dr,dc in (('Up',-1,0),('Down',1,0),('Left',0,-1),('Right',0,1)):
            nr,nc=r+dr,c+dc
            if 0<=nr<6 and 0<=nc<4:
                t=GRID[nr][nc]
                if t not in seen:seen.add(t);q.append((t,route+[key]))
    assert route
    tap(route[0],.3,0)  # DEBUG picker routes controller0 into cursor1
assert cursor(1)==20,cursor(1)
shot('pinky_selected',OUT);tap('Cross',.5);tap('Cross',.5)
assert read(0x80096CBC)==3,read(0x80096CBC)
for _ in range(19):
    if read(0x80096F56,1)==16:break
    tap('Right',.25)
assert read(0x80096F56,1)==16
shot('stage_selected',OUT);tap('Cross',.3);wait(STATE,15,60)
for _ in range(300):
    packed=raw(0x8008A318,2)
    if packed[0]&31==7 and packed[1]&31==21 and read(0x8005E7BC)==3:break
    time.sleep(.1)
else:raise AssertionError(('loaded pair/phase',packed.hex(),read(0x8005E7BC)))
if os.environ.get('CLAW_RAISE_DIAGNOSTIC')=='1':
    for site,old,new in ((0x801CE700,0x28420BB9,0x28421B59),(0x801CE70C,0x24020BB8,0x24021B58)):
        assert int.from_bytes(rt(site,4),'little')==old
        call('write_memory',address=hex(site),data=struct.pack('<I',new).hex())
rows=[];shots=0;last=None;end=time.monotonic()+float(os.environ.get('CLAW_SECONDS','65'))
call('capture',action='start',path=str(OUT/'attacks.mp4'))
while time.monotonic()<end and state() in (15,19,23):
    c=rt(0x801D2974,0x48);b=raw(0x8005FC18,100)
    phase,y=struct.unpack_from('<h',c,0x40)[0],struct.unpack_from('<h',c,10)[0]
    row=dict(clock=read(0x8008A354),beat=read(0x8005F7C0,2),claw_phase=phase,claw_y=y,active=c[0x44],
        camera_attack=read(0x8005E525,1),turn=read(0x8005FB4A,1),sides=[b[:50].hex(),b[50:].hex()],
        eye=list(struct.unpack('<3i',raw(0x8005E538,12))),target=list(struct.unpack('<3i',raw(0x8005E4A8,12))))
    row['actors']=[]
    for side in (0,1):
        a=read(0x80060E30+side*8)
        row['actors'].append(dict(pointer=a,current=list(struct.unpack('<3i',rt(a+0x810,12))),
            permanent=list(struct.unpack('<3i',rt(a+0x14B8,12))),spawn=list(struct.unpack('<3i',rt(a+0x1524,12)))))
    rows.append(row)
    if c[0x44] and phase==6 and y>=(7000 if os.environ.get('CLAW_RAISE_DIAGNOSTIC')=='1' else 3000):
        key=(row['beat'],row['camera_attack'])
        if key!=last:
            name=f'hold_{shots:03d}_beat_{row["beat"]}';shot(name,OUT)
            (OUT/f'{name}.json').write_text(json.dumps(row,indent=2)+'\n');shots+=1;last=key
    if not b[44] and b[27] and read(0x8005E7BC)==3 and row['turn']==3:
        call('press_button',button='R1',slot=0,duration_frames=3)
        time.sleep(.06);call('release_button',button='R1',slot=0)
    time.sleep(.07)
call('capture',action='stop');call('pause');shot('end',OUT)
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
report=dict(endpoint=drv.URL,cue=str(drv.CUE),packed=packed.hex(),hold_screenshots=shots,
    diagnostic_ram_height=os.environ.get('CLAW_RAISE_DIAGNOSTIC')=='1',
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
