"""Native label export and guarded relocation plan for the existing Studio."""
import sys,json,struct
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
import bag2font as font
from lettering_font import studio_font,native_pixels
from hamm_studio import Plan
import burger_select as b

OUT=Path(__file__).parent
font.make_studio(font.DEFAULT_OUT,font.load_font(font.DEFAULT_OUT))
data=studio_font(font.load_font(font.DEFAULT_OUT))
pixels=native_pixels('Burger\nDog',data,177,48)
label=font.write_outputs(ROOT/'tools/assets/burger_dog/select_name_native',pixels,
                         font.lettering_palettes()['select'],(960,256),text='Burger\nDog',no_clut=True)
p=Plan(); name='CE Select Assets and Hooks'
# Both caves are in the reserved zero padding between existing text and the
# stage image at 800A9000. Refuse to overwrite an occupied/newly edited cave.
assert p.get(name,b.NATIVE_SETUP,0x180)==bytes(0x180)
setup=bytearray(p.get(name,b.SETUP,0x6c))
# Relocate the already edited setup without losing the page-31 fix. Its only
# internal address pair needing change is the label RECT pointer in a0.
found=0
for i in range(0,len(setup)-4,4):
    a,c=struct.unpack_from('<II',setup,i)
    if a>>16==0x3c04 and c>>16==0x2484:
        value=((a&65535)<<16)+((c&65535)-0x10000 if c&0x8000 else c&65535)
        if value==b.LABEL+12:
            v=b.NATIVE_LABEL+12
            struct.pack_into('<II',setup,i,0x3c040000|((v+0x8000)>>16),0x24840000|(v&65535));found+=1
assert found==1
identity=p.get(name,b.IDENTITY,0x40)
p.put(name,b.NATIVE_SETUP,setup,'Relocate Burger setup into verified free picker padding')
p.put(name,b.NATIVE_IDENTITY,identity,'Relocate unchanged Hamm identity alias into free picker padding')
p.jump('Main Executable',0x8002D9D4,b.NATIVE_SETUP,why='Native-resolution name setup')
p.jump('Select Extension',0x800A211C,b.NATIVE_IDENTITY,why='Relocated unchanged Burger-to-Hamm alias')
assert len(label)==4340 and b.NATIVE_LABEL+len(label)<=b.ART
# Exact guarded replacement covers only the free tail of the stage card,
# obsolete helpers, and previous label. Portrait begins at 800BB000.
p.put(name,b.NATIVE_LABEL,label,'177x48 outline rasterization (180x48 padded TIM)',False)
plan=dict(components=p.changes)
(OUT/'studio_plan.json').write_text(json.dumps(plan,indent=2)+'\n')
print('Studio regenerated; native label exported; guarded plan saved. Import with BAG2CE_NativeLabel.java.')
