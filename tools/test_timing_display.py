"""Execute retail and rebuilt HUD MIPS in Unicorn and compare actual GPU packets.

Requires `pip install unicorn`. This is deterministic CPU/render verification,
not a substitute for cold-boot gameplay, audio synchronization, or real PS1 tests.
"""
import json
import hashlib
from pathlib import Path
import random
import struct
import unittest
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_V0
import timing_display as T

# Concurrent worktrees must not overwrite another client's compiler artifacts.
T.WORK = T.ROOT/'BAG2_build/tests/timing-mips'/hashlib.sha256(str(T.ROOT).encode()).hexdigest()[:12]


class Machine:
    def __init__(self, patched=False):
        self.u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0,0x200000)
        manifest=json.loads((T.ROOT/'BAG2_build/generated/ghidra/workspace.json').read_text())
        for name in ('Main Executable','Game Flow'):
            c=next(c for c in manifest['components'] if c['name']==name)
            self.write(int(c['base'],16),Path(c['baseline']).read_bytes())
        if patched:
            for a,b in TimingTests.blobs.items(): self.write(a,b)
        self.u.reg_write(UC_MIPS_REG_SP,0x801FE000)
        self.u.reg_write(UC_MIPS_REG_RA,0x801FF000)
        self.put(0x80052E10,0x801E0000)
        self.put(0x8006EE74,0x801EF000)
        self.put(0x8006EE88,0x801EE000)
        self.put(0x8006EE8C,2)
        self.put(0x801EF010,0xC0DEF00D) # native top OT has exactly four entries
        self.write(0x800527FF,b'\x01')   # COMBAT RULES = CLASSIC (combat.c): the stock circles as retail
        for i in range(10):
            a=0x80055FCC+i*48
            self.write(a+14,bytes((16,96)))
            self.put(a+20,0x73+i,'H'); self.put(a+22,0x19,'H')

    def write(self,a,b): self.u.mem_write(a&0x1fffff,bytes(b))
    def read(self,a,n): return bytes(self.u.mem_read(a&0x1fffff,n))
    def put(self,a,v,fmt='i'): self.write(a,struct.pack('<'+('I' if fmt=='i' else fmt),v&0xffffffff if fmt=='i' else v))
    def get(self,a,fmt='i'): return struct.unpack('<'+fmt,self.read(a,struct.calcsize(fmt)))[0]
    def call(self,a,*args):
        for i,v in enumerate(args[:4]): self.u.reg_write(UC_MIPS_REG_A0+i,v&0xffffffff)
        for i,v in enumerate(args[4:]): self.put(0x801FE010+i*4,v)
        self.u.reg_write(UC_MIPS_REG_RA,0x801FF000)
        self.u.emu_start(a,0x801FF000,count=500000)
        assert self.get(0x801EF010,'I')==0xC0DEF00D,'Write beyond four-entry HUD OT'
    def packets(self):
        end=self.get(0x80052E10,'I')
        return self.read(0x801E0000,end-0x801E0000)


class TimingTests(unittest.TestCase):
    def test_mix_face_feedback_waits_for_face_entry_steps(self):
        # Sequences are stored final-first. Heat's Mix 39 is entered Left Right
        # Up Triangle Up, then Triangle; Mix 54 Up Circle Down Circle Up, Circle.
        T_,O,S,U,D,R,L=0x10,0x20,0x80,0x1000,0x4000,0x2000,0x8000
        commands={39:(T_,U,T_,U,R,L),2:(S,R,R),54:(O,U,O,D,O,U)}
        cases=( # mode, command, steps before, steps after, pressed, marker
            (1,39,3,4,T_,False),  # the Triangle entry step itself
            (1,39,2,2,T_,False),  # Triangle too early: its entry step is unentered
            (1,39,0,0,O,False),   # wrong face button before the face entry
            (1,39,4,4,T_,True),   # face entry cleared: an early final shows
            (1,39,5,6,T_,True),   # the final
            (1,39,3,6,T_,True),   # face entry and final inside one batch
            (1,39,4,5,U,False),   # arrows never raise a marker
            (1,39,-1,-1,T_,False),# failed command with a face entry
            (1,39,0,0,0x8,True),  # shoulder buttons are independent
            (1,2,0,0,S,True),(1,2,-1,-1,S,True), # arrow-only entries: as Normal
            (1,54,0,0,O,False),(1,54,3,3,O,False),(1,54,3,4,O,False),
            (1,54,4,4,O,True),(1,54,5,6,O,True),
            (1,0,0,0,O,True),     # no command offered: ungated, as before
            (0,39,0,0,O,True),(2,39,0,0,O,True),(2,39,-1,-1,0x40,True), # Normal, Easy
        )
        for side in (0,1):
            for actor_side in (0,1):
                for mode,command,before,after,mask,visible in cases:
                    m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                    m.put(0x8005FBBC+side,mode,'B')
                    m.put(0x80060E30+side*8,0x801C0000);m.write(0x801C0004,bytes((3,actor_side)))
                    at=(3*8+mode*2+actor_side)*4
                    m.put(0x8004EDCC+at,0x801C1000);m.put(0x8004F00C+at,0x801C2000)
                    for cid,seq in commands.items():
                        a=0x801C3000+cid*32
                        m.write(a,struct.pack('<%dH'%(len(seq)+1),*seq,0))
                        m.put(0x801C1000+cid*4 if cid<50 else 0x801C2000+(cid-50)*4,a)
                    m.put(0x8005FC20+side*50,len(commands.get(command,())),'B')
                    m.put(0x8005E2F8+side*36,before,'b')
                    # Native ReadBar remains authoritative; isolate the display's
                    # before/after progress contract without changing its judgment.
                    stub=(0x24020000|(after&0xffff),0x3c088006,
                          0xa1020000|((0xe2f8+side*36)&0xffff),0x03e00008,0)
                    m.write(T.BINDINGS['PadJudge_ReadBar'],struct.pack('<5I',*stub))
                    m.put(0x8008A354,100);m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,3)
                    m.put(0x800606F8,0);m.put(0x8005FDBA+side*0x4A0,mask,'H')
                    m.put(s+8,100)
                    m.call(self.symbols['CE_TimingRead'],side,command,95)
                    self.assertEqual(m.get(s+3,'B'),int(visible),(side,actor_side,mode,command,before,after,mask))
                    self.assertEqual(m.get(0x8005E2F8+side*36,'b'),after)

    def test_battle_names_use_yellow_in_all_command_modes(self):
        for side in (0,1):
            for mode in (0,1,2):
                m=Machine(True)
                m.put(0x80060E30+side*8,0x801c0000)
                m.put(0x800548CC+side*19*4,0x801c0100)
                m.put(0x801c0100+22,0x19,'H')
                m.put(0x8005FBBC+side,mode,'B')
                m.call(0x80093D88,side)
                self.assertEqual(m.get(0x801e0016,'H'),m.get(0x80056010,'H')+5*0x40)

    @classmethod
    def setUpClass(cls):
        cls.blobs,cls.symbols=T.compile_code()

    def pair(self): return Machine(),Machine(True)

    def test_compact_stock_state_and_gpu_packets_match_native(self):
        for side in (0,1):
            for stock,shown in ((0,0),(1,1),(2,2),(1,2),(0,1),(0,2)):
                for timer in (0,10,11,95):
                    old,new=self.pair()
                    for m in (old,new):
                        m.put(0x8005FC33+side*50,stock,'B')
                        m.write(0x8009EE40+side*7,bytes((0,0,shown,0,0,timer&15,timer&15)))
                        m.put(0x8009EE20+side*20,timer,'h');m.put(0x8009EE22+side*20,2,'h')
                        m.write(0x801E0000,b'\xa5'*64)
                        m.call(0x80095004 if not side else 0x800951F0)
                    self.assertEqual(old.read(0x8009EE40+side*7,7),new.read(0x8009EE40+side*7,7))
                    self.assertEqual(old.packets(),new.packets(),(side,stock,shown,timer))

    def test_compact_score_panels_colors_effects_and_packets_match_native(self):
        for side in (0,1):
            for effect in (0,1,2):
                for timer in (0,19,95,97):
                    for pulse in (0,1):
                        old,new=self.pair()
                        for m in (old,new):
                            m.put(0x8005F7D8,264,'h');m.put(0x8005FBE8+side*4,14000)
                            m.write(0x8009EE10+side*20,bytes((12,44,67,99,45,22,71,98,31,52,66,97,75,32,54,96))+struct.pack('<hh',timer,effect))
                            m.put(0x8005FB42+side,pulse,'B');m.put(0x8006EE78,37)
                            m.write(0x801E0000,b'\xa5'*64)
                            m.call(0x80093FA4 if not side else 0x800940FC)
                        self.assertEqual(old.read(0x8009EE10+side*20,20),new.read(0x8009EE10+side*20,20),(side,effect,timer,pulse))
                        self.assertEqual(old.packets(),new.packets(),(side,effect,timer,pulse))

    def test_miss_text_says_early_or_late_outside_the_good_window(self):
        # 2026-11-17: HudPopup_DrawMissText 800916F8. MISS (retail packets, timer and
        # slot release) unless the side's final press missed the Good window.
        font=0x800524A0
        def glyphs(m):
            pk=m.packets();out=[]
            for at in range(0,len(pk),28):
                out.append(pk[at+8+12:at+8+14])
            return out
        def expect(m,text):
            return [m.read(font+4+(ord(c)-0x20)*3,2) for c in text]
        for side in (0,1):
            for slot in (0,1):
                # Bar of 120 ticks (g_BarFrames 8005FC04): a press more than half a bar
                # before the 4th beat came after the previous one's judge: LATE.
                for off,word in ((0,'MISS'),(5,'MISS'),(-5,'MISS'),(-6,'EARLY'),(6,'LATE'),(-40,'EARLY'),
                                 (40,'LATE'),(-60,'EARLY'),(-61,'LATE'),(-110,'LATE')):
                    for timer in (0,30):
                        old,new=self.pair()
                        p=0x8009EF70+side*0x226+slot*0x112
                        for m in (old,new):
                            # strlen 8004B59C is a BIOS A(0x1B) call: a plain loop here
                            m.write(0x8004B59C,struct.pack('<10I',0x00001021,0x00824021,0x91090000,0,
                                0x11200003,0,0x1000FFFA,0x24420001,0x03E00008,0))
                            m.put(0x8005F7A8+8,font)
                            m.put(0x8005FBF1,5,'b');m.put(0x8005E2E8+side*36+0xC,off,'h')
                            m.put(0x8005FC04,120,'h')
                            m.put(p+0x105,-1,'b');m.put(p+0x104,2,'B')
                            m.put(p+0x108,timer,'h');m.put(p+0x10A,32,'h')
                            m.put(p+0x10C,100+side*0x112,'h');m.put(p+0x10E,0xB4,'h')
                            # the compiled routine's own address: on the combat rebalance branch 800916F8 is
                            # inside the compiled pop-up code (hud_popups.c), which calls it (2026-11-20)
                            m.call(0x800916F8 if m is old else self.symbols['HudPopup_DrawMissText'],p)
                        case=(side,slot,off,timer)
                        self.assertEqual(new.read(p+0x104,12),old.read(p+0x104,12),case)
                        self.assertEqual(glyphs(new),expect(new,word),case)
                        if word=='MISS':
                            self.assertEqual(new.packets(),old.packets(),case)
                        else:
                            a,b=old.packets(),new.packets()
                            # same position, size rule, palette 13 (yellow) and colour
                            self.assertEqual(b[8+4:8+12],a[8+4:8+12],case)
                            self.assertEqual(b[8+14:8+16],a[8+14:8+16],case)

    def hint_machine(self,side=0,profile=0,profile2=0,version=3):
        m=Machine(True);calls=[]
        m.put(0x8004F650+0x3F,profile,'H');m.put(0x8004F650+0x92,profile2,'H')
        m.put(0x8004F650+0x91,version,'B');m.put(0x8005FC06,1,'B')
        m.put(0x8005E7BC,3);m.put(0x8005FB4A,3,'B');m.put(0x8005F7C0,12,'h')
        m.put(0x8005FC1A+side*50,1,'H');m.put(0x8005FC33+side*50,2,'B')
        m.put(0x8008A354,150);m.put(0x8005FB74,12,'h');m.put(0x8005F7E0+15*2,160,'h')
        # Ahead index 12 + 32 section beats left: section end 44, far from the
        # last bar, so D6c would still reflect a counter here.
        m.put(0x8005FBDA,12,'h');m.put(0x8005FB48,32,'h')
        return m,calls

    def hints(self,m,side,calls):
        import hud_hints as H
        calls.clear();m.put(0x80052E10,0x801E0000)
        m.call(self.symbols['action_hints'],side)
        packets=m.packets()
        # Meter_HintLabel (meter_hud.c, since the 2026-11-22 glow) draws the binding, then the word, and a ready
        # word (JAMMER with a heavy, DODGE with a heavy incoming) adds translucent shine / halo layers (code 0x2E).
        # Keep the opaque letter layers (0x2C) and put each pair back in the word-then-binding order used below.
        letters=[packets[o:o+40] for o in range(0,len(packets),40) if packets[o+7]==0x2c]
        for k in range(0,len(letters),2):
            letters[k],letters[k+1]=letters[k+1],letters[k]
        packets=b''.join(letters)
        for at in range(0,len(packets),80):
            pair=[];boxes=[]
            for offset in (at,at+40):
                p=packets[offset:offset+40]
                self.assertEqual(p[7],0x2c)
                u,v=p[12]-16,(p[13]-96)&255;w=(p[20]-p[12])&255
                index=H.RECTS.index((u,v,w));pair.append(H.LABELS[index])
                self.assertEqual((p[29]-p[13])&255,7)
                palette=4 if pair[0]=='DODGE' else 12
                self.assertEqual(struct.unpack_from('<H',p,14)[0],0x74+palette*0x40)
                xy=[struct.unpack_from('<hh',p,o) for o in (8,16,24,32)]
                boxes.append((min(x for x,y in xy),min(y for x,y in xy),max(x for x,y in xy),max(y for x,y in xy)))
            x,y=struct.unpack_from('<hh',packets,at+8)
            calls.append(dict(text=pair[0].title()+' '+pair[1].title(),x=x,y=y,
                width=H.RECTS[H.LABELS.index(pair[0])][2]*3//4+10+H.RECTS[H.LABELS.index(pair[1])][2]*3//4,
                word_width=H.RECTS[H.LABELS.index(pair[0])][2],
                palette=palette,rgb=list(packets[at+4:at+7]),font='name',
                word_bounds=boxes[0],button_bounds=boxes[1],
                button_width=H.RECTS[H.LABELS.index(pair[1])][2]))
        return [c['text'] for c in calls]

    def test_action_hints_use_word_then_one_r1_attack_and_one_l1_dodge(self):
        for side in (0,1):
            m,calls=self.hint_machine(side)
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
            other=side^1;m.put(0x8005FC44+other*50,1,'B');m.put(0x8005FC3E+other*50,1,'h')
            # 2026-11-17: Dodge shows for the whole response bar, as Parry does.
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            m.put(0x8005F7C0,13,'h');self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            m.put(0x8005F7C0,14,'h');self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            m.put(0x8005F7C0,15,'h');self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            self.assertEqual([(c['palette'],c['rgb']) for c in calls],[(4,[173,56,34]),(12,[128,128,128])])
            self.assertTrue(all(c['font']=='name' and '/' not in c['text'] for c in calls))
            self.assertEqual(sum((calls[0]['button_bounds'][0],calls[0]['button_bounds'][2]))//2,214+side*255)
            # 2026-11-05: Dodge and Parry words end at one right edge (aligned
            # rows) whatever their bindings' widths; bindings stay centred.
            self.assertEqual(calls[0]['word_bounds'][2],calls[1]['word_bounds'][2])
            for c in calls:
                gap=c['button_bounds'][0]-c['word_bounds'][2]
                self.assertTrue(9<=gap<=15,(c['text'],gap))
            self.assertEqual(calls[0]['y'],102)
            self.assertEqual(calls[1]['y'],139)
            self.assertEqual(sum((calls[1]['button_bounds'][0],calls[1]['button_bounds'][2]))//2,214+side*255)
            m.put(0x8005F7C0,16,'h');self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            m.put(0x8005FC44+other*50,0,'B')
            # Dodge now fades out (frame step 2: 128 -> 96) instead of vanishing.
            m.put(0x8005F7C0,17,'h');self.assertEqual(self.hints(m,side,calls),['Dodge L1','Jammer R1'])
            self.assertEqual(calls[0]['rgb'],[173*96>>7,56*96>>7,34*96>>7])
            for _ in range(3):self.hints(m,side,calls)
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])

    def test_action_hints_follow_explicit_independent_profiles(self):
        for side in (0,1):
            profile=0x1120 # R1/R2 unused, L2 Attack, default L1 Dodge.
            m,calls=self.hint_machine(side,profile if not side else 0,profile if side else 0)
            self.assertEqual(self.hints(m,side,calls),['Jammer L2'])
            other=side^1;m.put(0x8005FC44+other*50,1,'B');m.put(0x8005FC3E+other*50,1,'h')
            self.hints(m,side,calls);m.put(0x8005F7C0,15,'h')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry L2'])

    def test_outgoing_attack_hides_attack_hint_and_reflection_shows_response_immediately(self):
        for side in (0,1):
            m,calls=self.hint_machine(side)
            m.put(0x8005FC44+side*50,1,'B');m.put(0x8005FC3E+side*50,1,'h')
            self.assertEqual(self.hints(m,side,calls),[])
            m.put(0x8005FC44+side*50,2,'B');m.put(0x8005FC3E+side*50,2,'h')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            m.put(0x8005F7C0,15,'h')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])

    def test_parry_is_absent_for_the_last_bar_before_a_solo_but_dodge_stays(self):
        # Native D6c: a counter judged with g_SectionBeatsLeft < 4 only cancels.
        # The response bar's judge sees ahead = its start + 4, so the whole bar
        # whose start is within 8 ahead-beats of the section end loses Parry.
        for side in (0,1):
            for judged,bar in ((0,12),(1,8)):
                for left,parry in ((7,False),(8,True)):
                    m,calls=self.hint_machine(side)
                    m.put(0x8005FC0D,1,'B')                       # a solo follows
                    m.put(0x8005FB74,bar,'h');m.put(0x8005FC01,judged,'B')
                    m.put(0x8005FBDA,12,'h');m.put(0x8005FB48,left,'h')
                    m.put(0x8005F7E0+(12+left-5)*2,30000,'h')      # far-off JAMMER cutoff
                    other=side^1;m.put(0x8005FC44+other*50,1,'B');m.put(0x8005FC3E+other*50,1,'h')
                    self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'] if parry else ['Dodge L1'],(side,judged,left))
                    m.put(0x8005F7C0,15,'h')
                    self.assertEqual(self.hints(m,side,calls),
                                     ['Dodge L1','Parry R1'] if parry else ['Dodge L1'],(side,judged,left))

    def test_parry_needs_no_attack_stock(self):
        # D6c never reads the stock (+0x1B); only D6d's launch does.
        for side in (0,1):
            m,calls=self.hint_machine(side);m.put(0x8005FC33+side*50,0,'B')
            self.assertEqual(self.hints(m,side,calls),[])
            other=side^1;m.put(0x8005FC44+other*50,1,'B');m.put(0x8005FC3E+other*50,1,'h')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])

    def test_dodge_never_glows(self):
        # 2026-11-25 (user: "Dodge sprite should not glow when a player has two full attacks"): with a stock of 2 and
        # the opponent's heavy on its way (CombatSide.flight bit 1), Dodge and Parry draw only their letters.
        for side in (0,1):
            m,calls=self.hint_machine(side)
            other=side^1;m.put(0x8005FC44+other*50,1,'B');m.put(0x8005FC3E+other*50,1,'h')
            m.put(self.symbols['CE_Combat']+16*other+7,3,'B')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            packets=m.packets()
            self.assertEqual([packets[o+7] for o in range(0,len(packets),40) if packets[o+7]!=0x2c],[])
            self.assertEqual(calls[0]['rgb'],[173,56,34])

    def test_jammer_hint_hides_while_the_opponent_is_knocked_down(self):
        # NEW CE 2026-11-24 (user: the JAMMER indicator "should be gone when no attacks are available"): D6d refuses a
        # launch while the opponent's CombatSide.kd_bars (+9) is set, so the hint goes too; it returns when that ends.
        for side in (0,1):
            m,calls=self.hint_machine(side)
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
            m.put(self.symbols['CE_Combat']+16*(side^1)+9,2,'B')
            self.hints(m,side,calls)              # word gone; the fade tail still draws the old word
            for _ in range(12):
                self.hints(m,side,calls)
            self.assertEqual(calls,[])
            m.put(self.symbols['CE_Combat']+16*side+9,2,'B')   # one's own knockdown alone does not hide it
            m.put(self.symbols['CE_Combat']+16*(side^1)+9,0,'B')
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])

    def test_attack_hint_hides_for_solo_approach_knockdown_and_empty_stock(self):
        for side in (0,1):
            for turn,stock,recovery,command in ((1,2,0,1),(2,2,0,1),(3,0,0,1),(3,2,1,1),(3,2,0,0)):
                m,calls=self.hint_machine(side)
                m.put(0x8005FB4A,turn,'B');m.put(0x8005FC33+side*50,stock,'B')
                m.put(0x8005FC3A+side*50,recovery,'h');m.put(0x8005FC1A+side*50,command,'H')
                self.assertEqual(self.hints(m,side,calls),[])
            m,calls=self.hint_machine(side)
            m.put(0x8005FC0D,1,'B');m.put(0x8005FBDA,10,'h');m.put(0x8005FB48,4,'h')
            m.put(0x8005F7E0+9*2,200,'h');m.put(0x8008A354,187) # end=14: four beats before the solo
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
            m.put(0x8008A354,188);self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
            # A stock of 2 makes JAMMER glow (Meter_HintLabel, 2026-11-22): the fade to 96 shows on the glow's
            # full channel (0xFF), not as neutral grey.
            self.assertEqual(calls[0]['rgb'][2],0xFF*96>>7)
            for clock in (190,192,194):
                m.put(0x8008A354,clock);self.hints(m,side,calls)
            self.assertEqual(calls,[])
            m.put(0x8008A354,200);self.assertEqual(self.hints(m,side,calls),[])

    def test_action_buttons_pop_to_just_popup_size_about_fixed_centers(self):
        for side in (0,1):
            for incoming in (False,True):
                m,calls=self.hint_machine(side)
                if incoming:
                    m.put(0x8005FC44+(side^1)*50,1,'B');m.put(0x8005FC3E+(side^1)*50,1,'h')
                self.hints(m,side,calls);m.put(0x8005F7C0,16,'h')
                peak=0
                for clock in range(159,175):
                    age=clock-160
                    scale=3072+(m.get(0x8004F800+((age<<11)//12)*2,'h') if 0<=age<12 else 0)
                    peak=max(peak,scale)
                    m.put(0x8008A354,clock);self.hints(m,side,calls)
                    self.assertEqual([c['text'] for c in calls],
                                     ['Dodge L1','Parry R1'] if incoming else ['Jammer R1'])
                    for c in calls:
                        base=102 if c['text'].startswith('Dodge') else 139
                        self.assertEqual(c['y'],base,'the word remains stationary')
                        self.assertEqual(c['word_bounds'][3]-c['word_bounds'][1],5)
                        self.assertEqual(c['word_bounds'][2]-c['word_bounds'][0],c['word_width']*3//4)
                        x0,y0,x1,y1=c['button_bounds'];w=c['button_width']
                        self.assertEqual((x1-x0,y1-y0),(w*scale>>12,7*scale>>12))
                        self.assertEqual(((x0+x1)//2,(y0+y1)//2),
                                         (214+side*255,base+2),'fixed button center, no vertical bob')
                # The JUST popup's size: a 1.75x peak (an L1/R1 about 40-52 px wide).
                self.assertEqual(peak,7168)

    def test_shared_sprite_preserves_the_native_ot_command_count(self):
        for slot in (0,3):
            m=Machine(True);m.put(0x801EF000+slot*4,0x01801000)
            m.call(self.symbols['hud_sprite'],0,0,0,0x808080,slot)
            self.assertEqual(m.get(0x801EF000+slot*4,'I'),0x011E0000)
            self.assertEqual(m.get(0x801E0008,'I'),0x04801000)
            self.assertEqual(m.get(0x801E0000,'I'),0x011E0008)

    def test_unavailable_binding_fades_at_normal_size_even_on_peak_beat(self):
        for side in (0,1):
            m,calls=self.hint_machine(side);self.hints(m,side,calls)
            m.put(0x8008A354,161);m.put(0x8005FC33+side*50,0,'B')
            self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
            x0,y0,x1,y1=calls[0]['button_bounds']
            self.assertEqual((x1-x0,y1-y0),(calls[0]['button_width']*3//4,5))
            self.assertLess(calls[0]['rgb'][0],128)

    def test_attack_and_parry_fade_when_unavailable_and_reappear_with_stock(self):
        for side in (0,1):
            for field,value,fmt in ((0x8005FC33+side*50,0,'B'),(0x8005FC3A+side*50,1,'h'),
                                    (0x8005FC1A+side*50,0,'H'),(0x8005FB4A,1,'B')):
                m,calls=self.hint_machine(side);m.put(0x8006EE8C,1)
                m.put(0x8005FC33+side*50,1,'B');self.hints(m,side,calls)
                m.put(field,value,fmt)
                for alpha in range(112,-1,-16):
                    result=self.hints(m,side,calls)
                    self.assertEqual(result,['Jammer R1'] if alpha else [])
                    if alpha:self.assertEqual(calls[0]['rgb'],[alpha]*3)
                m.put(field,3 if field==0x8005FB4A else 1 if field in (0x8005FC33+side*50,0x8005FC1A+side*50) else 0,fmt)
                self.assertEqual(self.hints(m,side,calls),['Jammer R1'])
                self.assertEqual(calls[0]['rgb'],[128]*3)
            m,calls=self.hint_machine(side);m.put(0x8006EE8C,1)
            m.put(0x8005FC44+(side^1)*50,1,'B');m.put(0x8005FC3E+(side^1)*50,1,'h')
            self.hints(m,side,calls);m.put(0x8005F7C0,15,'h');self.hints(m,side,calls)
            m.put(0x8005FC3A+side*50,1,'h')
            self.assertEqual(self.hints(m,side,calls),['Dodge L1','Parry R1'])
            self.assertEqual(calls[0]['rgb'],[173*112>>7,56*112>>7,34*112>>7])
            self.assertEqual(calls[1]['rgb'],[112]*3)

    def test_unavoidable_native_victim_holds_never_advertise_a_response(self):
        for side in (0,1):
            for attacker in (6,7,15):
                m,calls=self.hint_machine(side)
                m.put(0x8005FC44+(side^1)*50,1,'B');m.put(0x8005FC3E+(side^1)*50,1,'h')
                m.put(0x8005FC47+side*50,attacker,'B')
                self.assertEqual(self.hints(m,side,calls),[])
                m.put(0x8005F7C0,15,'h');self.assertEqual(self.hints(m,side,calls),[])

    def test_packer_rejects_over_budget_and_preserves_feasible_sections(self):
        with self.assertRaisesRegex(ValueError,'cannot fit'):
            T.pack([('a',8),('b',8)],[4,8])
        self.assertEqual(sorted(sum(T.pack([('a',8),('b',4),('c',4)],[8,8]),[])),['a','b','c'])

    def test_score_color_matches_retail(self):
        rng=random.Random(2926)
        for beats in (16,64,128,192,256,400):
            for score in [0,1,*[beats*k//256+j for k in (4500,9300,14100,18900) for j in (-1,0,1)],
                          *[rng.randrange(0,beats*90) for _ in range(8)]]:
                old,new=self.pair()
                for m in (old,new):
                    m.put(0x8005F7D8,beats,'h'); m.write(0x801D0000,b'\xCC'*8)
                    m.call(0x800946D8,score,0x801D0000,0x801D0004)
                self.assertEqual(old.read(0x801D0000,8),new.read(0x801D0000,8),(beats,score))

    def test_score_counter_and_packets_match_retail(self):
        for side in (0,1):
            for target,shown,step,delta,shake in [(0,0,0,1,0),(999,0,0,2,0),(12345,12340,30,2,0),
                (100,990,20,2,0),(123456,123456,0,1,1),(10,11,-30,3,1)]:
                old,new=self.pair()
                for m in (old,new):
                    m.put(0x8006EE8C,delta)
                    m.write(0x8009EE50,struct.pack('<iiii',shown,shown,step,0))
                    # ScoreCounter declaration determines its field order below.
                    m.write(0x8009EE10+side*20,bytes(20))
                    if shake:
                        m.put(0x8009EE10+side*20+16,19,'h')
                        m.put(0x8009EE10+side*20+18,2,'B')
                    m.call(0x80094B44,162+side*261,213,target,0x8009EE50,side)
                self.assertEqual(old.read(0x8009EE50,16),new.read(0x8009EE50,16))
                self.assertEqual(old.packets(),new.packets(),(side,target,shown,shake))

    def test_command_frame_packets_match_retail(self):
        for started in (0,1):
            for ahead in range(4):
                for phase in (0,4,5,12):
                    old,new=self.pair()
                    for m in (old,new):
                        m.put(0x8005FC06,started,'B');m.put(0x8005FBDA,ahead,'h');m.put(0x8005FC7E,phase,'h')
                        m.call(0x80097DA0,30,113)
                    self.assertEqual(old.packets(),new.packets(),(started,ahead,phase))

    def test_compact_score_panels_match_native_including_padding(self):
        rng=random.Random(431)
        for entry in (0x80095520,0x80095704):
            for abr in (0,1,2,3,4):
                for _ in range(20):
                    old,new=self.pair()
                    args=[rng.getrandbits(32) for _ in range(4)]+[
                        rng.randrange(-300,500),rng.randrange(-50,240),rng.randrange(256),rng.randrange(256),
                        rng.randrange(65536),rng.randrange(1,256),rng.randrange(1,64),rng.randrange(1024),abr,0x801EF000]
                    for m in (old,new):
                        m.write(0x801E0000,b'\xa5'*52);m.put(0x801EF000,0x98765432)
                        m.call(entry,*args)
                    self.assertEqual(old.packets(),new.packets(),(entry,abr,args))
                    self.assertEqual(old.read(0x801EF000,16),new.read(0x801EF000,16))

    @staticmethod
    def gpu_packets(m):
        data=m.packets();i=0;out=[]
        while i<len(data):
            n=((struct.unpack_from('<I',data,i)[0]>>24)+1)*4
            out.append(data[i:i+n]);i+=n
        return out

    def guidance_row(self,side,clock,beats=(100,120,140,160,180),mode=0,human=1,entered=0,popup=0,command=1,recovery=0):
        m=Machine(True);m.put(self.symbols['CE_TimingMode'],0,'B')
        m.put(0x8005FC06,1,'B');m.put(0x8005FB74,0,'h')
        m.write(0x8005F7E0,struct.pack('<5h',*beats));m.put(0x8008A354,clock)
        index=sum(t<=clock for t in beats)
        ahead=sum(t<=clock+4 for t in beats)
        m.put(0x8005F7C0,index,'h');m.put(0x8005FBDA,ahead,'h')
        m.put(0x8005FB5E,clock-beats[max(0,index-1)],'h')
        m.put(0x8005FC7E,clock+4-beats[max(0,ahead-1)],'h')
        m.put(0x8005FBBC+side,mode,'B');m.put(0x8005E2F8+side*36,entered,'b')
        m.put(self.symbols['CE_TimingState']+side*20+15,human,'B')
        m.put(0x8009EE70+side*6+5,popup,'B') # ButtonPopup.active, confirmed struct offset
        m.put(0x8005FC1A+side*50,command,'H')
        m.put(0x8005FC3A+side*50,recovery,'h')
        m.write(0x801D0000,struct.pack('<4H',0x20,0x2000,0x4000,0))
        before=m.read(0x8005E2E8,72)+m.read(0x8005FC18,100)
        m.call(0x800981D4,30+side*255,113,0x801D0000,side)
        self.assertEqual(before,m.read(0x8005E2E8,72)+m.read(0x8005FC18,100))
        return m

    def test_unavailable_commands_have_no_native_flash_guidance_or_box_bounce(self):
        for side in (0,1):
            for mode in (0,1,2):
                for command,recovery in ((0,0),(0,1),(1,1),(0,2)):
                    reference=None
                    for clock in range(96,169):
                        m=self.guidance_row(side,clock,mode=mode,command=command,recovery=recovery)
                        packets=self.gpu_packets(m)
                        frame=[p for p in packets if p[7]==0x66]
                        self.assertEqual(len(frame),7)
                        self.assertEqual({p[4] for p in frame},{0x7f})
                        self.assertFalse(any(p[7]&0xfc==0x2c for p in packets))
                        geometry=[p[8:] for p in frame]
                        if reference is None:reference=geometry
                        else:self.assertEqual(reference,geometry,(side,mode,command,recovery,clock))

    def test_guidance_fill_tracks_native_clock_for_both_control_routes(self):
        for beats in ((100,120,140,160,180),(317,334,352,369,387),(7,41,76,110,145)):
            for side in (0,1):
                for mode in (0,2):
                    for clock in range(beats[0],beats[4]):
                        # Progress shows only during a beat's flash; between flashes the row is native.
                        ages=[clock-t for t in beats[:3] if 0<=clock-t<8]
                        expected=56*sum(clock>=t for t in beats[:3]) if ages else 0
                        reference=None
                        for human,entered in ((1,0),(1,2),(0,-1),(0,2)):
                            m=self.guidance_row(side,clock,beats,mode,human,entered)
                            packets=self.gpu_packets(m)
                            frame=[p for p in packets if p[7]==0x66]
                            filled=[p for p in frame if p[4]!=0x7f]
                            self.assertEqual(sum(struct.unpack_from('<h',p,16)[0] for p in filled),expected)
                            shades={p[4] for p in filled};self.assertLessEqual(len(shades),1)
                            if filled:self.assertEqual(shades,{0xF8})
                            # Full height, native flash-green row, and the unfilled part keeps its row.
                            normal=[p for p in frame if p[4]==0x7f and struct.unpack_from('<h',p,8)[0]<30+side*255+168]
                            for f in filled:
                                self.assertEqual(struct.unpack_from('<h',f,18)[0],17)
                                self.assertEqual(struct.unpack_from('<h',f,10)[0],113)
                            if filled and normal:
                                self.assertEqual(struct.unpack_from('<H',filled[0],14)[0]+0x40,
                                                 struct.unpack_from('<H',normal[0],14)[0])
                            # Completion can dim icons; their XY/UV/dimensions stay native.
                            icons=[p for p in packets if p[7]==0x64]
                            geom=[p[8:] for p in icons]
                            if reference is None:reference=geom
                            else:self.assertEqual(reference,geom)
                            self.assertLessEqual(len(m.packets()),3*28+8*28+12)

    def test_guided_row_has_two_shades_and_zero_beats_matches_between_beats(self):
        beats=(100,120,140,160,180)
        def green(clock,side,mode):
            frame=[p for p in self.gpu_packets(self.guidance_row(side,clock,beats,mode)) if p[7]==0x66]
            return [(p[4],struct.unpack_from('<H',p,14)[0]) for p in frame][:6]
        for side in (0,1):
            for mode in (0,2):
                # Between beats (past beat 1's flash) is the reference dark row.
                dark=green(110,side,mode)
                self.assertEqual({s for s,_ in dark},{0x7f})
                # Zero beats, including the four ticks in which native code leads the first beat.
                for clock in range(80,100):
                    self.assertEqual(green(clock,side,mode),dark,(side,mode,clock))
                for clock in range(100,180):
                    row=green(clock,side,mode)
                    self.assertLessEqual({s for s,_ in row},{0x7f,0xF8},clock)
                    lit=any(0<=clock-t<8 for t in beats[:3])
                    if not lit:self.assertEqual(row,dark,(side,mode,clock))
                    self.assertEqual(any(s==0xF8 for s,_ in row),lit,clock)

    def test_mix_command_row_packets_match_native_for_each_side_and_beat(self):
        for side in (0,1):
            for clock in range(80,180):
                m=self.guidance_row(side,clock,mode=1)
                old=Machine()
                for a,n in ((0x8005FC06,1),(0x8005FBDA,2),(0x8005FC7E,2),(0x8005E2F8+side*36,1)):
                    old.write(a,m.read(a,n))
                old.write(0x801D0000,struct.pack('<4H',0x20,0x2000,0x4000,0))
                old.call(0x800981D4,30+side*255,113,0x801D0000,side)
                self.assertEqual(old.packets(),m.packets(),(side,clock))

    def test_fourth_beat_box_bounces_from_clock_without_a_success(self):
        for side in (0,1):
            for clock in range(156,170):
                m=self.guidance_row(side,clock,human=0,entered=-1)
                quads=[p for p in self.gpu_packets(m) if p[7]&0xfc==0x2c]
                self.assertEqual(len(quads),int(160<=clock<168),(side,clock))
                if quads:
                    p=quads[0];xy=[struct.unpack_from('<hh',p,o) for o in (8,16,24,32)]
                    # Peak 1.25 stays under the native JUST glow's 1.5.
                    self.assertLessEqual(max(x for x,y in xy)-min(x for x,y in xy),36)
                    self.assertLessEqual(max(y for x,y in xy)-min(y for x,y in xy),22)
                    # The native red flash row is held for the whole bounce.
                    idle=[q for q in self.gpu_packets(self.guidance_row(side,150,human=0,entered=-1)) if q[7]==0x66]
                    self.assertEqual(struct.unpack_from('<H',p,14)[0],struct.unpack_from('<H',idle[-1],14)[0]-0x40)
                    self.assertEqual((min(x for x,y in xy)+max(x for x,y in xy))//2,30+side*255+183)

    def test_guidance_yields_to_active_native_just_popup(self):
        for side in (0,1):
            for clock in range(160,168):
                m=self.guidance_row(side,clock,popup=1)
                packets=self.gpu_packets(m)
                self.assertFalse(any(p[7]&0xfc==0x2c for p in packets))
                # Beat 4 belongs to the red box: the green is back on its native row.
                filled=[p for p in packets if p[7]==0x66 and p[4]!=0x7f]
                self.assertEqual(filled,[])
                self.assertEqual(m.get(0x8009EE70+side*6+5,'B'),1)

    def test_guidance_holds_when_paused_and_resets_at_native_next_bar(self):
        for side in (0,1):
            m=self.guidance_row(side,179)
            m.write(0x8005F7E0,struct.pack('<9h',100,120,140,160,180,200,220,240,260))
            m.put(0x8005FB74,4,'h')
            for clock,expected in ((180,56),(187,56),(188,0),(199,0),(200,112),(207,112),(208,0),(220,168),(227,168),(228,0),(240,0),(259,0)):
                reference=None
                for _ in range(3):
                    m.put(0x8008A354,clock);m.put(0x8005F7C0,5+(clock-180)//20,'h')
                    m.put(0x80052E10,0x801E0000);m.write(0x801EF000,bytes(16))
                    m.call(0x800981D4,30+side*255,113,0x801D0000,side)
                    filled=[p for p in self.gpu_packets(m) if p[7]==0x66 and p[4]!=0x7f]
                    self.assertEqual(sum(struct.unpack_from('<h',p,16)[0] for p in filled),expected)
                    if reference is None:reference=m.packets()
                    else:self.assertEqual(m.packets(),reference)

    def test_draw_mode_reset_matches_retail_packet_and_ordering(self):
        for link in (0,0x123456,0x09FFFFFF):
            old,new=self.pair()
            for m in (old,new):
                m.put(0x801EF00C,link)
                m.call(0x80098610)
            self.assertEqual(old.packets(),new.packets())
            self.assertEqual(old.read(0x801EF000,16),new.read(0x801EF000,16))
            self.assertEqual(old.get(0x80052E10,'I'),new.get(0x80052E10,'I'))

    def test_command_row_off_matches_retail(self):
        masks=(0x20,0x40,0x10,0x80,0x2000,0x8000,0x1000,0x4000)
        for side in (0,1):
            for count in range(1,8):
                for entered in (-1,0,1,5):
                    old,new=self.pair()
                    new.put(self.symbols['CE_TimingMode'],0,'B')
                    for m in (old,new):
                        m.put(0x8005E6A4,1,'h');m.put(0x8005E2F8+side*36,entered,'b')
                        m.write(0x801D0000,struct.pack('<'+'H'*(count+1),*masks[:count],0))
                        m.call(0x800981D4,30+side*255,113,0x801D0000,side)
                    self.assertEqual(old.packets(),new.packets(),(side,count,entered))

    def test_native_input_clock_observer_and_rapid_retrigger(self):
        m=Machine(True)
        # Isolate observer, preserving the native call ABI; gameplay evaluation
        # itself remains the unmodified native function in the built image.
        m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
        m.put(0x8008A354,100);m.put(0x8005FC0E,40,'h');m.put(0x8005FC04,80,'h')
        m.put(0x800606F8,0);m.put(0x8006EE8C,2)
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.put(0x8005FDBA,0x20,'H')
        m.call(self.symbols['CE_TimingRead'],0,1,95)
        state=self.symbols['CE_TimingState']
        self.assertEqual(m.get(state,'h'),182)
        self.assertEqual(m.read(state+2,2),b'\0\1')
        m.put(0x8008A354,101);m.put(0x8005FDBA,0x40,'H')
        m.call(self.symbols['CE_TimingRead'],0,1,95)
        self.assertEqual(m.get(state,'h'),185)
        self.assertEqual(m.get(state+2,'B'),0)

    def test_full_is_same_revamped_feedback_plus_native_pink_cursor(self):
        def commands(m):
            data=m.packets();out=[];i=0
            while i<len(data):
                n=(struct.unpack_from('<I',data,i)[0]>>24)+1
                out.append(data[i+4:i+n*4]);i+=n*4
            return out
        for kind in (1,2,3):
            partial,full=Machine(True),Machine(True)
            for m,mode in ((partial,1),(full,2)):
                m.put(0x8005E6A4,3,'h');m.put(self.symbols['CE_PracticeTimingMode'],mode,'B')
                m.put(0x8005F7C0,8,'h');m.put(0x8005FB4A,3,'b');m.put(0x8005FC06,1,'B')
                m.put(0x8005FB54,60,'h');m.put(0x8008A354,100)
                m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
                m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
                s=self.symbols['CE_TimingState'];m.put(s+8,100)
                m.put(s+4,179,'h');m.put(s+7,kind,'B');m.put(s+6,2,'B')
                m.write(0x801D0000,struct.pack('<4H',0x20,0x2000,0x4000,0))
                m.call(0x800981D4,30,113,0x801D0000,0)
            old=commands(partial);new=commands(full)
            pink=[p for p in new if p[:4]==bytes.fromhex('ff80ff60')]
            self.assertEqual(len(pink),1)
            self.assertEqual(struct.unpack_from('<4h',pink[0],4),(214,132,2,3))
            self.assertEqual(old,[p for p in new if p not in pink])
            self.assertEqual(partial.read(self.symbols['CE_TimingState'],40),full.read(self.symbols['CE_TimingState'],40))

    def test_button_bounce_state_and_packets_match_retail(self):
        for side in (0,1):
            for icon,mask in enumerate((0x20,0x40,0x10,0x80,0x2000,0x8000,0x1000,0x4000)):
                old,new=self.pair()
                for m in (old,new):
                    m.put(0x8005FBC8,1,'B');m.put(0x8005FC43+side*50,1,'B')
                    m.put(0x8005FC42+side*50,1,'B');m.put(0x8005E2FA+side*36,mask,'H')
                for tick in range(9):
                    for m in (old,new):
                        m.put(0x80052E10,0x801E0000);m.write(0x801EF000,bytes(16))
                        m.call(0x800958F4,side);m.put(0x8005FBC8,0,'B')
                    self.assertEqual(old.read(0x8009EE70+side*6,6),new.read(0x8009EE70+side*6,6),(side,icon,tick))
                    self.assertEqual(old.packets(),new.packets(),(side,icon,tick))

    def test_awards_use_native_result_and_full_mode_default(self):
        m=Machine(True);s=self.symbols['CE_TimingState']
        self.assertEqual(m.get(self.symbols['CE_TimingMode'],'B'),1)
        self.assertEqual(m.get(self.symbols['CE_PracticeTimingMode'],'B'),2)
        m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.put(s+15,1,'B') # Feedback.human
        m.put(0x8005E2F0,59,'h');m.put(0x8005FC42,1,'B');m.put(0x8005FC43,0,'B')
        m.call(self.symbols['CE_TimingNext'])
        self.assertEqual(m.get(s+4,'h'),179)
        self.assertEqual(m.get(s+7,'B'),2)
        m.put(0x8005FC43,1,'B');m.call(self.symbols['CE_TimingNext'])
        self.assertEqual(m.get(s+7,'B'),3)

    def test_boundary_uses_previous_native_bar_start(self):
        m=Machine(True);s=self.symbols['CE_TimingState']
        m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
        m.put(0x8008A354,100);m.put(0x8005FC0E,100,'h');m.put(0x8005FB74,4,'h')
        m.put(0x8005F7E0,22,'h');m.put(0x8005FC04,80,'h')
        m.put(0x800606F8,0);m.put(0x8006EE8C,2)
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.put(0x8005FDBA+147*8,0x20,'H')
        m.call(self.symbols['CE_TimingRead'],0,1,95)
        self.assertEqual(m.get(s+16,'h'),77)
        self.assertEqual(m.get(s,'h'),233)

    def test_rapid_presses_cannot_keep_old_sparks_alive(self):
        m=Machine(True);s=self.symbols['CE_TimingState']
        m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
        m.put(0x8005FC06,1,'B');m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,1)
        m.put(0x800606F8,0);m.put(0x8005FDBA,0x20,'H')
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.put(s+8,100);m.put(s+4,182,'h');m.put(s+7,3,'B')
        for clock in range(101,119):
            m.put(0x8008A354,clock)
            m.call(self.symbols['CE_TimingRead'],0,1,95)
            m.call(self.symbols['TimingGauge_Draw'],32,132,0,0)
        self.assertEqual(m.get(s+2,'B'),0)
        self.assertGreaterEqual(m.get(s+6,'B'),15)
        # A long OFF interval also expires the old effect on the next draw.
        m.put(s+6,0,'B');m.put(0x8008A354,250)
        m.call(self.symbols['TimingGauge_Draw'],32,132,0,0)
        self.assertEqual(m.get(s+6,'B'),48)

    def test_just_palette_is_fixed_and_behind_the_command_panel(self):
        for side in (0,1):
            for age in (0,2,4,6,14,15,24,32,36,44,46,48):
                m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                m.put(0x8005FC06,1,'B');m.put(0x8008A354,100)
                m.put(s+8,100);m.put(s+4,179,'h')
                m.put(s+6,age,'B');m.put(s+7,3,'B')
                m.call(self.symbols['TimingGauge_Draw'],32,132,side,0)
                quads=[];p=m.get(0x801EF00C,'I')&0xffffff
                # Back HUD slot 3. Within it, later emission draws earlier.
                self.assertEqual(m.get(0x801EF000,'I'),0)
                while p:
                    tag=m.get(p,'I');packet=m.read(p+4,(tag>>24)*4)
                    if packet[3]==0x38:quads.append(packet)
                    p=tag&0xffffff
                self.assertEqual(len(quads),0 if age==48 else 6,(side,age))
                if age==48:continue
                quads.reverse();height=0
                hues=(0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff)
                for i,packet in enumerate(quads):
                    vertices=[struct.unpack_from('<Ihh',packet,j*8) for j in range(4)]
                    top=hues[i];bottom=hues[(i+1)%6]
                    self.assertEqual([c&0xffffff for c,x,y in vertices],[top,top,bottom,bottom])
                    self.assertEqual([x for c,x,y in vertices],[211,213,211,213])
                    self.assertEqual(vertices[0][2],vertices[1][2])
                    self.assertEqual(vertices[2][2],vertices[3][2])
                    self.assertGreaterEqual(vertices[2][2],vertices[0][2])
                    height+=vertices[2][2]-vertices[0][2]
                    if i:self.assertEqual(quads[i-1][20:24],packet[4:8])
                expected=6+((m.get(0x8004F800+((age*128)&4095)*2,'h')*(24-age)+8192)>>14) if age<24 else (50-age)>>2
                self.assertEqual(height,expected)

    def test_new_press_cancels_previous_just_bounce_and_flash(self):
        for side in (0,1):
            m=Machine(True);s=self.symbols['CE_TimingState']+side*20
            m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100)
            m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,1)
            m.put(0x800606F8,0);m.put(0x8005FDBA+side*0x4A0,0x20,'H')
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            m.put(s+8,100);m.put(s+4,182,'h');m.put(s+7,3,'B')
            m.put(s+14,1,'B')
            m.call(self.symbols['CE_TimingRead'],side,1,95)
            self.assertEqual(m.get(s+7,'B'),0)
            self.assertEqual(m.get(s+14,'B'),0)
            m.call(self.symbols['TimingGauge_Draw'],32,132,side,0)
            data=m.packets()
            # Only the new, stationary red 2x3 input, the normal target and the
            # 188x3 base (part of TimingGauge_Draw since 2026-11-05); no burst.
            self.assertEqual(len(data),56)
            self.assertEqual(data[4:8],bytes.fromhex('ff000060'))
            self.assertEqual(struct.unpack_from('<4h',data,8),(214,132,2,3))
            self.assertEqual(data[20:24],bytes.fromhex('0aa01460'))
            self.assertIn(struct.pack('<4h',30,132,188,3),data[32:])

    def test_six_rounded_particles_expand_rotate_and_expire_without_accumulating(self):
        starts={};remaining=[]
        hues=(0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff)
        for age in (0,2,4,8,16,24,28,30,32,34,36,38,40,42,44,46,48):
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100);m.put(s+8,100)
            m.put(s+4,179,'h');m.put(s+6,age,'B');m.put(s+7,3,'B')
            m.call(self.symbols['TimingGauge_Draw'],32,132,0,0)
            tiles=[];p=m.get(0x801EF00C,'I')&0xffffff
            while p:
                tag=m.get(p,'I');packet=m.read(p+4,(tag>>24)*4)
                if packet[3]==0x60 and int.from_bytes(packet[:3],'little') in hues:tiles.append(packet)
                p=tag&0xffffff
            tiles.reverse()
            sizes=[max(0,min(3,(39+2*i-age)>>2)) for i in range(6)]
            self.assertEqual(len(tiles),sum(2 if d==3 else bool(d) for d in sizes))
            if age>=28:remaining.append(sum(1 for d in sizes if d))
            index=0;phase=min(age,32);radius=phase*phase*(48-phase)//512
            for i,(hue,d) in enumerate(zip(hues,sizes)):
                if not d:continue
                vertical=tiles[index];index+=1
                vx,vy,vw,vh=struct.unpack_from('<4h',vertical,4)
                # 2026-11-05: a rounded 6x5 dot (26 px), between the first 4x3
                # (8 px) and the doubled 8x6 (32 px); then 4x4 and 2x2.
                self.assertEqual((vw,vh),(4,5) if d==3 else (2*d,2*d))
                self.assertEqual(int.from_bytes(vertical[:3],'little'),hue)
                if d==3:
                    horizontal=tiles[index];index+=1
                    hx,hy,hw,hh=struct.unpack_from('<4h',horizontal,4)
                    self.assertEqual((hx,hy,hw,hh),(vx-1,vy+1,6,3))
                    self.assertEqual(vertical[:4],horizontal[:4])
                # Born at the fourth command box's centre (213,121), not ButtonPopup_X.
                if age==0:self.assertEqual((vx,vy),(211,119))
                dx,dy=vx+(2 if d==3 else d)-213,vy+(2 if d==3 else d)-121
                radius_squared=dx*dx+4*dy*dy
                # Integer X and half-height Y truncation give at most sqrt(5)
                # native X-pixels of radial error, rounded up to three.
                self.assertLessEqual(radius_squared,(radius+3)**2)
                self.assertGreaterEqual(radius_squared,max(0,radius-3)**2)
                if i==0:starts[age]=(dx,dy)
            self.assertLessEqual(len(m.packets()),448)
        self.assertEqual(starts[16],(16,0))
        self.assertEqual(starts[32],(0,-16))
        self.assertEqual(remaining,sorted(remaining,reverse=True))
        self.assertTrue(all(n in remaining for n in range(7)))

    def test_burst_birth_matches_native_just_button_growth_on_both_sides(self):
        for side in (0,1):
            m=Machine(True);s=self.symbols['CE_TimingState']+side*20
            j=0x8005E2E8+side*36;c=0x8005FC18+side*50
            m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100)
            m.put(s+15,1,'B');m.put(j+8,59,'h');m.put(j+18,0x20,'H')
            m.put(c+42,1,'B');m.put(c+43,1,'B');m.put(0x8005FBC8,1,'B')
            m.call(self.symbols['CE_TimingNext'])
            m.call(0x800958F4,side)
            self.assertEqual(m.get(0x8009EE70+side*6+5,'B'),1)
            self.assertEqual(m.get(s+6,'B'),0)
            m.put(0x80052E10,0x801E0000);m.write(0x801EF000,bytes(16))
            m.call(self.symbols['TimingGauge_Draw'],32+side*255,132,side,0)
            p=m.get(0x801EF00C,'I')&0xffffff;dots=[]
            colours={0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff}
            while p:
                tag=m.get(p,'I');packet=m.read(p+4,(tag>>24)*4)
                if packet[3]==0x60 and int.from_bytes(packet[:3],'little') in colours:
                    dots.append(struct.unpack_from('<4h',packet,4))
                p=tag&0xffffff
            self.assertEqual(len(dots),12)
            # The burst is centred on the fourth command box (command_frame draws
            # it at row x+169 for 28 px, rows y..y+17 from row y 113): 213/468,121.
            box_x=30+side*255+169+14
            self.assertEqual(set(dots),{(box_x-2,119,4,5),(box_x-3,120,6,3)})
            # The actual input marker stays at its own native timestamp X179.
            self.assertEqual(m.get(s+4,'h'),179)

    def test_burst_draws_behind_the_timing_bar_and_markers(self):
        # Slot 3 is prepended: traversal order is draw order. Every burst dot
        # must come before the base bar, green window and rainbow line.
        hues={0x7f7fff,0x7fffff,0x7fff7f,0xffff7f,0xff7f7f,0xff7fff}
        for side in (0,1):
            for age in (0,8,24,36):
                m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                m.put(0x8005FC06,1,'B');m.put(0x8008A354,100);m.put(s+8,100)
                m.put(s+4,179,'h');m.put(s+6,age,'B');m.put(s+7,3,'B')
                m.call(self.symbols['TimingGauge_Draw'],32+side*255,132,side,0)
                order=[];p=m.get(0x801EF00C,'I')&0xffffff
                while p:
                    tag=m.get(p,'I');packet=m.read(p+4,(tag>>24)*4)
                    colour=int.from_bytes(packet[:3],'little')
                    order.append('dot' if packet[3]==0x60 and colour in hues else
                                 'base' if len(packet)>=12 and struct.unpack_from('<4h',packet,4)[2:]==(188,3) else 'other')
                    p=tag&0xffffff
                self.assertIn('dot',order,(side,age))
                last_dot=max(i for i,k in enumerate(order) if k=='dot')
                self.assertTrue(all(k=='dot' for k in order[:last_dot+1]),(side,age,order))
                # Then the base's own draw-mode word and the base tile itself.
                self.assertEqual(order[last_dot+1:last_dot+3],['other','base'])

    def test_result_banners_match_retail_packets(self):
        # Compact table-driven equivalents of the five retail constructors.
        for entry in (0x80092FB8,0x800931E0,0x80093404,0x80093620,0x80093840):
            old,new=self.pair()
            for m in (old,new):
                for i in (2,8):
                    a=0x80055FCC+i*48
                    m.write(a+14,bytes((0x40+i,0x90-i)));m.put(a+20,0x7123+i,'H');m.put(a+22,0x15+i,'H')
                m.write(0x801E0000,b'\xa5'*96);m.write(0x801EF000,bytes(16))
                m.call(entry)
            self.assertEqual(old.packets(),new.packets(),hex(entry))
            self.assertEqual(old.read(0x801EF000,16),new.read(0x801EF000,16),hex(entry))
            self.assertEqual(new.read(entry,4)[3]>>2,0x08>>2,'native entry is a direct j')

    def test_ordinary_markers_hold_full_size_then_fade(self):
        for side in (0,1):
            for kind,offset in ((1,0),(2,4)):
                for age in range(49):
                    m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                    m.put(0x8005FC06,1,'B');m.put(0x8008A354,100);m.put(s+8,100)
                    m.put(s+offset,182,'h');m.put(s+offset+2,age,'B');m.put(s+offset+3,kind,'B')
                    m.call(self.symbols['TimingGauge_Draw'],32+255*side,132,side,0)
                    data=m.packets()
                    self.assertEqual(len(data),56 if age<24 else 40,(side,kind,age))
                    if age<24:
                        level=255 if age<9 else (24-age)*16
                        self.assertEqual(int.from_bytes(data[4:7],'little'),level*(257 if kind==2 else 1))
                        self.assertEqual(struct.unpack_from('<4h',data,8),(214+255*side,132,2,3))

    def test_ordinary_markers_expire_when_clock_advances(self):
        m=Machine(True);s=self.symbols['CE_TimingState']
        m.put(0x8005FC06,1,'B');m.put(s,182,'h');m.put(s+3,1,'B')
        m.put(s+8,100);m.put(0x8008A354,124)
        m.call(self.symbols['TimingGauge_Draw'],32,132,0,0)
        self.assertEqual(m.get(s+2,'B'),24)
        self.assertEqual(len(m.packets()),40) # target + 24-byte base only

    def test_rainbow_keeps_everything_but_the_burst_from_accepted_effect(self):
        reference=json.loads((Path(__file__).parent/'testdata/timing_rainbow_accepted.json').read_text())
        canon={(r['side'],r['age'],r['full']):r['canonical_sha256'] for r in json.loads(
            (Path(__file__).parent/'testdata/timing_rainbow_canonical.json').read_text())['rows']}
        import importlib.util
        spec=importlib.util.spec_from_file_location('rainbow_canonical',
            T.ROOT/'notes/css_glyph_persist_20261105/make_rainbow_canonical.py')
        R=importlib.util.module_from_spec(spec);spec.loader.exec_module(R)
        for row in reference['rows']:
            side,age,full=(row[k] for k in ('side','age','full'))
            m=Machine(True);s=self.symbols['CE_TimingState']+side*20
            m.put(T.BINDINGS['g_GameType'],1,'h');m.put(0x8005FC06,1,'B')
            m.put(0x8008A354,100);m.put(s+8,100)
            m.put(T.BINDINGS['g_BeatIndex'],8,'h')
            m.put(T.BINDINGS['g_SectionTurn'],3,'B')
            m.put(T.BINDINGS['g_FramesSinceBar'],30,'h')
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            m.put(s+4,179,'h');m.put(s+6,age,'B');m.put(s+7,3,'B')
            m.call(self.symbols['TimingGauge_Draw'],32+side*255,132,side,full)
            # 2026-11-05: the burst moved (fourth-box centre, 6x5 dots, emitted
            # after the base) and the base joined TimingGauge_Draw. Everything
            # else must stay byte-exact to the accepted source (626722e): compare
            # the canonical slot-3 payloads (see make_rainbow_canonical.py).
            self.assertEqual(R.canonical(m),canon[(side,age,full)],row)
            self.assertEqual(m.read(s,20).hex(),row['state'],row)

    def test_timing_primitives_draw_before_their_command_panel_in_back_slot(self):
        for side in (0,1):
            m=Machine(True);s=self.symbols['CE_TimingState']+side*20
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100);m.put(s+8,100)
            m.put(s+4,182,'h');m.put(s+7,3,'B');m.put(s+6,16,'B')
            m.write(0x801D0000,struct.pack('<3H',0x20,0x2000,0))
            m.call(0x800981D4,30+side*255,113,0x801D0000,side)
            codes=[];p=m.get(0x801EF00C,'I')&0xffffff
            while p:
                tag=m.get(p,'I');codes.append(m.get(p+7,'B'));p=tag&0xffffff
            timing=[i for i,c in enumerate(codes) if c in (0x38,0x60,0x62)]
            panel=[i for i,c in enumerate(codes) if c in (0x64,0x66)]
            self.assertTrue(timing and panel)
            self.assertLess(max(timing),min(panel))
            self.assertEqual(m.get(0x801EF000,'I'),0)
            self.assertEqual(m.get(0x801EF004,'I'),0)
            self.assertEqual(m.get(0x801EF008,'I'),0)

    def test_command_entry_arrows_do_not_create_or_move_timing_markers(self):
        # Retail ReadBar observes all command inputs via 4EDB4 but updates its
        # gauge timestamp only for 4EDAC final inputs. Verify the same split.
        for side in (0,1):
            for mode in (0,1,2):
                for mask in (0x1000,0x2000,0x4000,0x8000,0x20,0x40,0x10,0x80,0x8,0x2):
                    m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                    m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
                    m.put(0x8008A354,100);m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,1)
                    m.put(0x800606F8,0);m.put(0x8005FDBA+side*0x4A0,mask,'H')
                    m.put(0x8005FBBC+side,mode,'B')
                    m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
                    m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
                    m.put(s+8,100);m.put(s+4,179,'h');m.put(s+7,3,'B')
                    m.put(s,133,'h')
                    final_mask=m.get(0x8004EDAC+mode*2,'H')
                    m.call(self.symbols['CE_TimingRead'],side,1,95)
                    if final_mask&mask:
                        self.assertEqual(m.get(s+3,'B'),1)
                        self.assertEqual(m.get(s,'h'),182)
                        self.assertEqual(m.get(s+7,'B'),0)
                    else:
                        self.assertEqual(m.get(s+3,'B'),0)
                        self.assertEqual(m.get(s,'h'),133)
                        self.assertEqual(m.get(s+4,'h'),179)
                        self.assertEqual(m.get(s+7,'B'),3)

    def test_cpu_award_uses_native_error_and_result_without_changing_gameplay(self):
        for side in (0,1):
            for error,expected in ((-5,166),(-1,179),(0,182),(1,185),(5,197)):
                for perfect in (0,1):
                    m=Machine(True);s=self.symbols['CE_TimingState']+side*20
                    j=0x8005E2E8+side*36;c=0x8005FC18+side*50
                    m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
                    m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
                    m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
                    m.put(j+8,0,'h');m.put(j+12,error,'h')
                    m.put(c+42,1,'B');m.put(c+43,perfect,'B')
                    before=m.read(j,36)+m.read(c,50)
                    m.call(self.symbols['CE_TimingNext'])
                    self.assertEqual(m.get(s+4,'h'),expected)
                    self.assertEqual(m.get(s+7,'B'),2+perfect)
                    self.assertEqual(m.get(s+12,'h'),60+error)
                    self.assertEqual(m.read(j,36)+m.read(c,50),before)
        m.put(c+42,0,'B');m.put(s+7,0,'B')
        m.call(self.symbols['CE_TimingNext'])
        self.assertEqual(m.get(s+7,'B'),0)

    def test_cpu_route_calls_native_and_clears_only_its_human_flag(self):
        for side in (0,1):
            m=Machine(True);s=self.symbols['CE_TimingState']
            # Native stand-in mutates each argument, proving both pointer
            # arguments survive the wrapper and the native call still runs.
            m.write(T.BINDINGS['Cpu_AdvanceCommandInput'],struct.pack('<6I',
                0x24020077,0xA0820031,0x24020055,0xA0A20010,0x03E00008,0))
            m.put(s+15,1,'B');m.put(s+35,1,'B')
            j=0x8005E2E8+side*36;c=0x8005FC18+side*50
            m.call(self.symbols['CE_TimingCpu'],c,j)
            self.assertEqual(m.get(s+side*20+15,'B'),0)
            self.assertEqual(m.get(s+(side^1)*20+15,'B'),1)
            self.assertEqual(m.get(c+49,'B'),0x77)
            self.assertEqual(m.get(j+16,'B'),0x55)

    def test_demo_both_cpu_results_draw_with_shared_partial_full_and_off(self):
        for mode in (0,1,2):
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.put(0x8005E6A4,0,'h') # native demonstration game type
            m.put(self.symbols['CE_TimingMode'],mode,'B')
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100)
            m.put(0x8005F7C0,8,'h');m.put(0x8005FB4A,3,'b')
            m.put(0x8005FB54,30,'h')
            m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            for side,error,perfect in ((0,1,1),(1,5,0)):
                j=0x8005E2E8+side*36;c=0x8005FC18+side*50
                m.put(j+8,0,'h');m.put(j+12,error,'h')
                m.put(c+42,1,'B');m.put(c+43,perfect,'B')
            m.call(self.symbols['CE_TimingNext'])
            self.assertEqual(m.get(s+7,'B'),3 if mode else 0)
            self.assertEqual(m.get(s+27,'B'),2 if mode else 0)
            m.write(0x801D0000,struct.pack('<2H',0x20,0))
            for side in (0,1):
                m.call(0x800981D4,30+side*255,113,0x801D0000,side)
            packets=m.packets();p=0;quads=0;pink=0;yellow=0
            while p<len(packets):
                size=(struct.unpack_from('<I',packets,p)[0]>>24)*4
                command=packets[p+4:p+4+size]
                quads+=command[3]==0x38
                pink+=command[:4]==bytes.fromhex('ff80ff60')
                yellow+=command[:4]==bytes.fromhex('ffff0060')
                p+=size+4
            self.assertEqual(quads,6 if mode else 0)
            self.assertEqual(yellow,1 if mode else 0)
            self.assertEqual(pink,2 if mode==2 else 0)

    def test_two_players_have_independent_positions(self):
        m=Machine(True);s=self.symbols['CE_TimingState']
        m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
        m.put(0x8008A354,100);m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,1)
        m.put(0x800606F8,0);m.put(0x8005FDBA,0x20,'H')
        m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
        m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
        m.call(self.symbols['CE_TimingRead'],0,1,95)
        before=m.read(s,20)
        m.put(0x8008A354,102);m.put(0x8005FDBA+0x4A0,0x40,'H')
        m.call(self.symbols['CE_TimingRead'],1,1,95)
        self.assertEqual(m.read(s,20),before)
        self.assertEqual(m.get(s+20,'h'),188)

    def test_off_does_not_queue_awards(self):
        for mode,game_type,practice in [(0,1,2),(1,3,0)]:
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
            m.put(self.symbols['CE_TimingMode'],mode,'B')
            m.put(self.symbols['CE_PracticeTimingMode'],practice,'B')
            m.put(0x8005E6A4,game_type,'h');m.put(s+15,1,'B')
            m.put(0x8005E2F0,60,'h');m.put(0x8005FC42,1,'B');m.put(0x8005FC43,1,'B')
            m.call(self.symbols['CE_TimingNext'])
            self.assertEqual(m.get(s+7,'B'),0)
            self.assertEqual(m.get(s+14,'B'),0)

    def test_single_player_and_practice_share_native_awards(self):
        outputs=[]
        for game_type in (1,3):
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.write(self.symbols['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
            m.put(0x8005E6A4,game_type,'h');m.put(s+15,1,'B')
            m.put(0x8005E2F0,59,'h');m.put(0x8005FC42,1,'B');m.put(0x8005FC43,1,'B')
            m.put(0x8005FC06,1,'B');m.put(0x8008A354,100)
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            m.call(self.symbols['CE_TimingNext'])
            self.assertEqual(m.get(s+7,'B'),3)
            self.assertEqual(m.get(s+14,'B'),1)
            m.call(self.symbols['TimingGauge_Draw'],32,132,0,int(game_type==3))
            self.assertEqual(m.get(s+14,'B'),0)
            outputs.append(m.read(s+4,4))
        self.assertEqual(outputs[0],outputs[1])

    def test_native_attack_and_dodge_masks_get_immediate_feedback(self):
        for mask in (0x8,0x2):
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.write(T.BINDINGS['PadJudge_ReadBar'],bytes.fromhex('0800e00300000000'))
            m.put(0x8008A354,100);m.put(0x8005FC0E,40,'h');m.put(0x8006EE8C,1)
            m.put(0x800606F8,0);m.put(0x8005FDBA,mask,'H');m.put(0x8005FBBC,1,'B')
            m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
            m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
            m.call(self.symbols['CE_TimingRead'],0,1,95)
            self.assertEqual(m.get(s,'h'),182)
            self.assertEqual(m.get(s+3,'B'),1)


if __name__=='__main__': unittest.main()
