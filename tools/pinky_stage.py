"""Relocate Pinky's BAG1 stage (ST_PINK.DFS) to the BAG2 stage-overlay ABI.

Recipe of hamm_stage.py / frida_stage_ovl.py: her BAG1 body keeps its BAG1
load address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000), exe
data references and calls move to BAG2, and the stage-object/node/character
fields that differ between the engines are rewritten. Evidence for every
table below: notes/pinky_port/PINKY_PORT_TECHNICAL_ANALYSIS.md section 5.

Layout (same prefix convention as Hamm's stage):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart (her 10 sections: 30 B)
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714 / 800979D0)
  BASE+0x800 texture records (2 + terminator; BAG1 80058844)
  801E17B0   her body + bss, then the private sprite routine, then camera.
"""
import pinky_env
import json
import struct
import frida_stage_ovl as ov
import stage_bonus_bridge
import frida_reloc as reloc
from frida_extasm import ExtAssembler
import build_frida_model as f

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E2900, 0x801E3374      # BAG1 tables 80056D7C[6] / 80058FC4[6]
END_CODE = 0x801E3440                    # code ends; literal data follows
SWITCH = 0x801E17B4                      # 14-word jump table before the first function
TEX = BASE+0x800
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
HYPE1, HYPE2 = 5000, 14999               # BAG1 15000/45000 divided by 3, as Frida
CHART = 0x80051214                       # BAG1 USA chart table 800513DC[6] (JP 8004D7B8 identical)
SPRITE1, SPRITE1_SIZE = 0x80035F10, 600  # BAG1 billboard routine, no BAG2 twin: private copy
OUT = pinky_env.OUT/'stage'

# BAG1 exe -> BAG2 calls not in the shared table, each checked byte for byte
# (8004C11C differs only in its rcossin table address, an identical table at
# BAG2 80059820, and its internal jump).
CALLS = {**ov.CALLS,
         0x8001E0F0: 0x8001F110, 0x8004AB6C: 0x8004572C, 0x8004FAAC: 0x8004AE0C,
         0x8004FAEC: 0x8004AE4C, 0x8004FBAC: 0x8004AF0C, 0x8004C11C: 0x80046C8C}

# (pc, old immediate, new immediate, why). Bases checked by notes/pinky_port/
# research/objscan.py and the loader comparison in the analysis document.
FIELDS = [
    *[(pc, 0x14, 0x28, 'stage object: per-object matrices') for pc in
      (0x801E23C0, 0x801E23F0, 0x801E2410, 0x801E2E54, 0x801E2F9C,
       0x801E30A8, 0x801E30BC, 0x801E30DC)],
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in (0x801E29C0, 0x801E2D0C, 0x801E3424)],
    *[(pc, 0x18, 0x2C, 'stage object: positions') for pc in (0x801E2EC0, 0x801E2F10)],
    (0x801E29C8, 0x2DC, 2*0xB0+0x8C, 'node 2 mesh pointer (BAG1 0x100*2+0xDC)'),
    (0x801E2D1C, 0x1F0, 0xB0+0xA0, 'node 1 type/visibility (BAG1 0x100+0xF0)'),
    (0x801E342C, 0x1F0, 0xB0+0xA0, 'node 1 type/visibility (BAG1 0x100+0xF0)'),
    # Character colour matrix: BAG1 char+0x4420 (written by 8002A2B8), BAG2
    # char+0x157C (SetColorMatrix at 8002C454). Column 1 = light 1 colour.
    *[(pc, old, old-0x4420+0x157C, 'character colour matrix') for pc, old in
      ((0x801E32A8, 0x4422), (0x801E32B4, 0x4428), (0x801E32C0, 0x442E),
       (0x801E32D8, 0x4422), (0x801E32E4, 0x4428), (0x801E32F0, 0x442E),
       (0x801E32FC, 0x4422), (0x801E3308, 0x4428), (0x801E3314, 0x442E),
       (0x801E3328, 0x4422), (0x801E3334, 0x4428), (0x801E3340, 0x442E))],
]
# A multiplier constant (lui 0x8001 / ori 3 at 801E30E0) that the
# constant-propagation pass sees as an address pair.
NOT_ADDRESSES = {0x80010003}


def source(path):
    return f.kids((f.BAG1/path).read_bytes())


def camera_c(base,camera_base,creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c: framing 132/85, Ready/Go,
    BAG1 intro and attack front shot, solo floor) compiled at `base` for her camera block."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base,camera_base,creport,OUT/'camera')


def chart():
    e=(f.BAG1/'SCUS_942.63').read_bytes();a=CHART-0x80010000+0x800
    start,frames,beats=struct.unpack_from('<3H',e,a);a+=6;sections=[]
    while (v:=struct.unpack_from('<H',e,a)[0])!=65535:
        sections.append((v&255,v>>8));a+=2
    tail=beats-sum(n for n,t in sections)
    if tail:sections.append((tail,0))
    from build_frida_song import _pack
    data=_pack(start,frames,beats,[(n,3 if t==0 else t) for n,t in sections],intro_beats=0)
    assert len(data)<=0x40
    return data+bytes(0x40-len(data)),(start,frames,beats,sections)


def adjust(buf,base,start,end,entries,variables,report,name):
    uses,reached,_=reloc.analyse(ov.Mem(base,bytes(buf)+bytes(4)),entries,start,end)
    mapping={}
    for k,pc,d,a,op in uses:
        if k=='memoff' or not 0x80010000<=a<0x80100000 or a in NOT_ADDRESSES:continue
        mapping[a]=variables.get(a,ov.remap(a))
    missing={hex(a) for a,v in mapping.items() if v is None}
    assert not missing,f'{name}: unmapped {missing}'
    ov.relocate(buf,base,start,end,entries,mapping,report,name)
    return reached


def retarget(buf,base,lo,hi,local,extra={}):
    """Retarget j/jal; returns how many used `extra`."""
    used=0
    for pc in range(lo,hi,4):
        off=pc-base;w=struct.unpack_from('<I',buf,off)[0]
        if w>>26 not in (2,3):continue
        target=0x80000000|(w&0x3FFFFFF)<<2
        if base<=target<base+len(buf):new=local(target)
        elif target in extra:new=extra[target];used+=1
        else:new=CALLS.get(target)
        assert new is not None,(hex(pc),hex(target))
        struct.pack_into('<I',buf,off,(w&0xFC000000)|(new>>2)&0x3FFFFFF)
    return used


def build():
    report={}
    fk=source('STAGEE/ST_PINK.DFS');dbi=fk[0]
    assert len(fk)==6 and [c[:4] for c in fk[2:4]]==[b'\x10\0\0\0']*2
    size,bss=struct.unpack_from('<II',dbi,4);body=bytearray(dbi[12:12+size])
    body+=bytes(bss+(-size-bss)%4)
    sprite=OLD+len(body)
    variables={0x80068714:HYPE,0x800979D0:HYPE_PREV,
               **{0x80058844+i:TEX+i for i in range(3*48)}}
    # 801E1C6C is the body's only indirect jump: a 14-entry switch table at
    # 801E17B4 (bounded by sltiu 0xE). Its targets are entries too, so every
    # code word is analysed (Hamm's hype-2 crash came from unanalysed code).
    switch=sorted(set(struct.unpack_from('<14I',body,SWITCH-OLD)))
    reached=adjust(body,OLD,OLD+4,END_CODE,[DRAW,INIT,*switch],variables,report,'stage')
    report['stage_words_reached']=len(reached)
    report['stage_code_words']=(END_CODE-SWITCH-14*4)//4
    assert len(reached)==report['stage_code_words'],'unanalysed code in her stage body'
    # Calls to the BAG1 sprite routine reach the private copy after the body.
    report['sprite_calls']=retarget(body,OLD,OLD+4,END_CODE,lambda t:t,{SPRITE1:sprite})
    e=(f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    spr=bytearray(e[SPRITE1-0x80010000:SPRITE1-0x80010000+SPRITE1_SIZE])
    adjust(spr,SPRITE1,SPRITE1,SPRITE1+SPRITE1_SIZE,[SPRITE1],{},report,'sprite')
    retarget(spr,SPRITE1,SPRITE1,SPRITE1+SPRITE1_SIZE,lambda t:sprite+t-SPRITE1)
    for pc,old,new,why in FIELDS:
        w=struct.unpack_from('<I',body,pc-OLD)[0]
        assert w&0xFFFF==old,(hex(pc),hex(w),why)
        struct.pack_into('<I',body,pc-OLD,(w&0xFFFF0000)|new)
    report['fields']=len(FIELDS)
    import frida_camera
    camera_base=sprite+len(spr)
    cb,timing=chart();camera,frame,creport=frida_camera.build(camera_base,timing)
    # Shared camera policy, as Frida's and Hamm's: the score-lead cap in the director, and the
    # C wrapper (framing, Ready/Go, attack-camera yield) after the block; the director's pose
    # helper ('angle') jumps to the C one, which adds the solo floor.
    from bag1_camera_policy import score_limit_patches
    camera=bytearray(camera)
    for at,old,new in score_limit_patches('Pinky - Stage',camera_base):
        assert camera[at-camera_base:at-camera_base+4]==old,hex(at)
        camera[at-camera_base:at-camera_base+4]=new
    c_base=(camera_base+len(camera)+15)&~15
    ccode,csym=camera_c(c_base,camera_base,creport)
    angle=int(creport['angle'],16)
    struct.pack_into('<II',camera,angle-camera_base,0x08000000|(csym['FridaCamera_Angle']>>2)&0x3FFFFFF,0)
    frame=csym['FridaCamera_Update']
    camera=bytes(camera)+bytes(c_base-camera_base-len(camera))+ccode
    report['camera_c']={'base':hex(c_base),'bytes':len(ccode),
                        **{k:hex(v) for k,v in csym.items() if k.startswith(('FridaCamera','Bag1Stage'))}}
    prefix=bytearray(OLD-BASE)
    update=stage_bonus_bridge.install(prefix,BASE)
    _,tl=ov.heat_chart_timeline();prefix[:28]=tl;prefix[0x40:0x80]=cb
    a=ExtAssembler(BASE+0x100)
    a.add(f'''stub:
 jr ra
 nop
init:
 la t0, {HYPE}
 sb zero, 0(t0)
 j {INIT}
 sb zero, 1(t0)
''')
    prefix[0x100:0x100+len(a.finish())]=a.finish()
    d=ExtAssembler(BASE+0x500)
    d.add(f'''draw:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la t0, 0x8005fbe8
 lw t1, 0(t0)
 lw t2, 4(t0)
 nop
 slt t3, t1, t2
 beq t3, zero, maximum
 nop
 move t1, t2
maximum:
 la t0, {HYPE}
 lbu t4, 0(t0)
 bne t1, zero, rise
 nop
 move t4, zero
rise:
 slti t3, t1, {HYPE1}
 bne t3, zero, second
 nop
 bne t4, zero, second
 nop
 li t4, 1
second:
 li t3, {HYPE2}
 slt t3, t3, t1
 beq t3, zero, store
 nop
 li t4, 2
store:
 jal {DRAW}
 sb t4, 0(t0)
 la t0, {HYPE}
 lbu t1, 0(t0)
 lw ra, 16(sp)
 sb t1, 1(t0)
 jr ra
 addiu sp, sp, 24
''')
    prefix[0x500:0x500+len(d.finish())]=d.finish()
    assert BASE+0x500+len(d.finish())<=HYPE
    # Two TIM records (her ST_PINK children 2, 3) and BAG2's terminator.
    record=struct.pack('<I2B4h',0x80010D54,0,0,-1,-1,-1,-1)+bytes(34)
    prefix[0x800:0x800+3*48]=record*2+struct.pack('<I',0x80010D50)+bytes(44)
    full=prefix+body+spr+camera
    assert BASE+len(full)<0x801F0000
    slots={0x80052F10:update,0x80052F44:d.labels['draw'],0x80052F78:a.labels['stub'],
           0x80055F98:a.labels['init'],0x8004F280:BASE+0x40,
           0x80052E50:BASE,0x80052E80:BASE+4,0x80052EB0:BASE+0xC,0x80052EE0:BASE+0x14,
           0x8005674C:1536,0x80056750:1536,0x80056754:1536,
           0x80013E18:0x0C000000|(frame>>2)&0x3FFFFFF,0x80055F64:TEX}
    report.update(camera=creport,slots={hex(k):hex(v) for k,v in slots.items()},bytes=len(full),
                  end=hex(BASE+len(full)),sprite=hex(sprite),camera_base=hex(camera_base),chart=timing)
    model=f.conv.convert(fk[4])
    assert f.conv.M.parse_model(model)[2]==len(model)
    import build_frida_stage as bfs
    common=source('DFS1/G_COMM_E.DFS')
    heat=f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    cams=bfs.ported_camera_paths(bfs.clip_list(fk[5])[0],bfs.clip_list(common[0]),bfs.clip_list(heat[-1]))
    assert len(cams)==28
    camblock=b''.join(struct.pack('<I',len(c))+c for c in cams)+bytes(4)
    sounds=bfs.stage_sound_bank(fk[1],heat[1])
    package=f.dfs([b'DBI_'+struct.pack('<II',len(full),0)+full,sounds,fk[2],fk[3],model,camblock])
    return package,slots,report


if __name__=='__main__':
    OUT.mkdir(parents=True,exist_ok=True)
    package,slots,report=build()
    (OUT/'stage.dfs').write_bytes(package)
    (OUT/'stage_report.json').write_text(json.dumps(report,indent=1)+'\n')
    print(json.dumps({k:v for k,v in report.items() if k!='camera'},indent=1))
