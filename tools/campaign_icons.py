"""Compile/import campaign icon C and pack its C bitmap into build copies."""
import json,struct,sys,hashlib
from pathlib import Path
from hamm_studio import Plan,request
from controller_remapping import compile_unit
from c_assets import compile_source
from bag2icons import child
ROOT=Path(__file__).resolve().parents[1]
WORK=ROOT/'BAG2_build/generated/hamm/campaign_icons'
CODE,TABLE,BRIDGE=0x80048560,0x80048410,0x8002D9DC
ROSTER_MAP_ICON=0x8005FE90   # first routine of tools/roster.py (test_port_registry checks it); absolute, the relink keeps it
# Pinky's record: the table is full (live code follows it), so it is the last free word after the
# C code, read as TABLE + 118*4 (campaign_icons.c PINKY_RECORD). Her diamond sits beside the
# hamburger in the extended sheet rows (decomp/pinky/assets/campaign_icon.c).
PINKY_RECORD,PINKY_INDEX,CODE_END=0x800485E8,118,0x800485EC
# Gas-O's record (campaign value 22) is the word before Pinky's, 800485E4 = TABLE + 117*4, which the
# compacted CE_CampaignMapIcon left free (2026-10-29); his G sits beside her diamond.
GASO_RECORD,GASO_INDEX=0x800485E4,117
# Keep native 35x21 sprite records. Port icons take the native button frame (user report 2026-11-10:
# Hamm's burger and the other port icons lacked the rounded corners the CSS shows). Every native map
# icon shares one frame: transparent corner pixels (indices 0/1, both 0x0000), a soft grey rim and
# face index 0xD (7BBD). The retail blank cell at sheet (216,21) (extracted BUST2.BIN row 93 child 0;
# built archives put Frida there) is that frame alone. Where it is not face, the frame pixel wins;
# inside, the port pixel stays, and plain face pixels (0xE/0xF, 7BDE/7FFF) joined to the rim become
# 0xD so the face matches the natives while white parts of a glyph stay white. Replaces the
# 2026-11-03 hard radius-3 clip of a 32x18 face (the art now comes from the CSS cell's face without
# its drop shadow, tools/pinky_campaign_icon.py).
FACE,FRAME_CELL=0xD,(216,21)
FRIDA_CELL=(132,28,44,28)   # Select_Icon_UV[18], Frida's CSS cell

def native_frame_template(w=35,h=21):
 tim=child(child((ROOT/'extracted/USA/BUST2.BIN').read_bytes(),93),0);px=tim[128:];x0,y0=FRAME_CELL
 return bytes((px[(y0+y)*128+(x0+x)//2]>>(((x0+x)&1)*4))&15 for y in range(h) for x in range(w))

def native_frame(pixels,w=35,h=21,template=None):
 """35x21 CLUT-row-0 indices -> the same icon inside the native button frame."""
 assert len(pixels)==w*h
 t=template or native_frame_template(w,h);out=bytearray(pixels)
 inside=lambda i:t[i]==FACE
 todo=[i for i in range(w*h) if inside(i) and out[i] in (0xE,0xF) and any(
     not(0<=x<w and 0<=y<h) or not inside(y*w+x)
     for x,y in ((i%w-1,i//w),(i%w+1,i//w),(i%w,i//w-1),(i%w,i//w+1)))]
 seen=set(todo)
 while todo:
  i=todo.pop();out[i]=FACE;x,y=i%w,i//w
  for nx,ny in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
   j=ny*w+nx
   if 0<=nx<w and 0<=ny<h and j not in seen and inside(j) and out[j] in (0xE,0xF):
    seen.add(j);todo.append(j)
 for i in range(w*h):
  if not inside(i):out[i]=t[i]
 return bytes(out)

def frame_sheet_icon(pixels,x,y,w=35,h=21,template=None):
 """4bpp build-copy edit. All pixels outside this icon and every CLUT stay exact."""
 cell=bytes((pixels[(y+dy)*128+(x+dx)//2]>>(((x+dx)&1)*4))&15 for dy in range(h) for dx in range(w))
 framed=native_frame(cell,w,h,template)
 for dy in range(h):
  for dx in range(w):
   off=(y+dy)*128+(x+dx)//2;shift=((x+dx)&1)*4
   pixels[off]=(pixels[off]&~(15<<shift))|(framed[dy*w+dx]<<shift)
# The map's route-node read (blink) follows the icon bridge call. Its lui in the call's delay
# slot made tools/relayout.py treat v0 as the call's result, so the read kept the pre-relink
# g_RouteNode (blink on the wrong node, 2026-10-29): the lui now follows the call.
BLINK_SITE,BLINK_OLD,BLINK_NEW=0x80034768,bytes.fromhex('0680023c00000000'),bytes.fromhex('000000000680023c')

def compiled():
 code,symbols=compile_unit('decomp/main_executable/readable/campaign_icons.c',CODE,dict(NativeLoad=0x800302cc,Roster_MapIcon=ROSTER_MAP_ICON))
 bridge,_=compile_unit('decomp/main_executable/readable/campaign_icon_bridge.c',BRIDGE,dict(CE_CampaignMapIcon=symbols['CE_CampaignMapIcon']))
 assert symbols['CE_CampaignMapIcon']==CODE and len(code)<=140 and len(bridge)<=44
 assets=compile_source(ROOT/'decomp/hamm/assets/campaign_icon.c')
 assets.update(compile_source(ROOT/'decomp/pinky/assets/campaign_icon.c'))
 assets.update(compile_source(ROOT/'decomp/gaso/assets/campaign_icon.c'))
 assert TABLE+PINKY_INDEX*4==PINKY_RECORD and TABLE+GASO_INDEX*4==GASO_RECORD and CODE+len(code)<=GASO_RECORD
 original=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
 table=original[0x800+0x469fc:0x800+0x469fc+76]+assets['campaign_hamm_rect']
 return code,bridge+bytes(44-len(bridge)),table,symbols,assets

def make():
 p=Plan();code,bridge,table,symbols,assets=compiled();name='Main Executable'
 receipt=WORK/'imported.json';prior=json.loads(receipt.read_text()) if receipt.exists() else None
 original=(ROOT/'extracted/USA/SLUS_011.59').read_bytes()
 old_bridge=bytes.fromhex('0700601013000124030061160c00612e0800e0030d00132402002014000000000c0013240800e00300000000')
 def put(address,data,old,why,code=True):
  current=p.get(name,address,len(data))
  if current!=data:
   assert current==old,f'Independent campaign icon edit at {address:08X}'
   p.put(name,address,data,why,code)
 for address,data,key in ((CODE,code+bytes(GASO_RECORD-CODE-len(code)),'code'),(TABLE,table,'table')):
  old=(bytes.fromhex(prior[key]) if prior else original[0x800+address-0x80010000:])[:len(data)]
  put(address,data,old,'Compiled C campaign map '+key,key!='table')
 put(BRIDGE,bridge,bytes.fromhex(prior['bridge']) if prior else old_bridge,'Native map register bridge')
 put(PINKY_RECORD,assets['campaign_pinky_rect'],bytes(4),'Pinky map record (index 118)',False)
 put(GASO_RECORD,assets['campaign_gaso_rect'],bytes(4),'Gas-O map record (index 117)',False)
 put(BLINK_SITE,BLINK_NEW,BLINK_OLD,'Route-node read after the bridge call (relinkable lui)')
 for address,old,target in ((0x80034704,0x3c028005,TABLE),(0x80034868,0x3c028005,TABLE+3),(0x800349f4,0x3c028005,TABLE),(0x80034bb0,0x3c028005,TABLE+3)):
  lo=struct.unpack('<I',p.get(name,address+4,4))[0]
  oldlo=(lo&0xffff0000)|(0x69ff if target==TABLE+3 else 0x69fc)
  hi=(old&0xffff0000)|((target+0x8000)>>16&65535)
  newlo=(lo&0xffff0000)|(target&65535)
  put(address,struct.pack('<2I',hi,newlo),struct.pack('<2I',old,oldlo),'Complete map table and matching height base')
 hook=0x0c000000|(symbols['CE_CampaignMapUpload']>>2)&0x3ffffff
 old_hook=0x0c000000|(prior['symbols']['CE_CampaignMapUpload']>>2)&0x3ffffff if prior else 0x0c00c0b3
 put(0x80032384,struct.pack('<I',hook),struct.pack('<I',old_hook),'Shared sheet upload and virtual UV origin')
 WORK.mkdir(parents=True,exist_ok=True)
 (WORK/'plan.json').write_text(json.dumps(p.changes,indent=2))
 (WORK/'next.json').write_text(json.dumps(dict(code=(code+bytes(GASO_RECORD-CODE-len(code))).hex(),bridge=bridge.hex(),table=table.hex(),symbols=symbols),indent=2))
 return p

def install_assets(archive,exe):
 at=lambda a:0x800+a-0x80010000
 current=exe[at(BRIDGE):at(BRIDGE)+44]
 if current[:4]==bytes.fromhex('07006010'):return archive,None
 code,bridge,table,symbols,assets=compiled()
 if current!=bridge or exe[at(CODE):at(CODE)+len(code)]!=code or exe[at(TABLE):at(TABLE)+80]!=table:
  raise ValueError('Campaign icon C differs from Studio import; sync campaign_icons.py first')
 canonical=child(child(archive,93),0);prefix=bytearray(assets['campaign_hamm_prefix'])
 for who,record in (('pinky',PINKY_RECORD),('gaso',GASO_RECORD)):
  if exe[at(record):at(record)+4]!=assets[f'campaign_{who}_rect']:
   raise ValueError(f'{who} campaign map record differs from Studio import; sync campaign_icons.py first')
  px,py,pw,ph=assets[f'campaign_{who}_rect'];py=((200+py)&255)-176   # virtual V origin 200: V 232 -> sheet row 176 = prefix row 0
  for y in range(ph):
   for x in range(pw):
    v=assets[f'campaign_{who}_pixels'][y*pw+x];o=(py+y)*128+(px+x)//2;shift=((px+x)&1)*4
    assert not prefix[o]>>shift&15,f'{who} icon overlaps the extended sheet'
    prefix[o]|=v<<shift
 frame=native_frame_template()
 import pinky_campaign_icon
 frida=native_frame(pinky_campaign_icon.pixels(FRIDA_CELL),template=frame)
 frame_sheet_icon(prefix,0,0,template=frame)        # Hamm
 frame_sheet_icon(prefix,36,0,template=frame)       # Pinky
 frame_sheet_icon(prefix,72,0,template=frame)       # Gas-O
 prefix=bytes(prefix)
 assert len(prefix)==3072 and canonical[20:116]==assets['campaign_common_clut']
 def extended(tim):
  assert tim[:8]==canonical[:8] and tim[20:116]==assets['campaign_common_clut']
  assert struct.unpack_from('<I4H',tim,116)==(7180,960,200,64,56)
  pixels=bytearray(tim[128:])
  # Frida's cell in every copy of this sheet: her CSS face (no drop shadow) in the native frame, as the
  # other ports (2026-11-11). build_stage_select.map_icon, inside her model generator, resized the
  # whole cell with its shadow; its output stays as generated and is replaced here.
  for y in range(21):
   for x in range(35):
    o=(21+y)*128+(216+x)//2;shift=((216+x)&1)*4
    pixels[o]=(pixels[o]&~(15<<shift))|(frida[y*35+x]<<shift)
  return tim[:116]+struct.pack('<I4H',10252,960,176,64,80)+prefix+pixels
 out=bytearray(archive);changed=[]
 from build_frida_model import dfs,kids
 for row in range(int.from_bytes(archive[4:8],'little')):
  pkg=child(archive,row)
  if pkg[:4]!=b'DFS_':continue
  parts=kids(pkg)
  if not parts or parts[0][:8]!=canonical[:8] or len(parts[0])!=len(canonical):continue
  if parts[0][116:128]!=canonical[116:128]:continue
  parts[0]=extended(parts[0]);blob=dfs(parts)
  end=(len(out)+2047)&~2047;out+=bytes(end-len(out))
  struct.pack_into('<II',out,8+row*8,end,len(blob));out+=blob;changed.append(row)
 assert 93 in changed and 46 in changed
 out+=bytes((-len(out))%2048)
 sources=('decomp/main_executable/readable/campaign_icons.c',
          'decomp/main_executable/readable/campaign_icon_bridge.c',
          'decomp/hamm/assets/campaign_icon.c','decomp/pinky/assets/campaign_icon.c',
          'decomp/gaso/assets/campaign_icon.c','tools/campaign_icons.py','tools/pinky_campaign_icon.py')
 return bytes(out),dict(rows=changed,sha256=hashlib.sha256(prefix).hexdigest(),
     source_sha256={name:hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in sources},
     code_sha256=hashlib.sha256(code+bridge+table).hexdigest(),
     icon_frame=dict(cell=list(FRAME_CELL),face=FACE),
     sprite=[0,232,35,21],pinky_sprite=list(assets['campaign_pinky_rect']),
     gaso_sprite=list(assets['campaign_gaso_rect']),virtual_origin=200,upload=[960,176,64,80])

if __name__=='__main__':
 p=make()
 if '--apply' in sys.argv:
  for name,changes in p.changes.items():
   path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
   print(request('patch_bytes',project='BAG2CE_Studio',path=path,changes=json.dumps([{k:v for k,v in q.items() if k!='reason'} for q in changes])))
   import time
   for attempt in range(8):
    try:
     print(request('save_program',project='BAG2CE_Studio',path=path));break
    except RuntimeError as error:
     if 'PROGRAM_BUSY' not in str(error) or attempt==7:raise
     time.sleep(.5)
  (WORK/'imported.json').write_bytes((WORK/'next.json').read_bytes())
 print('Prepared',sum(map(len,p.changes.values())),'guarded campaign icon edits')
