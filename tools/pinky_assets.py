"""BAG1 Pinky character assets, converted for the existing Heat engine ABI.

Same recipe as hamm_assets.py (shared contract: docs/PORTING_BAG1.md).
Original disc files are read-only; products go to pinky_env.OUT.
Evidence for the constants: notes/pinky_port/PINKY_PORT_TECHNICAL_ANALYSIS.md.

Differences from Hamm:
- no prop model: P_PINKA2 has two children (model, clips), so the package is
  dfs([model, clips]) and no prop-loader hook is needed;
- BAG1 character SFX ids 0x1600..0x1608 become 0x2300..0x2308. Native BAG2
  banks use 0x10xx..0x22xx (scan of every retail SEDT), so 0x23 is unused;
- her attack clip (BAG1 63) keeps both type-0x10 events (0 = deal the cards,
  2 = throw them), as Hamm's keeps 1 and 2.
"""
import pinky_env
import json
import struct
import numpy as np
from PIL import Image
import build_frida_model as f
import hamm_assets as h
from tim2png import tim_to_images

OUT = pinky_env.OUT/'assets'
CODE = 'PINK'                      # BAG1 file stem / bag1_maps.json key
BAG1_ID = 6                        # BAG1 character id (song, chart and table index)
SFX = {0x1600+i: 0x2300+i for i in range(16)}
WIN_VOICE = 0x1604                 # BAG1 table 0x80054E3C[6]
FEVER_CLIPS = (82, 83, 82)         # her 32-beat routines, as for Frida/Hamm
LINKS = [(0,14,15),(0,17,18),(1,14,15),(2,14,19),(3,14,21),(4,17,18),(5,17,20),(6,17,22)]
COPIES = [(15,19),(15,21),(18,20),(18,22)]


def source(path):
    return f.kids((f.BAG1/path).read_bytes())


def events(clip, own=True):
    """Her sounds into 0x23xx, common ids kept; hand codes 0-6 kept; both
    attack events (type 0x10, values 0 and 2) kept."""
    if len(clip)<8:return clip
    b=bytearray(clip);o=struct.unpack_from('<I',b)[0]
    if not o:return clip
    r=o+struct.unpack_from('<I',b,o)[0];p=r+4+2*struct.unpack_from('<H',b,r+2)[0];start=p
    kept=[]
    while struct.unpack_from('<H',b,p)[0]:
        typ,frame,val=struct.unpack_from('<3H',b,p);p+=6
        if typ==2:
            val=({**f.COMMON_SFX,**SFX}.get(val) if own else (val if val<0x100 else None))
            if val is None:continue
        if typ==1 and val not in range(7):continue
        kept.append((typ,frame,val))
    data=b''.join(struct.pack('<3H',*e) for e in kept)
    b[start:p+2]=data+bytes(p+2-start-len(data))
    return bytes(b)


def clip_block():
    own,_=f.anim.clip_list(source('PLAYER2/P_PINKA2.DFS')[1])
    retail=f.kids(f.BAG2_BIN.read_bytes())
    donor,_=f.anim.clip_list(f.kids(retail[f.DONOR_MODEL])[1])
    heat,_=f.anim.clip_list(f.kids(retail[f.MODEL_ENTRIES[0]])[1])
    assert len(own)==84 and len(donor)==101
    # The frozen ROLE map was derived for Frida. It holds for Pinky because
    # each BAG1 clip it assigns has the beat count of the Heat slot it fills.
    for i in range(101):
        kind,j=f.ROLE[i]
        if i not in f.BEATS_FREE and kind=='F':
            assert f.clip_beats(own[j])==f.clip_beats(heat[i]),f'clip {i}: beat count differs'
    root=lambda c:np.array(f.anim.decode_clip(c)['tracks'][-1])[:,1].mean()
    scale=root(own[0])/root(donor[0])
    from bag1_animation_policy import own_result
    out=bytearray()
    for i in range(101):
        kind,j=f.ROLE[i]
        if f.SLOT[f.ROLE[i]]!=i:c=bytes(4)
        elif own_result(i) is not None:c=events(own[own_result(i)])
        elif kind=='F':c=events(own[j])
        else:c=f.donor_clip(donor[j],scale)
        out+=struct.pack('<I',len(c))+c
    return bytes(out)+bytes(4)


def character_overlay(dbi,base):
    # BAG1 overlay 801DA778: hand handler 801DAA20 (codes 1-3 set node 14's
    # child to 15/19/21, codes 4-6 node 17's to 18/20/22) and init 801DC394
    # (copies 15->19, 18->20, 15->21, 18->22). The same layout as Hamm's.
    maps=json.loads(f.MAPS.read_text())[CODE]['0']
    body=bytearray(dbi[12:])
    for off,blob in f.code(base,maps,LINKS,COPIES).items():body[off:off+len(blob)]=blob
    return dbi[:12]+body


def sound_bank(blob):
    b=bytearray(blob);n=struct.unpack_from('<I',b,4)[0];k=n//3
    for table in struct.unpack_from(f'<{n}I',b,8)[2*k:]:
        for i in range(struct.unpack_from('<I',b,table)[0]):
            at=table+4+i*8;v=struct.unpack_from('<H',b,at)[0]
            assert v in SFX,hex(v)
            struct.pack_into('<H',b,at,SFX[v])
    return bytes(b)


def hud_label():
    """PINKY in the in-match HUD font from stock glyphs: P and N from PANDER,
    I from HIRO, K and Y from KELLY (Hamm's label is built the same way)."""
    folder=f.ASSETS/'hud_labels'
    pa,hi,ke=(np.load(folder/f'{n}.npy') for n in ('c0_06_PANDER','c0_08_HIRO','c0_04_KELLY'))
    parts=[pa[:,0:16],hi[:,16:22],pa[:,32:47],ke[:,0:15],ke[:,57:72]]
    word=parts[0]
    for p in parts[1:]:word=np.concatenate([word[:,:-1],np.maximum(word[:,-1:],p[:,:1]),p[:,1:]],axis=1)
    assert word.shape[1]<=64
    label=np.zeros((7,64),np.uint8);label[:,:word.shape[1]]=word
    return label


def character_entries():
    retail=f.kids(f.BAG2_BIN.read_bytes());bag=source('PLAYER1E/P_PINKA1.DFS')
    package=source('PLAYER2/P_PINKA2.DFS');alternate=source('PLAYER4/P_PINKA4.DFS')
    assert len(package)==2 and package[1:]==alternate[1:]
    clips=clip_block()
    result={}
    for key,src in (('model',package[0]),('alt_model',alternate[0])):
        model=f.conv.convert(src)
        assert f.conv.M.parse_model(model)[2]==len(model)
        result[key]=f.dfs([model,clips])
        assert len(result[key])<=len(retail[129]),'larger than the model buffer Heat uses'
    # Costume 2 (BAG1 PLAYER3E) replaces only the first model TIM.
    third=source('PLAYER3E/P_PINKA3.DFS')
    assert [i for i in range(8) if third[i]!=bag[i]]==[4]
    label=hud_label()
    for side,entry in enumerate((93,94)):
        ch=f.kids(retail[entry]);tims=[i for i,c in enumerate(ch) if c[:4]==b'\x10\0\0\0'
              and struct.unpack_from('<4H',c,12+struct.unpack_from('<I',c,8)[0])[:2]!=(960,200)]
        for j,i in enumerate(tims[:2]):ch[i]=f.with_position(bag[4+j],ch[i])
        tex=bytearray(ch[tims[1]]);pix=8+struct.unpack_from('<I',tex,8)[0]+12
        for y in range(7):
            for x in range(0,64,2):
                tex[pix+((168+y)*256+56+x)//2]=int(label[y,x])|(int(label[y,x+1])<<4)
        ch[tims[1]]=bytes(tex)
        d=next(i for i,c in enumerate(ch) if c[:4]==b'DBI_')
        ch[d]=character_overlay(ch[d],(0x801CC510,0x801D3B64)[side])
        ch[-2]=sound_bank(bag[6]);ch[-1]=f.name_bank(ch[-1],0x3000+side,bag[7],0x2060+side)
        result[f'tex{side+1}']=f.dfs(ch)
        ch[tims[0]]=f.with_position(third[4],ch[tims[0]])
        result[f'alt_tex{side+1}']=f.dfs(ch)
    name=tim_to_images(bag[1])[0].resize((156,27),Image.Resampling.NEAREST)
    for side,entry in enumerate((61,62)):
        ch=f.kids(retail[entry])
        ch[-1]=f.with_position(h.rgba_tim(name,0,rows=3),ch[-1])
        result[f'vs{side+1}']=f.dfs(ch)
    heat,common=f.kids(retail[20]);hc,_=f.anim.clip_list(heat)
    own,_=f.anim.clip_list(package[1])
    fever=[events(own[j]) for j in FEVER_CLIPS]+hc[3:]
    assert all(f.clip_beats(c)==32 for c in fever[:3])
    result['fever']=f.dfs([b''.join(struct.pack('<I',len(c))+c for c in fever)+bytes(4),common])
    return result


if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True)
    r=character_entries()
    for k,v in r.items():(OUT/f'{k}.dfs').write_bytes(v)
    print({k:len(v) for k,v in r.items()})
