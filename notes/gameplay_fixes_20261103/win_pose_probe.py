"""Observe every native result-wait frame in the already cold-booted 1P Pinky match.
DEBUG CPU parameters win the match; no score/route/state writes or save states.
Native execution breakpoints stop before each wait and before Fever/exit begins.
"""
import os,sys,json,time,struct,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names'
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
from drv import *
OUT=Path(__file__).parent/os.environ.get('POSE_PROBE_NAME','kitty_pinky_win_pose');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd');before=hashlib.sha256(CARD.read_bytes()).hexdigest()
assert Path(call('get_disc_info')['media_path'])==CUE
assert state()==15 and raw(0x8008A318,2)==bytes((7,21))
write(0x800527FC,bytes((100,0)))
call('set_speed',speed=8);call('continue');end=time.monotonic()+90
while time.monotonic()<end:
    if read(0x8005E7BC)==4:break
    time.sleep(.08)
else:raise RuntimeError('did not reach native result phase')
call('pause');call('set_speed',speed=1)
for address in (0x80098F04,0x8009901C,0x80099270):call('breakpoint',action='add',type='execute',address=hex(address))
call('capture',action='start',path=str(OUT/'win_pose.mp4'))
L=lambda a:R.linked(a,EXE)&0x1FFFFF
rows=[];shots=set();stop_pc=None
for i in range(1200):
    call('continue');timeout=time.monotonic()+8
    while time.monotonic()<timeout:
        paused=call('wait_for_pause')
        if paused.get('status')=='paused':break
        time.sleep(.01)
    else:raise RuntimeError('result breakpoint timeout')
    pc=int(paused['pc'],16)
    call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'latest.ram'));b=(OUT/'latest.ram').read_bytes()
    def v(a,fmt='i',runtime=False):return struct.unpack_from('<'+fmt,b,a&0x1fffff if runtime else L(a))[0]
    def xyz(a):return list(struct.unpack_from('<3i',b,a&0x1fffff))
    actor=v(0x80060E30,'I');clip=v(actor+0x154c,runtime=True);frame=v(actor+0x1554,runtime=True)
    lengths=v(actor+0x828,'I',True);count=v(lengths+clip*2,'H',True)
    row=dict(index=i,pc=hex(pc),phase=v(0x8005E7BC),clock=v(0x8008A354),match_timer=v(0x8006EE78),
        frame_step=v(0x8006EE8C),actor=actor,clip=clip,frame=frame,count=count,
        current=xyz(actor+0x810),permanent=xyz(actor+0x14B8),spawn=xyz(actor+0x1524),
        model_offsets=xyz(actor+0x1534),
        eye=list(struct.unpack('<3i',b[L(0x8005E538):L(0x8005E538)+12])),
        target=list(struct.unpack('<3i',b[L(0x8005E4A8):L(0x8005E4A8)+12])),
        control=b[L(0x80060CC8):L(0x80060CC8)+0x98].hex(),
        internal_frame=call('get_status')['internal_frame_number'])
    rows.append(row)
    if i%20==0:(OUT/'trace.partial.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
    if clip in (94,95,96):
        key=0 if frame<3 else 1 if count//2<=frame<count//2+3 else 2 if frame>=count-2 else None
        if key is not None and key not in shots:
            shot(f'pose_{key}_frame_{frame}',OUT);shots.add(key)
    if pc!=0x80098F04:stop_pc=pc;break
else:raise RuntimeError('result wait did not release')
call('capture',action='stop');call('breakpoint',action='clear');call('pause')
poses=[r for r in rows if r['clip'] in (94,95,96)]
assert poses,'no native Kitty win clip observed'
report=dict(cue=str(CUE),endpoint=URL,samples=len(rows),stop_pc=hex(stop_pc),
    clips={str(c):dict(length=max(r['count'] for r in poses if r['clip']==c),
        first=min(r['frame'] for r in poses if r['clip']==c),last=max(r['frame'] for r in poses if r['clip']==c),
        frames=sorted({r['frame'] for r in poses if r['clip']==c})) for c in {r['clip'] for r in poses}},
    disc_sha256=json.loads((CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
