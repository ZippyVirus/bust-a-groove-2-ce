"""Cold-boot Kitty's native ending viewer and record its scripted clamp origin."""
import os,sys,json,struct,time,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/os.environ.get('ENDING_ORIGIN_NAME','kitty_ending_origin_fixed');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=4);options();options_row(4);tap('Cross',.8);options_row(1);tap('Cross',1)
wait(STATE,13);choose(7);tap('Cross',.6);tap('Cross',.5)
rows=[];seen=set();audited=False;end=time.monotonic()+180
while time.monotonic()<end:
    s=state();timer=int.from_bytes(rt(0x801C9EA0,4),'little')
    row=dict(state=s,timer=timer,ending_phase=read(0x8005E7B8),camera_call=rt(0x80013E18,4).hex(),actors=[])
    for side in (0,1):
        actor=read(0x80060E30+side*8)
        if 0x80000000<=actor<0x801FE000:
            ctrl=raw(0x80060CC8+side*0x98,0x98)
            row['actors'].append(dict(pointer=actor,id=rt(actor+4,3).hex(),
                current=list(struct.unpack('<3i',rt(actor+0x810,12))),
                permanent=list(struct.unpack('<3i',rt(actor+0x14B8,12))),
                spawn=list(struct.unpack('<3i',rt(actor+0x1524,12))),
                origin=list(struct.unpack_from('<3i',ctrl,0x28)),limit=struct.unpack_from('<i',ctrl,0x38)[0],
                clip=int.from_bytes(rt(actor+0x154c,4),'little'),frame=int.from_bytes(rt(actor+0x1554,4),'little')))
    rows.append(row)
    if s not in seen:shot(f'state_{s}',OUT);print('state',s,timer,flush=True);seen.add(s)
    if s==27 and 2100<timer<3000 and not audited:
        shot('scripted_origin',OUT)
        call('dump_vram',path=str(OUT/'ending_vram.bin'),format='bin')
        call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'ending_mid.ram'))
        audited=True
    if s in (6,7,20,30) and 27 in seen:break
    time.sleep(.08 if s==27 and timer<3200 else .5)
call('pause');shot('end',OUT)
valid=[r for r in rows if r['state']==27 and 2150<=r['timer']<=3000 and r['actors'] and r['actors'][0]['id'][:2]=='07']
assert valid,'missing native ending origin interval'
assert all(r['actors'][0]['origin'][2]==-4550 for r in valid),valid
assert all(abs(r['actors'][0]['current'][2]+4550)<1100 for r in valid),valid
report=dict(cue=str(drv.CUE),endpoint=drv.URL,states=sorted(seen),samples=len(rows),
    max_ending_timer=max(r['timer'] for r in rows if r['state']==27),
    scripted_origin_retained=True,interval_samples=len(valid),
    disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
