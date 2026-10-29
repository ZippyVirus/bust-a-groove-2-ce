"""Convert the user's complete word artwork into existing native TIM slots.

Keep the frozen generator inputs and every unrelated Studio edit intact.
"""
import sys,json,struct,shutil
from pathlib import Path
import numpy as np
from PIL import Image,ImageFilter
sys.path.insert(0,'tools')
import bag2font as f
from hamm_studio import Plan
from lettering_font import options_quantize
from bag2font_vectors import quantize

HERE=Path(__file__).resolve().parent
SOURCES=dict(tweaks='94764a74-c246-4a48-93b0-468d62e134b6',debug='090114c5-3183-4f82-909b-16d4fa515558',soundtrack='74e56342-96aa-4cbd-95ae-d97affdf101e',rivals='792f26a6-d7ef-46dd-982e-4df7862ade9f',burger_dog='6645f104-614d-4a38-9b92-74545007a1f5')

def pixels(name,options):
    src=Path('C:/Users/NinSe/AppData/Local/Temp')/('codex-clipboard-'+SOURCES[name]+'.png')
    target=Path('tools/assets/supplied_words')/(name+'.png');target.parent.mkdir(exist_ok=True)
    if src.exists() and not target.exists():shutil.copy2(src,target)
    im=Image.open(target).convert('RGBA');im=im.crop(im.getbbox())
    # Separate the two ink roles before downsampling so hidden RGB and the
    # background cannot create dark fringes or sever thin letter strokes.
    a=np.asarray(im,dtype=float);alpha=a[:,:,3]/255
    fill=(a[:,:,0]+a[:,:,1]-2*a[:,:,2]) if name=='burger_dog' else (a[:,:,1]-a[:,:,0])
    vals=fill[alpha>.99];lo,hi=np.percentile(vals,[10,90])
    fill=np.clip((fill-lo)/max(1,hi-lo),0,1)*alpha
    size=(round(im.width*20/im.height),20) if options else (177,48)
    masks=[]
    for mask in (fill,alpha):
        masks.append(Image.fromarray(np.rint(mask*255).astype('uint8')).resize(size,Image.Resampling.LANCZOS))
    if options:
        # The supplied thick outline needs a small coverage contraction at
        # native size to retain the existing retail heading stroke weight.
        # Keep the yellow contours intact; contract only the outer AA fringe.
        masks[1]=Image.blend(masks[1],masks[1].filter(ImageFilter.MinFilter(3)),.1)
    pix=options_quantize(*masks) if options else quantize(*masks)
    if options:
        canvas=np.zeros((25,size[0]+12),np.uint8);canvas[:20,:size[0]]=pix;pix=canvas
    return pix

def prepare():
    p=Plan();report={}
    for page,name in {1:'tweaks',2:'soundtrack',3:'debug',5:'rivals'}.items():
        base,data=p.data['CE Options Menus']
        ptr=struct.unpack_from('<I',data,0x3f00+page*8)[0]
        capacity=len(Path('tools/assets/options',name+'.tim').read_bytes())
        pix=pixels(name,True)
        raw=f.write_outputs(HERE/name,pix,f.lettering_palettes()['options'],(960,256),(960,511),text=name.capitalize())
        for suffix in ('.tim','.png','.json','.4bpp'):
            src=(HERE/name).with_suffix(suffix)
            if src.exists():shutil.copy2(src,Path('tools/assets/options/retail')/(name+suffix))
        assert len(raw)<=capacity,(name,len(raw),capacity)
        p.put('CE Options Menus',ptr,raw+bytes(capacity-len(raw)),'Supplied '+name.capitalize()+' word artwork',False)
        p.put('CE Options Menus',base+0x3f00+page*8+4,struct.pack('<2H',((pix.shape[1]+3)//4)*4,25),'Native supplied heading dimensions',False)
        report[name]=dict(size=list(pix.shape[::-1]),bytes=len(raw),capacity=capacity)
    pix=pixels('burger_dog',False)
    raw=f.write_outputs(HERE/'burger_dog',pix,f.lettering_palettes()['select'],(960,256),text='Burger\nDog',no_clut=True)
    assert len(raw)==4340
    for suffix in ('.tim','.png','.json','.4bpp'):
        src=(HERE/'burger_dog').with_suffix(suffix)
        if src.exists():shutil.copy2(src,Path('tools/assets/burger_dog')/('select_name_native'+suffix))
    p.put('CE Select Assets and Hooks',0x800b9dc0,raw,'Supplied complete Burger Dog lettering at native draw size',False)
    (HERE/'artwork_plan.json').write_text(json.dumps(p.changes,indent=2)+'\n')
    (HERE/'artwork_report.json').write_text(json.dumps(report,indent=2)+'\n')
    print(report)

if __name__=='__main__':prepare()
