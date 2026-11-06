"""Capture the ordinary 1P route-map loading screen, including state15/load phase0."""
import os,sys,json,hashlib,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/os.environ.get('MAP_PROBE_NAME','campaign_pinky_icons');OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest();boot(speed=1)
# Match_ResetState snapshots these DEBUG levels; setting them after the reset
# changes routing but leaves the old per-side skill, so it cannot ensure a win.
write(0x800527FC,bytes((int(os.environ.get('MAP_CPU_P1','100')),int(os.environ.get('MAP_CPU_P2','0')))))
base=R.linked(0x8004F650,drv.EXE);save=bytearray(rt(base,148));old=bytes(save);pool=1<<20
rawmask=pool^0x7BF
rawmask=(rawmask&~((1<<6)|(1<<11)))|((pool>>12)&(1<<6))|(((pool>>24)&1)<<11)
save[0x45]=rawmask&255;save[0x46]=(rawmask>>8)&255
save[0x47]=(save[0x47]&0x3F)|((rawmask>>10)&0xC0)|0x30
if(save[0x91]&3)<2:save[0x92:0x94]=save[0x3F:0x41]
save[0x3A]=(pool>>26)&0x3F
save[0x91]=(save[0x91]&0x80)|3|((pool>>17)&12)|((pool>>18)&16)|((pool>>20)&32)|((pool>>15)&64)
call('write_memory',address=hex(base),data=save.hex());assert poolmask()==pool
one_player();choose(7);tap('Cross',.3);tap('Cross',.03);call('set_speed',speed=float(os.environ.get('MAP_SPEED','.25')))
rows=[];dumped=False;end=time.monotonic()+90
while time.monotonic()<end:
    row=dict(index=len(rows),state=state(),step=read(0x8005E7BC),substep=read(0x8005E7C0),
        load_state=read(0x8008A2DD,1),load_clock=read(0x8008A2D8))
    rows.append(row)
    if row['state']==15 and row['load_state']>=8:
        shot(f'loading_{len(rows):03d}_{row["load_state"]}',OUT)
        if not dumped:
            call('dump_vram',path=str(OUT/'map_vram.bin'),format='bin')
            call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'map.ram'))
            dumped=True
    # State15 initially retains stale step1 while the outer mode still loads.
    # The route map appears later inside Scene_LoadStep, before active dance.
    if row['state']==15 and row['step']==3:break
    time.sleep(.12)
call('pause');shot('end',OUT)
# Restore fixture fields in RAM now; no test pool may be saved later.
for i,(a,b) in enumerate(zip(old,save)):
    if a!=b:call('write_memory',address=hex(base+i),data=bytes((a,)).hex())
report=dict(cue=str(drv.CUE),endpoint=drv.URL,rows=rows,captured_map=dumped,
    fixture_preferences_restored=True,memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
(OUT/'results.json').write_text(json.dumps(report,indent=2)+'\n');print(report,flush=True)
