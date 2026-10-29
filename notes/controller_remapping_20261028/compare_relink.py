import sys,json,struct
from pathlib import Path
sys.path.insert(0,'tools');import relayout as R
m,o,mods=R.load({n:'BAG2_build/candidate/prelink/'+n for n in ('SLUS_011.59','BUST2.BIN')});s=json.loads(Path('BAG2_build/generated/controller_remapping/symbols.json').read_text());b=s['bindings']
control=[]
for n,base,raw in mods:
 d=bytearray(raw)
 def word(a,v):struct.pack_into('<I',d,a-base,v)
 def j(a,t,link=False):word(a,(0x0c000000 if link else 0x08000000)|((t>>2)&0x3ffffff))
 if n=='CE Options Menus':
  d[0x2000:0x3f00]=bytes(0x1f00);j(0x800a0000,b['PreviousUpdate']);j(0x800a0010,b['PreviousDispatch'])
 if n=='Title and Options':j(0x80092864,b['PreviousPopup'],True)
 if n=='CE Options Pages':word(0x8009e5c8,0x8009e6be);d[0x8009e627-base]=1
 control.append((n,base,d))
p=R.Program(mods);x,_=R.relink(p,R.all_flows(p));p=R.Program(control);y,_=R.relink(p,R.all_flows(p))
for n,base,d in mods:
 if n not in ['CE Options Menus','Title and Options','CE Options Pages']:
  diff=[(hex(base+i),x[n][i:i+4].hex(),y[n][i:i+4].hex()) for i in range(0,len(d)-3,4) if x[n][i:i+4]!=y[n][i:i+4]]
  if diff:print(n,diff[:40])
