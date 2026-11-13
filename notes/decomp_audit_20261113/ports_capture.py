"""Read-only evidence capture. Run from task checkout; --root names primary inputs."""
import argparse,hashlib,json,struct,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
sys.path.insert(0,str(ROOT/'tools/ollama'))
from mips_tools import Exe
p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=Path('C:/Bust a Groove 2 CE'));a=p.parse_args()
sha=lambda b:hashlib.sha256(b).hexdigest()
paths={ 'retail':a.root/'extracted/USA/SLUS_011.59', 'prelink':a.root/'BAG2_build/candidate/prelink/SLUS_011.59','linked':a.root/'BAG2_build/candidate/files/SLUS_011.59'}
ranges={'mode_loader':(0x8002A6C0,0x8002A798),'dbi_installer':(0x8001F7E0,0x8001F86C),'dbi_magic':(0x8001F884,0x8001F89C),'fever':(0x800313EC,0x800316EC),'scene_entry':(0x80033324,0x80033468),'clip_helpers':(0x800123E8,0x800124E4),'camera_append':(0x800140EC,0x80014124)}
report={'inputs':{},'ranges':{}}
for name,path in paths.items():
 data=path.read_bytes();report['inputs'][name]={'path':str(path),'sha256':sha(data)};x=Exe(path)
 for label,(start,end) in ranges.items():
  raw=data[0x800+start-0x80010000:0x800+end-0x80010000]
  report['ranges'].setdefault(label,{})[name]={'start':hex(start),'end_exclusive':hex(end),'sha256':sha(raw)}
  if name in ('retail','prelink'):
   out=[]
   for addr in range(start,end,4):
    m,o,_=x.decode(addr);out.append(f'{addr:08X} {x.word(addr):08X} {m} {o}')
   (HERE/f'ports_{label}_{name}.txt').write_text('\n'.join(out)+'\n')
for label,(start,end) in ranges.items():
 vals=[]
 for path in paths.values():
  data=path.read_bytes();vals.append(data[0x800+start-0x80010000:0x800+end-0x80010000])
 report['ranges'][label]['retail_equals_prelink']=vals[0]==vals[1]
 report['ranges'][label]['retail_equals_linked']=vals[0]==vals[2]
 report['ranges'][label]['retail_vs_prelink_changed_words']=[hex(start+i) for i in range(0,end-start,4) if vals[0][i:i+4]!=vals[1][i:i+4]]
(HERE/'ports_byte_audit.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))

def children(blob):
 if blob[:4] not in (b'DF2_',b'DFS_'): return []
 n=struct.unpack_from('<I',blob,4)[0]
 return [blob[o:o+sz] for o,sz in [struct.unpack_from('<II',blob,8+i*8) for i in range(n)]]
def dbis(blob):
 if blob[:4]==b'DBI_': return [blob]
 return [d for c in children(blob) for d in dbis(c)]
archives={n:(a.root/rel).read_bytes() for n,rel in [('retail_archive','extracted/USA/BUST2.BIN'),('prelink_archive','BAG2_build/candidate/prelink/BUST2.BIN')]}
report['archives']={n:sha(b) for n,b in archives.items()}
report['hiro']=[]
sys.path.insert(0,str(ROOT/'tools'))
import hiro_jp,stage_bonus_bridge
for name,blob in archives.items():
 rows=children(blob)
 for row,child,base in hiro_jp.OVERLAYS:
  d=children(rows[row])[child];size,bss=struct.unpack_from('<II',d,4);body=d[12:12+size]
  item={'input':name,'row':row,'base':hex(base),'body_size':size,'bss_size':bss,'dbi_sha256':sha(d),'routine_words':[hex(struct.unpack_from('<I',body,i)[0]) for i in range(hiro_jp.ROUTINE,hiro_jp.RETURN+16,4)]}
  if name=='retail_archive':
   expected=hiro_jp.smoke_overlay(d,base)
   actual=children(children(archives['prelink_archive'])[row])[child]
   item['prelink_matches_generator_exactly']=expected==actual
  report['hiro'].append(item)
report['bonus_bridge']=[]
for row in (41,49,150,210,230,152,591,599):
 ds=dbis(children(archives['prelink_archive'])[row])
 matches=[]
 for d in ds:
  body=d[12:];at=stage_bonus_bridge.ADDRESS-0x801DB1B8
  if body[at:at+len(stage_bonus_bridge.CODE)]==stage_bonus_bridge.CODE:matches.append(sha(d))
 report['bonus_bridge'].append({'row':row,'dbi_count':len(ds),'exact_prelink_bridge_matches':matches})
(HERE/'ports_byte_audit.json').write_text(json.dumps(report,indent=2)+'\n')
print('Hiro exact generator:',[x.get('prelink_matches_generator_exactly') for x in report['hiro'][:4]])
print('Bridge:',[(x['row'],len(x['exact_prelink_bridge_matches'])) for x in report['bonus_bridge']])

retail_stage_row=struct.unpack_from('<H',paths['retail'].read_bytes(),0x800+0x80056958-0x80010000)[0]
d=dbis(children(archives['retail_archive'])[retail_stage_row])[0]
x=Exe.__new__(Exe);x.base=0x801DB1B8;x.text=d[12:]
out=[]
for addr in range(0x801DC8E0,0x801DC904,4):
 m,o,_=x.decode(addr);out.append(f'{addr:08X} {x.word(addr):08X} {m} {o}')
(HERE/'ports_native_heat_bonus_fragment.txt').write_text('\n'.join(out)+'\n')
report['native_bonus_fragment']={'row':retail_stage_row,'start':'0x801dc8e0','end_exclusive':'0x801dc904','dbi_sha256':sha(d),'equals_bridge_first_36_bytes':d[12+0x801DC8E0-x.base:12+0x801DC904-x.base]==stage_bonus_bridge.CODE[:36]}
# Pinned Studio hooks, existing generated/guarded binary owners are retained.
x=Exe(paths['prelink'])
for label,start,end in [('hamm_fever',0x80038D64,0x80038D8C),('frida_fever',0x8004AA70,0x8004AA98)]:
 out=[]
 for addr in range(start,end,4):
  m,o,_=x.decode(addr);out.append(f'{addr:08X} {x.word(addr):08X} {m} {o}')
 (HERE/f'ports_{label}_prelink.txt').write_text('\n'.join(out)+'\n')
(HERE/'ports_byte_audit.json').write_text(json.dumps(report,indent=2)+'\n')
assert report['native_bonus_fragment']['equals_bridge_first_36_bytes']
assert all(x['prelink_matches_generator_exactly'] for x in report['hiro'] if 'prelink_matches_generator_exactly' in x)
assert all(len(x['exact_prelink_bridge_matches'])==1 for x in report['bonus_bridge'])

assert report['ranges']['mode_loader']['retail_vs_prelink_changed_words']==['0x8002a6c4','0x8002a778']
assert report['ranges']['dbi_installer']['retail_equals_prelink']
assert report['ranges']['dbi_installer']['retail_equals_linked']
assert report['ranges']['dbi_magic']['retail_equals_prelink']

# Fixed guards pin the reviewed mode-loader bytes, not merely two arbitrary inputs.
for name,expected in [('retail',0x358C5068),('prelink',0x358C9068)]:
 x=Exe(paths[name])
 assert x.word(0x8002A6C4)==expected and x.word(0x8002A778)==expected
# Manifest only: inherited authored sources count as existing coverage, not new decomp.
report['existing_source_manifest']={}
for pattern in ('decomp/main_executable/c_build/*.c','decomp/*/overlay/*.c','decomp/frida_stage/readable/*.c','decomp/hiro/*.c','decomp/pinky/stage/*.c'):
 for path in sorted(ROOT.glob(pattern)):
  report['existing_source_manifest'][path.relative_to(ROOT).as_posix()]=sha(path.read_bytes())
(HERE/'ports_byte_audit.json').write_text(json.dumps(report,indent=2)+'\n')

# Stable text artifacts across Windows and Unix.
for path in HERE.glob("ports*"):
 if path.suffix in (".txt", ".json", ".md", ".py"):
  path.write_bytes(("\n".join(line.rstrip() for line in path.read_text().splitlines())+"\n").encode())
