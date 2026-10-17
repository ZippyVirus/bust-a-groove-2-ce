"""Extract BAG1 USA (SCUS_942.63) dance commands: shared 35-move tree + a character's 12 solo moves.
usage: python b1_frida_cmds.py [char=2] [out.json]"""
from mdis import *
from tri import f43f4, f4394
import json
d,base=image('b1exe')
def u32(a): return struct.unpack_from('<I',d,a-base)[0]
def u8(a): return d[a-base]
SYM={0x10:'↑',0x20:'→',0x40:'↓',0x80:'←',1:'△',2:'○',4:'×',8:'□'}
ASC={0x10:'U',0x20:'R',0x40:'D',0x80:'L',1:'Tri',2:'O',4:'X',8:'Sq'}
NAMES='Heat Strike Frida Hamm Kelly Shorty Pinky Kitty-N Hiro Gas-O Kapoeira Robo-Z'.split()
def cmd(p):
    n=u8(p); b=[u8(p+1+i) for i in range(n)]; assert u8(p+1+n)==0xff,hex(p)
    return {'addr':'%08X'%p,'raw':bytes([n]+b+[0xff]).hex(' '),'len':n,
            'seq':' '.join(SYM[x] for x in b),'ascii':' '.join(ASC[x] for x in b)}
def match_table(t):
    """10 slots (final-button masks 0x80054ED0) -> list of (cmd ptr, result id)"""
    out={}
    for i in range(10):
        p=u32(t+4*i)
        if p in (0,0xffffffff): continue
        l=[]
        while u32(p):
            c=cmd(u32(p)); r=u32(p+4); c['result']=r if r!=0xffffffff else -1; l.append(c); p+=8
        out['slot%d_mask%X'%(i,u8(0x80054ed0+i))]=l
    return out
def shared():
    mv={}
    for i in range(1,36):
        a=0x80056708+8*(i-1); lo,hi=struct.unpack_from('<hh',d,a-base); c=cmd(u32(a+4))
        r=f43f4(i); nx=f4394(i)
        c.update({'id':i,'step_row':r>>8,'difficulty_col':r&0xff,'score':hi,'gauge_weight':lo,
                  'next_on_success':([nx,nx+1] if i<22 else [nx]) if nx>0 else [1],'entry_addr':'%08X'%a})
        mv[i]=c
    return mv
def solo(ch):
    t=u32(0x80056D10+4*ch); out=[]
    for k in range(12):
        a=t+8*k; typ,score=struct.unpack_from('<hh',d,a-base); c=cmd(u32(a+4))
        g,j=divmod(k,4); res=(5+g)*10+j
        c.update({'result_id':res,'chain':g,'step':j,'score':score,'type_lo':typ,'entry_addr':'%08X'%a}); out.append(c)
    return t,out
if __name__=='__main__':
    ch=int(sys.argv[1]) if len(sys.argv)>1 else 2
    st,so=solo(ch)
    sh=shared()
    gauge=[struct.unpack_from('<h',d,0x80054e2c-base+2*i)[0] for i in range(7)]
    rows={}
    for i,c in sh.items(): rows.setdefault(c['step_row'],[]).append(i)
    res={'game':'Bust a Groove USA SCUS_942.63','char':ch,'name':NAMES[ch],
     'encoding':'byte list: count n, then n codes (first input first), 0xFF. dirs 10=U 20=R 40=D 80=L (pad>>8&F0); buttons 1=Tri 2=O 4=X 8=Sq (pad>>4&F)',
     'normal_sections_shared_by_all_characters':{
        'note':'used when chart section type 0 (both dance). Same for every character. Tree: step row 0..7, column = difficulty (higher col = longer). After performing id n, next accepted = next_on_success (col+1 or same col); col must be <= gauge level (thresholds 0x80054E2C on 0x80068738+p*4, x1/256 = gauge_weight*combo/2 per hit). Display (0x80033228) shows the higher option if gauge allows. Row 7 (ids 29-35) = finishers; then back to id 1.',
        'gauge_thresholds_80054E2C':gauge,
        'rows':{r:[ '%d:%s'%(i,sh[i]['ascii']) for i in sorted(v,key=lambda i:sh[i]['difficulty_col'])] for r,v in sorted(rows.items())},
        'moves_table_80056708':sh,
        'match_table_80055F00':match_table(0x80055F00)},
     'solo_sections_character_specific':{
        'note':'used only in chart type 1/2 sections (owner = P1/P2); 3 chains of 4 performed in order (x0->x1->x2->x3); a chain can only be started at step 0. result id = (5+chain)*10+step.',
        'table_80056D10_entry':'%08X'%(0x80056D10+4*ch),'table':'%08X'%st,'moves':so,
        'match_table_80056CD8_entry':'%08X'%u32(0x80056CD8+4*ch),'match_table':match_table(u32(0x80056CD8+4*ch))},
     'mode_variants':'none found: matcher 0x8002A048 only uses 0x80056CA0 (14x the same shared table 0x80055F00) and 0x80056CD8 (per char). No EASY/MIX equivalent of BAG2 cfg.'}
    json.dump(res,open(sys.argv[2] if len(sys.argv)>2 else 'frida_bag1_commands.json','w',encoding='utf-8'),ensure_ascii=False,indent=1)
    for r,v in res['normal_sections_shared_by_all_characters']['rows'].items(): print('row',r,v)
    for c in so: print(c['result_id'],c['ascii'],c['score'],c['type_lo'])
