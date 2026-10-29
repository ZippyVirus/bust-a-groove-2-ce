import sys,struct,json
from pathlib import Path
sys.path.insert(0,'tools')
import frida_stage_ovl as ov
from capstone import *
cs=Cs(CS_ARCH_MIPS,CS_MODE_MIPS32|CS_MODE_LITTLE_ENDIAN)
w=json.loads(Path('BAG2_build/generated/ghidra/workspace.json').read_text())
for c in w['components']:
 if c['name'] in ('Game Flow','Main Executable','Frida - Stage'):
  b=Path(c['baseline']).read_bytes(); base=int(c['base'],16)
  spans={'Game Flow':[(0x8009c8b0,0x8009cd90)],'Main Executable':[(0x80013d70,0x80013e90),(0x80017998,0x80017b50)],'Frida - Stage':[]}[c['name']]
  for start,end in spans:
   print('\n',c['name'])
   for i in cs.disasm(b[start-base:end-base],start):print(f'{i.address:08X} {i.bytes.hex()} {i.mnemonic:8} {i.op_str}')
full,bss,t,rep=ov.build();print(json.dumps(rep['camera']));Path('notes/frida_intro_fixes/ported_stage.bin').write_bytes(full)
from build_frida_stage import kids,entry
banks={'BAG1':kids(Path('extracted/BAG1_USA/STAGEE/ST_FRIE.DFS').read_bytes())[1],'BAG2':kids(entry(Path('extracted/USA/BUST2.BIN').read_bytes(),234))[1]}
for name,b in banks.items():
 n=struct.unpack_from('<I',b,4)[0]; ts=struct.unpack_from(f'<{n}I',b,8);k=n//3
 print(name,'SEDT',n,ts)
 for i in range(k):
  t=ts[2*k+i];cnt=struct.unpack_from('<I',b,t)[0]; print(' bank',i,'ids',[hex(struct.unpack_from('<H',b,t+4+8*j)[0]) for j in range(cnt)])
# Locate loads/stores of projection global in original games.
for name,p,addr in [('BAG1','extracted/BAG1_USA/SCUS_942.63',0x800774e0),('BAG2','extracted/USA/SLUS_011.59',0x8006ee84)]:
 b=Path(p).read_bytes()[0x800:];print(name,'projection refs')
 for o in range(0,len(b)-4,4):
  word=struct.unpack_from('<I',b,o)[0]
  if word&65535==addr&65535:
   for ins in cs.disasm(b[max(0,o-12):o+12],0x80010000+max(0,o-12)):print(f'{ins.address:08X} {ins.mnemonic} {ins.op_str}')
