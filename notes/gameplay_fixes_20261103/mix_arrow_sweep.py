"""Prime-spaced P2 direction edges across active play and the first solo, native2346."""
import os,sys,json,time,hashlib,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names'
import runtime_http;runtime_http.install()
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
from drv import *
OUT=Path(__file__).parent/'mix_arrow_sweep';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
assert Path(call('get_disc_info')['media_path'])==CUE
assert state()==19 and raw(0x8005FBBC,2)[1]==1
symbols=json.loads((ROOT/'decomp/timing_display/imported.json').read_text())['symbols']
feedback=R.linked(symbols['CE_TimingState'],EXE);hints=R.linked(symbols['CE_ActionHints'],EXE)
rows=[];events=[];last_key=None
call('capture',action='start',path=str(OUT/'directions_and_solo.mp4'))
for index in range(2400):
 direction=('Up','Right','Down','Left')[(index//17)%4];phase=index%17
 if phase==0:call('press_button',button=direction,slot=1)
 if phase==2:call('release_button',button=direction,slot=1)
 call('frame_step');end=time.monotonic()+5
 while call('wait_for_pause').get('status')!='paused':
  assert time.monotonic()<end,'frame step timeout'
  time.sleep(.02)
 f=rt(feedback+20,20);h=rt(hints,12);match=raw(0x8005FC18,100)
 row=dict(index=index,direction=direction,press=phase==0,clock=read(0x8008A354),
  turn=read(0x8005FB4A,1),next_section=read(0x8005FC0D,1),beat=read(0x8005F7C0,2),
  command=[int.from_bytes(match[2:4],'little'),int.from_bytes(match[52:54],'little')],
  stock=[match[27],match[77]],alpha=[h[3],h[9]],feedback=f.hex())
 rows.append(row)
 if f[3]==1 and f[2]==0:events.append(row);shot(f'input_event_{index:04d}',OUT)
 key=(row['turn'],tuple(row['alpha']))
 if key!=last_key:
  shot(f'window_{index:04d}_turn{row["turn"]}_alpha{row["alpha"][1]}',OUT);last_key=key
 if index%400==0:print('frame',index,'clock',row['clock'],'turn',row['turn'],'events',len(events),flush=True)
for direction in ('Up','Right','Down','Left'):call('release_button',button=direction,slot=1)
call('capture',action='stop');call('pause');shot('end',OUT)
report=dict(endpoint=URL,cue=str(CUE),samples=len(rows),
 unique_clocks=len({r['clock'] for r in rows}),direction_edges=sum(r['press'] for r in rows),
 active_command_frames=sum(bool(r['command'][1]) for r in rows),
 turns=sorted({r['turn'] for r in rows}),input_markers_from_arrows=events,
 disc_sha256=json.loads((CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'trace.json').write_text(json.dumps(rows,separators=(',',':'))+'\n')
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
assert report['unique_clocks']==2400 and not events,report
