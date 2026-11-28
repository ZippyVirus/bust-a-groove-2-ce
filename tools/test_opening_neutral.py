"""Execute the shared compiled opening request; preserve native animation ownership."""
import importlib.util
import struct
import unittest
import bag1_stage_presentation as P

spec=importlib.util.spec_from_file_location('camera_cpu',P.ROOT/'notes/frida_port_research/test_camera_director.py')
cpu=importlib.util.module_from_spec(spec);spec.loader.exec_module(cpu)

class OpeningNeutral(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.code,cls.symbols,cls.fever=P.hamm_camera()

    def machine(self):
        c=cpu.CPU();c.blob(P.HAMM_CAMERA_C,self.code)
        for a,v,n in ((0x8005E7BC,3,4),(0x8005FBCC,0,2),(0x8005E6A4,2,2),
                      (0x8005F7C0,1,2),(0x8008A354,600,4),
                      (0x8005F7E0,600,2),(0x8005F7E6,660,2),(0x8005F7E8,680,2)):
            c.put(a,v,n)
        for side in (0,1):
            actor=0x80140000+side*0x2000
            c.put(0x80060E30+side*8,actor)
            c.put(actor+0x154C,71)
            c.put(0x8005E300+side*36,-1,2);c.put(0x8005FC18+side*50,-1,2)
            for off in (0x14B8,0x14BC,0x14C0,0x1524,0x1528,0x152C):
                c.put(actor+off,0x12340000+off+side)
        return c

    def run_helper(self,c):c.run(self.symbols['Bag1Stage_StartNeutral'])
    def pending(self,c):return [c.get(0x8005E300+s*36,2) for s in (0,1)]

    def test_candidate_native_neutral_and_standing_idle_mapping(self):
        exe=(P.ROOT/'BAG2_build/candidate/prelink/SLUS_011.59').read_bytes()
        byte=lambda a:exe[0x800+a-0x80010000]
        self.assertEqual(byte(0x80052B84),0,'logical Neutral maps to physical0')
        self.assertEqual(byte(0x80052B94+106),71,'logical idle106 maps to physical71')

    def test_both_sides_start_through_native_queue_without_anchor_writes(self):
        c=self.machine()
        anchors=lambda:[c.get(0x80140000+s*0x2000+o)for s in(0,1)
                         for o in(0x14B8,0x14BC,0x14C0,0x1524,0x1528,0x152C)]
        before=anchors();self.run_helper(c)
        self.assertEqual(self.pending(c),[0,0]);self.assertEqual(anchors(),before)
        for s in (0,1):self.assertEqual(c.get(0x8005E304+s*36),80)
        # Once native flush consumes it, an active Neutral is never restarted.
        for s in (0,1):
            c.put(0x80140000+s*0x2000+0x154C,0);c.put(0x8005E300+s*36,-1,2)
        self.run_helper(c);self.assertEqual(self.pending(c),[65535,65535])

    def test_preserves_pending_forced_nonidle_and_missing_actor(self):
        for address,value,width in ((0x8005E300,7,2),(0x8005FC18,4,2),
                                    (0x8014154C,72,4),(0x80060E30,0,4)):
            c=self.machine();c.put(address,value,width);self.run_helper(c)
            self.assertEqual(self.pending(c),[7 if address==0x8005E300 else 65535,0])

    def test_practice_only_queues_the_active_dancer(self):
        for active in (0,1):
            c=self.machine();c.put(0x8005E6A4,3,2);c.put(0x8005FBB8,active,1)
            self.run_helper(c);self.assertEqual(self.pending(c),[0 if s==active else 65535 for s in(0,1)])

    def test_excludes_preroll_native_intro_judgment_later_bars_and_fever(self):
        for a,v,n in ((0x8008A354,599,4),(0x8008A354,660,4),(0x8008A354,900,4),
                       (0x8005E7BC,2,4),(0x8005E7BC,7,4),(0x8005FBCC,32,2),
                       (0x8005E6A4,4,2),(0x8005F7C0,0,2)):
            c=self.machine();c.put(a,v,n);self.run_helper(c)
            self.assertEqual(self.pending(c),[65535,65535],(hex(a),v))

if __name__=='__main__':unittest.main()
