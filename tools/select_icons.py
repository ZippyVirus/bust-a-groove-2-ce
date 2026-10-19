"""24-cell select grid, carried in Frida's independently loaded row-40 blob.

The attachment is column-major (seven icons per column). Public positions are
screen reading order, while the game's object numbers follow character IDs.
All source discs and the persistent card are read-only inputs.
"""
from pathlib import Path
import json
import struct

from PIL import Image
from build_debug_menu import Assembler
from build_frida_select_art import parse_patch

ROOT = Path(__file__).resolve().parents[1]
BUF = 0x80098000
START = 0xA000
CODE = BUF + START
GRID, UV, DESC = BUF + 0xA800, BUF + 0xA840, BUF + 0xA900
COLOR, NAMES, PROFILE, TIM = [BUF + x for x in (0xAE80, 0xAF00, 0xB000, 0xB200)]
BASE, OFF = 0x8008F6C0, 0x7E80C
GROUP = 0x80097000
ACTIVE = 24
COUNT = 24
ROWS = [[1,3,6,2],[4,11,10,9],[8,5,13,12],[7,14,17,15],
        [16,18,19,20],[21,22,23,24],[0,0,0,0]]
# Objects 0..11 retain their retail symbols; 12..17 use independent '?' cells.
SPRITES = [8,2,12,5,7,6,4,1,9,11,3,10,15,16,17,18,19,20,23,24,25,26,27,28]


def original():
    return (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()


def source(ram, size):
    return original()[OFF + ram - BASE:OFF + ram - BASE + size]


def atlas():
    from bpe import decompress
    from bag2icons import child
    from tim2png import c16
    # The source canvas has transparent padding below its seven populated rows.
    im = Image.open(ROOT / 'tools/select_assets/character_icons.png').convert('RGBA')
    im = im.crop((0, 0, 178, 196)).resize((176,196), Image.Resampling.NEAREST)
    old = child(decompress(child(original(),13)),1)
    pal = struct.unpack_from('<16H',old,20)
    rgba = [c16(v) for v in pal]
    transparent = pal.index(0)
    opaque = [i for i,v in enumerate(pal) if v]
    indices = []
    for r,g,b,a in im.getdata():
        indices.append(transparent if a < 128 else min(opaque, key=lambda i:
            sum((v-w)**2 for v,w in zip((r,g,b),rgba[i][:3]))))
    packed = bytes(indices[i] | indices[i+1]<<4 for i in range(0,len(indices),2))
    # Dedicated page at (960,0), clear of select art, labels and framebuffers.
    tim = struct.pack('<III4H',16,0,12+len(packed),960,0,44,196)+packed
    return tim


def program():
    a = Assembler(CODE)
    assembly = (ROOT/'ghidra/assembly/select_icons.s').read_text()
    a.add(assembly.format_map(dict(
        atlas_rectangle=TIM+12, descriptors=DESC, extra_descriptors=COUNT-18,
        frida_descriptor=DESC+18*48, frida_palette=BUF+0x800+0x14,
        frida_pixels=BUF+0x800+0x220, group=GROUP,
        group_end=GROUP+12+COUNT*28, first_icon=GROUP+12, icon_count=COUNT)))
    return a


def extension():
    a = program()
    payload = bytearray(TIM-CODE)
    def put(addr, data):
        o = addr-CODE
        payload[o:o+len(data)] = data
    put(CODE,a.finish())
    thunks = (ROOT/'BAG2_build/generated/frida_select/icon_thunks.bin').read_bytes()
    put(CODE+0x400,thunks)
    put(GRID,b''.join(struct.pack('<4h',*r) for r in ROWS))
    put(UV,bytes(x for n in SPRITES for x in (((n-1)//7)*44,((n-1)%7)*28,44,28)))
    put(COLOR,source(0x80096118,72)+source(0x80096118,4)*(COUNT-18))
    put(NAMES,source(0x80096B00,144)+bytes([0,226,144,27,1,0,0,0])+source(0x80096B00,8)*(COUNT-19))
    put(PROFILE,source(0x80096BC4,216)+bytes([1]+[255]*11)+source(0x80096BC4,12)*(COUNT-19))
    put(TIM,atlas())
    assert BUF+START+len(payload) < 0x800F8CF8
    return bytes(payload)


def main():
    b = bytearray(original())
    folder = ROOT / 'patches/experimental/frida_select'
    for name in ('frida_select_row.patch','frida_select_row_art.patch'):
        for off,old,new in parse_patch(folder/name):
            assert b[off:off+len(old)] == old
            b[off:off+len(new)] = new
    lines = []
    def put(addr,data,why):
        off = OFF+addr-BASE
        old = b[off:off+len(data)]
        lines.append(f'@0x{off:X}: {old.hex(" ")} -> {data.hex(" ")} ; {why}')
        b[off:off+len(data)] = data
    def word(addr,w,why): put(addr,struct.pack('<I',w),why)
    def imm(addr,n,why):
        off=OFF+addr-BASE
        w=struct.unpack_from('<I',b,off)[0]
        word(addr,(w&0xFFFF0000)|(n&0xFFFF),why)
    a=program()
    # Append compact relocation thunks to the separately loaded executable payload.
    # Each replaces an addiu and its following non-control instruction.
    thunk_code=bytearray()
    def pointer(addr,target):
        off=OFF+addr-BASE
        old,following=struct.unpack_from('<II',b,off)
        assert old>>26==9 and following>>26 not in (1,2,3,4,5,6,7)
        reg=(old>>16)&31
        thunk=CODE+0x400+len(thunk_code)
        thunk_code.extend(struct.pack('<5I',15<<26|reg<<16|((target+0x8000)>>16)&65535,
            9<<26|reg<<21|reg<<16|target&65535,following,
            2<<26|((addr+8)>>2)&0x3ffffff,0))
        put(addr,struct.pack('<II',2<<26|(thunk>>2)&0x3ffffff,0),f'relocated table {target:08X}')
    for addr in (0x800922B8,0x8009235C,0x8009260C): pointer(addr,GRID)
    pointer(0x8008F814,UV)
    # The retail loader continues resolving the original 18 descriptors in place.
    for addr in (0x80092114,0x80092EC8,0x80094EC8,0x800950BC,0x800952C0):pointer(addr,DESC)
    for addr in (0x80092F44,0x80094F34,0x800951F8):pointer(addr,COLOR)
    pointer(0x800932D8,NAMES)
    pointer(0x80093DC0,PROFILE)
    assert 0x400+len(thunk_code)<=0x800
    (ROOT/'BAG2_build/generated/frida_select/icon_thunks.bin').write_bytes(thunk_code)
    word(0x80096E3C+44,2<<26|(a.labels['load']>>2)&0x3ffffff,'upload replacement sheet after row-40 load')
    word(0x8008F834,3<<26|(a.labels['init']>>2)&0x3ffffff,'initialize 24 grid cells on the dedicated atlas page')
    for addr in (0x800917D0,0x80091974):word(addr,3<<26|(a.labels['fix']>>2)&0x3ffffff,'Heat test positions before final selection store')
    for addr in (0x80092350,0x8009267C):imm(addr,6,'six roster rows')
    for addr in (0x8008F88C,0x8008F8D4,0x8008F95C):imm(addr,34,'fit six full rows inside the visible area with overscan cropped')
    imm(0x80094934,12,'raise select heading four pixels to leave room for the top cursor label')
    for addr in (0x800924DC,0x800925F8,0x80090E14):imm(addr,COUNT,'24 cells')
    for addr in (0x800929A8,0x800920E0,0x800903A8,0x80090530,0x800906BC,0x80090880,0x80090EC8,0x80090FD8):imm(addr,COUNT-1,'24 cells, last index 23')
    imm(0x800920E4,12+(COUNT-1)*28+25,'last cursor flag in enlarged group')
    imm(0x800926C0,0xFC,'Frida and Heat test positions enabled; retail unlock flags preserved')
    # All locked records use the replacement atlas's blank at column 2, row 7.
    # Existing override already writes (44,168); keep that tile intact.
    head=['# name: Character select top-left 24-cell icon grid','# region: USA','# file: BUST2.BIN',
          '# description: Generated by tools/select_icons.py; applies after the Frida select patches.',
          '# tested: see notes/select_icons/HANDOFF.md']
    (folder/'zz_select_icons.patch').write_text('\n'.join(head+lines)+'\n')
    report=[]
    for r,row in enumerate(ROWS[:-1]):
        for c,obj in enumerate(row):
            if 0 < obj <= ACTIVE:report.append(dict(position=len(report)+1,object=obj-1,sprite=SPRITES[obj-1],row=r,column=c))
    (ROOT/'notes/select_icons/mapping.json').write_text(json.dumps(report,indent=2)+'\n')
    print('24 grid cells, all selectable; no trailing blank row')


if __name__=='__main__':main()
