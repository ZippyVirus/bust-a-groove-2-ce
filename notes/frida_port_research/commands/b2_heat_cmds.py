"""Dump BAG2 USA per-character command lists (exe 0x8004EDCC ids 1-42, 0x8004F00C ids 50-80) to JSON.
usage: python b2_heat_cmds.py [char=0] [out.json]"""
from mdis import *
import json
d,base=image('b2exe')
def u32(a): return struct.unpack_from('<I',d,a-base)[0]
ENT=[struct.unpack_from('<H',d,0x80056778-base+2*i)[0] for i in range(36)]
OBASE=(0x801CC510,0x801D3B64)
SYM={0x1000:'↑',0x2000:'→',0x4000:'↓',0x8000:'←',0x10:'△',0x20:'○',0x40:'×',0x80:'□',0x8:'R1',0x4:'L1',0x2:'R2',0x1:'L2'}
ASC={0x1000:'U',0x2000:'R',0x4000:'D',0x8000:'L',0x10:'Tri',0x20:'O',0x40:'X',0x80:'Sq',0x8:'R1',0x4:'L1',0x2:'R2',0x1:'L2'}
def nm(m,t): return '+'.join(v for k,v in t.items() if m&k) or '?'
def ovl(e): return [x for p,k,n,x in rows_of(bag2_entry(e)) if k=='DBI_'][0][12:]
o4,o4b=image('b2ov:4:8008F6C0')
NEXT={i:[o4[0x8009ec98-o4b+2*i],o4[0x8009ec98-o4b+2*i+1]] for i in range(1,43)}
NEXT3={i:o4[0x8009ecf0-o4b-0x32+i] for i in range(50,81)}
def dump(ch):
    res={'char':ch,'note':'raw = u16 pad masks as stored (last input first, 0-terminated); input = player order',
         'level_start_ids_8004ED8C':list(d[0x8004ed8c-base:0x8004ed91-base]),
         'type3_groups':{'singles_8004ED94':[50,51,52],'pairs_8004ED9C(id,id+1)':[53,55,57,59,61,63],'quads_8004EDA4(id..id+3)':[65,69,73,77]},
         'next_ids_1_42_ov4_8009EC98':NEXT,'next_ids_50_80_ov4_8009ECF0':NEXT3,'cfg':{}}
    for cfg in range(3):
        slot=0; e=ENT[ch+18*slot]; b=ovl(e); ob=OBASE[slot]
        out={}
        for tb,ids,adj in ((0x8004EDCC,range(1,43),0),(0x8004F00C,range(50,81),-0xc8)):
            t=u32(tb+ch*32+cfg*8+slot*4)
            for i in ids:
                p=struct.unpack_from('<I',b,t+4*i+adj-ob)[0]
                o=p-ob; raw=[]
                while True:
                    v=struct.unpack_from('<H',b,o)[0]
                    if v==0 or len(raw)>16: break
                    raw.append(v); o+=2
                inp=raw[::-1]
                out[i]={'ptr':'%08X'%p,'raw':['%04X'%v for v in raw],'len':len(inp),
                        'seq':' '.join(nm(v,SYM) for v in inp),'ascii':' '.join(nm(v,ASC) for v in inp)}
        res['cfg'][cfg]={'entry':e,'table_1_42':'%08X'%u32(0x8004EDCC+ch*32+cfg*8),'table_50_80':'%08X'%u32(0x8004F00C+ch*32+cfg*8),'cmds':out}
    return res
if __name__=='__main__':
    ch=int(sys.argv[1]) if len(sys.argv)>1 else 0
    r=dump(ch)
    json.dump(r,open(sys.argv[2] if len(sys.argv)>2 else 'heat_bag2_commands.json','w',encoding='utf-8'),ensure_ascii=False,indent=1)
    for cfg in range(3):
        c=r['cfg'][cfg]['cmds']; print('cfg',cfg,'maxlen',max(v['len'] for v in c.values()),'buttons',sorted({x for v in c.values() for x in v['ascii'].split()}))
