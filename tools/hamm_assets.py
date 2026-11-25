"""BAG1 Hamm assets, converted for the existing Heat engine ABI.

Original disc files are read-only. All products live under BAG2_build/generated.
The resident/select hooks are edited in Studio, not emitted as legacy patches.
"""
from pathlib import Path
import json
import struct
import numpy as np
from PIL import Image
import build_frida_model as f
from tim2png import tim_to_images
from bpe import decompress

ROOT = f.ROOT
OUT = ROOT/'BAG2_build/generated/hamm'
# Japanese BAG1 disc (Bust A Move), extracted by dumpsxiso like BAG1_USA.
BAG1_JPN = ROOT/'extracted/BAG1_JPN'
ENTRIES = dict(tex1=46, tex2=47, model=48, stage=49, fever=50, vs1=130, vs2=132,
               alt_tex1=134, alt_tex2=136, alt_model=138)
# Retail rows reused above are byte-identical P2 copies of these rows; the
# executable's model tables point the originals' users at the copy they equal.
ALIASES = {130: 129, 132: 131, 134: 133, 136: 135, 138: 137}
BASE = 0x801DB1B8
# His BAG1 SFX 0x13xx renumbered (clip events, Fever, bank, burger SFX_LAND, winner 0x2F07). 2026-11-24: was 0x1D00,
# native Sushi Boy's (id 13) range: the shared Fever block (row 33) plays every native's 0xNN00/0xNN01 on the same
# frame for the bank that has them, so Hamm answered Sushi Boy's 0x1D00/0x1D01 over and over in a two-dancer Fever,
# and opposite Sushi Boy the earlier bank answered both. 0x2Fxx is used by no bank or code (tools/test_port_voices.py).
HAMM_SFX = 0x2F00

def source(path):
    return f.kids((f.BAG1/path).read_bytes())

def rgba_tim(image, depth, xy=(0,0), clut=(0,0), rows=1):
    im=image.convert('RGBA'); w,h=im.size; a=np.array(im)
    n=16 if depth==0 else 256
    q=im.convert('RGB').quantize(colors=n-1,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    idx=np.array(q,dtype=np.uint8)+1; idx[a[:,:,3]<128]=0
    pal=q.getpalette();pal+= [0]*(n*3-len(pal)); colors=[0]
    for i in range(n-1):
        r,g,b=pal[i*3:i*3+3];colors.append((r>>3)|((g>>3)<<5)|((b>>3)<<10) or 0x421)
    pix=(idx[:,0::2]|idx[:,1::2]<<4).tobytes() if depth==0 else idx.tobytes()
    return (struct.pack('<III4H',16,8|depth,12+n*2*rows,*clut,n,rows)
            +struct.pack(f'<{n}H',*colors)*rows
            +struct.pack('<I4H',12+len(pix),*xy,w//(4 if depth==0 else 2),h)+pix)

def select_art():
    # Frozen first-import baseline. The reviewed native Hamm replacement is
    # installed as guarded Studio data edits; never regenerate this baseline.
    from bag1_portraits import select_portrait
    return select_portrait()


def reviewed_select_art():
    """Hamm's select portrait: Heat's retail portrait (user request 2026-10-28), which is also the
    frozen first-import baseline (select_art), so no Studio edit remains on it. The earlier
    supplied art stays in tools/assets/hamm/select_art.png (frida_assets.select_art.convert_art)."""
    return select_art()

def label_tim():
    # Keep every supplied texel and palette entry. Only relocate VRAM and
    # repeat the palette for the selector's three command-mode CLUT rows.
    raw=(ROOT/'tools/assets/hamm/select_name.tim').read_bytes()
    assert len(raw)==4464 and struct.unpack_from('<III4H',raw)==(16,8,44,0,0,16,1)
    assert struct.unpack_from('<I4H',raw,52)==(4412,0,0,44,50)
    tim=(struct.pack('<III4H',16,8,108,944,508,16,3)+raw[20:52]*3
         +struct.pack('<I4H',4412,896,458,44,50)+raw[64:])
    tim_to_images(tim)[0].save(OUT/'select_name.png')
    return tim


def events(clip, own=True):
    if len(clip)<8:return clip
    b=bytearray(clip);o=struct.unpack_from('<I',b)[0]
    if not o:return clip
    r=o+struct.unpack_from('<I',b,o)[0];p=r+4+2*struct.unpack_from('<H',b,r+2)[0];start=p
    kept=[]
    while struct.unpack_from('<H',b,p)[0]:
        typ,frame,val=struct.unpack_from('<3H',b,p);p+=6
        if typ==2:
            val=({**f.COMMON_SFX,**{0x1300+i:HAMM_SFX+i for i in range(32)}}.get(val)
                 if own else (val if val<0x100 else None))
            if val is None:continue
        # Hamm's attack clip has two attack events: 1 takes the burger out,
        # 2 throws it. BAG2 passes each value to the overlay attack routine.
        if typ==1 and val not in range(7):continue
        kept.append((typ,frame,val))
    data=b''.join(struct.pack('<3H',*e) for e in kept)
    b[start:p+2]=data+bytes(p+2-start-len(data))
    return bytes(b)

def clip_block():
    own,_=f.anim.clip_list(source('PLAYER2/P_HAM_A2.DFS')[1])
    donor,_=f.anim.clip_list(f.kids(f.kids(f.BAG2_BIN.read_bytes())[f.DONOR_MODEL])[1])
    assert len(own)==84 and len(donor)==101
    root=lambda c:np.array(f.anim.decode_clip(c)['tracks'][-1])[:,1].mean()
    scale=root(own[0])/root(donor[0])
    ground=f.ground_rigs(source('PLAYER2/P_HAM_A2.DFS')[0],own[0],'HAM_',f.DONOR_MODEL)   # floor contact per key (2026-11-14)
    # Shared BAG1 result roles; neutral BAG2-only reactions use the same
    # root-normalized donor as Frida, never the Heat host's gestures.
    from bag1_animation_policy import own_result
    out=bytearray()
    for i in range(101):
        kind,j=f.ROLE[i]
        if f.SLOT[f.ROLE[i]]!=i:c=bytes(4)
        elif own_result(i) is not None:c=events(own[own_result(i)])
        elif kind=='F':c=events(own[j])
        else:c=f.donor_clip(donor[j],scale,ground)
        out+=struct.pack('<I',len(c))+c
    return bytes(out)+bytes(4)

def character_overlay(dbi,base):
    maps=json.loads(f.MAPS.read_text())['HAM_']['0']
    links=[(0,14,15),(0,17,18),(1,14,15),(2,14,19),(3,14,21),
           (4,17,18),(5,17,20),(6,17,22)]
    copies=[(15,19),(15,21),(18,20),(18,22)]
    body=bytearray(dbi[12:])
    for off,blob in f.code(base,maps,links,copies).items():body[off:off+len(blob)]=blob
    # Heat's first hook is a no-op. Keep only his projectile update, omitting
    # his fire/hair node operations, which do not apply to Hamm's skeleton.
    return dbi[:12]+body

def sound_bank(blob):
    b=bytearray(blob);n=struct.unpack_from('<I',b,4)[0];k=n//3
    ids=struct.unpack_from(f'<{n}I',b,8)[2*k:]
    for table in ids:
        for i in range(struct.unpack_from('<I',b,table)[0]):
            at=table+4+i*8;v=struct.unpack_from('<H',b,at)[0]
            assert 0x1300<=v<0x1320
            struct.pack_into('<H',b,at,HAMM_SFX+v-0x1300)
    return bytes(b)

def character_entries():
    retail=f.kids(f.BAG2_BIN.read_bytes());bag=source('PLAYER1E/P_HAM_A1.DFS')
    package=source('PLAYER2/P_HAM_A2.DFS');alternate=source('PLAYER4/P_HAM_A4.DFS')
    # Child 2 is the burger. BAG2's loader (FUN_80030A4C) reads a third child
    # as the side's prop model; the Studio loader hook enables it for Hamm.
    assert package[1:]==alternate[1:]
    burger=f.conv.convert(package[2]);clips=clip_block()
    result={}
    for key,src in (('model',package[0]),('alt_model',alternate[0])):
        model=f.conv.convert(src)
        assert f.conv.M.parse_model(model)[2]==len(model)
        result[key]=f.dfs([model,clips,burger])
        assert len(result[key])<=len(retail[129]),'larger than the model buffer Heat uses'
    # Costume 5: BAG1's second costume replaces only the first model TIM.
    third=source('PLAYER3E/P_HAM_A3.DFS')
    assert [i for i in range(8) if third[i]!=bag[i]]==[4]
    for side,entry in enumerate((93,94)):
        ch=f.kids(retail[entry]);tims=[i for i,c in enumerate(ch) if c[:4]==b'\x10\0\0\0'
              and struct.unpack_from('<4H',c,12+struct.unpack_from('<I',c,8)[0])[:2]!=(960,200)]
        for j,i in enumerate(tims[:2]):ch[i]=f.with_position(bag[4+j],ch[i])
        # HUD labels use their own seven-row font and CLUT, rather than the
        # select-screen typeface. Compose stock H/A/M glyphs in that palette.
        folder=f.ASSETS/'hud_labels'
        heat=np.load(folder/'c0_00_HEAT.npy')
        comet=np.load(folder/'c0_02_COMET.npy')
        parts=[heat[:,:16],heat[:,31:47],comet[:,31:47],comet[:,31:47]]
        word=parts[0]
        for p in parts[1:]:word=np.concatenate([word[:,:-1],np.maximum(word[:,-1:],p[:,:1]),p[:,1:]],axis=1)
        label=np.zeros((7,64),np.uint8);label[:,:word.shape[1]]=word
        tex=bytearray(ch[tims[1]]);pix=8+struct.unpack_from('<I',tex,8)[0]+12
        for y in range(7):
            for x in range(0,64,2):
                tex[pix+((168+y)*256+56+x)//2]=int(label[y,x])|(int(label[y,x+1])<<4)
        ch[tims[1]]=bytes(tex)
        d=next(i for i,c in enumerate(ch) if c[:4]==b'DBI_')
        ch[d]=character_overlay(ch[d],(0x801CC510,0x801D3B64)[side])
        ch[-2]=sound_bank(bag[6]);ch[-1]=f.name_bank(ch[-1],0x3000+side,bag[7],0x2030+side)
        result[f'tex{side+1}']=f.dfs(ch)
        ch[tims[0]]=f.with_position(third[4],ch[tims[0]])
        result[f'alt_tex{side+1}']=f.dfs(ch)
    name=tim_to_images(bag[1])[0].resize((156,27),Image.Resampling.NEAREST)
    for side,entry in enumerate((61,62)):
        ch=f.kids(retail[entry])
        # Keep Heat's retail portrait for every BAG1 character by default.
        ch[-1]=f.with_position(rgba_tim(name,0,rows=3),ch[-1])
        result[f'vs{side+1}']=f.dfs(ch)
    heat,common=f.kids(retail[20]);hc,_=f.anim.clip_list(heat)
    own,_=f.anim.clip_list(source('PLAYER2/P_HAM_A2.DFS')[1])
    fever=[events(own[j]) for j in (82,83,82)]+hc[3:]
    result['fever']=f.dfs([b''.join(struct.pack('<I',len(c))+c for c in fever)+bytes(4),common])
    return result
