"""Execute the compiled MIPS input routine, independent of DuckStation.

python tools/controller_remapping.py (prepare first)
python tools/test_controller_remapping.py
"""
import json,struct,sys,unittest
from unittest.mock import patch
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
WORK=ROOT/'BAG2_build/generated/controller_remapping'
sys.path.insert(0,str(WORK/'test_deps'))
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_SP,UC_MIPS_REG_RA,UC_MIPS_REG_A0
import unicorn.mips_const as regs
from controller_remapping import RESIDENT
import relayout
from ce_paths import CANDIDATE

class OverlayOwnership(unittest.TestCase):
    def test_extension_resolves_only_its_native_overlay(self):
        data=struct.pack('<4I',0x27BDFFE8,0,0x03E00008,0)
        p=relayout.Program([('Main Executable',0x80010000,data),
            ('Character Select',0x80090000,data),('Title and Options',0x80090000,data),
            ('Select Extension',0x800A0000,data),('CE Options Menus',0x800A0000,data)],fixes=False)
        self.assertEqual(p.exit_targets(3,0x80090000),[(1,0)])
        self.assertEqual(p.exit_targets(4,0x80090000),[(2,0)])
        self.assertFalse(p.compatible_overlay(3,p.mods[4]))
    def test_main_selection_shim_cannot_taint_options_at_same_address(self):
        # Main hands a global base in t0 to the Select continuation. Options
        # reuses that address with an unrelated object pointer in t0.
        main=struct.pack('<5I',0x3C088006,0x08028849,0,0x03E00008,0)
        select=struct.pack('<3I',0x9109FB90,0x0800FE8A,0)
        options=struct.pack('<3I',0x91090006,0x03E00008,0)
        p=relayout.Program([('Main Executable',0x8003FA1C,main),
            ('Select Extension',0x800A2124,select),
            ('CE Options Menus',0x800A2124,options)],fixes=False)
        flows=relayout.all_flows(p)
        with patch.object(relayout,'DIR_LIMITS',()):
            bodies,_=relayout.relink(p,flows,tables=False)
        self.assertEqual(bodies['CE Options Menus'],options)
        self.assertEqual(struct.unpack_from('<I',bodies['Select Extension'])[0],0x91091030)
    def test_campaign_backup_preserves_route_a_and_autosave_instruction(self):
        import native_tables as n
        n.layout()
        t=next(t for t in n.TABLES if t.name=='CampaignRoutePristine')
        exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
        at=0x800+0x800526AC-0x80010000;original=exe[at:at+68]
        self.assertEqual(t.build(b'\x6a\xa5'+original[2:]),original)
        self.assertEqual(t.new,0x8004F41C)
        with self.assertRaises(ValueError):t.build(b'\x6a\xa5'+bytes(66))

class Input(unittest.TestCase):
    def setUp(self):
        self.uc=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN)
        self.uc.mem_map(0,0x200000)
        self.write(RESIDENT,(WORK/'remap_input.bin').read_bytes())
        self.uc.reg_write(UC_MIPS_REG_SP,0x801FF000)
        self.uc.reg_write(UC_MIPS_REG_RA,0x80010000)
    def write(self,a,data):self.uc.mem_write(a & 0x1FFFFFFF,data)
    def read(self,a,n):return self.uc.mem_read(a & 0x1FFFFFFF,n)
    def w(self,a,v):self.write(a,struct.pack('<I',v))
    def h(self,a,v):self.write(a,struct.pack('<H',v))
    def run_input(self,cfg,raw,mode=0,state=15,index=0,cfg2=None,version=2):
        self.w(0x8005FC54,state);self.w(0x80061B98,index)
        self.write(0x8005490B,struct.pack('<H',cfg))
        self.write(0x8005495D,bytes([version]))
        self.write(0x8005495E,struct.pack('<H',cfg if cfg2 is None else cfg2))
        self.write(0x8006105C,bytes([mode,mode] if isinstance(mode,int) else mode))
        for side in range(2):
            for j in range(3):self.h(0x80061BA0+side*8+j*2,raw)
        self.uc.emu_start(RESIDENT,0x80010000,count=20000)
        n=(index+1)%148
        return [struct.unpack('<3H',self.read(0x80061258+s*0x4A0+n*8,6)) for s in range(2)]
    def test_defaults_l1_dodge_and_other_inputs_unchanged(self):
        for state in (11,15,19,23,21):
            for mode in (0,1,2):
                for raw in (0,1,2,4,8,15,0xFFFF,0x1014):
                    expected=raw
                    if state in (15,19,23):
                        expected=raw&~(4|2)
                        if raw&(4|2):expected|=64 if mode==2 else 2
                    self.assertEqual(self.run_input(0,raw,mode=mode,state=state),[(expected,)*3]*2)
    def test_every_mapping_both_sides_and_all_ring_fields(self):
        targets=[None,0,8,2,0x1000,0x2000,0x4000,0x8000,16,32,64,128]
        for mode in range(3):
            for i,bit in enumerate((4,1,8,2)):
                for choice,target in enumerate(targets):
                    if target is None:target=(64 if mode==2 else 2) if i in (0,3) else bit
                    if mode==2 and choice in (2,3):target=32 if choice==2 else 64
                    self.assertEqual(self.run_input(choice<<(i*4),bit|0x1000,mode),
                        [(target|0x1000,)*3]*2,(i,choice,mode))
    def test_ui_and_demo_history_unchanged(self):
        for state in (7,11,17,21):
            self.assertEqual(self.run_input(0x1111,0xFFFF,state=state),[(0xFFFF,)*3]*2)
    def test_wrap_and_raw_source_preserved(self):
        self.assertEqual(self.run_input(0x1111,15,index=147),[(0,0,0)]*2)
        self.assertEqual(bytes(self.read(0x80061BA0,6)),struct.pack('<3H',15,15,15))
    def test_duplicate_mappings_are_or_combined(self):
        self.assertEqual(self.run_input(0xAAAA,15),[(64,64,64)]*2)
    def test_players_have_independent_mappings(self):
        self.assertEqual(self.run_input(4,4,cfg2=10),[(0x1000,)*3,(0x40,)*3])
    def test_extended_pool_versions_keep_independent_player_inputs(self):
        for version in (3,7,0x3F,0xFF):
            self.assertEqual(self.run_input(4,4,cfg2=10,version=version),[(0x1000,)*3,(0x40,)*3])
    def test_old_shared_settings_inherit_for_p2(self):
        self.assertEqual(self.run_input(0x4444,15,cfg2=0xAAAA,version=1),[(0x1000,)*3]*2)
    def test_command_modes_resolve_per_player(self):
        self.assertEqual(self.run_input(0x2222,8,mode=(0,2)),[(8,)*3,(32,)*3])
    def test_vblank_bridge_preserves_temporaries(self):
        exe=(CANDIDATE/'files/SLUS_011.59').read_bytes()
        at=0x800+0x800229FC-0x80010000
        self.write(0x800229FC,exe[at:at+0xB8])
        self.w(0x8005FC54,15)
        names=['T0','T1','T2','T3','T4','T5','T6','T7','T8','T9','S0','S1','S2','S3','S4']
        for i,n in enumerate(names):self.uc.reg_write(getattr(regs,'UC_MIPS_REG_'+n),0x123400+i)
        self.uc.emu_start(0x800229FC,0x80010000,count=20000)
        for i,n in enumerate(names):self.assertEqual(self.uc.reg_read(getattr(regs,'UC_MIPS_REG_'+n)),0x123400+i,n)

class Menu(unittest.TestCase):
    write=Input.write
    read=Input.read
    w=Input.w
    h=Input.h
    def setUp(self):
        Input.setUp(self)
        self.symbols=json.loads((WORK/'symbols.json').read_text())
        self.s=self.symbols['menu'];self.b=self.symbols['bindings'];self.calls=[]
        self.write(0x800A2000,(WORK/'remapping.bin').read_bytes())
        self.w(self.b['save'],0x800548CC);self.w(self.b['work'],0x80054964)
        for key in ('PreviousUpdate','RetailUpdate','TransitionStart','Effect','LoadImage',
                    'MemCard_ProbeRetry','MemCard_SaveRetry','TransitionPeak'):
            self.stub(key,0)
        card_entries={self.b[k]:k for k in ('MemCard_ProbeRetry','MemCard_SaveRetry')}
        self.uc.hook_add(UC_HOOK_CODE,lambda uc,a,size,user:
            self.calls.append(card_entries[a]) if a in card_entries else None)
        self.write(0x8009E58C,b'\x06');self.write(0x80191AD5,b'\x00')
        self.write(0x800548CC,bytes(range(148)))
        self.write(0x80054964,bytes(range(148)))
        self.write(0x8005495D,b'\x02')
        self.h(self.s['draft'],0x4444);self.h(self.s['draft']+2,0xAAAA)
    def stub(self,key,result):
        self.write(self.b[key],struct.pack('<3I',0x24020000|result,0x03E00008,0))
        self.uc.ctl_remove_cache(self.b[key],self.b[key]+12)
    def frame(self,row,keys):
        self.write(0x80191AD5,bytes([row]));self.h(0x8005FD62,keys)
        self.uc.reg_write(UC_MIPS_REG_RA,0x80010000)
        self.uc.emu_start(self.s['CE_RemapUpdate'],0x80010000,count=30000)
    def val(self,n):return struct.unpack('<I',self.read(self.s[n],4))[0]
    def test_switch_and_reset_are_staged(self):
        before=bytes(self.read(0x800548CC,148))
        self.frame(0,0x2000);self.assertEqual(self.val('player'),1)
        self.frame(5,0x40)
        self.assertEqual(bytes(self.read(self.s['draft'],4)),b'\x44\x44\x00\x00')
        self.assertEqual(bytes(self.read(0x800548CC,148)),before)
    def test_exit_saves_both_profiles_before_leaving(self):
        before=bytes(self.read(0x800548CC,148))
        self.frame(0,0x10)
        self.assertEqual(self.val('saving'),2)
        self.assertEqual(bytes(self.read(0x800548CC,148)),before)
        self.assertEqual(self.val('pending'),0)
        self.frame(0,0x4000) # Ignore navigation while the deferred save completes.
        for base in (0x800548CC,0x80054964):
            self.assertEqual(bytes(self.read(base+0x3F,2)),b'\x44\x44')
            self.assertEqual(bytes(self.read(base+0x91,3)),b'\x02\xAA\xAA')
        self.assertEqual(self.val('status'),1)
        self.assertEqual(self.val('pending'),1)
        self.assertEqual(self.calls,['MemCard_ProbeRetry','MemCard_SaveRetry'])
        self.stub('TransitionPeak',1);self.frame(0,0)
        self.assertEqual(bytes(self.read(0x8009E58C,1)),b'\x01')
    def test_save_failure_rolls_back_active_settings(self):
        self.stub('MemCard_SaveRetry',1)
        before=bytes(self.read(0x800548CC,148));work=bytes(self.read(0x80054964,148))
        self.frame(0,0x10);self.frame(0,0)
        self.assertEqual(self.val('status'),3)
        self.assertEqual(bytes(self.read(0x800548CC,148)),before)
        self.assertEqual(bytes(self.read(0x80054964,148)),work)
        self.assertEqual(bytes(self.read(self.s['draft'],4)),b'\x44\x44\xAA\xAA')
        self.assertEqual(self.val('pending'),0)
        self.assertEqual(bytes(self.read(0x8009E58C,1)),b'\x06')
        self.stub('MemCard_SaveRetry',0);self.frame(0,0x10);self.frame(0,0)
        self.assertEqual(self.val('pending'),1)
    def test_exit_preserves_extended_character_pool_flags(self):
        self.write(0x8005495D,b'\x3F')
        self.frame(0,0x10);self.frame(0,0)
        for base in (0x800548CC,0x80054964):
            self.assertEqual(bytes(self.read(base+0x91,3)),b'\x3F\xAA\xAA')
    def test_missing_card_preserves_active_settings(self):
        self.stub('MemCard_ProbeRetry',1)
        before=bytes(self.read(0x800548CC,148))
        self.frame(0,0x10);self.frame(0,0)
        self.assertEqual(self.val('status'),2)
        self.assertEqual(bytes(self.read(0x800548CC,148)),before)
        self.assertEqual(self.val('pending'),0)
        self.assertEqual(self.calls,['MemCard_ProbeRetry'])
    def test_unchanged_exit_does_not_write_the_card(self):
        self.write(self.s['draft'],bytes(self.read(0x8005490B,2))+bytes(self.read(0x8005495E,2)))
        self.frame(0,0x10)
        self.assertEqual(self.val('pending'),1)
        self.assertEqual(self.val('saving'),0)
        self.assertEqual(self.calls,[])
    def test_navigation_wraps_at_reset_with_no_apply_row(self):
        self.frame(0,0x1000)
        self.assertEqual(bytes(self.read(0x80191AD5,1)),b'\x05')
        self.frame(5,0x4000)
        self.assertEqual(bytes(self.read(0x80191AD5,1)),b'\x00')
    def test_cancel_dropdown_does_not_save_or_exit(self):
        self.frame(1,0x40);self.w(self.s['ready'],1)
        self.frame(1,0x10)
        self.assertEqual(self.val('opened'),0)
        self.assertEqual(self.val('saving'),0)
        self.assertEqual(self.val('pending'),0)
        self.assertEqual(self.calls,[])
    def test_dropdown_never_offers_legacy_default(self):
        self.h(self.s['draft'],0);self.frame(1,0x40)
        self.assertEqual(self.val('choice'),3)
        self.w(self.s['choice'],1)
        self.w(self.s['ready'],1);self.frame(1,0x1000)
        self.assertEqual(self.val('choice'),11)
        self.frame(1,0x4000);self.assertEqual(self.val('choice'),1)
        for key in (0x2000,0x8000):
            for choice in range(1,12):
                self.w(self.s['choice'],choice);self.frame(1,key)
                self.assertTrue(1<=self.val('choice')<=11)
    def test_zero_and_reset_profiles_show_both_default_dodge_bindings(self):
        for player in (0,1):
            for mode in (0,1,2):
                self.w(self.s['player'],player)
                self.h(self.s['draft']+player*2,0)
                self.write(0x8005FBBC+player,bytes([mode]))
                for row in (1,4):
                    self.w(self.s['opened'],0);self.frame(row,0x40)
                    self.assertEqual(self.val('choice'),3,(player,mode,row))
    def test_dropdown_tracks_each_row_and_stays_above_reset(self):
        self.stub('PopupFrame',0)
        observed=[]
        self.uc.hook_add(UC_HOOK_CODE,lambda uc,a,size,user:
            observed.append((uc.reg_read(regs.UC_MIPS_REG_A0),uc.reg_read(regs.UC_MIPS_REG_A1)))
            if a==self.b['PopupFrame'] else None)
        for row,y in ((1,52),(2,70),(3,88),(4,106)):
            self.w(self.s['opened'],0);self.frame(row,0x40)
            self.assertEqual(struct.unpack('<I',self.read(0x80191AC0,4))[0],y)
            self.assertEqual(struct.unpack('<I',self.read(0x80191AD0,4))[0],56)
            self.assertLess(y+56+16,182) # Include the native frame's full border.
            self.w(0x80191AC4,240);self.w(0x80191AC8,56)
            self.uc.reg_write(UC_MIPS_REG_RA,0x80010000)
            self.uc.emu_start(self.s['CE_RemapPopup'],0x80010000,count=30000)
            self.assertEqual(observed[-1],(228,y))

if __name__=='__main__':unittest.main()
