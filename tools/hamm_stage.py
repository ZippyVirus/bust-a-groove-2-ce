"""Relocate Hamm's BAG1 stage machine code to the BAG2 object ABI.

Ghidra evidence: notes/hamm_port/bag1_overlays.c. The original body stays at
801E17B0; data/call references and the explicitly reviewed struct loads change.

This constructs the preserved initial Studio baseline. Later ABI fixes and the
stack-safe camera/animation layout are exported Ghidra edits, described in
notes/HAMM_PORT.md. The upper original camera/table reservation is now unused.
"""
import struct
from pathlib import Path
import frida_stage_ovl as ov
import frida_reloc as reloc
from frida_extasm import ExtAssembler
import hamm_assets as h

BASE, OLD = h.BASE, 0x801E17B0
DRAW, INIT = 0x801E2164, 0x801E3B38
END_CODE = 0x801E3E58
TEX = BASE+0x800

def chart():
    e=(h.f.BAG1/'SCUS_942.63').read_bytes();a=0x511D4-0x10000+0x800
    start,frames,beats=struct.unpack_from('<3H',e,a);a+=6;sections=[]
    while (v:=struct.unpack_from('<H',e,a)[0])!=65535:
        sections.append((v&255,v>>8));a+=2
    tail=beats-sum(n for n,t in sections)
    if tail:sections.append((tail,0))
    from build_frida_song import _pack
    data=_pack(start,frames,beats,[(n,3 if t==0 else t) for n,t in sections],intro_beats=0)
    assert len(data)<=28
    return data+bytes(28-len(data)),(start,frames,beats,sections)

# Only loads whose base is the stage object, checked in Ghidra. Matrix fields
# inside MATRIX/SVECTOR records retain their original offsets.
FIELDS={
    0x801E2198:0x20,0x801E21A0:0xA0,
    0x801E31FC:0x2C,0x801E3220:0x28,
    0x801E3318:0x30,0x801E3348:0x28,0x801E3354:0x30,
    0x801E3384:0x2C,0x801E3390:0x30,0x801E33AC:0x2C,
    0x801E33B0:0x30,0x801E33BC:0x28,0x801E33E8:0x28,
    0x801E33F4:0x2C,0x801E3468:0x30,0x801E3498:0x28,
    0x801E34A4:0x30,0x801E34D4:0x2C,0x801E34E0:0x30,
    0x801E368C:0x2C,0x801E36B0:0x28,0x801E36E0:0x2C,
    0x801E36F0:0x28,0x801E37FC:0x28,0x801E38F8:0x28,
    0x801E39D8:0x2C,0x801E39FC:0x28,0x801E3A44:0x2C,
    0x801E3A68:0x28,0x801E3CA4:0x28,0x801E3CF4:0x28,
    0x801E3D44:0x28,
}

def build():
    fk=h.source('STAGEE/ST_HAM.DFS');dbi=fk[0]
    size,bss=struct.unpack_from('<II',dbi,4);body=bytearray(dbi[12:12+size])
    body+=bytes(bss+(-size-bss)%4)
    extra=OLD+len(body)
    # Private SDK/table copies preserve BAG1 stage rendering conventions.
    sprite=extra;rot=sprite+624;trig=rot+280;camera_base=trig+0x4000
    e=(h.f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    cv=lambda a,n:bytearray(e[a-0x80010000:a-0x80010000+n])
    sprites=cv(0x80036610,624);rotation=cv(0x8004BF7C,280)
    report={}
    variables={0x80068714:BASE+0x700,
               **{0x800582A4+i:TEX+i for i in range(10*48)},
               **{0x8005C8A0+i:trig+i for i in range(0x4000)}}
    def adjust(buf,base,start,end,entries,name):
        uses,_,_=reloc.analyse(ov.Mem(base,buf+bytes(4)),entries,start,end)
        mapping={a:variables.get(a,ov.remap(a)) for k,p,d,a,op in uses
                 if k!='memoff' and 0x80010000<=a<0x80100000}
        assert all(v is not None for v in mapping.values()),mapping
        ov.relocate(buf,base,start,end,entries,mapping,report,name)
    adjust(body,OLD,OLD+4,END_CODE,[DRAW,INIT],'stage')
    adjust(sprites,0x80036610,0x80036610,0x80036880,[0x80036610],'sprite')
    adjust(rotation,0x8004BF7C,0x8004BF7C,0x8004C094,[0x8004BF7C],'rotation')
    calls={**ov.CALLS,0x80015C44:0x800126B8,0x80036610:sprite,0x8004BF7C:rot,
           0x8004D044:0x800482F4,0x80049E1C:0x80044FCC}
    for buf,base,lo,hi in [(body,OLD,OLD+4,END_CODE),(sprites,0x80036610,0x80036610,0x80036880),
                           (rotation,0x8004BF7C,0x8004BF7C,0x8004C094)]:
        for pc in range(lo,hi,4):
            off=pc-base;w=struct.unpack_from('<I',buf,off)[0]
            if w>>26 not in (2,3):continue
            target=0x80000000|(w&0x3FFFFFF)<<2
            if base<=target<base+len(buf):
                new=target if base==OLD else (sprite if base==0x80036610 else rot)+target-base
            else:new=calls.get(target)
            assert new is not None,(hex(pc),hex(target))
            struct.pack_into('<I',buf,off,(w&0xFC000000)|(new>>2)&0x3FFFFFF)
    for pc,new in FIELDS.items():
        off=pc-OLD;w=struct.unpack_from('<I',body,off)[0]
        assert w>>26==35
        struct.pack_into('<I',body,off,(w&0xFFFF0000)|new)
    # BAG1's PET-only mesh suppression uses its old inline-node ABI. Neither
    # Hamm nor any existing BAG2 character has PET id 13 with that ABI.
    for pc in range(0x801E3BF8,0x801E3C54,4):
        # Patched below only after validating the branch window in Ghidra.
        pass
    import frida_camera
    cb,timing=chart();camera,frame,creport=frida_camera.build(camera_base,timing,frozen=True)
    prefix=bytearray(OLD-BASE)
    _,tl=ov.heat_chart_timeline();prefix[:28]=cb;prefix[28:56]=tl
    a=ExtAssembler(BASE+0x100)
    a.add(f'''stub:
 jr ra
 nop
init:
 lui t0, 0x801e
 j {INIT}
 nop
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
 slti t3, t1, 5000
 xori t3, t3, 1
 slti t4, t1, 15000
 bne t4, zero, hype
 nop
 li t3, 2
hype:
 la t0, {BASE+0x700}
 jal {DRAW}
 sb t3, 0(t0)
 lw ra, 16(sp)
 jr ra
 addiu sp, sp, 24
''')
    prefix[0x500:0x500+len(d.finish())]=d.finish()
    # Preserved Studio baseline. The empty-string sentinel pointer at
    # 801DBB98 is corrected by the exported Hamm Stage edit; do not regenerate
    # this mapped component to replace that edit or the ABI/SDK corrections.
    descriptor=struct.pack('<I2B4h',0x80010D54,0,0,-1,-1,-1,-1)+bytes(34)
    assert len(descriptor)==48
    prefix[0x800:0x800+11*48]=descriptor*10+bytes(48)
    full=prefix+body+sprites+rotation+cv(0x8005C8A0,0x4000)+camera
    assert BASE+len(full)<0x801F0000
    slots={0x80052F10:a.labels['stub'],0x80052F44:d.labels['draw'],0x80052F78:a.labels['stub'],
           0x80055F98:a.labels['init'],0x8004F280:BASE,
           0x80052E50:BASE+28,0x80052E80:BASE+32,0x80052EB0:BASE+40,0x80052EE0:BASE+48,
           0x8005674C:1536,0x80056750:1536,0x80056754:1536,
           0x80013E18:0x0C000000|(frame>>2)&0x3FFFFFF,0x80055F64:TEX}
    report.update(camera=creport,slots={hex(k):hex(v) for k,v in slots.items()},bytes=len(full))
    (h.OUT/'stage_report.json').write_text(__import__('json').dumps(report,indent=2)+'\n')
    model=h.f.conv.convert(fk[12])
    common=h.source('DFS1/G_COMM_E.DFS');paths=ov._load('build_frida_stage',h.ROOT/'tools/build_frida_stage.py').clip_list
    from build_frida_stage import ported_camera_paths
    heat=h.f.kids(h.f.kids(h.f.BAG2_BIN.read_bytes())[234])
    cams=ported_camera_paths(paths(fk[13])[0],paths(common[0]),paths(heat[-1]))
    assert len(cams)==28
    camblock=b''.join(struct.pack('<I',len(c))+c for c in cams)+bytes(4)
    from build_frida_stage import stage_sound_bank
    sounds=stage_sound_bank(fk[1],heat[1])
    return h.f.dfs([b'DBI_'+struct.pack('<II',len(full),0)+full,sounds]+fk[2:12]+[model,camblock]),slots
