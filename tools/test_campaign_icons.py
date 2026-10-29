"""Execute campaign icon bridge/upload C from the linked candidate."""
import sys,struct,unittest,json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'BAG2_build/generated/controller_remapping/test_deps'))
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
import unicorn.mips_const as r
import campaign_icons as c
class CampaignIcons(unittest.TestCase):
 def setUp(self):
  self.u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);self.u.mem_map(0,0x200000)
  exe=(ROOT/'BAG2_build/candidate/files/SLUS_011.59').read_bytes()
  self.u.mem_write(0x10000,exe[0x800:]);self.symbols=c.compiled()[3]
 def write(self,a,b):self.u.mem_write(a&0x1fffffff,b)
 def execute(self,a):
  self.u.reg_write(r.UC_MIPS_REG_SP,0x801ff000);self.u.reg_write(r.UC_MIPS_REG_RA,0x80010000)
  self.u.emu_start(a,0x80010000,count=10000)
  self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_PC),0x80010000)
 def test_bridge_maps_all_visible_and_hidden_route_values(self):
  for visible in (0,1):
   for rival in list(range(32))+[0xffffffff]:
    self.u.reg_write(r.UC_MIPS_REG_S3,rival);self.u.reg_write(r.UC_MIPS_REG_V1,visible)
    self.u.reg_write(r.UC_MIPS_REG_V0,0x80060000)
    self.execute(c.BRIDGE)
    expected=12 if not visible else (13 if rival==19 else 19 if rival==20 else rival if rival<12 else 12)
    self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_S3),expected)
    self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_V0),0x80060000)
 def test_upload_preserves_native_child_index_and_virtual_origin(self):
  self.write(0x800302cc,struct.pack('<3I',0x24020001,0x03e00008,0))
  self.write(0x8005624b,bytes([176]))
  self.execute(self.symbols['CE_CampaignMapUpload'])
  self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_V0),1)
  self.assertEqual(bytes(self.u.mem_read(0x5624b,1)),bytes([200]))
 def test_bridge_preserves_the_callers_base_register_and_stack(self):
  for base in (0x80050000,0x80060000,0x80070000):
   self.u.reg_write(r.UC_MIPS_REG_S3,20);self.u.reg_write(r.UC_MIPS_REG_V1,1)
   self.u.reg_write(r.UC_MIPS_REG_V0,base)
   self.execute(c.BRIDGE)
   self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_V0),base)
   self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_SP),0x801ff000)
 def test_all_map_records_remain_inside_the_uploaded_texture(self):
  table=bytes(self.u.mem_read(c.TABLE&0x1fffffff,80))
  for index in range(20):
   x,y,w,h=table[index*4:index*4+4];physical_y=(200+y)&255
   self.assertLessEqual(x+w,256)
   self.assertGreaterEqual(physical_y,176)
   self.assertLessEqual(physical_y+h,256)
  self.assertEqual(table[19*4:],bytes([0,232,35,21]))
if __name__=='__main__':unittest.main()
