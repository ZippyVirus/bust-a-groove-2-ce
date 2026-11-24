"""Native emulator experiments. Explicit endpoint; controller input only; no save states.

FORK (2026-11-17, combat rebalance Phase 0 step 8) of
C:/workspace/battle-balance-20261108/notes/battle_balance_20261108/harness.py. Changes: the project root, the
image (and its executable) and the run-data folder come from environment.json / the environment instead of the
primary checkout's candidate; client name. Measurement code is unchanged.

Examples (from the worktree): python notes/battle_balance_20261108/harness.py boot
python notes/battle_balance_20261108/harness.py tap Down Cross
python notes/battle_balance_20261108/harness.py run --p1 accurate --p2 good --seed 101
"""
import argparse, base64, csv, hashlib, http.client, json, os, random, struct, sys, time, uuid
from datetime import datetime, timezone
from pathlib import Path
sys.stdout.reconfigure(encoding='utf-8')
HERE=Path(os.environ.get('BATTLE_BALANCE_HOME',str(Path(__file__).resolve().parent)))
PROJECT=Path(os.environ.get('BAG2CE_PROJECT',str(Path(__file__).resolve().parents[3])))
sys.path.insert(0,str(PROJECT/'tools'))
from duckstation_http import NativeMCP
import relayout as R
import native_tables as N
N.layout()
ENV=json.loads((HERE/'environment.json').read_text())
EXE=(Path(ENV['disc']).parent/'files/SLUS_011.59').read_bytes()
DATA=Path(ENV.get('data',str(HERE/'data')))
# NEW CE 2026-11-19: the groove bar (lamp_meter.c, REBALANCE): owners[9], ages[9], next, newest, pop; its address
# comes from the compiled pool's receipt, so it follows the build being tested (None before the groove import).
# 2026-11-23: the pool's addresses belong to the disc under test: a copy saved next to it (imported_symbols.json) wins
# over the working tree's receipt, which a rebuild for the next image changes under a running batch
_SYMFILE=Path(ENV['disc']).parent/'imported_symbols.json'
_SYMS=json.loads((_SYMFILE if _SYMFILE.exists() else PROJECT/'decomp/timing_display/imported.json').read_text())['symbols']
GROOVE=_SYMS.get('G')
COMBAT=_SYMS.get('CE_Combat')   # NEW CE 2026-11-19: both sides' CombatSide (meter Q8 at +0, profile +6, flight +7)
BUTTONS={0x10:'Triangle',0x20:'Circle',0x40:'Cross',0x80:'Square',0x1000:'Up',0x2000:'Right',0x4000:'Down',0x8000:'Left',8:'R1',4:'L1',2:'R2',1:'L2'}

class PersistentMCP(NativeMCP):
    """Keep one HTTP connection and MCP session for an entire bounded batch."""
    def __init__(self):
        # 2026-11-23: 300 s (was 120): after a long session the emulator's shutdown + cold boot can take longer
        super().__init__(ENV['endpoint'],timeout=300)
        from urllib.parse import urlparse
        self.conn=http.client.HTTPConnection('127.0.0.1',urlparse(ENV['endpoint']).port,timeout=300)
    def request(self,method,params=None,notification=False):
        self.sequence+=1
        p={'jsonrpc':'2.0','method':method}
        if not notification:p['id']=self.sequence
        if params is not None:p['params']=params
        h={'Content-Type':'application/json','Accept':'application/json, text/event-stream'}
        if self.session:h.update({'MCP-Session-Id':self.session,'MCP-Protocol-Version':self.version})
        self.conn.request('POST','/mcp',json.dumps(p),h)
        r=self.conn.getresponse(); body=r.read().decode()
        if r.status>=400:raise RuntimeError(f'HTTP {r.status}: {body}')
        self.session=r.getheader('MCP-Session-Id') or self.session
        if not body:return None
        if 'text/event-stream' in (r.getheader('Content-Type') or ''):
            messages=[json.loads(s[5:].strip()) for s in body.splitlines() if s.startswith('data:')]
            m=next(m for m in messages if m.get('id')==p.get('id'))
        else:m=json.loads(body)
        if 'error' in m:raise RuntimeError(m['error'])
        return m['result']

class Game:
    def __enter__(self):
        self.c=PersistentMCP().__enter__();return self
    def __exit__(self,*a):self.c.close();self.c.conn.close()
    def call(self,name,**args):
        r=self.c.call(name,args)
        if r.get('isError'):raise RuntimeError((name,args,r))
        return json.loads(r['content'][0]['text'])
    def raw(self,a,n,linked=True):
        a=R.linked(a,EXE) if linked else a
        return bytes.fromhex(self.call('read_memory',address=hex(a),size=n)['data'])
    def val(self,a,n=4,signed=False):return int.from_bytes(self.raw(a,n),'little',signed=signed)
    def tap(self,b,slot=0,wait=.35):
        self.call('press_button',button=b,slot=slot,duration_frames=3)
        time.sleep(.10);self.call('release_button',button=b,slot=slot);time.sleep(wait)
    def boot(self):
        actual=hashlib.file_digest(Path(ENV['disc']).with_suffix('.bin').open('rb'),'sha256').hexdigest()
        assert actual==ENV['disc_sha256'],'Candidate changed since environment inventory; start a new explicit baseline'
        if self.call('get_status')['state']!='shutdown':self.call('shutdown_system',save_resume_state=False)
        self.call('boot_game',path=ENV['disc'],fast_boot=True)
        self.call('set_speed',speed=2)
        for _ in range(60):
            if self.val(0x8005E7B4)==7:break
            self.tap('Start',wait=.4)
        else:raise RuntimeError('title timeout')
        time.sleep(2)
        print('cold boot title',self.call('get_status',detail='full'),flush=True)
    def choose(self,want,side=0):
        grid=[[0,2,5,1],[3,10,9,8],[7,4,11,6],[12,13,16,14],[15,17,18,19],[20,21,22,23]]
        pos={v:(r,c) for r,row in enumerate(grid) for c,v in enumerate(row)}
        for _ in range(24):
            cur=self.val(0x80096F16+side*32,1)
            if cur==want:return
            r,c=pos[cur];tr,tc=pos[want]
            self.tap('Down' if r<tr else 'Up' if r>tr else 'Right' if c<tc else 'Left',slot=side)
        raise RuntimeError(('select failed',want,cur))
    def prepare(self,p1=0,p2=7,stage=0,mode=0,cpu=None):
        self.boot()
        # CPU overrides through the real menu; no save action.
        if cpu is not None:
            self.tap('Up');self.tap('Cross',wait=1.5)
            assert self.val(0x8005E7B4)==21,('not Options',self.val(0x8005E7B4))
            assert self.val(0x8009E58C,1)==0,('not main Options',self.val(0x8009E58C,1))
            for _ in range(12):
                if self.val(0x80191AD5,1)==4:break
                self.tap('Down')
            assert self.val(0x80191AD5,1)==4
            self.tap('Cross',wait=1.5)
            assert self.val(0x8009E58C,1)==3,('not Debug',self.val(0x8009E58C,1))
            for side,level in enumerate(cpu):
                if level is None:continue
                for _ in range(12):
                    if self.val(0x80191AD5,1)==2+side:break
                    self.tap('Down')
                for _ in range(30):
                    if self.val(0x800527FC+side,1)==level:break
                    self.tap('Right')
                assert self.val(0x800527FC+side,1)==level,('CPU level',side,level,self.val(0x800527FC+side,1),self.val(0x80191AD5,1),self.val(0x8009E58C,1))
            for _ in range(8):
                print('CPU menu exit',self.val(0x8005E7B4),self.val(0x8009E58C,1),self.val(0x80191AD5,1),flush=True)
                if self.val(0x8005E7B4)==7:break
                self.tap('Triangle',wait=1)
            assert self.val(0x8005E7B4)==7,('failed returning to title',self.val(0x8005E7B4))
        self.tap('Down');self.tap('Cross',wait=1)
        deadline=time.monotonic()+20
        while self.val(0x8005E7B4)!=13:
            if time.monotonic()>deadline:raise RuntimeError('VS select timeout')
            time.sleep(.1)
        time.sleep(.5)
        # 2026-11-23: in the VERSUS select (candidate af52dfd) P2's first press joins it; when P2's cursor already rests on
        # the wanted character (Comet, object 2), choose() pressed nothing, the join used up the select press and the
        # mode menu was never confirmed (runtime: sel_steps.png). One direction press on pad 2 joins first; choose()
        # then puts the cursor where it belongs.
        self.choose(p1,0);self.tap('Right',slot=1);self.choose(p2,1)
        for side in (0,1):
            self.tap('Cross',slot=side,wait=.5)
            for _ in range(mode):self.tap('Down',slot=side)
            self.tap('Cross',slot=side,wait=.6)
        for _ in range(30):
            if self.val(0x80096F56,1)==stage:break
            self.tap('Right')
        assert self.val(0x80096F56,1)==stage
        self.call('pause');self.call('set_speed',speed=1)
        self.call('press_button',button='Cross',slot=0,duration_frames=3)
        # Capture starts before loading, thus before any score-producing gameplay.
    def step(self):
        r=self.call('frame_step')
        end=time.monotonic()+5
        while self.call('wait_for_pause')['status']!='paused':
            if time.monotonic()>end:raise RuntimeError('frame_step pause timeout')
            time.sleep(.001)
        return r.get('frame_number')
    def snapshot(self,frame):
        block=self.raw(0x8005F7C0,0x4E8)
        def v(a,n=4,s=False):
            i=a-0x8005F7C0;return int.from_bytes(block[i:i+n],'little',signed=s)
        xa=self.raw(0x8008A2A8,0xB0)
        lamp=self.raw(0x8009EE80,0x53C)
        anim=self.raw(0x8005E2E8,0x1E0)
        flow=self.raw(0x8005E7B4,16)
        sides=[]
        for s in (0,1):
            a=0x8005FC18+s*50;j=anim[s*36:(s+1)*36]
            sides.append(dict(command=v(a+2,2),command_len=v(a+8,1),streak=v(a+22,2,True),last_result=v(a+24,2,True),
                stock=v(a+27,1),tier=v(a+28,2),attack_timer=v(a+30,2,True),sitout=v(a+32,2,True),
                recovery=v(a+34,2,True),power=v(a+38,2,True),big_move=v(a+40,1),miss=v(a+41,1),
                result_kind=v(a+42,1),just=v(a+43,1),attack=v(a+44,1),hit=v(a+46,1),cpu_level=v(a+48,1),
                steps=int.from_bytes(j[16:17],'little',signed=True),input_time=int.from_bytes(j[8:10],'little',signed=True),
                judged_command=int.from_bytes(j[22:24],'little',signed=True),judged_offset=int.from_bytes(j[12:14],'little',signed=True),
                good_total=v(0x8005FC98+s*4),just_total=v(0x8005FC88+s*4)))
            sides[-1]['opportunities_total']=v(0x8005FBF8+s*4)
        scores=[v(0x8005FBE8+s*4,4,True) for s in (0,1)]
        total=v(0x8005FCA2,2);beat=v(0x8005F7C0,2,True);bar=v(0x8005FB74,2,True)
        flow=list(struct.unpack('<4I',flow))
        return dict(frame=frame,clock=int.from_bytes(xa[0xAC:0xB0],'little'),beat=beat,bar=bar,measure=bar//4,
            total_beats=total,progress=beat/total if total else None,flow=flow,
            overlay_valid=flow[0]==19 and flow[1]==1,stage_request=v(0x8005FCA0,1),
            hype_level=v(0x8005FB70,1),hype_voice_tick=v(0x8005FC91,1),
            scores=scores,gap=scores[0]-scores[1],section=v(0x8005FB4A,1),next_section=v(0x8005FC0D,1),
            section_raw=v(0x8005FC09,1),turn_owner=v(0x8005FBDE,1),turn_owner2=v(0x8005FB5C,1),
            next_section_beats=v(0x8005FC0A,1),section_beats_left=v(0x8005FB48,2),
            winner=v(0x8005FB89,1),bonus=[v(0x8005FBDC+s,1) for s in (0,1)],bonus_latched=v(0x8005FB52,1),
            score_panel_pulse=[v(0x8005FB42+s,1) for s in (0,1)],
            popups=[[{'state':lamp[0xF0+s*0x226+p*0x112+0x104],
                       'type':int.from_bytes(lamp[0xF0+s*0x226+p*0x112+0x105:0xF0+s*0x226+p*0x112+0x106],'little',signed=True)}
                       for p in (0,1)] for s in (0,1)],
            sentinel=v(0x8005FBC5,1,True),ownership=v(0x8005FBF4,1),judge_tick=v(0x8005FBC8,1),
            bar_judged=v(0x8005FC01,1),commands_started=v(0x8005FC06,1),
            columns=[lamp[s*76+72] for s in range(3)],shown=[lamp[s*76+73] for s in range(3)],
            delivered=list(lamp[228:230]),matched=lamp[232],handler=lamp[233],finale_state=lamp[234],
            pulse=list(lamp[235:237]),groove=list(self.raw(GROOVE,24)) if GROOVE else None,
            combat=list(self.raw(COMBAT,32)) if COMBAT else None,scoring_beats=v(0x8005F7D8,2),
            stage_events=xa[:32].hex(),sides=sides,
            stage_camera_gate=int.from_bytes(anim[0x1D4:0x1D8],'little',signed=True),
            stage_effect_id=v(0x8005FB46,1,True),stage_camera_event_id=v(0x8005FC03,1,True),
            beat_target=v(0x8005F7E0+(bar+3)*2,2) if 0<=bar+3<432 else None)
    def command(self,side,cid):
        char=self.val(0x8008A318+side,1)&31;mode=self.val(0x8005FBBC+side,1)
        t=next(t.new for t in N.TABLES if t.name==('CommandTableShort' if cid<50 else 'CommandTableLong'))
        row=int.from_bytes(self.raw(t+char*32+mode*8+side*4,4,False),'little')
        ptr=int.from_bytes(self.raw(row+(cid if cid<50 else cid-50)*4,4,False),'little')
        if not 0x80000000<=ptr<0x80200000:raise RuntimeError(('invalid command pointer',side,cid,hex(ptr)))
        words=struct.unpack('<20H',self.raw(ptr,40,False));seq=[]
        for w in words:
            if not w:break
            seq.append(w)
        return seq[::-1]

# Initial calibration candidates, not validated human skill classes.
PROFILES={'perfect':(0,0,0),'no_input':(1,0,0),'always_miss':(1,0,0),'beginner':(.30,5,3),'good':(.04,0,3),
          'accurate':(.03,1,0),'expert':(.005,.6,0),'erratic':(.04,0,3)}
def profile(name,progress,rng,measure,length=1,beginner_step_hazard=.04):
    if name=='recovery':name='beginner' if progress<1/3 else 'expert'
    if name=='late_recovery':name='beginner' if progress<.5 else 'expert'
    if name=='decline':name='expert' if progress<1/3 else 'beginner'
    if name=='timing_improvement':name='good' if progress<.5 else 'accurate'
    miss,sd,mean=PROFILES[name]
    if name=='beginner':miss=1-(1-miss)*(1-beginner_step_hazard)**max(0,length-2)
    if name=='erratic':miss=.22 if measure%16<3 else 0
    if rng.random()<miss:return None
    return round(rng.gauss(mean,sd))

def run(g,args):
    runid=datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%SZ')+'_'+uuid.uuid4().hex[:8]
    out=DATA/runid;out.mkdir(parents=True)
    rng=random.Random(args.seed)
    meta=dict(run_id=runid,experiment_id=args.experiment,scenario=[args.p1,args.p2],harness_seed=args.seed,
        game_rng_seed=None,game_rng_reason='not yet verified',build_id=ENV['disc_sha256'],
        source_head=ENV['source_head'],endpoint=ENV['endpoint'],status='running',synthetic_ram=args.diagnostic!='none',
        diagnostic=args.diagnostic,
        limitations=['frame-boundary snapshots; intra-frame write ordering unavailable',
        'profiles are uncalibrated until achieved judgement distributions verified',
        'XA time is tick count; beat fraction is not remaining-opportunity equivalence'],
        profiles=PROFILES,stage_slot=args.stage,characters=[args.char1,args.char2],mode=args.mode,
        beginner_step_hazard=args.beginner_step_hazard,
        timing_shifts=[args.timing_shift_p1,args.timing_shift_p2],
        capture_speed=args.capture_speed,
        phase_profiles={'recovery':['beginner',1/3,'expert'],'late_recovery':['beginner',.5,'expert'],
            'decline':['expert',1/3,'beginner'],'timing_improvement':['good',.5,'accurate']},
        cpu_levels=[args.cpu1,args.cpu2],tactics=[args.tactic1,args.tactic2],
        harness_sha256=hashlib.file_digest(Path(__file__).open('rb'),'sha256').hexdigest(),
        harness_source_path=str(Path(__file__).resolve()),
        helper_sha256={str(p.relative_to(PROJECT)):hashlib.file_digest(p.open('rb'),'sha256').hexdigest() for p in
            (PROJECT/'tools/duckstation_http.py',PROJECT/'tools/relayout.py',PROJECT/'tools/native_tables.py')},
        cold_boot=True,input_method='native press_button/release_button, no RAM writes',
        source_head_role='checkout inventory; build receipt does not attest a source commit',
        unavailable={'song_region':'not yet decoded','rng':'not verified','finisher_type':'event decode pending',
        'opportunity_points':'table reconciliation pending','rainbow_active':'counter proxy only; visual confirmation pending'})
    def save(): (out/'metadata.json').write_text(json.dumps(meta,indent=2)+'\n')
    save();print('RUN',runid,flush=True)
    trace=(out/'score_trace.jsonl').open('x',buffering=1)
    events=(out/'events.jsonl').open('x',buffering=1)
    prev=None;scheduled={};done=set();held=[{},{}];active=False;final=None;intervened=False
    points=list(struct.unpack('<82H',EXE[0x800526F0-0x80010000+0x800:0x800526F0-0x80010000+0x800+164]))
    try:
        cpu=[None if x<0 else x for x in (args.cpu1,args.cpu2)]
        # NEW CE 2026-11-21 (lottery measurement): the only RAM writes, both recorded in the metadata. The COMBAT RULES
        # byte (RAM-only DEBUG setting) before the match; the draw-opening knob once the match dances (read from 40%).
        meta['ram_writes']=[]
        if args.classic:
            g.call('write_memory',address='0x800527ff',data='01');meta['ram_writes'].append('COMBAT RULES = CLASSIC (800527FF = 1)')
        g.prepare(args.char1,args.char2,args.stage,args.mode,cpu if any(x is not None for x in cpu) else None)
        if args.classic and g.raw(0x800527FF,1,False)!=b'':
            g.call('write_memory',address='0x800527ff',data='01')
        g.call('set_speed',speed=args.capture_speed)
        for index in range(args.max_frames):
            frame=g.step();row=g.snapshot(frame);row.update(run_id=runid,experiment_id=args.experiment)
            row['synthetic_ram']=args.diagnostic!='none'
            row['score_delta']=[row['scores'][s]-(prev['scores'][s] if prev else row['scores'][s]) for s in (0,1)]
            row['reason']='unclassified_score_delta' if any(row['score_delta']) else None
            row['expected_dance_awards']=[0,0]
            if any(row['score_delta']) and row['judge_tick']:
                for side,S in enumerate(row['sides']):
                    cmd=S['judged_command'];award=0
                    if not S['hit'] and S['result_kind']==1 and (1<=cmd<=42 or 50<=cmd<=80):
                        award=points[cmd]+((30 if cmd<50 else 60) if S['just'] else 0)
                    elif cmd==0x81:award=1
                    if prev and prev['bonus'][side]:award*=2
                    row['expected_dance_awards'][side]=award
                row['reason']='dance_awards_verified' if row['score_delta']==row['expected_dance_awards'] else 'battle_transfer_or_unexplained_delta'
            trace.write(json.dumps(row,separators=(',',':'))+'\n')
            if row['flow'][0]==19 and row['commands_started']:
                if not active:
                    active=True
                    # Actual loaded Main code must match selected candidate. Code at these addresses is resident.
                    for a,n in ((0x8002F528,0xA58),(0x80011700,0x970)):
                        expected=EXE[a-0x80010000+0x800:a-0x80010000+0x800+n]
                        assert g.raw(a,n,False)==expected,('resident executable mismatch',hex(a))
                    meta['loaded_code_verified']=True;save()
                    if args.open_lamps is not None:
                        at=_SYMS['CE_GrooveOpenLamps']
                        g.call('write_memory',address=hex(at),data=f'{args.open_lamps:02x}')
                        meta['ram_writes'].append(f'CE_GrooveOpenLamps ({at:08X}) = {args.open_lamps}');save()
                    private=DATA.parent/'private';private.mkdir(parents=True,exist_ok=True)  # fork: game RAM stays out of the repo
                    g.call('read_memory',address='0x80000000',size=2097152,path=str(private/(runid+'.ram')))
                    try:
                        bios=g.raw(0xBFC02200,48,False)
                        reference=Path('C:/Users/NinSe/OneDrive/Documents/DuckStation/bios/scph5501.bin').read_bytes()[0x2200:0x2230]
                        if bios!=reference:raise RuntimeError('Loaded rand code differs from inspected BIOS implementation')
                        meta['game_rng_state_first_command']=int.from_bytes(g.raw(0x80009010,4,False),'little')
                        meta['game_rng_reason']='Initial seed unknown; BIOS rand code verified, state at first command recorded at physical9010'
                        meta['bios_rand_sha256']=hashlib.sha256(bios).hexdigest()
                        meta['unavailable']['rng']='Initial seed unknown; first-command state verified and recorded'
                    except Exception as e:meta['rng_verification_unavailable']=repr(e)
                    meta['context_runtime']={'packed_characters':list(g.raw(0x8008A318,2)),
                        'selected_characters':[g.val(0x8005FB90+s*4) for s in (0,1)],
                        'costumes':list(g.raw(0x8005FB58,2)), 'command_modes':list(g.raw(0x8005FBBC,2)),
                        'stage_id':g.val(0x8005FB56,2),'game_type':g.val(0x8005E6A4,2),
                        'cpu_override':list(g.raw(0x800527FC,2)),
                        'remap_p1_bytes':g.raw(0x8005490B,2,False).hex(),
                        'remap_p2_bytes':g.raw(0x8005495D,3,False).hex(),
                        'emulator_status':g.call('get_status',detail='full')};save()
                key=row['bar']
                # Explicitly separated counter-reader diagnostics. Never touch score,
                # move tier, stocks, stage requests or the activation sentinel.
                inject_side=None
                if not intervened and args.diagnostic=='forced-watch' and row['section'] in (1,2) and row['bar']>=64:
                    inject_side=2-row['section']
                if not intervened and args.diagnostic=='bonus-hit' and prev and row['sides'][0]['stock']<prev['sides'][0]['stock']:
                    inject_side=1
                if inject_side is not None:
                    address=R.linked(0x8005FBDC+inject_side,EXE)
                    before_scores=g.raw(0x8005FBE8,8)
                    before_counter=g.raw(0x8005FBDC+inject_side,1)
                    g.call('write_memory',address=hex(address),data='08')
                    assert g.raw(0x8005FBE8,8)==before_scores,'Counter diagnostic unexpectedly changed scores immediately'
                    intervention=dict(type='synthetic_counter_intervention',frame=frame,clock=row['clock'],
                        address=hex(address),side=inject_side,old=int.from_bytes(before_counter,'little'),new=8,
                        reason=args.diagnostic,excluded_from_natural_matches=True)
                    events.write(json.dumps(intervention)+'\n');meta['intervention']=intervention;save();intervened=True
                if not intervened and args.diagnostic=='finale' and row['flow'][2]==3:
                    # Downstream activation diagnostic, not a claim that a real finisher
                    # produced this state. Let native HUD publish ownership and let the
                    # stage bridge decide whether the sentinel ever becomes negative.
                    state=bytearray(0xEE)
                    for column in range(3):
                        state[column*0x4C+0x48]=state[column*0x4C+0x49]=1
                        state[column*0x4C+0x2E]=6
                    state[0xE6]=1;state[0xE8]=1;state[0xE9]=1;state[0xEA]=1;state[0xEC]=5
                    before_scores=g.raw(0x8005FBE8,8)
                    g.call('write_memory',address='0x8009EE80',data=state.hex())
                    assert g.raw(0x8005FBE8,8)==before_scores
                    intervention=dict(type='synthetic_hud_finale_intervention',frame=frame,clock=row['clock'],
                        address='0x8009EE80',size=len(state),sha256=hashlib.sha256(state).hexdigest(),
                        reason='Test downstream stage bridge only; native HUD must publish mask; no sentinel, score, tier or stock writes',
                        excluded_from_natural_matches=True)
                    events.write(json.dumps(intervention)+'\n');meta['intervention']=intervention;save();intervened=True
                if key not in done and row['flow'][2] in (2,3) and row['beat_target'] and row['clock']<row['beat_target']-10:
                    done.add(key)
                    for side,name in enumerate((args.p1,args.p2)):
                        S=row['sides'][side];cid=S['command']
                        eligible=bool(cid and not S['sitout'] and S['recovery']<2)
                        events.write(json.dumps(dict(type='offered',frame=frame,bar=key,side=side,cid=cid,
                            points=points[cid] if 0<=cid<82 and eligible else None,
                            reason=None if eligible else 'sitout_or_busy_or_no_command',cpu_level=cpu[side],
                            human=cpu[side] is None))+'\n')
                        if cpu[side] is not None:continue
                        if not cid or S['sitout'] or S['recovery']>=2:continue
                        seq=g.command(side,cid)
                        offset=profile(name,row['progress'] or 0,rng,row['measure'],len(seq),args.beginner_step_hazard)
                        intended_kind='dance'
                        if offset is None and name!='no_input' and (name=='always_miss' or rng.random()<.6):
                            # An actual wrong final press, distinct from omitting the press.
                            wrong=0x40 if seq and seq[-1]!=0x40 else 0x20
                            if args.mode==2:wrong=0x1000 if seq and seq[-1]!=0x1000 else 0x2000
                            seq=[wrong];offset=0;intended_kind='incorrect_press'
                        elif offset is None:intended_kind='no_input'
                        tactic=(args.tactic1,args.tactic2)[side]
                        opponent=row['sides'][1-side]
                        selected='dance';override=None
                        if row['section']==3 and S['recovery']<2:
                            incoming=(opponent['attack']!=0 and opponent['power']%2==1) or (S['attack']!=0 and S['power']%2==0)
                            if incoming and tactic in ('block','dodge','reverse','mixed'):
                                defense=rng.choice(('block','dodge','reverse')) if tactic=='mixed' else tactic
                                override=8 if defense=='reverse' else 2
                                if args.mode==2:override=0x20 if defense=='reverse' else 0x40
                                offset=3 if defense=='block' else 0
                                selected=defense
                            elif S['stock']>0 and not S['attack'] and opponent['recovery']<2:
                                attack=(tactic=='early' or (tactic in ('random','mixed') and rng.random()<.20) or
                                    (tactic=='save' and (row['progress'] or 0)>.70) or
                                    (tactic=='solo' and row['next_section']==2-side and row['section_beats_left']<=12))
                                if attack:override=0x20 if args.mode==2 else 8;selected='initiate'
                        if override is not None:seq=[override]
                        compensation=(args.timing_shift_p1,args.timing_shift_p2)[side]
                        event=dict(type='intention',frame=frame,bar=key,side=side,cid=cid,sequence=seq,offset=offset,
                            controller_timing_shift=compensation,tactic=selected,intended_kind=intended_kind)
                        events.write(json.dumps(event)+'\n')
                        if offset is None or not seq:continue
                        start=row['clock']+12
                        for k,mask in enumerate(seq[:-1]):
                            scheduled.setdefault(start+6*k,[]).append((side,mask))
                        scheduled.setdefault(row['beat_target']+offset-2+compensation,[]).append((side,seq[-1]))
                # Release previous single-frame inputs before the next press.
                for side in (0,1):
                    for b,release_frame in list(held[side].items()):
                        if frame>=release_frame:
                            g.call('release_button',slot=side,button=b);del held[side][b]
                for tick in sorted(list(scheduled)):
                    if tick>row['clock']:break
                    for side,mask in scheduled.pop(tick):
                        for bit,b in BUTTONS.items():
                            if mask&bit:g.call('press_button',slot=side,button=b);held[side][b]=frame+2
                        events.write(json.dumps(dict(type='controller_press',frame=frame,clock=row['clock'],intended_tick=tick,side=side,mask=mask))+'\n')
            if any(row['score_delta']) or (prev and row['bonus']!=prev['bonus']):events.write(json.dumps(dict(type='score_or_bonus',sample=row))+'\n')
            if active and prev and (row['matched'] and not prev['matched']):
                g.call('take_screenshot',path=str(out/'columns_matched.png'))
            if active and prev and any(row['bonus'][s]>0 and prev['bonus'][s]==0 for s in (0,1)):
                g.call('take_screenshot',path=str(out/f"bonus_activation_{frame}.png"))
            if active and row['winner'] in (1,2,3):
                if final is None:
                    final=dict(frame=frame,scores=row['scores'],winner=row['winner']);meta['winner_decision']=final;save()
                if frame-final['frame']>=120:
                    g.call('take_screenshot',path=str(out/'result.png'))
                    assert row['scores']==final['scores'],'scores changed after winner decision'
                    expected=1 if row['gap']>0 else 2 if row['gap']<0 else 3
                    assert row['winner']==expected,('winner mismatch',row)
                    meta.update(status='completed',final=row,frame_samples=index+1,winner_score_agree=True,
                        final_emulator_status=g.call('get_status',detail='full'))
                    break
            prev=row
            if index%600==0:print(runid,index,row['flow'],row['beat'],row['scores'],flush=True)
        else:meta.update(status='aborted',error='frame budget exhausted',last=row)
    except BaseException as e:
        meta.update(status='invalid',error=repr(e),last=prev)
        try:g.call('take_screenshot',path=str(out/'aborted.png'))
        except Exception as capture_error:meta['error_screenshot']=repr(capture_error)
        raise
    finally:
        save();trace.close();events.close()
        meta['card_after_sha256']=hashlib.file_digest(Path(ENV['card']).open('rb'),'sha256').hexdigest()
        meta['card_unchanged_from_inventory']=meta['card_after_sha256']==ENV['card_before_sha256'];save()
        for side in (0,1):
            for b in held[side]:g.call('release_button',slot=side,button=b)
        print('END',runid,meta['status'],meta.get('error'),flush=True)

def main():
    global ENV
    p=argparse.ArgumentParser();p.add_argument('--port',type=int,default=2433);sub=p.add_subparsers(dest='action',required=True)
    sub.add_parser('boot');sub.add_parser('status');t=sub.add_parser('tap');t.add_argument('buttons',nargs='+');t.add_argument('--slot',type=int,default=0)
    sub.add_parser('shot')
    r=sub.add_parser('run');r.add_argument('--p1',default='perfect');r.add_argument('--p2',default='no_input')
    r.add_argument('--seed',type=int,default=101);r.add_argument('--stage',type=int,default=0)
    r.add_argument('--char1',type=int,default=0);r.add_argument('--char2',type=int,default=7)
    r.add_argument('--mode',type=int,default=0);r.add_argument('--max-frames',type=int,default=18000)
    r.add_argument('--cpu1',type=int,default=-1);r.add_argument('--cpu2',type=int,default=-1)
    r.add_argument('--diagnostic',choices=['none','forced-watch','bonus-hit','finale'],default='none')
    r.add_argument('--beginner-step-hazard',type=float,default=.04)
    r.add_argument('--timing-shift-p1',type=int,default=0);r.add_argument('--timing-shift-p2',type=int,default=0)
    r.add_argument('--capture-speed',type=float,default=1)
    r.add_argument('--tactic1',default='none',choices=['none','early','random','solo','save','block','dodge','reverse','mixed'])
    r.add_argument('--tactic2',default='none',choices=['none','early','random','solo','save','block','dodge','reverse','mixed'])
    r.add_argument('--experiment',default='instrumentation-pilot')
    r.add_argument('--classic',action='store_true',help='COMBAT RULES = CLASSIC (the retail lottery)')
    r.add_argument('--open-lamps',dest='open_lamps',type=int,default=None,help='lit lamps that open the draw (10: never)')
    a=p.parse_args()
    if a.port!=2433:ENV=json.loads((HERE/f'environment_{a.port}.json').read_text())
    with Game() as g:
        if a.action=='boot':g.boot()
        elif a.action=='status':print(g.call('get_status',detail='full'));print(g.snapshot(None))
        elif a.action=='shot':
            g.call('take_screenshot',path=str(HERE/'current.png'))
            print('UI',{'page':g.val(0x8009E58C,1),'row':g.val(0x80191AD5,1),'cpu':g.raw(0x800527FC,2).hex(),'state':g.val(0x8005E7B4)},flush=True)
        elif a.action=='tap':
            for b in a.buttons:g.tap(b,slot=a.slot)
        else:run(g,a)
if __name__=='__main__':main()
