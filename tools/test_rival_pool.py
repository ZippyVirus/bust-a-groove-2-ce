"""Execute the final linked candidate C as MIPS: pool migration, unlock parity and clone rules."""
import sys,os,struct,json,subprocess,unittest,random,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'BAG2_build/generated/controller_remapping/test_deps'))
from unicorn import Uc,UC_ARCH_MIPS,UC_MODE_MIPS32,UC_MODE_LITTLE_ENDIAN,UC_HOOK_CODE
import unicorn.mips_const as r
from hamm_studio import Plan
from ce_c_functions import toolchain
P=Plan()
# CE_TEST_BUILD selects a `ce_build.py build --out` folder instead of the candidate.
import ce_paths
BUILD_DIR=ROOT/os.environ['CE_TEST_BUILD'] if os.environ.get('CE_TEST_BUILD') else ce_paths.CANDIDATE
GATE=os.environ.get('BAG2CE_PORT_GATE')=='1'   # inside ce_build: the receipt comes after the gate
BUILD=None if GATE else json.loads((BUILD_DIR/'BUILD.json').read_text())
ELF=ROOT/'BAG2_build/generated/c_source/functions/select_functions.elf'
if not GATE: assert hashlib.sha256(ELF.read_bytes()).hexdigest()==BUILD['c_source']['functions']['toolchain']['elf_sha256'], 'Build the current C before testing its final addresses'
import ce_ghidra as G,relayout,native_tables
EXE=(BUILD_DIR/'files/SLUS_011.59').read_bytes()
FILES={name:(BUILD_DIR/'files'/name).read_bytes() for name in ('SLUS_011.59','BUST2.BIN')}
FINAL={}
for component in P.m['components']:
 data=FILES[component['file']];loc=component['locator']
 if loc['kind']=='packed':body=G.read_packed(data,loc)
 else:
  offset,length=G.span(data,loc);body=data[offset:offset+length]
 FINAL[component['name']]=(int(component['base'],16),body)
P.data=FINAL
native_tables.layout()
BASE=next(t.new for t in native_tables.TABLES if t.old==0x80052684)
PRISTINE=next(t.new for t in native_tables.TABLES if t.name=='CampaignRoutePristine')
ROUTE_INDEX=relayout.linked(0x8005fb50,EXE)
listing=subprocess.check_output([str(toolchain()['objdump']),'-t',str(ROOT/'BAG2_build/generated/c_source/functions/select_functions.elf')],text=True)
SYMS={f[-1]:int(f[0],16) for line in listing.splitlines() if len(f:=line.split())>=6 and len(f[0])==8}
SAVE=0x800548CC
PAIRS=[(5,12),(2,13),(10,14),(7,15),(4,16),(8,17)]
MASK=sum(1<<i for i in range(23))     # every select object but reserved 23 (21 = Gas-O, 2026-10-29)
HIDDEN=1<<6|1<<11                      # Pander, Robo-Z: never drawn for the ordinary nodes (user request 2026-10-29)
POOLABLE=MASK&~HIDDEN
PANDER=1<<6                            # the only cell the editor hides since 2026-11-17
GOLD=1<<11                             # Robo-Z Gold: final fight only (2026-11-17)
ENTRY=23                               # pool entry k is bit 23 + k since 2026-11-25 (24 + k before; 9 entries)
ROBO1=1<<(ENTRY+7)                     # Robo-Z (1G): pool entry 7, final fight only (2026-11-17)
COLUMBO1=1<<(ENTRY+8)                  # Columbo (1G): pool entry 8, saved in +0x3A bit 7 (2026-11-25)
def expect(pool):
 """pool_load after pool_store(pool): Pander never loads; Gold stays unless Robo-Z (1G) replaces him."""
 pool&=~PANDER
 return pool if pool&(GOLD|ROBO1) else pool|GOLD
PORT=1<<ENTRY                          # the 1st Groove entry (Heat (BAG1), route value 23)
STRIKE=1<<(ENTRY+1)                    # the 1st Groove entry of object 1 (Strike (BAG1), route value 24)
PATHS=[[n for n in range(17) if p>>n&1] for p in (0x000FF,0x01C1F,0x01F07,0x1E307)]
class Pool(unittest.TestCase):
 def setUp(self):
  self.u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);self.u.mem_map(0,0x200000)
  for name in ('Main Executable','Character Select','Select Extension','CE Select Assets and Hooks'):
   a,data=P.data[name];self.write(a,bytes(data))
  self.write(SAVE,bytes(148))
  # the link writes this table into the freed RAM; C reads it at its Studio address (tools/roster.py)
  import port_registry
  self.write(0x8005E9A8,(bytes(v for e in port_registry.POOL_ENTRIES for v in e)+bytes([255]*20))[:20])
 def write(self,a,data):self.u.mem_write(a&0x1fffffff,data)
 def read(self,a,n):return bytes(self.u.mem_read(a&0x1fffffff,n))
 def call(self,name,*args):
  for i,v in enumerate(args):self.u.reg_write(getattr(r,'UC_MIPS_REG_A'+str(i)),v)
  self.u.reg_write(r.UC_MIPS_REG_SP,0x801ff000);self.u.reg_write(r.UC_MIPS_REG_RA,0x80010000)
  self.u.emu_start(SYMS[name],0x80010000,count=2000000)
  self.assertEqual(self.u.reg_read(r.UC_MIPS_REG_PC),0x80010000,'routine must return')
  return self.u.reg_read(r.UC_MIPS_REG_V0)
 def store(self,pool):self.call('pool_store',pool)
 def test_pool_exit_retains_edits_without_any_card_save(self):
  self.store(MASK)
  before=self.read(SAVE,148)
  self.write(0x8002ed48,b'\x04')
  self.write(0x80096cbc,struct.pack('<I',5))
  self.write(0x80096ccc,struct.pack('<I',MASK))
  self.write(0x80096cdc,struct.pack('<H',6))
  self.write(0x80096ce1,b'\x01')
  self.write(0x80096ce3,b'\x01') # Even an old dirty flag cannot cause saving.
  self.write(relayout.linked(0x8005fbb8,EXE),b'\x00')
  self.write(0x8008f9b0,struct.pack('<2I',0x03e00008,0))
  def no_save(uc,address,size,data):
   if address in (0x80023d90,0x80023e3c,0x800239cc):
    self.fail('Character Pool exit called the memory-card save path')
  self.u.hook_add(UC_HOOK_CODE,no_save)
  for fade in (15,16,17):
   self.write(0x80096cc4,struct.pack('<I',fade))
   self.call('CE_Pool_SelectUpdate')
  self.assertEqual(self.read(0x80096cdc,2),struct.pack('<H',20))
  self.assertEqual(self.read(SAVE,148),before)
  self.assertEqual(self.call('pool_load'),expect(MASK))
 def test_extended_pool_roundtrips_and_preserves_settings(self):
  rng=random.Random(19)
  for pool in [0,MASK]+[1<<i for i in range(24) if MASK>>i&1]+[rng.getrandbits(23)&MASK for _ in range(100)]:
   before=bytearray(range(148));before[0x91]=0xC2;before[0x47]=0x3f
   self.write(SAVE,bytes(before));self.store(pool)
   self.assertEqual(self.call('pool_load'),expect(pool))
   after=self.read(SAVE,148)
   self.assertEqual(after[0x47]&63,63)
   for i in range(148):
    if i not in (0x3A,0x45,0x46,0x47,0x91):self.assertEqual(after[i],before[i],hex(i))   # +3A: cleared[27], pool entries 2..7
 def test_entries_above_the_first_two_are_saved(self):
  for k in range(9):
   self.write(SAVE,bytes(148));self.write(SAVE+0x91,bytes([3]));self.store(0x7bf|1<<(ENTRY+k))
   self.assertEqual(self.call('pool_load')>>ENTRY,1<<k,k)
   if k>=2:self.assertEqual(self.read(SAVE+0x3A,1)[0],(1<<(k-2) if k<8 else 0x80)|0x40,k)   # +0x40: Gold left out; entry 8 in bit 7 (2026-11-25)
  self.write(SAVE,bytes(148));self.assertEqual(self.call('pool_load')>>ENTRY,0,'an old card has no entry in the pool')
 def test_legacy_shared_remaps_migrate_without_losing_p2(self):
  self.write(SAVE+0x3f,b'\x54\x98');self.write(SAVE+0x91,b'\x01\x00\x00')
  self.store(MASK);self.assertEqual(self.read(SAVE+0x92,2),b'\x54\x98')
 def test_legacy_default_and_frida_do_not_invent_robo(self):
  self.assertEqual(self.call('pool_load'),0x7bf|GOLD)   # Gold: the retail final fight
  self.write(SAVE+0x45,b'\x40\x08')
  self.assertEqual(self.call('pool_load'),0x7bf|(1<<18)|GOLD)
 def test_normal_and_pool_share_unlocked_roster(self):
  for unlocked in (0,1):
   self.write(SAVE+0x17,bytes([unlocked])*8)
   masks=[]
   for mode in (0,4,5):
    self.write(0x8002ed48,bytes([mode]));self.write(0x80096ccc,bytes(4))
    self.call('CharacterSelect_LoadUnlocks')
    masks.append(int.from_bytes(self.read(0x80096ccc,4),'little'))
   self.assertEqual(masks[1],masks[0]&~PANDER)   # the editor has no Pander cell (Robo-Z's since 2026-11-17)
   self.assertEqual(masks[2],masks[0])           # SOUNDTRACK (marker 5): exactly the main select's unlocks, Pander too (user 2026-11-19)
   self.assertEqual(masks[0]&1<<23,0)
   self.assertEqual(masks[0]&(1<<19|1<<20|1<<21|1<<22),1<<19|1<<20|1<<21|1<<22)
   self.assertEqual(bool(masks[0]&1<<6),bool(unlocked))
   self.assertEqual(bool(masks[0]&1<<11),bool(unlocked))
 def test_all_clone_pairs_exclude_in_both_directions(self):
  self.assertEqual(self.read(BASE+12,6),bytes(b for b,c in PAIRS))
  row=0x801ef000
  for base,clone in PAIRS:
   for previous,excluded in ((base,clone),(clone,base)):
    self.write(row,bytes([previous])+bytes(16))
    self.write(SAVE+0x47,b'\x10')
    self.assertEqual(self.call('pool_without_clones',MASK,row,1),MASK&~(1<<excluded))
    self.assertEqual(self.call('pool_without_clones',MASK,row,0),MASK)
    self.write(SAVE+0x47,b'\x30')
    self.assertEqual(self.call('pool_without_clones',MASK,row,1),MASK)
 def test_first_groove_entry_is_its_own_pool_member_and_saved(self):
  # User rule 2026-11-02: BAG1 Heat is pool bit 24 beside BAG2 Heat, in or out independently.
  for pool in (1,PORT,1|PORT,MASK&~HIDDEN|PORT,MASK&~HIDDEN&~1|PORT):
   self.store(pool)
   self.assertEqual(self.call('pool_load'),expect(pool))
 def test_first_groove_is_bound_by_repeat_rivals(self):
  row=0x801ef000
  for previous,excluded in ((0,PORT),(23,1)):
   self.write(row,bytes([previous])+bytes(16))
   self.write(SAVE+0x47,b'\x10')
   self.assertEqual(self.call('pool_without_clones',1|PORT|2,row,1),(1|PORT|2)&~excluded)
   self.write(SAVE+0x47,b'\x30')
   self.assertEqual(self.call('pool_without_clones',1|PORT|2,row,1),1|PORT|2)
 def test_first_groove_never_shares_a_path_with_its_bag2_self(self):
  for row in self.route_rows(1|PORT,0):
   for nodes in PATHS:
    picks={row[n] for n in nodes if n not in (7,12,15,16)}
    self.assertFalse(0 in picks and 23 in picks,row.hex())
  picks=set().union(*map(set,self.route_rows(1|PORT,0x20)))
  self.assertLessEqual({0,23},picks,'Repeat Rivals on: both may appear')
 def test_first_groove_entry_alone_routes_to_his_id(self):
  self.assertEqual(set(self.route(PORT,0)),{23})
 # Strike (BAG1) (2026-11-02): pool bit 25 beside BAG2 Strike (object 1), route value 24, the same rules.
 def test_second_first_groove_entry_is_independent_and_saved(self):
  for pool in (2,STRIKE,2|STRIKE,PORT|STRIKE,MASK&~HIDDEN|PORT|STRIKE,MASK&~HIDDEN&~2|STRIKE):
   self.store(pool)
   self.assertEqual(self.call('pool_load'),expect(pool))
 def test_second_first_groove_is_bound_by_repeat_rivals(self):
  row=0x801ef000
  for previous,excluded in ((1,STRIKE),(24,2)):
   self.write(row,bytes([previous])+bytes(16))
   self.write(SAVE+0x47,b'')
   self.assertEqual(self.call('pool_without_clones',1|STRIKE|2,row,1),(1|STRIKE|2)&~excluded)
   self.write(SAVE+0x47,b'0')
   self.assertEqual(self.call('pool_without_clones',1|STRIKE|2,row,1),1|STRIKE|2)
 def test_second_first_groove_never_shares_a_path_with_its_bag2_self(self):
  for row in self.route_rows(2|STRIKE,0):
   for nodes in PATHS:
    picks={row[n] for n in nodes if n not in (7,12,15,16)}
    self.assertFalse(1 in picks and 24 in picks,row.hex())
 def test_second_first_groove_entry_alone_routes_to_his_id(self):
  self.assertEqual(set(self.route(STRIKE,0)),{24})
 def route_rows(self,pool,repeat):
  return self.lcg_routes(pool,repeat,60)
 def test_hidden_bosses_never_load_from_a_saved_pool(self):
  self.store(MASK)                       # a pool saved before Pander was hidden
  self.assertEqual(self.call('pool_load')&PANDER,0)
 # Robo-Z final fight (user request 2026-11-17): Gold and/or Robo-Z (1G) fill only the boss nodes 7, 12, 15.
 def test_robo_z_first_groove_is_pool_entry_seven(self):
  import port_registry
  self.assertEqual(port_registry.POOL_ENTRIES[7],[11,38])   # select_pool.c ROBO_ENTRY / ROBO_ROUTE
 def test_gold_is_saved_as_left_out_and_one_robo_z_always_stays(self):
  for pool,stored,loaded in ((0x7bf,0x40,0x7bf|GOLD),(0x7bf|GOLD,0,0x7bf|GOLD),(0x7bf|ROBO1,0x60,0x7bf|ROBO1),
                             (0x7bf|GOLD|ROBO1,0x20,0x7bf|GOLD|ROBO1)):
   self.write(SAVE,bytes(148));self.write(SAVE+0x3A,b'\x80');self.store(pool)
   self.assertEqual(self.read(SAVE+0x3A,1)[0],stored,hex(pool))   # bit 7 is entry 8 (Columbo (1G)) since 2026-11-25: not in these pools
   self.assertEqual(self.call('pool_load'),loaded,hex(pool))
  self.write(SAVE,bytes(148));self.write(SAVE+0x3A,b'\x40')   # a pre-layout-3 card: bit 6 is not a choice
  self.assertEqual(self.call('pool_load')&GOLD,GOLD)
 def final_rows(self,pool,runs=40):
  rows=self.lcg_routes(pool,0,runs)
  exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes();pristine=exe[0x800+0x426ac:0x800+0x426ac+68]
  for run,row in enumerate(rows):
   p=pristine[(run&3)*17:(run&3)*17+17]
   self.assertEqual({p[n] for n in (7,12,15)},{11},"retail: Robo-Z on every route's boss nodes")
   self.assertEqual(row[16],p[16],'Pander stays')
   self.assertEqual(len({row[n] for n in (7,12,15)}),1,'one final-fight Robo-Z per campaign')
   self.assertFalse({row[n] for n in range(17) if n not in (7,12,15,16)}&{11,38},'Robo-Z only in the final fight')
  return [row[15] for row in rows]
 def test_final_fight_is_gold_by_default(self):
  self.assertEqual(set(self.final_rows(POOLABLE)),{11})
  self.assertEqual(set(self.final_rows(POOLABLE|GOLD)),{11})
 def test_final_fight_is_first_groove_alone(self):
  self.assertEqual(set(self.final_rows(POOLABLE|ROBO1)),{38})
 def test_final_fight_draws_either_robo_z(self):
  picks=self.final_rows(POOLABLE|GOLD|ROBO1,200)
  self.assertEqual(set(picks),{11,38})
  self.assertLess(abs(picks.count(38)/len(picks)-.5),.15)
 def test_a_robo_z_only_pool_falls_back_to_the_default_rivals(self):
  for row in self.lcg_routes(GOLD|ROBO1,0,8):
   self.assertFalse({row[n] for n in range(17) if n not in (7,12,15,16)}-set(range(11)),row.hex())
 def test_ports_are_not_their_template_clones(self):
  row=0x801ef000
  for previous in (0,18,19,20,21,22):
   self.write(row,bytes([previous])+bytes(16))
   self.assertEqual(self.call('pool_without_clones',MASK,row,1),MASK)
 def route(self,pool,repeat):
  self.write(SAVE+0x47,bytes([0x10|repeat]));self.store(pool)
  self.write(0x80096ccc,struct.pack('<I',MASK));self.write(ROUTE_INDEX,bytes(4))
  exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes();pristine=exe[0x800+0x426ac:0x800+0x426ac+68]
  self.write(PRISTINE,pristine);self.write(0x800526ac,pristine)
  self.write(SYMS['rivals_seed'],struct.pack('<2I',0x03e00008,0))
  self.write(0x8004b5dc,struct.pack('<3I',0x03e00008,0,0))
  counter=[0]
  def rand(uc,a,size,data):
   if a==0x8004b5dc:
    counter[0]+=1;uc.reg_write(r.UC_MIPS_REG_V0,counter[0]&31)
  self.u.hook_add(UC_HOOK_CODE,rand)
  self.call('rivals_refill')
  row=self.read(0x800526ac,17)
  for node in (7,12,15,16):self.assertEqual(row[node],pristine[node])
  return [v for i,v in enumerate(row) if i not in (7,12,15,16)]
 def test_added_pool_characters_resolve_campaign_route_ids(self):
  for obj,native in ((18,19),(19,20),(20,21),(21,22),(22,20)):
   self.assertEqual(set(self.route(1<<obj,0)),{native})
 def test_repeat_off_strictly_prevents_counterpart_even_with_small_pool(self):
  self.assertEqual(set(self.route((1<<5)|(1<<12),0)),{5})
 def test_repeat_on_allows_both(self):
  self.assertEqual(set(self.route((1<<5)|(1<<12),0x20)),{5,12})
 def lcg_routes(self,pool,repeat,runs):
  """Refill `runs` campaigns from BIOS-rand seeds; returns the filled 17-node rows."""
  self.write(SAVE+0x47,bytes([0x10|repeat]));self.store(pool)
  self.write(0x80096ccc,struct.pack('<I',MASK))
  exe=(ROOT/'extracted/USA/SLUS_011.59').read_bytes();pristine=exe[0x800+0x426ac:0x800+0x426ac+68]
  self.write(PRISTINE,pristine)
  self.write(SYMS['rivals_seed'],struct.pack('<2I',0x03e00008,0))
  self.write(0x8004b5dc,struct.pack('<3I',0x03e00008,0,0))
  state=[0]
  def rand(uc,a,size,data):                    # BIOS A0:2Fh
   state[0]=(state[0]*0x41C64E6D+0x3039)&0xffffffff
   uc.reg_write(r.UC_MIPS_REG_V0,state[0]>>16&0x7fff)
  self.u.hook_add(UC_HOOK_CODE,rand,begin=0x8004b5dc,end=0x8004b5dc)
  rng=random.Random(30);rows=[]
  for run in range(runs):
   route=run&3;state[0]=rng.getrandbits(32)
   self.write(0x800526ac,pristine);self.write(ROUTE_INDEX,bytes([route]))
   self.call('rivals_refill')
   rows.append(self.read(0x800526ac+route*17,17))
  return rows
 def test_clone_rule_gives_every_member_an_equal_chance(self):
  # User report 2026-10-30: dancers without a clone counterpart were ~1.4x as likely on later nodes.
  PATHS=[0x000FF,0x01C1F,0x01F07,0x1E307];RANDOM=[n for n in range(17) if not 0x19080>>n&1]
  partner={}
  for b,c in PAIRS:partner[b]=c;partner[c]=b
  user17=sum(1<<i for i in (0,1,2,3,4,5,7,8,9,10,12,13,14,15,16,17,18))
  for pool,repeat,runs in ((user17,0,2000),(POOLABLE,0,2000),(user17,0x20,1000)):
   rows=self.lcg_routes(pool,repeat,runs)
   members=sorted({v for row in rows for n in RANDOM for v in [row[n]]})
   for row in rows:
    for p in PATHS:
     v=[row[n] for n in RANDOM if p>>n&1]
     self.assertEqual(len(set(v)),7,('repeat on a path',list(row)))
     if not repeat:self.assertFalse(any(partner.get(x) in v for x in v),('counterpart on a path',list(row)))
   first=[row[0] for row in rows];later=[row[n] for row in rows for n in RANDOM[1:]]
   for picks,tolerance in ((first,.35),(later,.10)):
    expected=len(picks)/len(members)
    for m in members:
     self.assertLess(abs(picks.count(m)/expected-1),tolerance,(hex(pool),repeat,m,picks.count(m),round(expected)))
   if pool==POOLABLE:   # Burger Dog (object 22) is Hamm's route 20: with both pooled, Hamm gets one share.
    self.assertEqual(len(members),bin(POOLABLE&~(1<<22)).count('1'));self.assertIn(20,members)
class RivalsUI(unittest.TestCase):
 def setUp(self):
  self.u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);self.u.mem_map(0,0x200000)
  for name in ('Main Executable','Title and Options','CE Options Pages','CE Options Menus'):
   a,data=P.data[name];self.write(a,bytes(data))
  self.symbols=json.loads((ROOT/'BAG2_build/generated/controller_remapping/symbols.json').read_text())['rivals']
  self.calls=[]
  for address in (0x80096990,0x80095e90,0x8001f970):self.write(address,struct.pack('<2I',0x03e00008,0))
  def capture(uc,a,size,data):
   if a in (0x80096990,0x80095e90,0x8001f970):
    args=[uc.reg_read(getattr(r,'UC_MIPS_REG_A'+str(i))) for i in range(4)]
    sp=uc.reg_read(r.UC_MIPS_REG_SP)
    args+=list(struct.unpack('<5I',self.read(sp+16,20)))
    self.calls.append((a,args,self.read(0x80191ad5,1)[0]))
  self.u.hook_add(UC_HOOK_CODE,capture)
 write=Pool.write
 read=Pool.read
 def call(self,name,args):
  sp=0x801ff000
  self.u.reg_write(r.UC_MIPS_REG_SP,sp);self.u.reg_write(r.UC_MIPS_REG_RA,0x80010000)
  for i,v in enumerate(args[:4]):self.u.reg_write(getattr(r,'UC_MIPS_REG_A'+str(i)),v)
  for i,v in enumerate(args[4:]):self.write(sp+16+4*i,struct.pack('<I',v))
  self.u.emu_start(self.symbols[name],0x80010000,count=10000)
 def test_text_frame_and_cursor_align_only_rivals(self):
  for page,offset in ((5,28),(2,0),(0,0)):
   self.write(0x8009e58c,bytes([page]));self.write(0x80191ad5,b'\x02')
   args=[128,128,128,94,118,6,0,1,0x801e0000]
   self.call('CE_RivalsText',args)
   wanted=args[:];wanted[4]-=offset
   self.assertEqual(self.calls[-1][1],wanted)
   self.call('CE_RivalsFrame',[304,118,42,10,128,128,128,0])
   self.assertEqual(self.calls[-1][1][1],118-offset)
   self.call('CE_RivalsCursor',[1])
   self.assertEqual(self.calls[-1][2],1 if page==5 else 2)
   self.assertEqual(self.read(0x80191ad5,1),b'\x02')
 def test_disabled_pool_has_only_dim_text_and_repeat_remains_visible(self):
  self.write(0x8009e58c,b'\x05');self.write(SAVE+0x47,b'\x00')
  self.call('CE_RivalsText',[128,128,128,94,146,5,0,1,0])
  self.assertEqual(self.calls,[])
  self.call('CE_RivalsText',[96,96,96,94,146,5,0,1,0])
  self.assertEqual(self.calls[-1][1][4],118)
  self.call('CE_RivalsText',[128,128,128,94,118,5,0,1,0])
  self.assertEqual(self.calls[-1][1][4],90)
if __name__=='__main__':unittest.main()
