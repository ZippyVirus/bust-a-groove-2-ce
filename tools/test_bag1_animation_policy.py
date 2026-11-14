"""Check actual candidate result animations and all four attack overlays."""
import ce_paths
import unittest
from pathlib import Path
import build_frida_model as f
import hamm_assets as h
from bag1_animation_policy import RESULT_CLIPS

class Bag1AnimationPolicy(unittest.TestCase):
    def test_imported_post_draw_hooks_cannot_fall_into_heat_effects(self):
        from hamm_studio import Plan
        from ce_ghidra import span
        p=Plan()
        for c in p.m['components']:
            name=c['name']
            if (name.startswith('Frida - ') and name!='Frida - Stage') or name in (
                    'Hamm - P1','Hamm - P2','Hamm - Alt - P1','Hamm - Alt - P2'):
                data=(ce_paths.CANDIDATE/'prelink'/c['file']).read_bytes()
                offset,size=span(data,c['locator']);actual=data[offset:offset+size]
                import struct
                self.assertEqual(struct.unpack_from('<I',actual,0x3b88)[0]>>26,2,name)
                self.assertEqual(actual[0x3b90:0x3c80],bytes(0xf0),name)

    def test_every_result_slot_uses_the_characters_own_bag1_clip(self):
        game=f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        for row,source,events in ((37,'PLAYER2/P_FRIEA2.DFS',f.fix_events),
                                  (48,'PLAYER2/P_HAM_A2.DFS',h.events),
                                  (138,'PLAYER2/P_HAM_A2.DFS',h.events)):
            own,_=f.anim.clip_list(f.kids((f.BAG1/source).read_bytes())[1])
            actual,_=f.anim.clip_list(f.kids(game[row])[1])
            for slot,original in RESULT_CLIPS.items():
                self.assertEqual(actual[slot],events(own[original]),(row,slot,original))

    def test_hamm_never_imports_a_heat_reaction(self):
        game=f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        actual,_=f.anim.clip_list(f.kids(game[48])[1])
        donor,_=f.anim.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[f.DONOR_MODEL])[1])
        own,_=f.anim.clip_list(h.source('PLAYER2/P_HAM_A2.DFS')[1])
        import numpy as np
        root=lambda c:np.array(f.anim.decode_clip(c)['tracks'][-1])[:,1].mean()
        scale=root(own[0])/root(donor[0])
        ground=f.ground_rigs(h.source('PLAYER2/P_HAM_A2.DFS')[0],own[0],'HAM_',f.DONOR_MODEL)
        for i in f.DONOR_FILL:
            if i not in RESULT_CLIPS:self.assertEqual(actual[i],f.donor_clip(donor[i],scale,ground),i)

    def test_all_four_hamm_overlays_have_reviewed_attack_code(self):
        import hamm_burger as b
        from hamm_studio import Plan
        p=Plan()
        for name,base in b.PROGRAMS.items():
            component=next(c for c in p.m['components'] if c['name']==name)
            original=Path(component['baseline']).read_bytes()[b.INIT:b.INIT+8]
            writes,_=b.build(base,original)
            # Verify both the Studio export and actual candidate DBI. Row and
            # child locations come from its established workspace mapping.
            from ce_ghidra import span
            data=(ce_paths.CANDIDATE/'prelink'/component['file']).read_bytes()
            offset,size=span(data,component['locator'])
            actual=data[offset:offset+size]
            for address,want in writes.items():
                self.assertEqual(p.get(name,address,len(want)),want,(name,hex(address)))
                self.assertEqual(actual[address-base:address-base+len(want)],want,(name,hex(address)))

if __name__=='__main__':unittest.main()
