"""Cold-boot HUD validation on the explicitly authorized primary DuckStation.
No old states, card saves, injected code or score writes. Debug CPU overrides
are selected through their existing menu. Snapshots describe native state.
"""
import hashlib,json,os,struct,sys,time
import runtime_http;runtime_http.install()
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_blue')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
MODE=sys.argv[1] if len(sys.argv)>1 else 'debug'
OUT=Path(__file__).resolve().parent/('runtime_'+drv.CUE.parent.name+'_'+MODE);OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
REPORT={'mode':MODE,'endpoint':drv.URL,'cue':str(drv.CUE),'checks':[]}
def check(name,ok,**data):
    REPORT['checks'].append(dict(name=name,ok=bool(ok),**data));print('PASS' if ok else 'FAIL',name,data,flush=True)
def u32(memory,address):return struct.unpack_from('<I',memory,address&0x1FFFFF)[0]
def snap(name):
    shot(name,OUT)
    p=OUT/(name+'.ram');call('read_memory',address='0x80000000',size=2097152,path=str(p))
    memory=p.read_bytes();ot=u32(memory,R.linked(0x8006EE74,drv.EXE))
    packets=[];address=u32(memory,ot+12)&0xFFFFFF;seen=set()
    while address not in seen and 0x10000<=address<0x200000 and len(seen)<2000:
        seen.add(address);tag=u32(memory,address);size=(tag>>24)*4
        payload=memory[address+4:address+4+size]
        if len(payload)>=4:packets.append(payload)
        address=tag&0xFFFFFF
    row=dict(clock=read(0x8008A354,signed=True),beat=read(0x8005F7C0,2,signed=True),
        phase=read(0x8005E7BC),turn=read(0x8005FB4A,1),sides=[],bars=[])
    for side in (0,1):
        b=raw(0x8005FC18+side*50,50)
        row['sides'].append(dict(command=int.from_bytes(b[2:4],'little'),stock=b[27],
            sitout=struct.unpack_from('<h',b,32)[0],recovery=struct.unpack_from('<h',b,34)[0],
            big=b[40],attack=b[44],hit=b[46]))
        bars=[]
        for p in packets:
            if (p[3]==0x66 and len(p)==16) or ((p[3]&0xFC)==0x2C and len(p)==36):
                x,y=struct.unpack_from('<hh',p,4)
                on=bool(memory[R.linked(0x8004F650,drv.EXE)+0x91&0x1FFFFF]&128)
                low,high=30+side*255,200+side*255
                # Current queues may still contain native sprites. Only quads
                # produced by the frame-end converter use squeezed coordinates.
                if on and (p[3]&0xFC)==0x2C:low,high=256+((low-256)*3//4),256+((high-256)*3//4)
                if y==113 and low<=x<=high:
                    bars.append(dict(x=x,y=y,rgb=list(p[:3]),clut=int.from_bytes(p[10:12],'little')))
        row['bars'].append(bars)
    (OUT/(name+'.json')).write_text(json.dumps(row,indent=2)+'\n')
    return row
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
receipt=json.loads((drv.CUE.parent/'BUILD.json').read_text())
REPORT['disc_sha256']=receipt['BAG2CE_USA.bin']
boot(speed=2)
if MODE=='debug':
    debug_stage(16,obj=7,p1_cpu=int(os.environ.get('HUD_P1_CPU','90')),p2_cpu=int(os.environ.get('HUD_P2_CPU','90')))
else:
    one_player();choose(7);tap('Cross',.8);tap('Cross',1.5)
    wait(STATE,15,60)
time.sleep(12)
check('exact requested image mounted',Path(call('get_disc_info')['media_path'])==drv.CUE)
check('persistent completed card valid',call('get_memory_card_info',slot=0)['valid'])
check('ordinary match running',state() in (15,19,23),state=state())
snap('opening')
seen=set();rows=[];end=time.monotonic()+float(os.environ.get('HUD_SECONDS','110' if MODE=='debug' else '12'))
while time.monotonic()<end and state() in (15,19,23):
    sides=[]
    for side in (0,1):
        b=raw(0x8005FC18+side*50,50);sides.append(b)
        kind='finisher' if b[40] and not int.from_bytes(b[2:4],'little') else 'knockdown' if b[46] and struct.unpack_from('<h',b,34)[0]>0 else None
        if kind and (side,kind) not in seen:
            call('pause');row=snap(f'{kind}_p{side+1}')
            check(f'P{side+1} {kind} has dark bar pieces',len(row['bars'][side])>=6 and all(p['rgb']==[127]*3 for p in row['bars'][side]),native=row['sides'][side],bar=row['bars'][side])
            seen.add((side,kind));call('continue')
    rows.append(dict(beat=read(0x8005F7C0,2,signed=True),sides=[b.hex() for b in sides]))
    time.sleep(.12)
call('pause');snap('end')
check('memory card unchanged',hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
REPORT['observed_states']=[list(x) for x in seen]
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
(OUT/'results.json').write_text(json.dumps(REPORT,indent=2)+'\n')
print('Finished',MODE,REPORT['observed_states'],flush=True)
