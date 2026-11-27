"""Candidate regressions for shared stage presentation and supplied title assets."""
import ce_paths
import struct,unittest
from pathlib import Path
from bag2font import children
import build_options_menus as menus
import bag1_stage_presentation as shared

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


class PortedPresentation(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        root=menus.ROOT
        cls.game=children((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        cls.retail=children((root/'extracted/USA/BUST2.BIN').read_bytes())

    def test_all_imported_costumes_have_both_movement_guards(self):
        from check_port_compatibility import check_movement
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        check_movement(exe)

    def test_gate_rejects_regression_of_either_movement_path(self):
        from check_port_compatibility import check_movement
        from bag1_movement import ANCHOR_HOOK,CLAMP_HOOK
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        for address in (ANCHOR_HOOK,CLAMP_HOOK):
            damaged=bytearray(exe);damaged[address-0x80010000]^=1
            with self.assertRaisesRegex(ValueError,'movement policy missing'):
                check_movement(damaged)

    def test_campaign_map_includes_connector_records(self):
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        # Scene_LoadStep must read all fourteen icons AND five connectors.
        # A fourteen-record relocated copy made +56 read executable code.
        hi,lo=struct.unpack_from('<II',exe,0x80034704-0x80010000)
        self.assertEqual(hi>>16,0x3C02)
        self.assertEqual(lo>>16,0x245E)
        ptr=((hi&65535)<<16)+struct.unpack('<h',struct.pack('<H',lo&65535))[0]
        retail=(menus.ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(exe[ptr-0x80010000:ptr-0x80010000+76],retail[0x469FC:0x46A48])
        self.assertEqual(tuple(exe[ptr-0x80010000+13*4:ptr-0x80010000+14*4]),(216,21,35,21))
        # Icon height is read through a second absolute pointer, independent
        # of fp above. A stale MapIconRects+3 pointer drew vertical streaks.
        hi,lo=struct.unpack_from('<II',exe,0x80034868-0x80010000)
        self.assertEqual(hi>>16,0x3C02)
        self.assertEqual(lo>>16,0x2442)
        height_ptr=((hi&65535)<<16)+struct.unpack('<h',struct.pack('<H',lo&65535))[0]
        self.assertEqual(height_ptr,ptr+3)

    def test_hamm_uses_current_shared_framing_and_countdown_code(self):
        body=children(self.game[49])[0][12:]
        base=0x801DB1B8
        for address,code in shared.compile_helpers().items():
            self.assertEqual(body[address-base:address-base+len(code)],code)
        code,sym,fever=shared.hamm_camera()        # camera.c in Hamm's block, current source
        self.assertEqual(body[shared.HAMM_CAMERA_C-base:shared.HAMM_CAMERA_C-base+len(code)],code)
        # 2026-11-27: the shared Fever-centre wrapper in the former floor block, his own pose helper gone, and the
        # director's pose stub on camera.c's FridaCamera_Angle like every port's (tools/bag1_shared_camera.py)
        self.assertEqual(body[shared.HAMM_FEVER-base:shared.HAMM_FEVER-base+len(fever)],fever)
        self.assertEqual(body[shared.ANGLE-base:shared.ANGLE-base+0xB4],bytes(0xB4))
        self.assertEqual(struct.unpack_from('<I',body,0x801DF4BC-base)[0],
                         0x08000000|(sym['FridaCamera_Angle']>>2)&0x3ffffff)

    def test_hamm_renders_with_bag1s_floor_and_retail_object_cull(self):
        """2026-11-27 (user: Frida and Hamm use the shared behaviour): Hamm's own floor clipper and CE_HammStageCull
        are gone; his floor sites hold BAG1's bytes and the exe's origin test is retail (tools/bag1_shared_camera.py)."""
        import hamm_floor as HF
        body=children(self.game[49])[0][12:]
        base=0x801DB1B8
        for at,(bag1,_) in HF.SITES.items():
            self.assertEqual(body[at-base:at-base+len(bag1)],bag1,hex(at))
        retail=(ce_paths.ROOT/'extracted/USA/SLUS_011.59').read_bytes()[0x800:]
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(exe[0x8002F314-0x80010000:0x8002F320-0x80010000],retail[0x8002F314-0x80010000:0x8002F320-0x80010000])
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(struct.unpack_from('<I',exe,0x80039740-0x80010000)[0],
                         0x0c000000|(shared.WRAPPER>>2)&0x3ffffff)

    def test_generated_camera_scale_symbols_name_the_local_helpers(self):
        # Only Hamm imports the external mapped helper. An unconditional linker
        # assignment produced a second absolute symbol that hid local symbols
        # in the other stages' reports, though their calls still bound locally.
        import pinky_stage,gaso_stage,heat1_stage,strike1_stage,native_tables as N
        for module,row in ((pinky_stage,N.PINKY_ROWS['stage']),(gaso_stage,N.GASO_ROWS['stage']),
                           (heat1_stage,N.HEAT1_ROWS['stage']),(strike1_stage,N.STRIKE1_ROWS['stage'])):
            package,_,full=module.build();report=full['camera_c']
            base=int(report['base'],16);helper=int(report['Bag1Stage_ApplyActorScale'],16)
            self.assertTrue(base<=helper<base+report['bytes'],module.__name__)
            actual=children(self.game[row])[0][12:];expected=children(package)[0][12:]
            at=base-0x801DB1B8;n=report['bytes']
            self.assertEqual(actual[at:at+n],expected[at:at+n],
                             'symbol metadata correction must not change emitted camera bytes')

    def test_hamm_map_icon_extends_the_complete_native_map_without_palette_loss(self):
        import campaign_icons
        from c_assets import compile_source
        assets=compile_source(menus.ROOT/'decomp/hamm/assets/campaign_icon.c')
        exe=(ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
        self.assertEqual(exe[campaign_icons.TABLE-0x80010000+76:campaign_icons.TABLE-0x80010000+80],
                         bytes([0,232,35,21]))
        report=__import__('json').loads((ce_paths.CANDIDATE/'CAMPAIGN_ICONS.json').read_text())
        for row in report['rows']:
            tim=children(self.game[row])[0]
            self.assertEqual(struct.unpack_from('<I4H',tim,116),(10252,960,176,64,80))
            self.assertEqual(tim[20:116],assets['campaign_common_clut'])
            # Hamm's burger and the CLUT copies stay exact; Pinky's diamond (2026-10-29) fills
            # x36..70 and Gas-O's G x72..106, rows 0..20 of the otherwise-empty extended rows.
            icons=[]
            for who in ('pinky','gaso'):
                a=compile_source(menus.ROOT/f'decomp/{who}/assets/campaign_icon.c')
                px,_,pw,ph=a[f'campaign_{who}_rect'];icons.append((px,pw,ph,campaign_icons.native_frame(a[f'campaign_{who}_pixels'],pw,ph)))
            prefix=tim[128:128+3072]
            hamm_prefix=bytearray(assets['campaign_hamm_prefix'])
            campaign_icons.frame_sheet_icon(hamm_prefix,0,0)
            for y in range(24):
                for x in range(256):
                    o=y*128+x//2;shift=(x&1)*4;got=(prefix[o]>>shift)&15
                    icon=next(((px,pw,pix) for px,pw,ph,pix in icons if px<=x<px+pw and y<ph),None)
                    if icon:
                        px,pw,pix=icon
                        self.assertEqual(got,pix[y*pw+x-px])
                    else:
                        self.assertEqual(got,(hamm_prefix[o]>>shift)&15)
            # Frida's cell (original sheet rows, after the 24-row prefix): her framed CSS face.
            import pinky_campaign_icon
            frida=campaign_icons.native_frame(pinky_campaign_icon.pixels(campaign_icons.FRIDA_CELL))
            sheet=tim[128+3072:]
            self.assertEqual(bytes((sheet[(21+y)*128+(216+x)//2]>>(((216+x)&1)*4))&15 for y in range(21) for x in range(35)),frida)
            # Uploading the expanded image must preserve all three CLUT rows.
            for palette_row in range(3):
                start=128+(21+palette_row)*128
                self.assertEqual(tim[start:start+32],tim[20+palette_row*32:52+palette_row*32])
        native=children(self.retail[93])[0]
        # Hiro's cell holds the retail JPN icon instead (tools/hiro_jp.py, user decision 2026-11-08).
        import hiro_jp
        japanese=children(children((Path(hiro_jp.ROOT)/'extracted/JPN/BUST2.BIN').read_bytes())[hiro_jp.ATTACK_SHEET[1]])[hiro_jp.ATTACK_SHEET[2]]
        hiro_x=range(hiro_jp.CELL_COLS[0]*2,hiro_jp.CELL_COLS[1]*2);hiro_y=range(*hiro_jp.CELL_ROWS)
        actual=children(self.game[93])[0][128+3072:]
        # Every old atlas pixel outside the pre-existing Frida cell is preserved.
        for y in range(56):
            for x in range(256):
                if 216<=x<251 and 21<=y<42:continue
                o=y*128+x//2;shift=(x&1)*4
                expected=japanese if x in hiro_x and y in hiro_y else native
                self.assertEqual((actual[o]>>shift)&15,(expected[128+o]>>shift)&15)

    def test_select_package_icon_sheet_has_hiros_japanese_icon(self):
        # Character Select's own package (retail row 13) still uploads the retail 88x224 icon sheet; its Hiro cell
        # is the JPN cigarette, every other byte of the package is USA (user request 2026-11-13, tools/hiro_jp.py).
        import hiro_jp
        from bpe import decompress
        us=(Path(hiro_jp.ROOT)/'extracted/USA/BUST2.BIN').read_bytes();jp=(Path(hiro_jp.ROOT)/'extracted/JPN/BUST2.BIN').read_bytes()
        _,expected=hiro_jp.select_sheet(us,jp)
        self.assertEqual(self.game[hiro_jp.CSS_ROWS[0]],expected)
        jp_sheet=children(decompress(hiro_jp.entry(jp,hiro_jp.table(jp),hiro_jp.CSS_ROWS[1])))[1]
        self.assertEqual(children(decompress(self.game[hiro_jp.CSS_ROWS[0]]))[1],jp_sheet)

    def test_added_map_icons_take_the_native_frame_and_keep_glyph_interiors(self):
        import campaign_icons as C
        from c_assets import compile_source
        # Native-sized records remain 35x21 (user report 2026-11-10: port icons lacked the native
        # rounded corners). Outside the face the retail blank cell's frame is copied (transparent
        # corners, grey rim); inside, every glyph pixel is kept and only rim-joined face pixels
        # become the native face index.
        t=C.native_frame_template()
        self.assertEqual((t[0],t[34],t[20*35],t[20*35+34]),(0,0,0,0),'retail frame corners are transparent')
        h=compile_source(menus.ROOT/'decomp/hamm/assets/campaign_icon.c')['campaign_hamm_prefix']
        cells={'hamm':bytes((h[y*128+x//2]>>((x&1)*4))&15 for y in range(21) for x in range(35))}
        for who in ('pinky','gaso'):
            cells[who]=compile_source(menus.ROOT/f'decomp/{who}/assets/campaign_icon.c')[f'campaign_{who}_pixels']
        import pinky_campaign_icon
        cells['frida']=pinky_campaign_icon.pixels(C.FRIDA_CELL)
        for who,original in cells.items():
            framed=C.native_frame(original)
            for i in range(35*21):
                if t[i]!=C.FACE:self.assertEqual(framed[i],t[i],(who,i%35,i//35))
                elif original[i] not in (0xE,0xF):self.assertEqual(framed[i],original[i],(who,i%35,i//35))
            # The face reaches the native edge: no drop-shadow columns/rows are left inside it.
            self.assertEqual([framed[10*35+x] for x in (1,33)],[C.FACE,C.FACE],who)
            self.assertNotEqual(framed,original,'the frame must change the generated art')

    def test_stage_ring_places_ports_before_random(self):
        select=self.game[5][12:];base=0x8008F6C0
        # 19 slots since Strike (BAG1) (tools/strike1_studio.py, 2026-11-02): each BAG1 version right after
        # its BAG2 self (Heat (BAG1) 17 after Heat 0, Strike (BAG1) 18 after Strike 1), Frida 13, Hamm 14,
        # Pinky 15, Gas-O 16 at slots 14..17, RANDOM 18. The inverse table at 80096118 (19 entries) follows
        # the ring; both readers use it.
        self.assertEqual(list(select[0x800960F8-base:0x8009610B-base]),
                         [0,17,2,5,1,18,10,7,3,8,4,9,11,6,13,14,15,16,0])
        inverse=list(select[0x80096118-base:0x8009612B-base])
        self.assertEqual(inverse,[0,4,2,8,10,3,13,7,9,11,6,12,18,14,15,16,17,1,5])
        import stage_ring
        body=compiled_body('SelectCursors_Setup')
        if body:
            # Compiled C (2026-11-04): SelectCursors_Setup reads the inverse table through its own
            # lui/addiu 0x6118 pair and sets the RANDOM slot with an `li` of STAGE_RING_RANDOM_SLOT, the registry
            # ring's last slot (ce_c_functions; 19 since Kelly (BAG1)'s stage 20, 2026-11-07).
            import port_registry
            random_slot=len(port_registry.STAGE_RING)-1
            words=body_words(select,base,body)
            self.assertTrue(any(w>>26 in (9,0x20) and w&0xFFFF==0x6118 for w in words),'inverse table 80096118')
            self.assertTrue(any(w>>26==9 and (w>>21)&31==0 and w&0xFFFF==random_slot for w in words),f'RANDOM slot {random_slot}')
        for address in (0x8008FF0C,0x8009002C):         # inside SelectCursors_Setup's original range
            if body:continue
            self.assertEqual(struct.unpack_from('<H',select,address-base)[0],0x6118,hex(address))
        for address in (0x8008FF48,0x80090060,0x800915EC,0x80091690,0x800917C0,0x80093AE0):
            if body and stage_ring.C_OWNED_SITES.get(address)=='SelectCursors_Setup':continue
            self.assertEqual(struct.unpack_from('<H',select,address-base)[0],18,hex(address))
        # The label lookup still uses stage-name id12 for the RANDOM text.
        self.assertEqual(struct.unpack_from('<H',select,0x80093B0C-base)[0],12)
        hooks=self.game[43]
        # Row43 is mapped at A8000; modulo14 must no longer skip slot12.
        self.assertEqual(hooks[0x314:0x324],bytes(16))

    def test_options_titles_use_exact_retail_palette_and_native_size_assets(self):
        self.assertEqual(self.game[2][:4],b'DBI_')
        overlay=self.game[2][12:]
        extension=overlay[menus.START-menus.BASE:menus.START-menus.BASE+menus.SIZE]
        palette=struct.unpack_from('<16H',children(self.retail[11])[1],20)
        for page,name in menus.NAMES.items():
            pointer=struct.unpack_from('<I',extension,0x3F00+page*8)[0]-menus.START
            source=(menus.ROOT/f'tools/assets/options/retail/{name}.tim').read_bytes()
            actual=extension[pointer:pointer+len(source)]
            self.assertEqual(actual[64:],source[64:])
            colors=struct.unpack_from('<16H',actual,20)
            self.assertEqual(colors,palette)
            self.assertEqual(struct.unpack_from('<H',actual,62)[0],25)
            # Visible TWEAKS ink must match the native OPTION MODE 20px height.
            if name=='tweaks':
                from bag2font import read_tim
                import numpy as np
                pixels=read_tim(actual)[0];ys=np.nonzero(pixels)[0]
                self.assertEqual(int(ys.max()-ys.min()+1),20)
                # Equal CLUTs and height alone do not establish equal stroke
                # weight. Compare solid-outline distance from pale fill to
                # the native heading, independently of the font generator.
                native=read_tim(children(self.retail[11])[1])[0][:25,:220]
                def weight(image):
                    border=np.argwhere(image==9);fill=np.argwhere(image>=14)
                    self.assertGreater(len(border),0);self.assertGreater(len(fill),0)
                    distance=np.sqrt(((border[:,None,:]-fill[None,:,:])**2).sum(axis=2).min(axis=1))
                    return np.percentile(distance,[25,50,75,90])
                np.testing.assert_allclose(weight(pixels),weight(native),atol=.05)

if __name__=='__main__':unittest.main()
