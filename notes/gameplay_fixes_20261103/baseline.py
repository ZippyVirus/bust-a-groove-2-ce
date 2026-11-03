"""Cold-boot baseline investigation on the user-authorized primary endpoint.
CPU overrides use the existing Debug menu. No save states or card saves.
"""
import json,os,sys,time,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
from drv import *
OUT=Path(__file__).resolve().parent/'runtime';OUT.mkdir(exist_ok=True)
boot(speed=2)
debug_stage(15,obj=7,p1_cpu=90,p2_cpu=90)
time.sleep(12)
print('match',state(),read(0x8005FB56,2),call('get_disc_info'),flush=True)
shot('kitty_pinky_baseline',OUT)
rows=[];seen=set();end=time.monotonic()+100
while time.monotonic()<end and state() in (15,19,23):
    row=dict(frame=call('get_status')['frame_number'],clock=read(0x8008A354,signed=True),
        beat=read(0x8005F7C0,2,signed=True),bar=read(0x8005FB74,2,signed=True),
        phase=read(0x8005E7BC),turn=read(0x8005FB4A,1),
        sides=[])
    for side in (0,1):
        b=raw(0x8005FC18+side*50,50)
        row['sides'].append(dict(command=int.from_bytes(b[2:4],'little'),stock=b[27],
            sitout=struct.unpack_from('<h',b,32)[0],recovery=struct.unpack_from('<h',b,34)[0],
            big=b[40],attack=b[44],hit=b[46]))
        for kind in ('big','hit','attack'):
            key=(side,kind)
            if b[dict(big=40,hit=46,attack=44)[kind]] and key not in seen:
                seen.add(key);shot('baseline_%s_%s'%key,OUT);print(key,row,flush=True)
    rows.append(row);time.sleep(.08)
call('pause')
(OUT/'baseline_hud_trace.json').write_text(json.dumps(rows,indent=1))
shot('baseline_end',OUT)
print('Saved',len(rows),'rows; observed',seen,flush=True)
