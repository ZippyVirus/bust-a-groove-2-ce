"""Opening clip/anchor trace: native 2346, cold boots and real menu inputs only."""
import os,sys,json,struct,time
from pathlib import Path
OUT=Path(__file__).resolve().parent
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
sys.path.insert(0,'C:/workspace/gameplay-fixes-20261103/notes/gameplay_fixes_20261103')
import vs_setup as V
from vs_setup import call,raw,read,drv

stage=int(sys.argv[1]);label=sys.argv[2]
V.prepare(p1=7,p2=4,mode2=1,stage=stage,p1_cpu=255,p2_cpu=255,start_clock=0)
rows=[]
for frame in range(200):
    sides=[]
    for s in (0,1):
        actor=read(0x80060E30+s*8)
        b=drv.rt(actor+0x14B8,0xA0)
        val=lambda off:struct.unpack_from('<i',b,off-0x14B8)[0]
        sides.append(dict(actor=hex(actor),clip=val(0x154C),frame=val(0x1554),
                          permanent=[val(x)for x in(0x14B8,0x14BC,0x14C0)],
                          spawn=[val(x)for x in(0x1524,0x1528,0x152C)],
                          logical=read(0x8005E302+s*36,2,signed=True)))
    row=dict(clock=read(0x8008A354),beat=read(0x8005F7C0,2),bar=read(0x8005FB74,2),
             started=read(0x8005FC06,1),intro=read(0x8005FBCC,2),sides=sides)
    rows.append(row)
    if row['started'] and row['beat']>row['intro']+4:break
    V.step()
(OUT/(label+'.json')).write_text(json.dumps(rows,indent=1)+'\n',encoding='utf-8')
print(label,'samples',len(rows),'first',rows[0],flush=True)
print('observed clips',[sorted(set(r['sides'][s]['clip']for r in rows))for s in(0,1)],flush=True)
