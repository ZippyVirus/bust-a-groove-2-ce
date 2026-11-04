"""Observe the already cold-booted Pinky match through native result transitions.
Full RAM reads give one coherent observation per sample; no states. The optional
story fixture restores its temporary pool settings in RAM before native autosave.
"""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_camera')
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
from drv import *
OUT=Path(__file__).parent/os.environ.get('CAMERA_PROBE_NAME','pinky_camera_end');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
assert Path(call('get_disc_info')['media_path'])==CUE
L=lambda a:R.linked(a,EXE)&0x1FFFFF
rows=[];last=None;capture_active=False;captures=0;uv_hits={};restored_fixture=None
end=time.monotonic()+float(os.environ.get('CAMERA_SECONDS','110'))
call('set_speed',speed=float(os.environ.get('CAMERA_SPEED','4')));call('continue')
while time.monotonic()<end:
    call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'latest.ram'))
    b=(OUT/'latest.ram').read_bytes()
    def v(a,fmt='i',runtime=False):
        return struct.unpack_from('<'+fmt,b,a&0x1FFFFF if runtime else L(a))[0]
    def xyz(a,runtime=False):
        return list(struct.unpack_from('<3i',b,a&0x1FFFFF if runtime else L(a)))
    row=dict(state=v(0x8005E7B4),phase=v(0x8005E7BC),substep=v(0x8005E7C0),
        route_node=v(0x8005FC7C,'B'),ending_phase=v(0x8005E7B8),ending_timer=v(0x801C9EA0,runtime=True),
        clock=v(0x8008A354),beat=v(0x8005F7C0,'h'),ahead=v(0x8005FBDA,'h'),chart_total=v(0x8005FCA2,'h'),winner=v(0x8005FB89,'B'),
        result=v(0x8005FBCA,'B'),fever=v(0x8005FC81,'B'),mode=v(0x8005FBB0,'B'),
        eye=xyz(0x8005E538),target=xyz(0x8005E4A8),actors=[],
        callback=hex(v(0x80013E18,'I')),match_timer=v(0x8006EE78),
        hamm_shadow_eye=xyz(0x801DEBEC,True),hamm_shadow_target=xyz(0x801DEB6C,True),
        hamm_last_timer=v(0x801DF4B4,runtime=True),hamm_intro_ticks=v(0x801DF4AC,runtime=True))
    for side in (0,1):
        a=v(0x80060E30+side*8,'I')
        if 0x80000000<=a<0x801FE000:
            row['actors'].append(dict(pointer=a,current=xyz(a+0x810,True),
                permanent=xyz(a+0x14B8,True),spawn=xyz(a+0x1524,True),
                clip=v(0x8005E302+36*side,'h'),next_clip=v(0x8005E300+36*side,'h'),
                anim_control=b[L(0x80060CC8)+side*0x98:L(0x80060CC8)+(side+1)*0x98].hex()))
    for side, actor in enumerate(row['actors']):
        a=actor['pointer'];clip=v(a+0x154C,runtime=True)
        frames=v(a+0x1554,runtime=True);lengths=v(a+0x828,'I',True);clips=v(a+0x82C,'I',True)
        actor.update(playing_clip=clip,animation_frame=frames)
        if 0<=clip<256 and 0x80000000<=lengths<0x801FF000 and 0x80000000<=clips<0x801FF000:
            count=v(lengths+clip*2,'H',True);pointer=v(clips+clip*4,'I',True)
            actor['clip_frames']=count
            ctrl=0x80060CC8+side*0x98
            delta=((v(ctrl+0x10,'I')+2*v(ctrl+0x14)*v(0x8006EE8C))&0xFFFFFFFF)>>28
            actor['native_end_flag']=int(frames+delta>=count) if v(ctrl+0x44)<1 else 0
            if 0x80000000<=pointer<0x801FFFF0:actor['clip_byte5']=v(pointer+5,'B',True)
    if os.environ.get('CAPTURE_RESULTS')=='1':
        if row['phase']==4 and not capture_active and captures<2:
            response=call('capture',action='start',path=str(OUT/f'result_{captures}.mp4'))
            capture_active=response.get('status') in ('started','recording') or response.get('capturing_video',False)
            captures+=1;print('capture start',response,flush=True)
        if capture_active and row['phase'] not in (4,5):
            print('capture stop',call('capture',action='stop'),flush=True);capture_active=False
    if os.environ.get('UV_AUDIT')=='1':
        sys.path.insert(0,str(Path(__file__).parent))
        from uv_audit import inspect
        for hit in inspect(b,lambda a:R.linked(a,EXE)):
            uv_hits.setdefault(str(hit),dict(hit,clock=row['clock'],state=row['state']))
    rows.append(row)
    if os.environ.get('RESTORE_STORY_POOL')=='1' and restored_fixture is None and row['state']==15 and row['route_node']==7:
        fixture=json.loads((Path(__file__).parent/'pinky_campaign_map/results.json').read_text())
        old=bytes.fromhex(fixture['original_settings']);temporary=bytes.fromhex(fixture['fixture_settings'])
        restored_fixture=[]
        for i,(before_byte,test_byte) in enumerate(zip(old,temporary)):
            if before_byte!=test_byte:
                call('write_memory',address=hex(R.linked(0x8004F650,EXE)+i),data=bytes((before_byte,)).hex())
                restored_fixture.append(i)
        print('Restored temporary pool preferences before final match autosave',restored_fixture,flush=True)
    key=tuple(row[k] for k in ('state','phase','substep','winner','result','fever','mode'))
    if key!=last:
        name=f'{len(rows):04d}_state{row["state"]}_phase{row["phase"]}_{row["substep"]}'
        shot(name,OUT);print(name,key,row['eye'],flush=True);last=key
    if row['state'] not in ((15,19,23,26,27,32,33) if os.environ.get('ALLOW_ENDING')=='1' else (15,19,23,26,32,33)):break
    time.sleep(.04)
if capture_active:call('capture',action='stop')
call('pause');shot('end',OUT)
(OUT/'uv_audit.json').write_text(json.dumps(list(uv_hits.values()),indent=2)+'\n')
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
(OUT/'results.json').write_text(json.dumps(dict(cue=str(CUE),endpoint=URL,samples=len(rows),
    disc_sha256=json.loads((CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    restored_fixture_offsets=restored_fixture,
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before),indent=2)+'\n')
