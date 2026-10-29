"""Reviewable guarded corrections, applied to existing Studio programs only."""
import argparse,json,struct,sys,time,math
from pathlib import Path
sys.path[:0]=['tools','notes/hamm_port']
from hamm_studio import Plan,request
from frida_extasm import ExtAssembler
import bag1_stage_presentation as shared
import build_options_menus as options
from bag2font import children
from tim2png import c16

p=Plan();MAIN='Main Executable';STAGE='Hamm - Stage';MENUS='CE Options Menus'
def asm(address,source):
    a=ExtAssembler(address);a.add(source);return a.finish()
def fresh(name,address,data,reason):
    # No arbitrary existing edits may be overwritten in newly allocated caves.
    old=p.get(name,address,len(data))
    manifest=next(c for c in p.m['components'] if c['name']==name)
    baseline=Path(manifest['baseline']).read_bytes();at=address-int(manifest['base'],16)
    assert old==baseline[at:at+len(data)] or old==data,(name,hex(address),'edited allocation')
    p.put(name,address,data,reason)

# Shared camera presentation fits checked zero padding below all active
# camera, stage animation and native stack reservations.
for address,code in shared.compile_helpers().items():
    base,data=p.data[STAGE]
    assert not any(Path(next(c['baseline'] for c in p.m['components'] if c['name']==STAGE)).read_bytes()[address-base:address-base+len(code)])
    fresh(STAGE,address,code,'Shared BAG1 framing/countdown')
wrapper=asm(shared.WRAPPER,f'''
 addiu sp, sp, -24
 sw ra, 16(sp)
 jal {shared.FRAMING}
 nop
 jal {shared.READY}
 nop
 lw ra, 16(sp)
 j 0x801df528
 addiu sp, sp, 24
''')
fresh(STAGE,shared.WRAPPER,wrapper,'Run shared presentation before original Hamm director')
p.word(MAIN,0x80039740,0x0C000000|(shared.WRAPPER>>2)&0x3FFFFFF,'Install shared Hamm camera pre-hook')

# The old seconds-minus-four convention stops XA at 6780, six frames before
# the JP chart ends at 6786. Preserve the full 2185-sector song instead.
p.put(MAIN,0x80048CB0+27*2,struct.pack('<H',math.ceil(2185/18.75)),
      'Full Japanese Hamm XA, with enough clock for chart completion',False)

# Use the native text-only loading path for either ported character in VS.
# Native campaign-map rendering still checks the real game type, so it stays
# absent. Actual game type, CPU input and winner judgement never change.
helper=0x800483AC
code=asm(helper,'''
 lui v0, 0x8006
 lh v0, -0x195c(v0)
 li t6, 2
 bne v0, t6, done
 nop
 lui t8, 0x8009
 lbu t9, -0x5ce8(t8)
 lbu t8, -0x5ce7(t8)
 andi t6, t9, 31
 bne t6, zero, second
 srl t7, t9, 5
 addiu t7, t7, -2
 sltiu t7, t7, 4
 bne t7, zero, text_only
 nop
second:
 andi t6, t8, 31
 bne t6, zero, done
 srl t7, t8, 5
 addiu t7, t7, -2
 sltiu t7, t7, 4
 beq t7, zero, done
 nop
text_only:
 li v0, 1
done:
 jr ra
 move v1, v0
''')
assert len(code)<=200
fresh(MAIN,helper,code,'VS presentation mode by proper portrait availability')
for site in [0x80033354,0x800334B8]:
    p.put(MAIN,site,asm(site,f'jal {helper}\nnop'),'Skip incompatible VS portrait upload/drawing')
site=0x800345C4
p.put(MAIN,site,asm(site,f'''
 jal {helper}
 nop
 li s2, 1
 bne v0, s2, 0x80034d84
 sltiu v0, v1, 3
'''),'Native Japanese-style names / VS / NOW LOADING, without campaign map')

# Compile the reviewed menu source, preserving asset and baseline allocations.
desired=options.extension('menus.c');base,current=p.data[MENUS]
start=None
for off in range(0,0x3F00+4,4):
    changed=off<0x3F00 and current[off:off+4]!=desired[off:off+4]
    if changed and start is None:start=off
    if start is not None and not changed:
        p.put(MENUS,base+start,desired[start:off],'Retail Options heading geometry/modulation');start=None

# Keep the source assets intact. Map their CLUT entries to colors from the
# retail title's first CLUT, retaining transparency and supplied glyph pixels.
retail=children((Path('extracted/USA/BUST2.BIN')).read_bytes())
native=struct.unpack_from('<16H',children(retail[11])[1],20)
for page,name in options.NAMES.items():
    pointer=struct.unpack_from('<I',desired,0x3F00+page*8)[0]
    source=struct.unpack_from('<16H',desired,pointer-base+20)
    greens=[c16(v)[1] for v in source if v]
    low,high=min(greens),max(greens)
    def nearest(v):
        if not v:return 0
        # Match outline and fill roles, not RGB distance between the old
        # saturated-yellow ramp and the retail desaturated yellow ramp.
        step=round((c16(v)[1]-low)*7/(high-low)) if high>low else 7
        return native[8+step]
    palette=struct.pack('<16H',*[nearest(v) for v in source])
    p.put(MENUS,pointer+20,palette,'Exact retail Options title colors: '+name,False)

out=Path('notes/port_regressions_20261024/workspace_plan.json')
out.write_text(json.dumps(p.changes,indent=2)+'\n')
print('Plan:',out,sum(map(len,p.changes.values())),'guarded regions')
if '--apply' in sys.argv:
    for name,changes in p.changes.items():
        component=next(c for c in p.m['components'] if c['name']==name)
        for change in changes:
            for attempt in range(6):
                try:
                    print(request('patch_bytes',project='BAG2CE_Studio',path=component['project_path'],
                        changes=json.dumps([{k:v for k,v in change.items() if k!='reason'}])));break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt==5:raise
                    time.sleep(.5)
        for attempt in range(3):
            try:
                print(request('save_program',project='BAG2CE_Studio',path=component['project_path']));break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt==2:raise
                time.sleep(.5)
