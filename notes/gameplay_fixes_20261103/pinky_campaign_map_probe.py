"""Ordinary 1P loader with a RAM-only Pinky rival-pool fixture; no saves/states."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ.setdefault('BAG2CE_CANDIDATE','C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_names')
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/'pinky_campaign_map';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
boot(speed=1)
# Use the exact pool_store codec; change only RAM settings, never card data.
base=R.linked(0x8004F650,drv.EXE);assert base==0x800548CC
save=bytearray(rt(base,148));old=bytes(save);pool=1<<20
rawmask=pool^0x7BF
rawmask=(rawmask&~((1<<6)|(1<<11)))|((pool>>12)&(1<<6))|(((pool>>24)&1)<<11)
save[0x45]=rawmask&255;save[0x46]=(rawmask>>8)&255
save[0x47]=(save[0x47]&0x3F)|((rawmask>>10)&0xC0)|0x30
if (save[0x91]&3)<2:save[0x92:0x94]=save[0x3F:0x41]
save[0x3A]=(pool>>26)&0x3F
save[0x91]=(save[0x91]&0x80)|3|((pool>>17)&12)|((pool>>18)&16)|((pool>>20)&32)|((pool>>15)&64)
call('write_memory',address=hex(base),data=save.hex());assert poolmask()==pool
if os.environ.get('CAMPAIGN_CPU_FIXTURE')=='1':write(0x800527FC,bytes((100,0)))
one_player();choose(7);tap('Cross',.3);tap('Cross',.03)
rows=[]
for i in range(45):
 row=dict(index=i,state=state(),step=read(0x8005E7BC),substep=read(0x8005E7C0))
 shot(f'load_{i:02d}_state{row["state"]}',OUT);rows.append(row)
 if row['state']==15:break
 time.sleep(.18)
call('pause');shot('end',OUT)
call('read_memory',address='0x80000000',size=2097152,path=str(OUT/'loaded.ram'))
call('dump_vram',path=str(OUT/'loaded_vram.png'),format='png')
(OUT/'results.json').write_text(json.dumps(dict(cue=str(drv.CUE),endpoint=drv.URL,
 fixture='RAM-only rival pool 1<<20 plus RANDOM/REPEAT; real 1P Kitty selection/loading',
 original_settings=old.hex(),fixture_settings=save.hex(),rows=rows,
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before),indent=2)+'\n')
print(rows,flush=True)
