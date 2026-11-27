"""Execute candidate score-camera routines across ties, leads and reversals."""
import ce_paths
import unittest,struct,importlib.util
from pathlib import Path
from bag2font import children
from bag1_camera_policy import capped_words,SCORE_LEAD_LIMIT,CAPPED_LIMIT,CAMERA_BASES
ROOT=Path(__file__).resolve().parents[1]
FRIDA_CAMERA=CAMERA_BASES['Frida - Stage']   # run_camera's addresses are Frida's, moved by delta
spec=importlib.util.spec_from_file_location('camera_cpu',ROOT/'notes/frida_port_research/test_camera_director.py')
cpu=importlib.util.module_from_spec(spec);spec.loader.exec_module(cpu)

class CameraPolicy(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.game=children((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        import pinky_stage,native_tables
        cam=int(pinky_stage.build()[2]['camera_base'],16)
        cls.rows=((41,0),(49,0xae0),(native_tables.PINKY_ROWS['stage'],cam-FRIDA_CAMERA))
    def run_camera(self,row,delta,lead,original=False):
        c=cpu.CPU();c.blob(0x80010000,self.exe)
        body=bytearray(children(self.game[row])[0][12:])
        for a,old,new in capped_words(None,FRIDA_CAMERA+delta):     # 2026-11-27: BAG1's words, never the cap
            self.assertEqual(body[a-0x801db1b8:a-0x801db1b8+4],old)
        c.blob(0x801db1b8,body)
        c.put(0x8008a2c8,0x800c0200);c.put(0x800c0200,0)
        c.put(0x8006ee8c,1)
        for side in (0,1):
            actor=0x80100000+side*0x5000;c.put(0x80060e30+side*8,actor)
            c.put(actor+0x1524,784 if side else -784);c.put(actor+0x1538,700)
        c.put(0x801de09c+delta,1)
        c.put(0x801de8fc+delta,max(0,-lead));c.put(0x801de900+delta,max(0,lead))
        for base,values in ((0x801de10c,(0,752,4000)),(0x801de08c,(0,752,0))):
            for i,v in enumerate(values):c.put(base+delta+i*4,v)
        for _ in range(100):c.run(0x801dbc04+delta)
        return tuple(cpu.signed(c.get(a+delta+i*4)) for a in (0x801de024,0x801de034) for i in range(3))
    def test_large_leads_follow_bag1s_own_range(self):
        """2026-11-27 (user: BAG1's camera system on every port): the director keeps BAG1's +-12288 clamp, so leads
        past the former +-6144 cap still move the camera (into the leader close-up) and leads past 12288 hold."""
        for row,delta in self.rows:
            for sign in (-1,1):
                top=self.run_camera(row,delta,sign*SCORE_LEAD_LIMIT)
                for lead in (SCORE_LEAD_LIMIT+1,60000,600000):
                    self.assertEqual(self.run_camera(row,delta,sign*lead),top)
                self.assertNotEqual(self.run_camera(row,delta,sign*CAPPED_LIMIT),top)
    def test_ties_and_small_leads_keep_original_motion(self):
        for row,delta in self.rows:
            for lead in (0,-3000,3000):
                self.assertEqual(self.run_camera(row,delta,lead),self.run_camera(row,delta,lead,True))   # deterministic

if __name__=='__main__':unittest.main()
