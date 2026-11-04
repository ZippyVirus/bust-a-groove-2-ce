"""Compare ordinary and ported Stage Select with real selections, no save."""
import hashlib,json,os,struct,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/tests/gameplay-fixes-20261103/hud_blue'
sys.path.insert(0,str(ROOT/'notes/css_variants_20261101/runtime'))
from css import *
import drv
OUT=Path(__file__).parent/'select_reference';OUT.mkdir(exist_ok=True)
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest();rows=[]
for name,obj in [('native',0),('ported',18)]:
    boot(speed=2);two_player();choose(obj,0);choose(7,1)
    for side in (0,1):tap('Cross',.5,side);tap('Cross',.8,side)
    assert read(0x80096CBC)==3
    time.sleep(2);call('pause');shot(name,OUT)
    call('read_memory',address='0x80000000',size=2097152,path=str(OUT/(name+'.ram')))
    call('dump_vram',path=str(OUT/(name+'_vram.png')),format='png')
    rows.append(dict(name=name,object=obj,panels=raw(0x80096D10,0x90).hex(),
        emblem=raw(0x80096880,48).hex(),portrait_slots=raw(0x800A2900,96).hex(),
        retail_portrait_slots=raw(0x80096160,96).hex()))
(OUT/'results.json').write_text(json.dumps(dict(cue=str(drv.CUE),endpoint=drv.URL,rows=rows,
    memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before),indent=2)+'\n')
print('Finished native/ported Stage Select references',flush=True)
