"""Execute the compiled variant frame and inspect its actual text quad calls."""
import struct
import unittest
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0,UC_MIPS_REG_SP,UC_MIPS_REG_RA,UC_MIPS_REG_V0
import select_variants as V

class StatsLabels(unittest.TestCase):
    @classmethod
    def setUpClass(cls):cls.blob,cls.report=V.build(write=False)

    def draw(self,variant,side=0,object=0,mode=1,other=0,cursor_state=1,pool=False):
        u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
        def put(a,v,n=4):u.mem_write(a&0x1fffff,(v&((1<<(n*8))-1)).to_bytes(n,'little'))
        def get(a,n=4):return int.from_bytes(u.mem_read(a&0x1fffff,n),'little')
        u.mem_write(V.PACKAGE_ADDR&0x1fffff,self.blob)
        _,frame,_,_,_,state=struct.unpack_from('<6I',self.blob)
        g={k:int(v,16)for k,v in self.report['globals'].items()}
        put(state,1,1);put(state+2+side,object,1);put(state+4+side,variant,1)
        put(g['LINKED_ACTIVE_SIDE'],side,1);put(g['LINKED_GAME_TYPE'],mode,2)
        if pool:put(g['LINKED_CE_MARKER'],4,1)
        put(0x80096CBC,1);put(0x80096EFC+side*32+26,object,1)
        put(0x80096EFC+side*32+30,cursor_state,1);put(0x80096EFC+(side^1)*32+30,other,1)
        put(0x80096970+16,144,2);put(0x80096970+18,112,2)
        put(g['LINKED_FONT_TABLES']+4,0x80100000);put(0x80100002,10,1)
        for c in range(32,127):
            u.mem_write(0x100004+(c-32)*3,bytes((1+(c-32)*2,32,10)))
        calls=[]
        for address in V.ROUTINES.values():u.mem_write(address&0x1fffff,struct.pack('<2I',0x03E00008,0))
        def hook(uc,address,size,data):
            if address==V.ROUTINES['VSync']:uc.reg_write(UC_MIPS_REG_V0,100)
            if address==V.ROUTINES['PolyFT4_DrawRect']:
                sp=uc.reg_read(UC_MIPS_REG_SP)
                a=[uc.reg_read(UC_MIPS_REG_A0+i)for i in range(4)]+[get(sp+16+i*4)for i in range(11)]
                char='/'if a[7]==136 and a[8]==160 else ':'if a[7]==128 and a[8]==160 else chr((a[7]-1)//2+32)
                calls.append(dict(char=char,x=a[3],y=a[4],right=a[5],bottom=a[6],clut=a[9]))
        u.hook_add(UC_HOOK_CODE,hook)
        u.reg_write(UC_MIPS_REG_SP,0x801FF000);u.reg_write(UC_MIPS_REG_RA,0x801FFF00)
        u.emu_start(frame,0x801FFF00,count=300000)
        return calls

    def test_persistent_four_variant_counter_and_even_variant_alt(self):
        for side in (0,1):
            for variant in range(4):
                calls=self.draw(variant,side);counter=[c for c in calls if c['y']==191]
                self.assertEqual(''.join(c['char']for c in counter),f'{variant+1:02}/04')
                # 2026-11-05: 4 px further left, full stats size, caption blue.
                self.assertEqual(counter[-1]['right'],299+44*side)
                self.assertTrue(all(c['clut']==5*64 for c in counter))
                self.assertTrue(all(c['bottom']-c['y']==10 for c in counter))
                self.assertEqual(counter[-1]["right"]-counter[0]["x"],4*10+8)
                alt=[c for c in calls if c['y']==63]
                self.assertEqual(''.join(c['char']for c in alt),'ALT'if variant&1 else '')
                self.assertTrue(all(c['clut']==5*64 and c['bottom']-c['y']==10 for c in alt))
                if alt:self.assertEqual(alt[-1]['right'],counter[-1]['right'])
                hint=[c for c in calls if c['y']==219]
                self.assertEqual(''.join(c['char']for c in hint),'CHANGEVARIANT:L1/R1')
                self.assertEqual(hint[-1]['right'],480)
                self.assertTrue(all(c['clut']==5*64 and c['bottom']-c['y']==7 for c in hint))

    def test_two_variant_family_uses_its_real_total(self):
        self.assertEqual(''.join(c['char']for c in self.draw(1,object=4)if c['y']==191),'02/02')

    def test_labels_remain_while_choosing_command_mode(self):
        calls=self.draw(1,cursor_state=2)
        self.assertEqual(''.join(c['char']for c in calls if c['y']==63),'ALT')
        self.assertEqual(''.join(c['char']for c in calls if c['y']==191),'02/04')

    def test_pool_counts_identities_and_does_not_call_first_groove_an_alt(self):
        calls=self.draw(2,pool=True)
        self.assertEqual(''.join(c['char']for c in calls if c['y']==191),'02/02')
        self.assertFalse(any(c['y']==63 for c in calls))

    def test_no_stats_labels_without_a_stats_card(self):
        for mode,other in ((2,0),(1,1)):
            self.assertTrue(all(c['y']==219 for c in self.draw(1,mode=mode,other=other)))

if __name__=='__main__':unittest.main()
