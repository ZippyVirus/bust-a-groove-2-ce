"""Prepare guarded Hamm byte edits for the live Studio project.

Run once after exporting current Studio edits. Existing baselines and edits are
inputs, never replaced. --apply sends the reviewable plan to Ghidra transactions.
"""
import argparse,json,struct,urllib.request,urllib.parse,urllib.error
from pathlib import Path
import ce_ghidra as g
from frida_extasm import ExtAssembler
import hamm_assets as h
import hamm_stage

CAVES=[(0x800483AC,200),(0x80048520,204),(0x8004819C,152),(0x80047DDC,180),
       (0x80048294,96),(0x800240AC,160),(0x80038D34,100),(0x80038E80,148),
       (0x800396DC,128),(0x800403E0,144),(0x80041AD8,100),(0x8003ACCC,96),
       (0x8003FA1C,104),(0x8003DDEC,76),(0x8001F720,192),(0x80048784,52)]

class Plan:
    def __init__(self):
        self.m=json.loads(g.MANIFEST.read_text());self.e=g.read_edits();self.data={};self.changes={};self.symbols={}
        for c in self.m['components']:
            b=bytearray(Path(c['baseline']).read_bytes())
            old=next((x for x in self.e['components'] if x['name']==c['name']),{})
            for q in old.get('changes',[]):
                o=q['offset'];a=bytes.fromhex(q['old']);n=bytes.fromhex(q['new'])
                assert b[o:o+len(a)]==a;b[o:o+len(n)]=n
            self.data[c['name']]=(int(c['base'],16),b)
        self.caves=[]
        base,b=self.data['Main Executable'];retail=(h.ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        for a,n in CAVES:
            if b[a-base:a-base+n]==retail[a-base:a-base+n]:self.caves.append([a,n])
    def get(self,name,a,n):
        base,b=self.data[name];return bytes(b[a-base:a-base+n])
    def put(self,name,a,data,why,code=True):
        old=self.get(name,a,len(data))
        if old==data:return
        self.changes.setdefault(name,[]).append(dict(address=f'{a:08X}',old=old.hex(),new=data.hex(),
                                                    disassemble=code,reason=why))
        base,b=self.data[name];b[a-base:a-base+len(data)]=data
    def jump(self,name,a,target,link=False,why='Hamm hook'):
        self.put(name,a,struct.pack('<I',(0x0C000000 if link else 0x08000000)|(target>>2)&0x3FFFFFF),why)
    def allocate(self,name,blob=None,source=None):
        options=[]
        for i,(a,n) in enumerate(self.caves):
            if source:
                asm=ExtAssembler(a);asm.add(source);data=asm.finish()
            else:data=blob
            if len(data)<=n:options.append((n-len(data),i,a,data))
        if not options:raise ValueError(f'No cave for {name}')
        _,i,a,data=min(options)
        self.caves[i][0]+=len(data);self.caves[i][1]-=len(data)
        # Clearing obsolete instructions is required even for data placed in a
        # former function. The annotation pass types these allocated tables.
        self.symbols[name]=f'{a:08X}';self.put('Main Executable',a,data,name,True)
        return a
    def word(self,name,a,value,why):self.put(name,a,struct.pack('<I',value),why)
    def imm(self,name,a,value,why):
        w=struct.unpack('<I',self.get(name,a,4))[0];self.word(name,a,(w&0xFFFF0000)|(value&65535),why)

def make():
    p=Plan();main='Main Executable'
    # Model rows 130 and 132 are exact retail duplicates. Consolidate their
    # references before reusing those TOC rows for Hamm's two VS packages.
    for a,n in [(0x80056850,72),(0x8003B8BC,144)]:
        data=bytearray(p.get(main,a,n*2))
        for i in range(n):
            v=struct.unpack_from('<H',data,i*2)[0]
            if v in (130,132):struct.pack_into('<H',data,i*2,v-1)
        p.put(main,a,data,'Alias byte-identical retail model rows',False)
    for side,site,entry in [(0,0x80033FB8,46),(1,0x800340E0,47),(0,0x800342B0,48),(1,0x800343F4,48)]:
        helper=p.allocate(f'Hamm_Load_{entry}_P{side+1}',source=f'''
 lui t6, 0x8009
 lbu t6, {-0x5CE8+side}(t6)
 li t7, 0x80
 andi t6, t6, 0xdf
 bne t6, t7, native
 nop
 li a0, {entry}
native:
 j 0x8001f5e8
 nop
''')
        p.jump(main,site,helper,True)
    # Preserve original VS helper branches and their Frida behavior.
    for old,entry,dst,reg,shift in [(0x8004A940,130,'a0','t0',1),(0x8004A96C,132,'a0','t0',1),
                                    (0x8004A998,None,'v1','t0',2),(0x8004A9C8,None,'t0','t1',2)]:
        assignment=f'li {dst}, {entry}' if entry else f'la {dst}, HAMM_NAME'
        if not entry:
            name=p.symbols.get('HAMM_NAME')
            if name is None:name=f'{p.allocate("HAMM_NAME",blob=b"HAMM\0\0\0\0"):08X}'
            assignment=f'la {dst}, 0x{name}'
        helper=p.allocate(f'Hamm_VS_{old:08X}',source=f'''
 andi t6, v0, 0xdf
 li t7, 0x80
 bne t6, t7, native
 nop
 {assignment}
 jr ra
 nop
native:
 andi {reg}, v0, 0x1f
 sll {reg}, {reg}, {shift}
 j {old+8}
 nop
''')
        p.jump(main,old,helper);p.word(main,old+4,0,'VS trampoline delay slot')
    record=p.allocate('Hamm_HUD_Record',blob=struct.pack('<4BH2x',56,168,64,7,1))
    hud=p.allocate('Hamm_HUD_Offset',source=f'''
 sltiu v0, t0, 4
 beq v0, zero, hamm
 nop
 sltiu v0, t0, 2
 beq v0, zero, frida
 nop
 sll v0, t0, 3
 subu v0, v0, t0
 sll v0, v0, 2
 subu v0, v0, t0
 jr ra
 sll v0, v0, 2
frida:
 j 0x8004aa18
 nop
hamm:
 la v1, {record}
 la v0, 0x8009eb20
 subu v1, v1, v0
 jr ra
 move v0, zero
''')
    p.jump(main,0x8004A9F8,hud);p.word(main,0x8004A9FC,0,'HUD trampoline delay slot')
    fever=p.allocate('Hamm_Fever_Load',source='''
 lbu t6, 6(a2)
 nop
 sltiu t7, t6, 4
 bne t7, zero, native
 nop
 li a0, 50
 j 0x8001f5e8
 nop
native:
 j 0x8004aa70
 nop
''')
    p.jump(main,0x8003147C,fever,True)
    # Extra character object 19 becomes Heat's id with a separate costume
    # namespace. Run before the existing extra-cell and Frida fixups.
    fix=p.allocate('Hamm_Select_StoreIdentity',source='''
 lui t0, 0x8006
 li t2, 19
 lw t1, -0x470(t0)
 li t3, 4
 bne t1, t2, p2
 nop
 sw zero, -0x470(t0)
 sb t3, -0x4a8(t0)
p2:
 lw t1, -0x46c(t0)
 nop
 bne t1, t2, done
 nop
 sw zero, -0x46c(t0)
 sb t3, -0x4a7(t0)
done:
 lui t0, 0x8006
 lw t1, -0x470(t0)
 j 0x800a2124
 nop
''')
    p.jump('Select Extension',0x800A211C,fix);p.word('Select Extension',0x800A2120,0,'Identity delay slot')
    # Loader row 43 now includes Hamm's data and setup routine.
    p.jump(main,0x8002D9D4,0x800A8100)
    # Chosen added stages use stage 0's bounded engine tables; their loader
    # installs the corresponding overlay, chart, texture records and camera.
    p.word(main,0x8002D95C,0x2D09000D,'Added stage IDs >=13 use host stage 0')
    p.word(main,0x8002D960,0x15200002,'Native stage IDs below 13 keep their value')
    _,slots=hamm_stage.build()
    table=p.allocate('Hamm_Stage_Slots',blob=b''.join(struct.pack('<II',a,v) for a,v in slots.items()))
    stage=p.allocate('Hamm_Stage_Load',source=f'''
 lui t0, 0x8009
 lbu t1, -0x5cf8(t0)
 lbu t2, -0x5ce7(t0)
 bne t1, zero, native
 nop
 lui t3, 0x8003
 lbu t3, -0x12b7(t3)
 li t4, 0x8e
 beq t3, t4, hamm
 andi t2, t2, 0xdf
 li t4, 0x80
 bne t2, t4, native
 nop
hamm:
 la t3, {table}
 li t4, {len(slots)}
copy:
 lw t5, 0(t3)
 lw t6, 4(t3)
 addiu t3, t3, 8
 addiu t4, t4, -1
 bne t4, zero, copy
 sw t6, 0(t5)
 li a0, 49
 j 0x8001f5e8
 nop
native:
 la t3, 0x80055f64
 la t4, 0x80054a94
 sw t4, 0(t3)
 j 0x80018818
 nop
''')
    p.jump(main,0x800341C0,stage,True)
    music=p.allocate('Hamm_XA_Route',source='''
 bne a0, zero, native
 lui t6, 0x8005
 lw t6, 0x2f44(t6)
 la t7, 0x801db6b8
 bne t6, t7, native
 nop
 li a0, 27
native:
 j 0x8004aa44
 nop
''')
    p.jump(main,0x80035768,music)
    # Same fixed reservation as the old channel; length follows actual sectors.
    source=(h.BAG1_JPN/'XA/DANCEXA1.XA').read_bytes()   # JP version since 2026-10-24
    count=sum(source[i+1]==3 and bool(source[i+2]&4) for i in range(0,len(source),2336))
    p.put(main,0x80048CB0+27*2,struct.pack('<H',round(count/18.75)-4),'Hamm XA duration',False)
    # Extend the ring's four directional bounds (14 slots ->15) and always
    # make the added stage bit selectable. These are instruction immediates.
    name='Character Select';base,data=p.data[name]
    for off in range(0x80091110-base,0x80091580-base,4):
        w=struct.unpack_from('<I',data,off)[0]
        if w>>26==10 and w&65535==14:p.imm(name,base+off,15,'15 stage ring slots')
        if w>>26==9 and (w>>21)&31==0 and w&65535==13:p.imm(name,base+off,14,'Last stage ring slot 14')
    p.imm(name,0x80090460,0x6800,'Frida and Hamm stage bits always available')
    p.jump(name,0x80091628,0x800A8300)
    # All row-33 duplicate extra-animation references must remain row 33.
    data=bytearray(p.get(main,0x80056704,72))
    for i in range(36):
        v=struct.unpack_from('<H',data,i*2)[0]
        if v in range(46,51):struct.pack_into('<H',data,i*2,33)
    p.put(main,0x80056704,data,'Preserve animation aliases for repurposed rows',True)
    return p

def _request_once(endpoint,**params):
    opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
    r=urllib.request.Request('http://127.0.0.1:8080/'+endpoint,
                             data=urllib.parse.urlencode(params).encode())
    try:
        with opener.open(r,timeout=40) as response:result=json.load(response)
    except urllib.error.HTTPError as error:
        raise RuntimeError(error.read().decode()) from error
    if result.get('error'):raise RuntimeError(result)
    return result


def request(endpoint, **params):
    """A save right after a patch can hit the patch's closing transaction: retry only that."""
    import time
    for attempt in range(40):
        try:
            return _request_once(endpoint, **params)
        except RuntimeError as error:
            if endpoint != 'save_program' or 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                raise
            time.sleep(.5)


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--apply',action='store_true');args=parser.parse_args()
    p=make();doc=dict(symbols=p.symbols,components=p.changes)
    path=h.OUT/'studio_plan.json';path.write_text(json.dumps(doc,indent=2)+'\n')
    print('Plan:',path,'regions',sum(map(len,p.changes.values())),'symbols',len(p.symbols))
    if args.apply:
        for name,changes in p.changes.items():
            component=next(c for c in p.m['components'] if c['name']==name)
            print(name,request('patch_bytes',project='BAG2CE_Studio',path=component['project_path'],
                               changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
            print(request('save_program',project='BAG2CE_Studio',path=component['project_path']))

if __name__=='__main__':main()
