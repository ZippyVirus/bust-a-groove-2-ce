"""Cold-boot real VS selection, name-only loading screen and P2 Mix arrows."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_blue'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/'vs_mix_blue';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1);two_player();choose(18,0);choose(7,1)
tap('Cross',.5,0);tap('Cross',.5,0)
tap('Cross',.5,1)
assert cursor_state(1)['state']==2,cursor_state(1)
tap('Down',.4,1);shot('p2_mix_select',OUT);tap('Cross',.8,1)
for _ in range(18):
    if read(0x80096F56,1)==16:break
    tap('Right',.25)
assert read(0x80096F56,1)==16
call('press_button',button='Cross',slot=0,duration_frames=3)
time.sleep(.05);call('release_button',button='Cross',slot=0)
last=None;end=time.monotonic()+35;n=0
while time.monotonic()<end:
    s=state()
    if s!=last:print('state',s,flush=True);last=s
    if s in (19,15):break
    shot(f'loading_{n:03d}',OUT);n+=1;time.sleep(.1)
assert state()==19,state()
time.sleep(12);call('pause');shot('mix_match',OUT)
modes=raw(0x8005FBBC,2);assert modes[1]==1,modes.hex()
symbols=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
feedback=R.linked(symbols['CE_TimingState'],drv.EXE)
rows=[]
for direction in ('Up','Right','Down','Left'):
    for attempt in range(5):
        for _ in range(20):call('frame_step')
        previous=rt(feedback+20,20)
        call('press_button',button=direction,slot=1)
        for frame in range(5):
            call('frame_step')
            head=read(0x800606F8)
            rows.append(dict(direction=direction,attempt=attempt,frame=frame,
                beat=read(0x8005F7C0,2,signed=True),clock=read(0x8008A354,signed=True),
                before=previous.hex(),feedback=rt(feedback+20,20).hex(),
                history=raw(0x8005FDB8+0x4A0+head*8,8).hex(),
                raw_pad=raw(0x80060700+8,8).hex()))
        call('release_button',button=direction,slot=1)
shot('after_arrows',OUT)
report=dict(cue=str(drv.CUE),endpoint=drv.URL,modes=modes.hex(),samples=len(rows),
    input_markers_from_arrows=[r for r in rows if bytes.fromhex(r['feedback'])[3]==1 and bytes.fromhex(r['feedback'])[2]<24],
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
