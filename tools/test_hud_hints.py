"""Verify new name-font art leaves every existing native resource intact."""
import os,struct,unittest
from pathlib import Path
import numpy as np
import hud_hints as H
from build_frida_model import kids
from bag2font import read_tim
class HudHintAssets(unittest.TestCase):
 def test_name_letters_and_native_sheet_are_preserved(self):
  original,_=H.ingredients();new,receipt=H.install(original)
  self.assertEqual(len(original),len(new))
  rows=kids(original);newrows=kids(new)
  for i,(a,b) in enumerate(zip(rows,newrows)):
   if i!=8:self.assertEqual(a,b)
  before,after=kids(rows[8]),kids(newrows[8])
  for i,(a,b) in enumerate(zip(before,after)):
   if i!=1:self.assertEqual(a,b)
  a=read_tim(before[1])[0];b=read_tim(after[1])[0]
  changed=np.zeros(a.shape,dtype=bool)
  for (u,v,w),pixels in zip(H.RECTS,H.bitmaps()):
   self.assertEqual(pixels.shape,(7,w))
   self.assertEqual(int(a[v:v+7,u:u+w].sum()),0)
   np.testing.assert_array_equal(b[v:v+7,u:u+w],pixels)
   changed[v:v+7,u:u+w]=True
  np.testing.assert_array_equal(a[~changed],b[~changed])
  cs=8+struct.unpack_from('<I',before[1],8)[0]+12
  self.assertEqual(before[1][:cs],after[1][:cs])
  self.assertEqual(original[:8+8*len(rows)],new[:8+8*len(rows)])
  self.assertEqual(receipt['palette_row'],12)
 def test_built_sheet_matches_reviewed_native_lettering(self):
  import ce_paths
  candidate=ce_paths.CANDIDATE
  built=candidate/'prelink/BUST2.BIN'
  if not built.exists():self.skipTest('candidate not built')
  expected,_=H.install(H.ingredients()[0])
  self.assertEqual(kids(kids(built.read_bytes())[8])[1],kids(kids(expected)[8])[1])
if __name__=='__main__':unittest.main()
