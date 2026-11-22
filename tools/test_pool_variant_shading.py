"""Run the real compiled pool callback: selected identity owns shade and toggles."""
import struct
import unittest
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_A0,UC_MIPS_REG_A1,UC_MIPS_REG_RA,UC_MIPS_REG_SP
import select_variants as V
import port_registry as P

class PoolVariantShading(unittest.TestCase):
    @classmethod
    def setUpClass(cls):cls.blob,cls.report=V.build(write=False)

    def machine(self,side,object,variant,pool,marker=4):
        u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
        def put(a,value,n=4):u.mem_write(a&0x1fffff,(value&((1<<(n*8))-1)).to_bytes(n,'little'))
        u.mem_write(V.PACKAGE_ADDR&0x1fffff,self.blob)
        for at,part in V.EXT_PARTS:u.mem_write(at&0x1fffff,part)   # sections ext1..ext3 (pool_bit is in ext3 since 2026-11-22)
        header=struct.unpack_from('<8I',self.blob);state=header[5]
        put(state+2+side,object,1);put(state+4+side,variant,1)
        globals={k:int(v,16) for k,v in self.report['globals'].items()}
        put(globals['LINKED_ACTIVE_SIDE'],side,1)
        put(globals['LINKED_CE_MARKER'],marker,1)   # pool_frame runs the editor only for marker 4 (2026-11-19)
        entries=bytes(x for row in P.POOL_ENTRIES for x in row)
        u.mem_write(globals['LINKED_POOL_ENTRIES']&0x1fffff,entries+bytes([255])*(16-len(entries)))
        put(0x80096CBC,1);put(0x80096CCC,(1<<24)-1)
        put(0x80096EFC+side*32+26,object,1);put(0x80096EFC+side*32+30,1,1)
        put(0x801C0100,pool)
        # Existing callback ABI: load() returns mask, store(mask) updates it.
        for at,words in ((0x801C0000,[0x3C02801C,0x8C420100,0x03E00008,0]),
                         (0x801C0020,[0x3C08801C,0xAD040100,0x03E00008,0]),
                         (V.FUNCTIONS['Sfx_Play'] if hasattr(V,'FUNCTIONS') else 0x8002D230,[0x03E00008,0]),
                         (0x800A8C00,[0x03E00008,0])):   # VERSUS CPU (versus_cpu.c): returns
            u.mem_write(at&0x1fffff,struct.pack('<'+'I'*len(words),*words))
        def run(pressed=0):
            put(globals['LINKED_PAD']+2+side*8,pressed,2)
            u.reg_write(UC_MIPS_REG_SP,0x801FF000);u.reg_write(UC_MIPS_REG_RA,0x801FFF00)
            u.reg_write(UC_MIPS_REG_A0,0x801C0000);u.reg_write(UC_MIPS_REG_A1,0x801C0020)
            u.emu_start(header[7],0x801FFF00,count=100000)
        def get(a,n=4):return int.from_bytes(u.mem_read(a&0x1fffff,n),'little')
        return run,get

    def test_selected_native_and_first_groove_follow_independent_bits(self):
        for side in (0,1):
            for object in (0,1):
                port=1<<(24+next(i for i,row in enumerate(P.POOL_ENTRIES)if row[0]==object))
                for native_on in (False,True):
                    for port_on in (False,True):
                        pool=((1<<object)if native_on else 0)|(port if port_on else 0)
                        for variant,on in ((0,native_on),(2,port_on)):
                            run,get=self.machine(side,object,variant,pool);run()
                            self.assertEqual(get(0x80097000+12+object*28+24,1),128 if on else 48)
                            self.assertEqual(bool(get(0x80096CD0)&(1<<object)),on)
                            self.assertEqual(get(0x801C0100),pool,'switching view does not toggle pool')

    def test_toggle_updates_only_the_shown_identity_and_its_shade(self):
        for object in (0,1):
            port=1<<(24+next(i for i,row in enumerate(P.POOL_ENTRIES)if row[0]==object))
            for variant,bit in ((0,1<<object),(2,port)):
                run,get=self.machine(0,object,variant,(1<<object)|port)
                run(0x40)
                self.assertEqual(get(0x801C0100),((1<<object)|port)^bit)
                self.assertEqual(get(0x80097000+12+object*28+24,1),48)
                run(0x20)
                self.assertEqual(get(0x801C0100),(1<<object)|port)
                self.assertEqual(get(0x80097000+12+object*28+24,1),128)

    def test_other_selects_leave_the_pool_alone(self):
        # 0 = the ordinary select (1P and VERSUS without the SOUNDTRACK package): Circle/Cross change nothing
        for object in (0,1):
            run,get=self.machine(0,object,0,1<<object,marker=0)
            run(0x40);run(0x20)
            self.assertEqual(get(0x801C0100),1<<object)
            self.assertEqual(get(0x80097000+12+object*28+24,1),0)

if __name__=='__main__':unittest.main()
