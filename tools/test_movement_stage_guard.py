"""Exercise the resident guard's routing with original ending and ported-stage fixtures."""
import struct,unittest
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
from unicorn.mips_const import *
import bag1_movement as M

class MovementStageGuard(unittest.TestCase):
 def route(self,ident,costume,camera,spawn,origin):
  u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
  code=M.patches()[M.CLAMP_GUARD];u.mem_write(M.CLAMP_GUARD&0x1fffff,code)
  u.mem_write(M.CLAMP_HOOK&0x1fffff,M.patches()[M.CLAMP_HOOK])
  u.mem_write(0x100004,bytes((ident,0,costume)))
  u.mem_write(0x101524,struct.pack('<i',spawn));u.mem_write(0x110000,struct.pack('<i',origin))
  u.mem_write(0x13E18,struct.pack('<I',camera))
  u.reg_write(UC_MIPS_REG_A0,0x80110000);u.reg_write(UC_MIPS_REG_A1,0x80100810)
  u.reg_write(UC_MIPS_REG_SP,0x801FE000);u.reg_write(UC_MIPS_REG_RA,0x80012340)
  target=[]
  def stop(uc,at,size,data):
   if at in (0x8002A860,M.SOFT_CLAMP):target.append(at);uc.emu_stop()
  u.hook_add(UC_HOOK_CODE,stop);u.emu_start(M.CLAMP_HOOK,0,count=100)
  self.assertEqual(u.reg_read(UC_MIPS_REG_A0),0x80110000)
  self.assertEqual(u.reg_read(UC_MIPS_REG_A1),0x80100810)
  self.assertEqual(u.reg_read(UC_MIPS_REG_SP),0x801FE000-(56 if target==[0x8002A860] else 0))
  return target
 def test_native_ending_keeps_its_scripted_origin_when_spawn_differs(self):
  for spawn,origin in ((-672,0),(-520,520),(520,0)):
   self.assertEqual(self.route(7,0,0x0C005E94,spawn,origin),[0x8002A860])
 def test_any_dancer_on_a_ported_stage_retains_soft_limit(self):
  for ident,costume in ((0,0),(7,0),(18,1),(19,0),(21,0),(0,2),(26,0)):
   self.assertEqual(self.route(ident,costume,0x0C077880,784,520),[M.SOFT_CLAMP])
 def test_imported_dancers_on_native_stages_retain_soft_limit(self):
  for ident,costume in ((19,0),(21,1),(0,2),(26,0)):
   self.assertEqual(self.route(ident,costume,0x0C005E94,784,520),[M.SOFT_CLAMP])

if __name__=='__main__':unittest.main()
