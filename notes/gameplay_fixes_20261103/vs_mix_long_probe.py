"""Cold-boot real VS selection, name-only loading screen and P2 Mix arrows."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
import runtime_http;runtime_http.install()
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/os.environ.get('VS_PROBE_NAME','vs_mix_counter');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1);write(0x800527FC,bytes((255,255)));two_player();choose(18,0);choose(7,1)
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
hints_state=R.linked(symbols['CE_ActionHints'],drv.EXE)
rows=[];events=[];launch_bars=set();release_at=-1;shot_keys=set()
# Both native human input paths. P1 launches real attacks; P2 supplies only arrows.
write(0x800527FC,bytes((255,255)))
call('capture',action='start',path=str(OUT/'mix_directions.mp4'))
for index in range(1200):
    direction=('Up','Right','Down','Left')[(index//60)%4]
    phase=index%60
    if phase==0:call('press_button',button=direction,slot=1)
    if phase==30:call('release_button',button=direction,slot=1)
    clock=read(0x8008A354,signed=True);bar=read(0x8005FB74,2,signed=True)
    centre=read(0x8005F7E0+(bar+3)*2,2,signed=True)
    if bar not in launch_bars and centre-2<=clock<=centre:
        call('press_button',button='R1',slot=0);release_at=index+3;launch_bars.add(bar)
    if index==release_at:call('release_button',button='R1',slot=0)
    previous=rt(feedback+20,20)
    call('frame_step');limit=time.monotonic()+5
    while True:
        paused=call('wait_for_pause')
        if paused.get('status')=='paused':break
        assert time.monotonic()<limit,paused
        time.sleep(.02)
    current=rt(feedback+20,20);head=read(0x800606F8)
    history=raw(0x8005FDB8+0x4A0+head*8,8)
    row=dict(index=index,direction=direction,held=phase<30,clock=read(0x8008A354,signed=True),
        before=previous.hex(),feedback=current.hex(),history=history.hex(),head=head,
        mode=raw(0x8005FBBC,2).hex(),human=current[15],hint_state=rt(hints_state,12).hex())
    match=raw(0x8005FC18,100)
    row.update(beat=read(0x8005F7C0,2,signed=True),bar=bar,centre=centre,
        stock=[match[27],match[77]],attack=[match[44],match[94]],
        command=[int.from_bytes(match[2:4],'little'),int.from_bytes(match[52:54],'little')],attacker=[match[47],match[97]],
        recovery=[int.from_bytes(match[34:36],'little',signed=True),int.from_bytes(match[84:86],'little',signed=True)])
    rows.append(row)
    key=(tuple(row['stock']),tuple(row['attack']),tuple(row['recovery']),row['beat']&3,row['hint_state'],min(8,max(-1,row['clock']-centre)))
    if any(row['attack']) and key not in shot_keys:
        shot(f'attack_{index:04d}_beat_{row["beat"]}',OUT);shot_keys.add(key)
    if index%100==0:(OUT/'trace.partial.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
    if current[3]==1 and current[2]==0:
        events.append(row);shot(f'input_event_{index:04d}',OUT)
    if index%200==0:print('frame',index,'clock',row['clock'],'events',len(events),flush=True)
for direction in ('Up','Right','Down','Left'):call('release_button',button=direction,slot=1)
call('release_button',button='R1',slot=0)
call('capture',action='stop')
assert any(r['human'] for r in rows),'P2 human hook never ran'
assert len({r['clock'] for r in rows})>1100,'stepped clocks did not advance'
shot('after_arrows',OUT)
report=dict(cue=str(drv.CUE),endpoint=drv.URL,modes=modes.hex(),samples=len(rows),disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    unique_clocks=len({r['clock'] for r in rows}),attack_samples=sum(any(r['attack']) for r in rows),
    input_markers_from_arrows=events,
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,indent=1)+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
