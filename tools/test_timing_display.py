"""Execute retail and rebuilt HUD MIPS in Unicorn and compare actual GPU packets.

Requires `pip install unicorn`. This is deterministic CPU/render verification,
not a substitute for cold-boot gameplay, audio synchronization, or real PS1 tests.
"""
import json
from pathlib import Path
import random
import struct
import unittest
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_RA
import timing_display as T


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
    def packets(self):
        end=self.get(0x80052E10,'I')
        return self.read(0x801E0000,end-0x801E0000)


class TimingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.blobs,cls.symbols=T.compile_code()

    def pair(self): return Machine(),Machine(True)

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

    def test_practice_full_row_packets_match_retail(self):
        for side in (0,1):
            for phase,input_time,flash in [(0,-1,0),(55,55,0),(60,60,1),(66,-1,0),(79,66,0)]:
                old,new=self.pair()
                for m in (old,new):
                    m.put(0x8005E6A4,3,'h');m.put(0x8005F7C0,8,'h');m.put(0x8005FB4A,3,'b')
                    m.put(0x8005FC06,1,'B');m.put(0x8005FB54,phase,'h')
                    m.put(0x8005E2F0+side*36,input_time,'h');m.put(0x8005E2F2+side*36,182,'h')
                    m.put(0x8005E2F6+side*36,flash,'B')
                    m.write(0x801CC4E8,bytes((0,166,179,182,185,197,242)))
                    m.write(0x801CC4F0,bytes((0,55,59,60,61,65,80)))
                    m.write(0x801D0000,struct.pack('<4H',0x20,0x2000,0x4000,0))
                    m.call(0x800981D4,30+side*255,113,0x801D0000,side)
                self.assertEqual(old.packets(),new.packets(),(side,phase,input_time,flash))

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
        m.write(T.BINDINGS['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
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
            m.call(self.symbols['partial'],32,132,0)
        self.assertEqual(m.get(s+2,'B'),0)
        self.assertEqual(m.get(s+6,'B'),15)
        # A long OFF interval also expires the old effect on the next draw.
        m.put(s+6,0,'B');m.put(0x8008A354,250)
        m.call(self.symbols['partial'],32,132,0)
        self.assertEqual(m.get(s+6,'B'),15)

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

    def test_full_and_off_do_not_queue_unseen_awards(self):
        for mode,game_type,practice in [(0,1,2),(2,1,2),(1,3,2)]:
            m=Machine(True);s=self.symbols['CE_TimingState']
            m.write(T.BINDINGS['Command_SelectNext'],bytes.fromhex('0800e00300000000'))
            m.put(self.symbols['CE_TimingMode'],mode,'B')
            m.put(self.symbols['CE_PracticeTimingMode'],practice,'B')
            m.put(0x8005E6A4,game_type,'h');m.put(s+15,1,'B')
            m.put(0x8005E2F0,60,'h');m.put(0x8005FC42,1,'B');m.put(0x8005FC43,1,'B')
            m.call(self.symbols['CE_TimingNext'])
            self.assertEqual(m.get(s+7,'B'),0)
            self.assertEqual(m.get(s+14,'B'),0)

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
