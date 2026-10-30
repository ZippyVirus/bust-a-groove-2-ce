"""Owned endpoint 2350. Native menu/input and cold-boot visual verification."""
import json,struct,sys,time,hashlib
from pathlib import Path
sys.path.insert(0,'tools')
from mcp_client import NativeMCP
from relayout import linked
from bag2icons import child
OUT=Path(__file__).resolve().parent
IMAGE=Path('BAG2_build/tests/four-beat-guidance')
IMPORT=json.loads(Path('decomp/timing_display/imported.json').read_text())
S=IMPORT['symbols']

class Harness:
    def __init__(self,c):self.c=c
    def call(self,n,**a):
        try:r=self.c.call(n,a)
        except RuntimeError as e:
            if 'missing or invalid MCP-Session-Id' not in str(e):raise
            self.c.session=None;self.c.__enter__();r=self.c.call(n,a)
        if r.get('isError'):raise RuntimeError((n,r))
        return json.loads(r['content'][0]['text'])
    def raw(self,a,n):return bytes.fromhex(self.call('read_memory',address=hex(a),size=n)['data'])
    def value(self,a,n=4,signed=False):return int.from_bytes(self.raw(a,n),'little',signed=signed)
    def v(self,a,n=4,signed=False):return self.value(linked(a),n,signed)
    def frames(self,n):
        for _ in range(n):self.call('frame_step')
    def press(self,b,slot=0,rest=20):
        self.call('press_button',button=b,slot=slot);self.frames(4)
        self.call('release_button',button=b,slot=slot);self.frames(rest)
    def wait_state(self,s,timeout=40):
        end=time.monotonic()+timeout
        while self.v(0x8005E7B4)!=s:
            if time.monotonic()>end:raise RuntimeError(('state timeout',s,self.v(0x8005E7B4)))
            time.sleep(.1)
    def cold_boot(self,mode=0,two=False,character_moves=(),stage_moves=(),practice=False):
        if self.call('get_status')['state']!='shutdown':self.call('shutdown_system',save_resume_state=False)
        self.call('boot_game',path=str((IMAGE/'BAG2CE_USA.cue').resolve()),fast_boot=True)
        end=time.monotonic()+40
        while self.v(0x8005E7B4)!=6:
            if time.monotonic()>end:raise RuntimeError('Title timeout')
            self.call('press_button',button='Start',duration_frames=6);time.sleep(.3)
        self.call('set_speed',speed=2);self.call('pause');self.frames(140)
        if two:self.press('Down')
        if practice:self.press('Down');self.press('Down')
        self.press('Cross');self.call('continue');self.wait_state(13);self.call('pause');self.frames(100)
        assert self.v(0x8005E6A4,2)==(3 if practice else 2 if two else 1)
        for b in character_moves:self.press(b)
        for side in range(2 if two else 1):
            self.press('Cross',side)
            selected=mode[side] if isinstance(mode,tuple) else mode
            if selected:self.press('Up' if selected==2 else 'Down',side)
            self.press('Cross',side)
        self.call('continue')
        if two or practice:
            time.sleep(2);self.call('pause');self.frames(50)
            for b in stage_moves:self.press(b)
            self.press('Cross');self.call('continue')
        self.wait_state(23 if practice else 19 if two else 15);self.call('pause')
        assert self.v(0x8002ED48,1)==0
        assert self.raw(0x800946D8,8)==bytes.fromhex(IMPORT['regions']['800946D8'])[:8]
        self.call('set_speed',speed=1)
        print('MATCH',dict(mode=mode,two=two,characters=self.raw(linked(0x8008A318),2).hex(),modes=self.raw(linked(0x8005FBBC),2).hex()),flush=True)
    def state(self):
        data=self.raw(linked(0x8005F7C0),0x460)
        def val(a,n=2):return int.from_bytes(data[a-0x8005F7C0:a-0x8005F7C0+n],'little')
        bar=val(0x8005FB74);clock=self.v(0x8008A354)
        beats=list(struct.unpack('<5h',self.raw(linked(0x8005F7E0)+bar*2,10)))
        feedback=self.raw(S['CE_TimingState'],40);popups=self.raw(0x8009EE70,12)
        return dict(clock=clock,bar=bar,beats=beats,index=val(0x8005F7C0),
            stage=val(0x8005FB56),
            turn=val(0x8005FB4A,1),started=val(0x8005FC06,1),
            modes=[val(0x8005FBBC+s,1) for s in range(2)],
            human=[feedback[15+s*20] for s in range(2)],
            popup=[popups[5+s*6] for s in range(2)],
            scores=[val(0x8005FBE8+s*4,4) for s in range(2)])
    def capture(self,prefix,cycles=2):
        # Stop immediately after native row rendering by using the two actual
        # caller return addresses. Capture the primitive allocations at entry
        # and return, so each side's emitted packets are measured independently.
        body=child((IMAGE/'files/BUST2.BIN').read_bytes(),4)[12:]
        jal=struct.pack('<I',0x0c000000|((0x800981D4>>2)&0x3ffffff))
        callers=[0x8008F6C0+i for i in range(0,len(body)-3,4) if body[i:i+4]==jal]
        assert len(callers)==2,callers
        # Run the intro normally. Stopping at every pre-command row wastes
        # capture time and adds no evidence about guidance.
        if not self.v(0x8005FC06,1):
            self.call('continue');end=time.monotonic()+35
            while not self.v(0x8005FC06,1):
                if time.monotonic()>end:raise RuntimeError('Command-start timeout')
                time.sleep(.1)
            self.call('pause')
        bp=0x800981D4
        self.call('breakpoint',action='add',type='execute',address=hex(bp))
        rows=[];seen=set();lastbar=None;bars=0;deadline=time.monotonic()+100
        try:
            self.call('continue')
            while bars<cycles:
                while self.call('get_status')['state']!='paused':
                    if time.monotonic()>deadline:raise RuntimeError(('Capture timeout',bars))
                    time.sleep(.01)
                regs=self.call('read_registers')
                if int(regs['pc'],16)!=bp:raise RuntimeError(regs)
                st=self.state();side=int(regs['a3'],16);start=self.v(0x80052E10)
                self.call('breakpoint',action='disable',type='execute',address=hex(bp))
                ret=int(regs['ra'],16)
                self.call('breakpoint',action='add',type='execute',address=hex(ret))
                self.call('continue')
                while self.call('get_status')['state']!='paused':
                    if time.monotonic()>deadline:raise RuntimeError('Row return timeout')
                    time.sleep(.002)
                self.call('breakpoint',action='remove',type='execute',address=hex(ret))
                end=self.v(0x80052E10);packets=self.raw(start,end-start)
                decoded=[];i=0
                while i<len(packets):
                    n=((struct.unpack_from('<I',packets,i)[0]>>24)+1)*4
                    assert n>=8 and i+n<=len(packets),(i,n,len(packets))
                    p=packets[i:i+n];i+=n
                    if p[7]==0x66:
                        decoded.append(dict(code=0x66,shade=p[4],x=struct.unpack_from('<h',p,8)[0],y=struct.unpack_from('<h',p,10)[0],w=struct.unpack_from('<h',p,16)[0],h=struct.unpack_from('<h',p,18)[0],clut=struct.unpack_from('<H',p,14)[0]))
                    elif p[7]&0xfc==0x2c:
                        decoded.append(dict(code=p[7],shade=p[4],clut=struct.unpack_from('<H',p,14)[0],xy=[struct.unpack_from('<hh',p,o) for o in (8,16,24,32)]))
                st.update(side=side,frame_packets=decoded,packet_bytes=end-start)
                st['fill']=sum(p['w'] for p in decoded if p['code']==0x66 and p['shade'] in (160,192))
                if st['started'] and st['bar']>=4:
                    expected=min(168,max(0,(st['clock']-st['beats'][0])*168//(st['beats'][3]-st['beats'][0])))
                    if st['modes'][side]!=1:assert st['fill']==expected,st
                    else:assert st['fill']==0,st
                    rows.append(st)
                    if st['bar']!=lastbar:
                        lastbar=st['bar'];bars+=1
                        print('BAR',prefix,st['bar'],st['beats'],st['turn'],flush=True)
                    phase=st['clock']-st['beats'][0];age=st['clock']-st['beats'][3]
                    key='begin' if phase<=1 else 'bounce' if 0<=age<3 else 'late' if -5<=age<0 else 'pulse' if any(0<=st['clock']-t<3 for t in st['beats'][1:3]) else 'partial'
                    if key=='bounce' and st['modes'][side]==1:key='beat4_original'
                    if (side,key) not in seen:
                        # Finish current frame for the native display buffer.
                        self.call('breakpoint',action='disable',type='execute',address=hex(bp));self.frames(1)
                        path=OUT/f'{prefix}_side{side}_{key}.png'
                        self.call('take_screenshot',path=str(path));seen.add((side,key))
                self.call('breakpoint',action='enable',type='execute',address=hex(bp));self.call('continue')
        finally:
            self.call('breakpoint',action='remove',type='execute',address=hex(bp));self.call('pause')
            (OUT/f'{prefix}_rows.json').write_text(json.dumps(rows,indent=2)+'\n')
        return rows
    def verify(self,prefix):
        body=child((IMAGE/'files/BUST2.BIN').read_bytes(),4)[12:]
        mutable=set(range(S['CE_TimingState'],S['CE_TimingState']+40))|{S['CE_TimingMode'],S['CE_PracticeTimingMode']}
        checked=0
        for a,h in IMPORT['regions'].items():
            a=int(a,16);live=self.raw(a,len(bytes.fromhex(h)));want=body[a-0x8008F6C0:a-0x8008F6C0+len(live)]
            for i,(x,y) in enumerate(zip(live,want)):
                if a+i not in mutable:assert x==y,(hex(a+i),x,y);checked+=1
        build=json.loads((IMAGE/'BUILD.json').read_text())
        assert hashlib.sha256((IMAGE/'BAG2CE_USA.bin').read_bytes()).hexdigest()==build['BAG2CE_USA.bin']
        result=dict(state=self.state(),game_type=self.v(0x8005E6A4,2),debug_request=self.v(0x8002ED48,1),
            characters=list(self.raw(linked(0x8008A318),2)),verified_bytes=checked,build=build['BAG2CE_USA.bin'],elf=IMPORT['elf_sha256'],disc=self.call('get_disc_info'),card=self.call('get_memory_card_info'))
        (OUT/f'{prefix}_verified.json').write_text(json.dumps(result,indent=2)+'\n');return result

if __name__=='__main__':
    mode={'normal':0,'mix':1,'easy':2}[sys.argv[1] if len(sys.argv)>1 else 'normal']
    prefix=sys.argv[1] if len(sys.argv)>1 else 'normal'
    with NativeMCP('http://127.0.0.1:2350/mcp') as c:
        h=Harness(c);h.cold_boot(mode,two='--two' in sys.argv)
        h.capture(prefix,cycles=4);print('VERIFIED',h.verify(prefix),flush=True)
