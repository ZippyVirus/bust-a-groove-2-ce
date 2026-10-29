"""Append a mapped CE submenu extension without replacing existing Studio bytes.

The original initialized prefix and packed controller are preserved. The DBI
body grows into its BSS, keeps its total RAM extent, and moves to the archive
tail. All existing archive entries keep their offsets. Studio owns hook edits.
"""
from pathlib import Path
import hashlib
import json
import struct
import subprocess
from bag2icons import child, overlaps, rects_for_tim
from bust2inv import table
from build_debug_menu import Assembler
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT/'BAG2_build/generated/options_menus'
BASE, START, SIZE, BUFFER = 0x8008F6C0, 0x800A0000, 0x8000, 0x800B0000
PREFIX = 59369
NAMES = {1:'tweaks',2:'soundtrack',3:'debug',5:'rivals'}
BINDINGS = dict(Loader=0x8009D7AC, NativeMain=0x8009311C,
    DrawPanel=0x800963D0, DrawScaled=0x800979C8,
    DrawCursor=0x80095E90, TransitionStart=0x8009636C,
    TransitionPeak=0x8009638C, Effect=0x8002D230, Text=0x8001F970,
    LoadImage=0x80048234,
    SetSprt=0x8004AECC, SetDrawTPage=0x8004AF6C, Logos=START+0x3F00)
BINDINGS.update(RetailPopup=0x800951A0, PopupAnimateOpen=0x800951E8,
    PopupFrame=0x80096990)

def extension(source='menus_base.c'):
    WORK.mkdir(parents=True,exist_ok=True)
    tc=toolchain()
    # DuckStation recursively scans the workspace and treats .elf as a game.
    # Keep this compiler intermediate outside its recognized extensions.
    obj=WORK/'menus.o'; elf=WORK/'menus.linked'; script=WORK/'menus.ld'
    script.write_text('OUTPUT_ARCH(mips)\n' + '\n'.join(
        f'PROVIDE({n} = 0x{v:X});' for n,v in BINDINGS.items()) + '''
SECTIONS {
 .menus 0x800A0100 : { *(.text*) *(.rodata*) *(.data*) *(.bss*) *(COMMON) }
 /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) }
 ASSERT(SIZEOF(.menus) <= 0x3E00, "menu code overflow")
}
''')
    subprocess.run([str(tc['gcc']),'-march=r3000','-mtune=r3000','-mabi=32',
        '-msoft-float','-mno-abicalls','-fno-pic','-G0','-Os','-std=c11',
        '-ffreestanding','-fno-builtin','-fno-common','-fno-stack-protector',
        '-fno-unwind-tables','-fno-asynchronous-unwind-tables',
        '-Wall','-Werror','-c',str(ROOT/'tools/options_menus'/source),'-o',str(obj)],check=True)
    subprocess.run([str(tc['ld']),'--no-undefined','--fatal-warnings','-T',str(script),
        '-Map',str(WORK/'menus.map'),'-o',str(elf),str(obj)],check=True)
    symbols={}
    listing=subprocess.check_output([str(tc['objdump']),'-t',str(elf)],text=True)
    for line in listing.splitlines():
        fields=line.split()
        if len(fields)>=6 and fields[-1].startswith('CE_Menu'):
            symbols[fields[-1]]=int(fields[0],16)
    binary=tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')
    subprocess.run([str(binary),'-O','binary','-j','.menus',str(elf),str(WORK/'menus.bin')],check=True)
    code=(WORK/'menus.bin').read_bytes()
    result=bytearray(SIZE)
    result[0x100:0x100+len(code)]=code
    a=Assembler(START)
    a.add(f'j {symbols["CE_MenuUpdate"]}\nnop\nnop\nnop\n'
          f'j {symbols["CE_MenuDispatch"]}\nnop\nnop\nnop\n'
          f'jal {symbols["CE_MenuEnter"]}\nnop\nj 0x8009E250\nnop\n'
          f'jal {symbols["CE_MenuBack"]}\nnop\nj 0x8009E250\nnop')
    result[:64]=a.finish()
    at=0x4000; assets=[]
    for page,name in NAMES.items():
        raw=bytearray((ROOT/f'tools/assets/options/{name}.tim').read_bytes())
        assert struct.unpack_from('<II',raw)==(16,8)
        assert struct.unpack_from('<I2H',raw,8)==(44,0,0)
        _,_,_,cw,ch=struct.unpack_from('<I4H',raw,8)
        assert (cw,ch)==(16,1)
        block,x,y,w,h=struct.unpack_from('<I4H',raw,52)
        assert len(raw)==52+block and block==12+w*h*2 and w<=64 and h<=46
        struct.pack_into('<2H',raw,12,960,511)
        struct.pack_into('<2H',raw,56,960,256)
        assert at+len(raw)<=SIZE
        result[at:at+len(raw)]=raw
        struct.pack_into('<I2H',result,0x3F00+page*8,START+at,w*4,h)
        assets.append(dict(name=name,page=page,offset=at,width=w*4,height=h,
            source_sha256=hashlib.sha256((ROOT/f'tools/assets/options/{name}.tim').read_bytes()).hexdigest()))
        at=(at+len(raw)+3)&~3
    (WORK/'extension.bin').write_bytes(result)
    (WORK/'symbols.json').write_text(json.dumps(symbols,indent=2))
    (WORK/'assets.json').write_text(json.dumps(assets,indent=2))
    (WORK/'menus.dis.txt').write_text(subprocess.check_output([str(tc['objdump']),'-dr',str(elf)],text=True))
    return bytes(result)

def build(raw):
    payload=extension()
    data=bytearray(raw); old=child(data,2)
    assert old[:4]==b'DBI_'
    body,bss=struct.unpack_from('<II',old,4)
    assert body==PREFIX and len(old)==12+body
    newbody=START-BASE+SIZE
    assert newbody<body+bss and BUFFER>=START+SIZE
    # Free during Options: framebuffers occupy x<512, and these banks are the
    # common font/UI, title and options textures that can remain resident.
    used=[]
    for bank in [0,7,8,11,14]:
        package=child(data,bank)
        for i in range(len(table(package))):
            tim=child(package,i)
            if tim[:4]==b'\x10\0\0\0': used+=rects_for_tim(tim,i)
    for rect in [dict(x=960,y=256,w=64,h=46),dict(x=960,y=511,w=16,h=1)]:
        assert not any(overlaps(rect,r) for r in used),rect
    grown=bytearray(b'DBI_'+struct.pack('<II',newbody,body+bss-newbody))
    grown+=old[12:]+bytes(START-BASE-body)+payload
    # Native overlay loader 8002A6C0 has a guarded Studio frame allocation of
    # 0x19068 (formerly 0x15068). Include CD sector rounding and saved registers.
    assert ((len(grown)+2047)&~2047)+16 <= 0x19068-16
    assert grown[12:12+body]==old[12:]
    data+=bytes((-len(data))%2048)
    struct.pack_into('<II',data,8+2*8,len(data),len(grown))
    data+=grown
    return bytes(data)

def map_workspace():
    """Add the new component; retain every existing baseline and program."""
    from ce_ghidra import MANIFEST, sha
    m=json.loads(MANIFEST.read_text())
    payload=extension()
    name='CE Options Menus'
    if any(c['name']==name for c in m['components']):
        raise ValueError('CE Options Menus is already mapped; preserve its baseline')
    prefix=next(c for c in m['components'] if c['name']=='Title and Options')
    assert prefix['size']==PREFIX
    prefix['locator']['mapped_size']=PREFIX
    packed=next(c for c in m['components'] if c['name']=='CE Options Pages')
    packed['locator']['container']=dict(prefix['locator'])
    baseline=MANIFEST.parent/'baseline'/f'{name}.bin'
    if baseline.exists():
        raise ValueError('Refusing to replace an existing extension baseline')
    baseline.write_bytes(payload)
    m['components'].append(dict(name=name,file='BUST2.BIN',
        locator=dict(kind='overlay_region',entry=2,offset=START-BASE,size=SIZE),
        base=f'{START:08X}',size=SIZE,baseline_sha256=sha(payload),
        baseline=str(baseline),project_path='/CE Workspace/CE Additions/Options/'+name,
        mapping_evidence='tools/build_options_menus.py extends Title/Options DBI initialized body, preserving its old prefix and total BSS end. State 21 calls 800A0000; native dispatch calls 800A0010; packed enter/back jump to 800A0020/30. Temporary asset buffer moves to 800B0000.',
        address_status='800A0000..800A7FFF initialized with overlay 2; code at +0x100, logo descriptors +0x3F00, supplied TIMs +0x4000. Only resident with Title/Options, not Character Select.'))
    MANIFEST.write_text(json.dumps(m,indent=2)+'\n')

if __name__=='__main__':
    import sys
    if '--map-workspace' in sys.argv: map_workspace()
    else: extension('menus.c' if '--compile-edited' in sys.argv else 'menus_base.c')
