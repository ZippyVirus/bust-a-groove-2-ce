"""BAG1 Pinky character assets, converted for the existing Heat engine ABI.

Same recipe as hamm_assets.py (shared contract: docs/PORTING_BAG1.md), but on
Kelly's base (user request 2026-10-28): her overlay, texture/sound package and
clips fill everything BAG1 Pinky does not provide, and native id 21 copies
Kelly's per-character tables (tools/native_tables.py).
Original disc files are read-only; products go to pinky_env.OUT.
Evidence for the constants: notes/pinky_port/PINKY_PORT_TECHNICAL_ANALYSIS.md.

Differences from Hamm:
- no prop model: P_PINKA2 has two children (model, clips), so the package is
  dfs([model, clips]) and no prop-loader hook is needed;
- BAG1 character SFX ids 0x1600..0x1608 become 0x2300..0x2308. Native BAG2
  banks use 0x10xx..0x22xx (scan of every retail SEDT), so 0x23 is unused;
- her attack clip (BAG1 63) keeps both type-0x10 events (0 = deal the cards,
  2 = throw them), as Hamm's keeps 1 and 2.
- no BAG1 2D artwork (docs/PORTING_BAG1.md s0): her VS screen keeps Kelly's
  package until supplied art exists; the HUD label is lettered from BAG2 glyphs.
"""
import pinky_env
import json
import struct
import numpy as np
import build_frida_model as f

OUT = pinky_env.OUT/'assets'
CODE = 'PINK'                      # BAG1 file stem / bag1_maps.json key
BAG1_ID = 6                        # BAG1 character id (song, chart and table index)
SFX = {0x1600+i: 0x2300+i for i in range(16)}
WIN_VOICE = 0x1604                 # BAG1 table 0x80054E3C[6]
FEVER_CLIPS = (82, 83, 82)         # her 32-beat routines, as for Frida/Hamm
LINKS = [(0,14,15),(0,17,18),(1,14,15),(2,14,19),(3,14,21),(4,17,18),(5,17,20),(6,17,22)]
COPIES = [(15,19),(15,21),(18,20),(18,22)]
# Kelly (BAG2 id 4): archive rows (exe CharOverlayRows / CharModelRows, costume 0),
# her name-call sfx ids (LoadNameVoice) and HUD label rectangle (NameLabelRecords).
TEMPLATE = 4
TEX_ROWS = (97, 98)
MODEL_ROW = 133                    # model, clips, third child kept for her overlay
NAME_VOICE = 0x3040
LABEL_UV = (104, 248, 72)
# Her overlay routines (exe tables Init/Event/Setup/HandlerB/HandlerC at id 4, minus the
# side base): node map, hand handler, init, per-frame hook, attack wrapper. Kelly's attack
# effect and hair update read state her init sets up, which is replaced: the hook and the
# wrapper return at once until the tarot-card effect is ported (hits stay exe-side).
KELLY_LAYOUT = dict(map=0x3DBC, evt=0x3FE4, init=0x4E1C, tb=0x4D24, fx=None, stubs=(0x4A70,),
                    limit={0x3DBC: 0x228, 0x3FE4: 0xA8C, 0x4E1C: 0xF0, 0x4D24: 0xF4, 0x4A70: 8})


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
    donor,_=f.anim.clip_list(f.kids(retail[MODEL_ROW])[1])
    assert len(own)==84 and len(donor)==101
    # The frozen ROLE map was derived for Frida. It holds for Pinky because
    # each BAG1 clip it assigns has the beat count of the BAG2 slot it fills.
    for i in range(101):
        kind,j=f.ROLE[i]
        if i not in f.BEATS_FREE and kind=='F':
            assert f.clip_beats(own[j])==f.clip_beats(donor[i]),f'clip {i}: beat count differs'
    root=lambda c:np.array(f.anim.decode_clip(c)['tracks'][-1])[:,1].mean()
    scale=root(own[0])/root(donor[0])
    ground=f.ground_rigs(source('PLAYER2/P_PINKA2.DFS')[0],own[0],'PINK',MODEL_ROW)   # floor contact per key (2026-11-14)
    from bag1_animation_policy import own_result
    out=bytearray()
    for i in range(101):
        kind,j=f.ROLE[i]
        if f.SLOT[f.ROLE[i]]!=i:c=bytes(4)
        elif own_result(i) is not None:c=events(own[own_result(i)])
        elif kind=='F':c=events(own[j])
        else:c=f.donor_clip(donor[i],scale,ground)     # Kelly's clip for this role
        out+=struct.pack('<I',len(c))+c
    return bytes(out)+bytes(4)


def character_overlay(dbi,base):
    """Kelly's overlay with Pinky's routines compiled from decomp/pinky/overlay/pinky_overlay.c."""
    import pinky_overlay
    return pinky_overlay.install(dbi,base)


def install_commands(dbi,side,table):
    """Her dance commands (C asset pinky_commands.c, [mode][id] x 8 inputs) packed into Kelly's
    list region of this overlay copy, the per-mode tables repointed (bag1_commands.repack)."""
    import bag1_commands
    cmds={cfg:{} for cfg in range(3)}
    for e in range(3*81):
        entry=struct.unpack_from('<8H',table,16*e)
        if entry[0]:cmds[e//81][e%81]=list(entry[:entry.index(0)])
    body,_=bag1_commands.repack(dbi[12:],(0x801CC510,0x801D3B64)[side],TEMPLATE,side,cmds)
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
    """Her archive packages: Kelly's packages around Pinky's assets, which are compiled
    from the C sources in decomp/pinky/assets (tools/c_assets.py). The converters above
    (clip_block, sound_bank, bag1conv) only feed the one-time exporter and its tests."""
    import c_assets
    a=c_assets.build_all()
    retail=f.kids(f.BAG2_BIN.read_bytes())
    result={}
    for key in ('model','alt_model'):
        # Kelly's third child (6628 B) stays: her package layout is kept whole.
        result[key]=f.dfs([a[key],a['clips'],f.kids(retail[MODEL_ROW])[2]])
        assert len(result[key])<=len(retail[129]),'larger than the largest retail model buffer'
    label=hud_label()
    u,v,w=LABEL_UV
    for side,entry in enumerate(TEX_ROWS):
        ch=f.kids(retail[entry]);tims=[i for i,c in enumerate(ch) if c[:4]==b'\x10\0\0\0'
              and struct.unpack_from('<4H',c,12+struct.unpack_from('<I',c,8)[0])[:2]!=(960,200)]
        for name,i in zip(('tim_main0','tim_main1'),tims[:2]):ch[i]=f.with_position(a[name],ch[i])
        tex=bytearray(ch[tims[1]]);pix=8+struct.unpack_from('<I',tex,8)[0]+12
        for y in range(7):
            for x in range(0,w,2):
                lo,hi=(int(label[y,x]),int(label[y,x+1])) if x<64 else (0,0)
                tex[pix+((v+y)*256+u+x)//2]=lo|(hi<<4)
        ch[tims[1]]=bytes(tex)
        d=next(i for i,c in enumerate(ch) if c[:4]==b'DBI_')
        ch[d]=character_overlay(ch[d],(0x801CC510,0x801D3B64)[side])
        ch[d]=install_commands(ch[d],side,a['commands'])
        ch[-2]=a['sfx_bank'];ch[-1]=f.name_bank(ch[-1],NAME_VOICE+side,a['name_calls'],0x2060+side)
        result[f'tex{side+1}']=f.dfs(ch)
        # Costume 2 (BAG1 PLAYER3E) replaces only the first model TIM.
        ch[tims[0]]=f.with_position(a['tim_costume2'],ch[tims[0]])
        result[f'alt_tex{side+1}']=f.dfs(ch)
    # Fever: her two 32-beat routines (BAG1 82, 83, 82) in Kelly's Fever set, with
    # Kelly's common block (row 22: clip set, common).
    kelly,common=f.kids(retail[22]);kc,_=f.anim.clip_list(kelly)
    # Kelly's Fever row has FOUR 32-beat routines (Heat's has three and two stubs); keeping kc[3]
    # made Pinky dance Kelly's fourth routine (tools/test_port_identity.py). Her BAG1 pair keeps
    # alternating: a, b, a, b; Kelly's empty stub after it stays.
    fever=[a['fever_a'],a['fever_b'],a['fever_a'],a['fever_b']]+kc[4:]
    assert all(f.clip_beats(c)==32 for c in fever[:4]) and all(len(c)<=4 for c in fever[4:])
    result['fever']=f.dfs([b''.join(struct.pack('<I',len(c))+c for c in fever)+bytes(4),common])
    # VS: BAG1 characters use the Japanese name-only VS screen; her name is lettered
    # separately (no BAG1 2D art).
    return result


if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True)
    r=character_entries()
    for k,v in r.items():(OUT/f'{k}.dfs').write_bytes(v)
    print({k:len(v) for k,v in r.items()})
