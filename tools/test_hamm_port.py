"""Integration checks against local retail inputs and the rebuilt candidate."""
import ce_paths
import struct
import unittest
from pathlib import Path
import hamm_assets as h
from bag2font import children
from bag1_portraits import select_portrait

def compiled_body(name):
    """(address, size) of a select routine that runs compiled C (the guarded C import receipt), else None."""
    import json
    receipt = ce_paths.ROOT/'BAG2_build/generated/c_source/applied.json'
    if not receipt.exists():
        return None
    symbol = json.loads(receipt.read_text()).get('functions', {}).get('symbols', {}).get(name)
    return (symbol['address'], symbol['size']) if symbol else None


def body_words(data, base, body):
    at, size = body
    return list(struct.unpack_from('<%dI' % (size // 4), data, at - base))


class HammPortTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path=ce_paths.CANDIDATE/'prelink/BUST2.BIN'
        if not path.exists():raise unittest.SkipTest('Local candidate unavailable')
        cls.retail=children(h.f.BAG2_BIN.read_bytes())
        cls.candidate=children(path.read_bytes())

    def test_reused_archive_rows_were_exact_aliases(self):
        for i in range(46,51):self.assertEqual(self.retail[i],self.retail[33])
        for a,b in h.ALIASES.items():self.assertEqual(self.retail[a],self.retail[b])

    def exe(self):
        return (ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]

    def code(self,data,base,start,count):
        import capstone
        md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
        o=start-base
        return [(i.mnemonic+' '+i.op_str).strip() for i in md.disasm(data[o:o+4*count],start)]

    def jal_target(self,data,base,at):
        w=struct.unpack_from('<I',data,at-base)[0]
        self.assertEqual(w>>26,3,hex(at))
        return 0x80000000|(w&0x3FFFFFF)<<2

    def test_imported_heat_costumes_get_hidden_character_ending(self):
        # notes/hamm_port/ending_secret_fix.py: id 0 with costume >= 2 -> id 12.
        exe=self.exe();base=0x80010000;play=self.candidate[3][12:];pbase=0x8008F6C0
        t0=self.jal_target(play,pbase,0x80092554)
        helper=self.code(exe,base,t0,11)
        self.assertIn('sltiu $t9, $t9, 0x40',helper);self.assertIn('addiu $t0, $zero, 0xc',helper)
        ident=self.jal_target(exe,base,0x8002EC78)       # per-frame effects table index
        self.assertIn('addiu $v0, $zero, 0xc',self.code(exe,base,ident,10))
        self.assertIn('jal 0x%x'%ident,self.code(play,pbase,0x800926A4,9))   # subtitle bank
        # host rows [costume][id] have two costume rows: costume low bit only
        self.assertEqual(self.code(exe,base,0x80034080,1),['andi $a0, $a0, 0x20'])
        self.assertEqual(self.code(exe,base,0x80034398,1),['andi $a0, $a0, 0x20'])
        frida=self.jal_target(exe,base,0x800342B0)
        self.assertIn('addiu $a0, $zero, 0x25',self.code(exe,base,frida,15))  # Frida model row 37

    def test_ending_viewer_skips_command_mode_prompt(self):
        sel=self.candidate[5][12:]
        body=compiled_body('CharacterCursor_Input')
        if body:
            # Compiled C (select_cursor.c select_confirm_state, 2026-11-04) reads the debug launch
            # marker 8002ED48 itself (lui 0x8002; ori 0xED48; lbu 0, or lui 0x8003; lbu -0x12b8) and
            # compares it with 1 and g_GameType with 4; the CE fragment 800240FC is no longer called.
            words=body_words(sel,0x8008F6C0,body)
            def upper(i,reg):                 # the nearest preceding lui into reg
                for w in reversed(words[:i]):
                    if w>>26==15 and (w>>16)&31==reg:return w&0xFFFF
            reads=False
            for i,w in enumerate(words):
                if w>>26==13 and w&0xFFFF==0xED48 and upper(i,(w>>21)&31)==0x8002:       # ori: 8002ED48 built
                    reg=(w>>16)&31
                    reads|=any(x>>26==0x24 and (x>>21)&31==reg and x&0xFFFF==0 for x in words[i+1:i+4])
                if w>>26==0x24 and w&0xFFFF==0xED48 and upper(i,(w>>21)&31)==0x8003:       # lbu -0x12b8
                    reads=True
            self.assertTrue(reads,'compiled confirm rule must read the marker 8002ED48')
            self.assertTrue(any(w>>26==9 and (w>>21)&31==0 and w&0xFFFF in (1,4) for w in words))
            return
        helper=self.jal_target(sel,0x8008F6C0,0x80091D68)
        self.assertIn('lbu $t0, -0x12b8($t0)',self.code(self.exe(),0x80010000,helper,10))

    def test_dance_view_uses_imported_stage_and_song(self):
        exe=self.exe();base=0x80010000
        wrap=self.jal_target(exe,base,0x800341C0)
        self.assertIn('jal 0x800403e0',self.code(exe,base,wrap,22))
        self.assertEqual(self.code(exe,base,0x80035768,1),['j 0x80038e80'])
        self.assertEqual(self.code(exe,base,0x80038E80,1),['andi $t5, $a0, 0xffef'])   # tracks 0 and 16
        sel=self.candidate[5][12:]
        unlocks=self.code(sel,0x8008F6C0,0x800926B4,90)
        # 2026-11-21: the routine outgrew its slot (the RANDOM cell); the C build leaves `j body` at its entry
        if unlocks[0].startswith('j 0x'):
            unlocks=self.code(sel,0x8008F6C0,int(unlocks[0].split()[1],16),90)
        # Select: Frida/Hamm, Pinky (object 20, native id 21), Gas-O (object 21, native id 22,
        # 2026-10-29) and the explicitly enabled Burger Dog alias (object 22). Dance View:
        # 18/19/22 only (the native-id ports are not wired for it yet).
        # Object 23 is not in the constant masks: since 2026-11-21 it is the RANDOM cell, unlocked
        # by its own game-type test (tools/test_select_random.py). No blanket final-row unlock.
        self.assertEqual(sum(i.startswith('lui') and i.endswith(', 0x7c') for i in unlocks),1,'select mask bits 18..22')
        self.assertEqual(sum(i.startswith('lui') and i.endswith(', 0x4c') for i in unlocks),1,'Dance View mask bits 18/19/22')
        self.assertFalse(any(i.startswith('lui') and i.endswith((', 0xfc', ', 0xdc')) for i in unlocks),
                         'object 23 must not be in the constant masks')

    def test_reused_model_rows_have_no_executable_users(self):
        exe=self.exe()
        for table,count in ((0x80056850,72),(0x8003B8BC,144)):
            rows=struct.unpack_from(f'<{count}H',exe,table-0x80010000)
            for row in (130,132,134,136,138):self.assertNotIn(row,rows)

    def test_model_packages_carry_burger_prop_and_costume_5_model(self):
        base,alt=children(self.candidate[48]),children(self.candidate[138])
        self.assertEqual(len(base),3)
        self.assertEqual(base[1:],alt[1:])                 # clips and burger shared
        self.assertNotEqual(base[0],alt[0])
        self.assertEqual(base[2],h.f.conv.convert(h.source('PLAYER2/P_HAM_A2.DFS')[2]))

    def test_costume_5_textures_differ_only_in_first_model_tim(self):
        for four,five in ((46,134),(47,136)):
            a,b=children(self.candidate[four]),children(self.candidate[five])
            self.assertEqual(len(a),len(b))
            self.assertEqual([i for i in range(len(a)) if a[i]!=b[i]],[2 if four==46 else 1])

    def test_attack_clip_keeps_both_bag1_attack_events(self):
        clips,_=h.f.anim.clip_list(children(self.candidate[48])[1])
        b=clips[74];o=struct.unpack_from('<I',b)[0];r=o+struct.unpack_from('<I',b,o)[0]
        p=r+4+2*struct.unpack_from('<H',b,r+2)[0];attack=[]
        while struct.unpack_from('<H',b,p)[0]:
            t,frame,v=struct.unpack_from('<3H',b,p);p+=6
            if t==0x10:attack.append((frame,v))
        self.assertEqual(attack,[(15,1),(34,2)])

    def test_song_is_japanese_version_with_its_chart_and_length(self):
        xa=(h.ROOT/'BAG2_build/generated/frida_model/BUST2_04.XA').read_bytes()   # build.py --replace source
        src=(h.BAG1_JPN/'XA/DANCEXA1.XA').read_bytes()
        jp=[src[i+8:i+2332] for i in range(0,len(src),2336) if src[i+1]==3 and src[i+2]&4]
        ours=[xa[i+8:i+2332] for i in range(0,len(xa),2336) if xa[i+1]==3 and xa[i+2]&4][:len(jp)]
        # The user requested a louder mix. Preserve Japanese region, exact
        # timing, padding and source identity; sound groups use the reviewed asset.
        import song_loudness
        authored,spec=song_loudness.verify()
        expected=[authored[i*2304:(i+1)*2304]+s[2304:] for i,s in enumerate(jp)]
        self.assertEqual(len(jp),2185);self.assertEqual(ours,expected)
        cutoff=struct.unpack_from('<H',self.exe(),0x80048CB0+27*2-0x80010000)[0]
        self.assertEqual(cutoff,117)  # full XA, not the old seconds-minus-four cutoff
        body=children(self.candidate[49])[0][12:]
        self.assertEqual(struct.unpack_from('<3H',body,0),(520,6266,192))
        start,frames,_=struct.unpack_from('<3H',body)
        self.assertGreater(cutoff*60,start+frames)  # otherwise song-clock stops before result phase

    def test_hamm_announcer_banks_and_effects_slot_are_native_bag2(self):
        # Stage zero opens bank 0 plus one randomly chosen bank 1..4.
        # A BAG1 announcer in bank 0 shadows every native Ready/Go voice.
        self.assertEqual(children(self.candidate[49])[1],children(self.retail[234])[1])

    def test_both_ports_preserve_native_result_camera_slots(self):
        from build_frida_stage import clip_list
        native=clip_list(children(self.retail[234])[-1])
        for entry in (41,49):
            paths=clip_list(children(self.candidate[entry])[-1])
            self.assertEqual(len(paths),28)
            self.assertEqual(paths[22:],native[22:])
            for path in paths[24:27]:
                self.assertEqual(struct.unpack_from('<H',path)[0],60)

    def test_stage_animation_targets_per_node_matrices(self):
        body=children(self.candidate[49])[0][12:]
        self.assertEqual(body[0x801E21EC-h.BASE:0x801E21F0-h.BASE],bytes.fromhex('2400458c'))

    def test_hype_routines_use_bag2_globals(self):
        # Reached only through a stack-built table; must not keep BAG1's frame
        # step (800774E8) or stage pointer (800979D4).
        import capstone
        body=children(self.candidate[49])[0][12:]
        md=capstone.Cs(capstone.CS_ARCH_MIPS,capstone.CS_MODE_MIPS32+capstone.CS_MODE_LITTLE_ENDIAN)
        start,end=0x801E30B0,0x801E3B38
        code=[i.op_str for i in md.disasm(body[start-h.BASE:end-h.BASE],start)]
        self.assertFalse([o for o in code if '0x74e8(' in o or '0x79d4(' in o])
        self.assertIn('$a0, -0x5d38($v0)',code)

    def test_native_hamm_portrait_preserves_frida_custom_art(self):
        from frida_assets.select_art import SOURCE, FRIDA_FRAMING, convert_art
        template=(h.f.ASSETS/'frida_out/select_bigart_from_select.tim').read_bytes()
        self.assertEqual(children(self.candidate[40])[1],convert_art(SOURCE,template,framing=FRIDA_FRAMING)[0])
        self.assertEqual(self.candidate[43][0x5800:0x5800+0x90a0],h.reviewed_select_art())
        # User request 2026-10-28: Hamm's select portrait is Heat's retail portrait (the baseline).
        self.assertEqual(h.reviewed_select_art(),select_portrait())
        for entry in (130,132):
            side=(entry in (39,132))
            self.assertEqual(children(self.candidate[entry])[-2],children(self.retail[62 if side else 61])[-2])
        portrait=(h.f.ASSETS/'frida_out/vs_portrait_from_select.tim').read_bytes()
        for entry,retail in ((38,61),(39,62)):
            self.assertEqual(children(self.candidate[entry])[-2],
                             h.f.with_position(portrait,children(self.retail[retail])[-2]))

    def test_supplied_hamm_label_pixels_and_palette_are_preserved(self):
        source=(h.ROOT/'tools/assets/hamm/select_name.tim').read_bytes()
        label=self.candidate[43][0x4000:0x4000+4528]
        self.assertEqual(label[20:116],source[20:52]*3)
        self.assertEqual(label[128:],source[64:])
        self.assertEqual(struct.unpack_from('<I4H',label,116),(4412,896,458,44,50))

    def test_stage_has_exactly_ten_textures_before_47_node_model(self):
        k=children(self.candidate[49])
        self.assertEqual(len(k),14)
        for t in k[2:12]:self.assertEqual(struct.unpack_from('<I',t)[0],16)
        nodes,order,end=h.f.conv.M.parse_model(k[12])
        self.assertEqual(len(nodes),47)
        self.assertEqual(end,len(k[12]))
        self.assertEqual(len(h.f.anim.clip_list(k[13])[0]),28)
        body=k[0][12:]
        self.assertEqual(struct.unpack_from('<I',body,0x800+10*48)[0],0x80010d50)

    def test_stage_return_respects_mips_load_delay(self):
        body=children(self.candidate[49])[0][12:]
        at=0x801db70c-h.BASE
        self.assertEqual(struct.unpack_from('<4I',body,at),
                         (0x8fbf0010,0x27bd0018,0x03e00008,0))

    def test_camera_install_stays_below_native_render_stack(self):
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()
        offset=0x800396dc-0x80010000+0x800
        pairs=dict(struct.iter_unpack('<II',exe[offset:offset+112]))
        target=0x80000000|((pairs[0x80013e18]&0x3ffffff)<<2)
        self.assertGreaterEqual(target,h.BASE)
        self.assertLess(target,0x801e17b0)

if __name__=='__main__':unittest.main()
