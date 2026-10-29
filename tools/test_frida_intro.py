import struct,sys,unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import build_frida_stage as stage

class StageAnnouncerTests(unittest.TestCase):
    def test_native_announcer_payloads_and_frida_effects_are_preserved(self):
        def split(blob):
            n=struct.unpack_from('<I',blob,4)[0];k=n//3
            offsets=struct.unpack_from(f'<{n}I',blob,8)
            result=[]
            for i in range(k):
                h,b,t=offsets[i],offsets[k+i],offsets[2*k+i]
                he=offsets[i+1] if i+1<k else offsets[k]
                be=offsets[k+i+1] if i+1<k else offsets[2*k]
                te=t+4+8*struct.unpack_from('<I',blob,t)[0]
                result.append((blob[h:he],blob[b:be],blob[t:te]))
            return result
        frida=stage.kids(stage.FRIE.read_bytes())[1]
        native=stage.kids(stage.entry(stage.BIN.read_bytes(),stage.HEAT_ST))[1]
        actual=split(stage.stage_sound_bank(frida,native))
        self.assertEqual(len(actual),5)
        self.assertEqual(actual[0],split(stage.sedt_renumber(frida,stage.SFX_MAP))[0])
        self.assertEqual(actual[1:],split(native)[1:])

if __name__=='__main__': unittest.main()
