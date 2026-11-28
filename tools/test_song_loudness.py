"""Verify reviewed Japanese-song mastering, sample timing and actual build bytes."""
import hashlib,unittest
from pathlib import Path
import numpy as np
import ce_paths
import song_loudness as S
class SongLoudness(unittest.TestCase):
 @classmethod
 def setUpClass(cls):
  cls.data,cls.recipe=S.verify();cls.native=S.original_sectors()
 def test_only_sound_groups_change_in_the_same_native_sectors(self):
  new=S.apply(self.native)
  self.assertEqual(len(new),2185)
  for old,authored in zip(self.native,new):
   self.assertEqual(len(old),len(authored));self.assertEqual(old[:8],authored[:8])
   self.assertEqual(old[2312:],authored[2312:])
 def test_decoded_level_and_stereo_timing(self):
  original=S.decode_payload(b''.join(s[8:2312] for s in self.native))
  authored=S.decode_payload(self.data)
  self.assertEqual(original.shape,authored.shape);self.assertEqual(len(authored),4404960)
  before,after=S.metrics(original),S.metrics(authored)
  self.assertGreater(after['rms_dbfs']-before['rms_dbfs'],3.)
  self.assertLess(after['rms_dbfs']-before['rms_dbfs'],3.8)
  self.assertLess(after['postmix_clipped_fraction'],1e-5)
  self.assertLess(after['postmix_clipped_fraction'],before['postmix_clipped_fraction'])
  # An independent decode must preserve sample alignment, not add an encoder
  # frame or swap stereo channels. Use a short, nonsilent music window.
  for ch in (0,1):
   left=original[756000:760096,ch].astype(float)
   shifts=range(-16,17)
   scores=[np.dot(left,authored[756000+i:760096+i,ch].astype(float)) for i in shifts]
   self.assertEqual(list(shifts)[int(np.argmax(scores))],0)
 def test_built_track_uses_reviewed_groups_and_preserves_native_metadata(self):
  import xml.etree.ElementTree as ET
  # The wrapper's generated XA replacement is exactly what its XML mounts.
  # Since 2026-11-27 the XA regroup (tools/xa_regroup.py) moves the song (input slot BUST2_04 channel 3 = 27) to the
  # slot its plan records, under that file's number; only the subheader file/channel bytes may change.
  import json,xa_regroup as R
  slot=json.loads(R.PLAN.read_text())['R']['27'];name=R.FILES[slot>>3];ch=slot&7;fnum=R.file_number(slot>>3)
  xml=ET.parse(ce_paths.CANDIDATE/'BAG2CE_USA.xml')
  path=Path(next(x.get('source') for x in xml.iter('file') if x.get('name')==name))
  if not path.exists():self.skipTest('build not generated')
  raw=path.read_bytes();sectors=[raw[i:i+2336] for i in range(0,len(raw),2336) if raw[i+1]==ch and raw[i+2]&4]
  self.assertEqual(len(sectors),2185)
  self.assertEqual(S.sha(b''.join(s[8:2312] for s in sectors)),self.recipe['authored_payload_sha256'])
  for old,new in zip(self.native,sectors):
   self.assertEqual((new[0],new[1],new[4],new[5]),(fnum,ch,fnum,ch))
   self.assertEqual(old[2:4]+old[6:8],new[2:4]+new[6:8]);self.assertEqual(old[2312:2332],new[2312:2332])
if __name__=='__main__':unittest.main()
