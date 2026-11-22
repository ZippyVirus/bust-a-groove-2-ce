"""Execute each native Kitty hold/release block against the bounded CE replacement."""
import json,struct,unittest
from pathlib import Path
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN
from unicorn.mips_const import *
import ce_ghidra as G
import kitty_claw_visibility as K

class ClawVisibility(unittest.TestCase):
 @classmethod
 def setUpClass(cls):
  cls.components={c['name']:c for c in json.loads(G.MANIFEST.read_text())['components']}
 def run_block(self,name,original,stage,camera,y,speed,release=False):
  base,branch,done,arg=K.VARIANTS[name];component=self.components[name]
  data=Path(component['baseline']).read_bytes();load=int(component['base'],16)
  u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x200000)
  u.mem_write(load&0x1fffff,data)
  if not original:
   for at,blob in K.patches(name).items():u.mem_write(at&0x1fffff,blob)
  claw=0x801D2974 if name.endswith('P1') else 0x801D7BC8
  u.reg_write(UC_MIPS_REG_A2,claw);u.reg_write(UC_MIPS_REG_S2,0x801D0000)
  u.mem_write(claw&0x1fffff,bytes(0x48))
  u.mem_write((claw+10)&0x1fffff,struct.pack('<h',y))
  u.mem_write((claw+0x1a)&0x1fffff,struct.pack('<h',speed))
  u.mem_write((claw+0x40)&0x1fffff,struct.pack('<h',6))
  u.mem_write((claw+0x44)&0x1fffff,b'\1')
  u.mem_write(0x1D0000+done,b'\7');u.mem_write(0x1D0000+arg,b'\0')
  u.mem_write(0x8A2C8,struct.pack('<I',0x80110000));u.mem_write(0x110000,bytes((stage,)))
  u.mem_write(0x13E18,struct.pack('<I',camera))
  if release:
   # Native incoming branch delay slot supplies a0 = the claw record.
   u.reg_write(UC_MIPS_REG_V1,0)
  u.emu_start(branch if release else base,base+K.SIZE,count=100)
  result=bytes(u.mem_read(claw&0x1fffff,0x48)),bytes(u.mem_read(0x1D0000+done,2))
  self.assertEqual(u.reg_read(UC_MIPS_REG_S4),0x80090000)
  self.assertEqual(u.reg_read(UC_MIPS_REG_S2),0x801D0000)
  return result
 def test_native_stages_and_below_ceiling_match_original_four_overlays(self):
  for name in K.VARIANTS:
   for stage in (0,5,11,12,15):
    for y,speed in ((-100,46),(0,46),(2800,46),(2999,46),(3000,46),(6900,46),(7000,46),(32760,100)):
     with self.subTest(name=name,stage=stage,y=y):
      self.assertEqual(self.run_block(name,False,stage,K.NATIVE_CAMERA_CALL,y,speed),
                       self.run_block(name,True,stage,K.NATIVE_CAMERA_CALL,y,speed))
 def test_ported_ceiling_parks_far_offscreen_without_extra_lift_time(self):
  for name in K.VARIANTS:
   for stage in (0,11,15):
    for y,speed in ((2800,46),(2999,46),(3000,46),(6900,46),(7000,46)):
     old=self.run_block(name,True,stage,0x0C077880,y,speed)
     new=self.run_block(name,False,stage,0x0C077880,y,speed)
     expected=bytearray(old[0]);next_y=y+speed*2
     if next_y>(7000 if stage==11 else 3000):struct.pack_into('<h',expected,10,K.PORTED_PARK_Y)
     self.assertEqual(new,(bytes(expected),old[1]),(name,stage,y))
 def test_release_timer_path_is_byte_identical_for_native_and_ported_stages(self):
  for name in K.VARIANTS:
   for stage in (0,11,15):
    for camera in (K.NATIVE_CAMERA_CALL,0x0C077880):
     self.assertEqual(self.run_block(name,False,stage,camera,7000,46,True),
                      self.run_block(name,True,stage,camera,7000,46,True))
 def test_bounded_block_and_entry_do_not_touch_other_native_instructions(self):
  for name in K.VARIANTS:
   blob,entry=K.code(name)
   self.assertEqual(len(blob),K.SIZE)
   self.assertEqual(entry,K.VARIANTS[name][0]+28*4)
 def test_built_four_overlays_change_only_the_reviewed_hold_and_release_entry(self):
  import ce_paths
  archive=(ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
  for name in K.VARIANTS:
   c=self.components[name];offset,size=G.span(archive,c['locator'])
   expected=bytearray(Path(c['baseline']).read_bytes());load=int(c['base'],16)
   for at,blob in K.patches(name).items():expected[at-load:at-load+len(blob)]=blob
   # The English ending subtitles also edit the P1 overlays' ending sprite data (reviewed plan, see
   # tools/ending_subtitles.py); every other byte must still match.
   plan=json.loads((Path(__file__).resolve().parent/'assets/ending_subtitles/studio_edits.json').read_text())
   for e in plan:
    if e['component']==name:
     at=int(e['address'],16)-load;new=bytes.fromhex(e['new']);expected[at:at+len(new)]=new
   import stage11_view as V  # the rider-view offset patches (stage11_view.py) are reviewed separately
   import mix_review as R  # and the reviewed Mix rebalance lists (tools/mix_review.py)
   body=archive[offset:offset+size]
   # her effect module (P4 group C, tools/combat/fx_modules.py): undone exactly, the bss zeros before it checked
   import sys,struct;sys.path.insert(0,str(Path(__file__).resolve().parent/'combat'));import fx_modules as FX
   d=FX.unmodule_inferred(b'DBI_'+struct.pack('<II',len(body),0)+body,load)
   if d[12:]!=body and not any(d[12+len(expected):]):body=d[12:12+len(expected)]
   self.assertEqual(V.unview(R.unlist(body,bytes(expected),7,load),bytes(expected)),bytes(expected),name)

if __name__=='__main__':unittest.main()
