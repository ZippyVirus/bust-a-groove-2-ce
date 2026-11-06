"""Native 2346 cold-boot UI checks; real controller input, no old states."""
import os,sys,time,json,struct,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
OUT=Path(__file__).parent
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
sys.path.insert(0,'C:/workspace/gameplay-fixes-20261103/notes/gameplay_fixes_20261103')
import vs_setup as V
from vs_setup import *
ROOT=Path(__file__).resolve().parents[2]
OUT=Path(__file__).parent
sys.path.insert(0,str(ROOT/'tools'))
import hud_hints as H
card=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(card.read_bytes()).hexdigest()
report={'disc_sha256':json.loads((drv.CUE.parent/'BUILD.json').read_text(encoding='utf-8'))['BAG2CE_USA.bin'],'endpoint':drv.URL,'candidate':str(drv.CUE),'checks':{},'attack':[]}

def packets(name):
    path=OUT/(name+'.ram')
    call('read_memory',address='0x80000000',size=2097152,path=str(path))
    ram=path.read_bytes()
    def word(a):return int.from_bytes(ram[a&0x1fffff:(a&0x1fffff)+4],'little')
    ot=word(R.linked(0x8006EE74,drv.EXE));at=word(ot)&0xffffff;seen=set();hints=[]
    uv=raw(0x80055FCC+14,2)
    while 0x10000<=at<0x200000 and at not in seen:
        seen.add(at);tag=word(at);p=ram[at:at+4+(tag>>24)*4]
        if len(p)>=40 and p[7]==0x2c:
            rect=((p[12]-uv[0])&255,(p[13]-uv[1])&255,(p[20]-p[12])&255)
            if rect in H.RECTS:
                label=H.LABELS[H.RECTS.index(rect)]
                xy=[struct.unpack_from('<hh',p,o)for o in (8,16,24,32)]
                hints.append(dict(text=label,rgb=list(p[4:7]),bounds=[min(x for x,y in xy),min(y for x,y in xy),max(x for x,y in xy),max(y for x,y in xy)]))
        at=tag&0xffffff
    shot(name,OUT)
    return hints

boot(speed=2);one_player();time.sleep(3);call('pause')
for _ in range(4):V.step()
shot('css_caption',OUT)
report['checks']['css_state']=state()==13
call('continue');choose(7);tap('Cross',.5);tap('Cross',1.5);wait(STATE,15,60)
deadline=time.monotonic()+60
while time.monotonic()<deadline:
    if read(0x8005E7B8)==1 and read(0x8005E7BC)==3 and read(0x8005FC06,1):break
    time.sleep(.1)
else:raise RuntimeError('Campaign did not reach active gameplay')
call('pause')
for _ in range(4):V.step()
report['campaign']=packets('campaign_hints')
report['checks']['campaign_loaded']=state()==15
V.prepare(p1=7,p2=20,mode2=1,stage=16,p1_cpu=255,p2_cpu=255,start_clock=600)
# Launch a genuine P2 R1 attack at the fourth beat; no judgment/state writes.
for frame in range(220):
    now=read(0x8008A354)
    bar=read(0x8005FB74,2)
    target=read(0x8005F7E0+(bar+3)*2,2)
    if read(0x8005FC06,1) and 0<=target-now<=2:break
    V.step()
else:raise RuntimeError('Could not reach a fourth beat')
call('press_button',button='Circle',slot=0,duration_frames=1)
call('press_button',button='R1',slot=1,duration_frames=1)
for _ in range(40):
    V.step();s=raw(0x8005FC18+50,50)
    if s[44]:break
else:raise RuntimeError('P2 R1 did not launch a native attack')
seen=set()
for frame in range(190):
    beat=read(0x8005F7C0,2);s=raw(0x8005FC18+50,50)
    key=(beat,s[44],s[38])
    if key not in seen:
        seen.add(key)
        row=dict(beat=beat,state=s[44],power=int.from_bytes(s[38:40],'little'),hints=packets('attack_'+str(len(seen))))
        report['attack'].append(row)
    if not s[44] and frame>8:break
    V.step()
report['checks']['persistent_card_unchanged']=hashlib.sha256(card.read_bytes()).hexdigest()==before
(OUT/'QA.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2),flush=True)
