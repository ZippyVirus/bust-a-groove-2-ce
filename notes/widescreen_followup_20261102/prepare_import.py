"""Prepare only owned menu allocations and references, guarding the full prior export."""
import copy,hashlib,json,struct,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]; OUT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
import widescreen as w
import controller_remapping as remap
from hamm_studio import Plan

before=json.loads((ROOT/'patches/ghidra/edits.json').read_text())
p,wide=w.plan_menu()
old=json.loads(remap.RECEIPT.read_text())
current=p.get(w.MENUS,0x800A0A00,0x600)
assert hashlib.sha256(current).hexdigest()==old['rivals_sha256']
code,sym=remap.compile_unit('tools/options_menus/rivals_menu.c',0x800A0A00,
    dict(NativeFrame=0x80096990,NativeCursor=0x80095E90,NativeText=0x8001F970),first='.text.rivals_frame')
assert len(code)<=0x600 and sym['CE_RivalsFrame']==0x800A0A00
p.put(w.MENUS,0x800A0A00,code+bytes(0x600-len(code)), 'Native boolean popup order in Rivals',True)
old_sym=old['symbols']['rivals']
for name in (w.MENUS,w.PAGES):
    base,data=p.data[name]
    for off in range(0,len(data)-3,4):
        address=base+off
        if name==w.MENUS and 0x800A0A00<=address<0x800A1000: continue
        word=struct.unpack_from('<I',data,off)[0]
        if word>>26 in (2,3):
            target=0x80000000|((word&0x3ffffff)<<2)
            for label in ('CE_RivalsFrame','CE_RivalsText','CE_RivalsCursor'):
                if target==old_sym[label] and target!=sym[label]:
                    p.jump(name,address,sym[label],word>>26==3,'Relocate owned Rivals call: '+label)
        if word==old_sym['CE_RepeatRivalsLabel']:
            p.word(name,address,sym['CE_RepeatRivalsLabel'],'Relocate owned Repeat Rivals label')
old['sources']['tools/options_menus/rivals_menu.c']=hashlib.sha256((ROOT/'tools/options_menus/rivals_menu.c').read_bytes()).hexdigest()
old['rivals_sha256']=hashlib.sha256(p.get(w.MENUS,0x800A0A00,0x600)).hexdigest()
old['symbols']['rivals']=sym
after=copy.deepcopy(before)
for component in after['components']:
    name=component['name']
    if name not in p.changes: continue
    spec=next(c for c in p.m['components'] if c['name']==name)
    baseline=Path(spec['baseline']).read_bytes(); desired=bytes(p.data[name][1])
    changes=[]; i=0
    while i<len(baseline):
        if baseline[i]==desired[i]: i+=1; continue
        j=i
        while j<len(baseline) and baseline[j]!=desired[j]: j+=1
        changes.append(dict(offset=i,old=baseline[i:j].hex(),new=desired[i:j].hex())); i=j
    component['changes']=changes
plan=dict(before=before,after=after,changes=p.changes,wide_receipt=wide,remap_receipt=old,
          menu_symbols={k:f'{v:08X}' for k,v in sym.items() if k.startswith('CE_')},
          source_hashes={n:hashlib.sha256((ROOT/n).read_bytes()).hexdigest() for n in
            ('tools/options_menus/widescreen_menu.c','tools/options_menus/rivals_menu.c','tools/options_menus/options_style.h')})
(OUT/'import_plan.json').write_text(json.dumps(plan,indent=2)+'\n')
print({name:len(changes) for name,changes in p.changes.items()})
