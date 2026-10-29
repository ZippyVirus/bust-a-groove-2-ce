"""Cold-boot character/stage scale survey using native DuckStation MCP."""
import sys,time,json,struct
from pathlib import Path
sys.path.insert(0,str(Path('notes/select_updates_20261025').resolve()))
import runtime as r
HERE=Path(__file__).resolve().parent
r.HERE=HERE
client=r.NativeMCP();client.__enter__()
def call(tool,**args):
    global client
    # Current candidate relinks BSS; old harness addresses are prelink symbols.
    if tool in ('read_memory','write_memory'):
        a=int(args['address'],16)
        if 0x8005e2e0<=a<0x8008d2f8:args['address']=hex(a+0x14a0)
    if tool=='set_speed' and args.get('speed')==2:args['speed']=4
    try:result=client.call(tool,args)
    except RuntimeError as error:
        if 'MCP-Session-Id' not in str(error):raise
        client=r.NativeMCP()
        client.__enter__();result=client.call(tool,args)
    if result.get('isError'):raise RuntimeError(result)
    return json.loads(result['content'][0]['text'])
r.call=call
original_tap=r.tap
def quick_tap(button,wait=.16,slot=0):
    call('press_button',button=button,slot=slot,duration_frames=6)
    time.sleep(.10)
    call('release_button',button=button,slot=slot)
    time.sleep(wait)
r.tap=quick_tap
def stage_by_id(stage_id):
    target={13:12,14:13}.get(stage_id,stage_id)
    for _ in range(16):
        current=r.read(0x80096f56,1)
        if current==target:return
        r.tap('Right' if (target-current)%15 <= (current-target)%15 else 'Left',.16)
    raise RuntimeError('stage cursor failed')
r.stage=stage_by_id
select_state_ready=False

def actors():
    pointers=struct.unpack('<4I',r.raw(0x80060e30,16));out=[]
    for slot,p in enumerate(pointers):
        if not 0x80010000<=p<0x80200000:continue
        b=r.raw(p,0x1558)
        def ints(off):return list(struct.unpack_from('<3i',b,off))
        out.append(dict(slot=slot,pointer=hex(p),id=b[4],side=b[5],costume=b[6],
            current=ints(0x14e4),base=ints(0x1514),anchor=ints(0x14b8),spawn=ints(0x1524),position=ints(0x810),
            clip=struct.unpack_from('<i',b,0x154c)[0]))
    return out

def match(p1,p2,stage,costume=False):
    global select_state_ready
    from hashlib import sha256
    disc_hash=sha256((r.ROOT/'BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()
    reuse=sys.argv[1] in ('survey','full')
    if reuse and select_state_ready:
        receipt=json.loads((HERE/'fresh_state.json').read_text())
        assert receipt['disc_sha256']==disc_hash,'Discard test state after a disc change'
        r.call('load_state',slot=10);r.call('continue');time.sleep(.25)
    else:
        r.boot();r.options()
        for _ in range(4):r.tap('Down',.15)
        r.tap('Cross',.5);r.tap('Cross',.5);r.wait(0x8005e7b4,13);time.sleep(.5)
        if reuse:
            import shutil
            states=r.call('list_save_states')['states']
            old=next((x for x in states if x['slot']==10 and not x['global']),None)
            if old:
                backup=HERE/'original_slot10.sav'
                assert not backup.exists(),'Original state backup already exists; reconcile before reuse'
                shutil.copy2(old['path'],backup)
            r.call('pause');r.call('save_state',slot=10);r.call('continue')
            (HERE/'fresh_state.json').write_text(json.dumps(dict(disc_sha256=disc_hash,
                original=old,slot=10,created_from='cold boot of final candidate at debug character select'),indent=2)+'\n')
            select_state_ready=True
    r.choose(p1);r.tap('Circle' if costume else 'Cross',.25);r.tap('Cross',.25)
    # Debug P2 is controlled by controller 1.
    original=r.choose.__globals__['tap']
    def p2tap(button,wait=.2,slot=0):return original(button,wait,0)
    r.choose.__globals__['tap']=p2tap
    try:r.choose(p2,side=1)
    finally:r.choose.__globals__['tap']=original
    r.tap('Circle' if costume else 'Cross',.25);r.tap('Cross',.5)
    r.wait(0x80096cbc,3);r.stage(stage);r.tap('Cross',.1)
    end=time.monotonic()+40
    while time.monotonic()<end:
        row=r.sample()
        if row['state']==15 and row['phase']==1 and row['clock']>750:break
        time.sleep(.15)
    else:raise RuntimeError(('match timeout',row))
    r.call('pause');result=dict(p1=p1,p2=p2,stage=stage,alternate=costume,
        packed=r.raw(0x8008a318,2).hex(),sample=row,actors=actors())
    r.shot(f'{sys.argv[1]}_{stage}_{p1}_{p2}_{int(costume)}')
    if sys.argv[1]!='before':
        table=list((r.ROOT/'BAG2_build/candidate/prelink/SLUS_011.59').read_bytes()[0x4347c:0x4347c+18])
        for actor in result['actors']:
            ident=actor['id'];native=table[ident]
            if actor['side']>1 and ident==6:native=47
            if actor['side']>1 and ident==14:native=60
            expected=(native*132+42)//85 if stage in (13,14) else native
            assert actor['base']==[expected]*3,(actor,expected)
            assert actor['current']==[expected]*3,(actor,expected)
            height=[0]*12+[-88,-80,-88,-40,-236,-144]
            y=height[ident]
            if actor['side']>1 and ident==6:y-=72
            if actor['side']>1 and ident==14:y-=48
            expected_y=int((y*132+(-42 if y<0 else 42))/85) if stage in (13,14) else y
            if sys.argv[1]!='floor_before':assert actor['spawn'][1]==expected_y,(actor,expected_y)
        result['scale_assertions']='passed'
    r.call('continue');print(json.dumps(result),flush=True);return result

if __name__=='__main__':
    mode=sys.argv[1];out=HERE/(mode+'.json')
    rows=json.loads(out.read_text()) if mode=='survey' and out.exists() else []
    cases=[(0,8,13),(0,9,14)] if mode=='before' else (
        [(i,i+1,stage) for stage in (13,14) for i in range(0,20,2)]+
        [(22,8,13),(22,9,14),(8,0,13,True),(9,0,14,True),(8,9,0)]
        if mode=='survey' else json.loads(sys.argv[2]))
    for case in cases:
        if any((x['p1'],x['p2'],x['stage'],x['alternate'])==tuple(list(case[:3])+[bool(case[3]) if len(case)>3 else False]) for x in rows):continue
        rows.append(match(*case));(HERE/(mode+'.json')).write_text(json.dumps(rows,indent=2)+'\n')
    r.call('set_speed',speed=1)
