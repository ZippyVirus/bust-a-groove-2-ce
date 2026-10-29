"""Allocated Hamm select art and stage-picker extension, loaded with row 43."""
import struct
from PIL import Image
from frida_extasm import ExtAssembler
import hamm_assets as h

BASE=0x800A8000
SETUP,PREVIEW,RANDOM=BASE+0x100,BASE+0x200,BASE+0x300
LABEL,ART,STAGE=BASE+0x4000,BASE+0x5800,BASE+0xF000

def extend(original):
    h.OUT.mkdir(parents=True,exist_ok=True)
    out=bytearray(original)
    def put(addr,data):
        off=addr-BASE
        if off+len(data)>len(out):out.extend(bytes(off+len(data)-len(out)))
        out[off:off+len(data)]=data
    a=ExtAssembler(SETUP)
    a.add(f'''setup:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la t0, {0x800A2900+19*48}
 la t1, {ART+20}
 la t2, {ART+544}
 sw t1, 24(t0)
 sw t2, 28(t0)
 # Fourth descriptor is the retail sentinel, free after the loader finishes.
 # Leave its empty name intact so any later reload still terminates normally.
 la t0, 0x800967f0
 li t1, {(508<<6)|(944>>4)}
 sh zero, 14(t0)
 sh t1, 20(t0)
 li t1, 30
 sh t1, 22(t0)
 la a0, {LABEL+12}
 jal 0x80048234
 addiu a1, a0, 8
 la a0, {LABEL+120}
 jal 0x80048234
 addiu a1, a0, 8
 lw ra, 16(sp)
 j 0x80092928
 addiu sp, sp, 24
''')
    put(SETUP,a.finish())
    a=ExtAssembler(PREVIEW)
    a.add(f'''preview:
 lbu t0, 0x1d(a0)
 li t1, 14
 beq t0, t1, hamm
 nop
 j {BASE+8}
 li t1, 13
hamm:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la a0, 0x80096518
 la a1, {STAGE+544}
 jal 0x80048234
 nop
 la a0, 0x80096510
 la a1, {STAGE+20}
 jal 0x8004a6a4
 nop
 lw ra, 16(sp)
 li v0, 1
 jr ra
 addiu sp, sp, 24
''')
    put(PREVIEW,a.finish());put(BASE,struct.pack('<II',0x08000000|PREVIEW>>2&0x3FFFFFF,0))
    a=ExtAssembler(RANDOM)
    a.add('''random:
 jal 0x8004b5dc
 nop
 li t0, 14
 divu v0, t0
 mfhi v0
 sltiu t0, v0, 12
 bne t0, zero, index
 nop
 addiu v0, v0, 1
index:
 j 0x80091658
 addu v0, v0, s5
''')
    put(RANDOM,a.finish())
    put(BASE+0x838,struct.pack('<I',BASE+0x860))
    put(BASE+0x84E,bytes([0]));put(BASE+0x860,b'HAMM\0')
    label=h.label_tim()
    assert LABEL+len(label)<=ART
    assert len(original)<=LABEL-BASE
    put(LABEL,label);put(ART,h.select_art())
    # BAG1's dedicated stage-select thumbnail. Index is verified by the
    # contact sheet in notes/hamm_port; retain the game's own artwork.
    from bpe import decompress
    from tim2png import tim_to_images
    thumbs=h.f.kids(decompress((h.f.BAG1/'DFS1/ST_SEL.BPE').read_bytes()))
    im=tim_to_images(thumbs[26])[0].resize((186,60),Image.Resampling.LANCZOS)
    im.save(h.OUT/'stage_preview.png')
    put(STAGE,h.rgba_tim(im,1,(640,256),(512,511)))
    assert BASE+len(out)<0x800F8CF8
    from burger_select import extend as burger_extend
    return burger_extend(bytes(out))
