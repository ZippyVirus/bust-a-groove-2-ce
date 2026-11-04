"""Execute the bounded CE volume body; compare exact native integer arithmetic."""
import struct,unittest
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
from unicorn.mips_const import *
from controller_remapping import compile_unit
class XaVolume(unittest.TestCase):
 @classmethod
 def setUpClass(cls):
  cls.code,_=compile_unit('decomp/game_flow/c_build/xa_volume.c',0x80035BE0,{})
 def machine(self,native=False):
  u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
  code=self.code
  if native:
   from pathlib import Path
   original=(Path(__file__).resolve().parents[1]/'extracted/USA/SLUS_011.59').read_bytes()
   code=original[0x800+0x25BE0:0x800+0x25BE0+104]
  u.mem_write(0x35BE0,code);u.mem_write(0x359A0,bytes.fromhex('0800e00300000000'))
  u.reg_write(UC_MIPS_REG_SP,0x801FE000);u.reg_write(UC_MIPS_REG_RA,0x801FF000)
  for i in range(32):u.mem_write(0x48E70+i,bytes((17+i,)))
  return u
 def run_body(self,u,request):
  u.reg_write(UC_MIPS_REG_A0,request&0xFFFFFFFF)
  u.emu_start(0x80035BE0,0x801FF000,count=100)
  return u.reg_read(UC_MIPS_REG_A0),u.mem_read(0x8A35C,1)[0]
 def test_reference_cpu_unsigned_division_matches_unicorn(self):
  import importlib.util
  from pathlib import Path
  spec=importlib.util.spec_from_file_location('xa_delay_cpu',Path(__file__).resolve().parents[1]/'notes/frida_port_research/test_camera_director.py')
  ref=importlib.util.module_from_spec(spec);spec.loader.exec_module(ref)
  for numerator,denominator in ((0,127),(65025,127),(0xFFFFFFFF,65536),(0x80000000,127),(0xFFFFFFFF,0xFFFFFFFE)):
   words=[0x3C080000|(numerator>>16),0x35080000|(numerator&65535),
      0x3C090000|(denominator>>16),0x35290000|(denominator&65535),
      0x0109001B,0x00001012,0x00001810,0x3C0A8010,0xAD420000,0xAD430004,0x03E00008,0]
   code=struct.pack('<12I',*words);c=ref.CPU();c.blob(0x80010000,code);c.run(0x80010000)
   u=self.machine();u.mem_write(0x10000,code);u.emu_start(0x80010000,0x801FF000,count=100)
   self.assertEqual(c.get(0x80100000),u.reg_read(UC_MIPS_REG_V0))
   self.assertEqual(c.get(0x80100004),u.reg_read(UC_MIPS_REG_V1))
 def test_relink_exclusion_is_the_exact_added_track_byte_read(self):
  import native_tables as N
  self.assertIn(('Main Executable',0x80035BF0),N.EXCLUDE)
  self.assertNotIn(('Main Executable',0x80035BF4),N.EXCLUDE)
  self.assertEqual(struct.unpack_from('<I',self.code,0x10)[0],0x90482684)
 def test_full_byte_arithmetic_and_native_byte_wrap(self):
  self.assertEqual(len(self.code),104)
  u=self.machine();original=self.machine(native=True)
  for master in range(256):
   u.mem_write(0x8A332,bytes((master,)));original.mem_write(0x8A332,bytes((master,)))
   for table in range(256):
    u.mem_write(0x48E75,bytes((table,)));original.mem_write(0x56BCD,bytes((table,)))
    want=(master*table//127)&255
    self.assertEqual(self.run_body(u,5),(want,want),(master,table))
    self.assertEqual(self.run_body(original,5),(want,want),('retail',master,table))
 def test_actual_stage_routing_and_nonstage_requests(self):
  for request,added,draw,track in ((0,0,0,0),(16,0,0,16),
    (0,0,0x801DB214,29),(16,0,0x801DB214,29),(0,26,0x801DB214,26),
    (16,27,0,27),(5,26,0x801DB214,5),(28,26,0x801DB214,28),(0x100,0,0x801DB214,29)):
   u=self.machine();u.mem_write(0x8A332,b'\x7f');u.mem_write(0x52684,bytes((added,)))
   u.mem_write(0x52F44,struct.pack('<I',draw))
   self.assertEqual(self.run_body(u,request),(17+track,17+track),(request,added,draw))
if __name__=='__main__':unittest.main()
