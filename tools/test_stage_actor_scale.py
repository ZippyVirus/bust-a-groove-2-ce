"""Execute actual candidate framing code with R3000 load/branch delays."""
import ce_paths
import struct,unittest
from pathlib import Path
from bag2font import children
import bag1_stage_presentation as shared

ROOT=Path(__file__).resolve().parents[1]

def execute(code,memory,entry=shared.FRAMING,calls=None,codebase=shared.FRAMING):
    regs=[0]*32;regs[31]=0x123400;regs[29]=0x801f0000;pc=entry;branch=load=None;lo=0
    def signed(v):return v-0x100000000 if v&0x80000000 else v
    for _ in range(3000):
        if pc==0x123400:return
        if calls is not None and pc in (shared.FRAMING,shared.READY,0x80017a50,0x801df528,0x80017998):
            calls.append(pc);pc=regs[31];continue
        w=struct.unpack_from('<I',code,pc-codebase)[0]
        op=w>>26;rs=w>>21&31;rt=w>>16&31;rd=w>>11&31;f=w&63
        imm=struct.unpack('<h',struct.pack('<H',w&65535))[0]
        next_branch=next_load=write=None
        if w==0:pass
        elif op in (35,36):
            a=(regs[rs]+imm)&0xffffffff;n=4 if op==35 else 1
            next_load=(rt,sum(memory.get(a+i,0)<<(8*i) for i in range(n)))
        elif op==43:
            a=(regs[rs]+imm)&0xffffffff
            for i in range(4):memory[a+i]=regs[rt]>>(8*i)&255
        elif op==15:write=(rt,(w&65535)<<16)
        elif op==9:write=(rt,regs[rs]+imm)
        elif op==12:write=(rt,regs[rs]&(w&65535))
        elif op==13:write=(rt,regs[rs]|(w&65535))
        elif op==10:write=(rt,int(signed(regs[rs])<imm))
        elif op==11:write=(rt,int(regs[rs]<(imm&0xffffffff)))
        elif op in (4,5):
            take=regs[rs]==regs[rt]
            if op==5:take=not take
            next_branch=pc+4+imm*4 if take else pc+8
        elif op==1 and rt==0:next_branch=pc+4+imm*4 if signed(regs[rs])<0 else pc+8
        elif op==3:
            write=(31,pc+8);next_branch=0x80000000|(w&0x3ffffff)<<2
        elif op==2:next_branch=0x80000000|(w&0x3ffffff)<<2
        elif op==0 and f==0:write=(rd,regs[rt]<<(w>>6&31))
        elif op==0 and f==33:write=(rd,regs[rs]+regs[rt])
        elif op==0 and f==35:write=(rd,regs[rs]-regs[rt])
        elif op==0 and f==37:write=(rd,regs[rs]|regs[rt])
        elif op==0 and f==26:lo=int(signed(regs[rs])/signed(regs[rt]))&0xffffffff
        elif op==0 and f==18:write=(rd,lo)
        elif op==0 and f==8:next_branch=regs[rs]
        else:raise AssertionError(f'Unexpected instruction {w:08X} at {pc:08X}')
        if load:regs[load[0]]=load[1]
        if write:regs[write[0]]=write[1]&0xffffffff
        regs[0]=0;pc=branch if branch is not None else pc+4
        branch=next_branch;load=next_load
    raise AssertionError('Framing helper failed to return')

class StageActorScaleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        game=children((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        body=children(game[49])[0][12:]
        cls.hamm_body=body
        cls.frida_body=children(game[41])[0][12:]
        cls.code=body[shared.FRAMING-0x801DB1B8:shared.READY-0x801DB1B8+0x1c0]
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        cls.table=exe[0x80052c7c-0x80010000:0x80052c7c-0x80010000+18]
        cls.heights=[0]*12+list(struct.unpack_from('<6h',exe,0x80052c9c-0x80010000))

    def fixture(self,ident,slot,temporary=False):
        m={0x80052c7c+i:v for i,v in enumerate(self.table)};actor=0x80100000
        def put(a,v):
            for i,b in enumerate(struct.pack('<I',v&0xffffffff)):m[a+i]=b
        put(0x80060e30+slot*4,actor);m[actor+4]=ident;m[actor+5]=slot//2+(2 if slot&1 else 0)
        native=47 if slot&1 and ident==6 else 60 if slot&1 and ident==14 else self.table[ident]
        for axis in range(3):
            put(actor+0x1514+axis*4,native)
            put(actor+0x14e4+axis*4,native//2 if temporary and axis==2 else native)
        put(actor+0x1524,520 if slot//2 else -520)
        y=self.heights[ident]
        if slot&1 and ident==6:y-=72
        if slot&1 and ident==14:y-=48
        for offset in (0x1528,0x14bc,0x814):put(actor+offset,y)
        def get(off):return sum(m.get(actor+off+i,0)<<(8*i) for i in range(4))
        return m,native,get,put,actor

    def test_every_native_id_on_both_sides_and_companions(self):
        for ident in range(18):
            for slot in range(4):
                m,native,get,put,actor=self.fixture(ident,slot)
                execute(self.code,m)
                want=(native*132+42)//85
                self.assertEqual([get(0x1514+i*4) for i in range(3)],[want]*3,(ident,slot))
                self.assertEqual([get(0x14e4+i*4) for i in range(3)],[want]*3,(ident,slot))
                first=m.copy();execute(self.code,m)
                self.assertEqual(m,first,'framing must not accumulate')
                # Replay reset restores current scale from the corrected base.
                for i in range(3):put(actor+0x14e4+i*4,want)
                execute(self.code,m);self.assertEqual(m,first)

    def test_temporary_attack_scale_is_preserved(self):
        for ident in range(18):
            m,native,get,_,_=self.fixture(ident,2,True);execute(self.code,m)
            self.assertEqual(get(0x14ec),((native//2)*132+42)//85)
            before=m.copy();execute(self.code,m);self.assertEqual(m,before)

    def test_bind_model_offsets_track_the_enlarged_mesh_once(self):
        # Kitty's native height646 was left unchanged while her mesh grew.
        # Exercise candidate instructions, including signed offset truncation.
        for ident in range(18):
            m,_,get,put,actor=self.fixture(ident,0)
            offsets=(-23,646,71)
            for i,v in enumerate(offsets):put(actor+0x1534+4*i,v)
            execute(self.code,m)
            self.assertEqual([get(0x1534+4*i) for i in range(3)],
                             [int(v*132/85)&0xffffffff for v in offsets])
            first=m.copy();execute(self.code,m);self.assertEqual(m,first)

    def test_empty_actor_slots_are_safe(self):
        m={};execute(self.code,m)
        self.assertFalse(any(a<0x801eff00 for a in m))

    def test_hamm_wrapper_enters_the_shared_bag1_camera(self):
        # User request 2026-10-29: attacks keep BAG1's camera (front two-shot), not BAG2's close-up.
        # The wrapper only enters camera.c, which handles framing, Ready/Go, intro and attacks;
        # test_ported_stage_guards runs that code.
        wrapper=self.hamm_body[shared.WRAPPER-0x801DB1B8:shared.WRAPPER-0x801DB1B8+8]
        self.assertEqual(struct.unpack('<II',wrapper),(0x08000000|(shared.HAMM_CAMERA_C>>2)&0x3ffffff,0))

    def test_all_solo_path_frames_keep_bag1s_rendered_eye(self):
        """2026-11-27: the shared pose copy keeps BAG1's eye Y (no clamp; BAG1's floor code skips the whole floor below
        Y = 0), Frida's and Hamm's alike: Hamm's director runs camera.c's FridaCamera_Angle (tools/bag1_shared_camera.py)."""
        _,hsym,_=shared.hamm_camera()
        hamm_angle=hsym['FridaCamera_Angle']
        from build_frida_stage import clip_list
        paths=clip_list(children((ROOT/'extracted/BAG1_USA/DFS1/G_COMM_E.DFS').read_bytes())[0])
        # Exercise the actual candidate pose code for both layouts. Path15
        # reaches -2548 before dancer offset; high eye samples must not move.
        for body,entry,eye,target,roll in (
            (self.frida_body,0x801df800,0x801de10c,0x801de08c,0x801de12c),
            (self.hamm_body,hamm_angle,0x801debec,0x801deb6c,0x801dec0c)):
            code=body[entry-0x801db1b8:entry-0x801db1b8+0x100]
            for path in paths[13:21]:
                frames,header=struct.unpack_from('<HH',path);mode=header>>14
                start=4 if mode&1 else 10;stride=(6,12,8,14)[mode]
                for frame in range(frames):
                    y=struct.unpack_from('<h',path,start+frame*stride+2)[0]+503
                    m={}
                    def put(a,v):
                        for i,b in enumerate(struct.pack('<I',v&0xffffffff)):m[a+i]=b
                    def get(a):return int.from_bytes(bytes(m.get(a+i,0) for i in range(4)),'little',signed=True)
                    for a,v in [(eye,-811),(eye+4,y),(eye+8,2100),
                                (target,-700),(target+4,700),(target+8,20),(roll,0)]:put(a,v)
                    calls=[];execute(code,m,entry,calls,entry)
                    self.assertEqual([get(0x8005e538+i*4) for i in range(3)],[-811,y,2100])
                    self.assertEqual([get(0x8005e4a8+i*4) for i in range(3)],[-700,700,20])
                    self.assertEqual(get(eye+4),y,'private spline must stay intact')
                    self.assertEqual(calls,[0x80017998])
        hook=struct.unpack_from('<II',self.hamm_body,0x801df4bc-0x801db1b8)
        self.assertEqual(hook,(0x08000000|(hamm_angle>>2)&0x3ffffff,0))
        self.assertEqual(self.hamm_body[0x801db8b8-0x801db1b8],0,
                         'live Hamm hype byte must not contain camera instructions')

    def test_floor_offsets_follow_mesh_scale_once(self):
        for ident in range(18):
            for slot in range(4):
                m,_,get,_,_=self.fixture(ident,slot)
                old=get(0x1528);old=old-0x100000000 if old&0x80000000 else old
                execute(self.code,m)
                expected=int((old*132+(-42 if old<0 else 42))/85)&0xffffffff
                self.assertEqual([get(o) for o in (0x1528,0x14bc,0x814)],[expected]*3,(ident,slot))
                first=m.copy();execute(self.code,m);self.assertEqual(m,first)

if __name__=='__main__':unittest.main()
