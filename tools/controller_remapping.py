"""Compile the new remapping allocation and import guarded Studio edits.

No existing generator baseline changes. The resident code's hex transport is
decoded only after table relocation, into the now-vacant short-command slot.
"""
import hashlib,json,struct,subprocess,sys
from pathlib import Path
from ce_c_functions import toolchain
from hamm_studio import Plan,request
from build_options_menus import BINDINGS
ROOT=Path(__file__).resolve().parents[1]
WORK=ROOT/'BAG2_build/generated/controller_remapping'
RESIDENT=0x8004EDCC
TRANSPORT=0x800A3800
RECEIPT=ROOT/'decomp/controller_remapping/imported.json'
SOURCES=('tools/options_menus/remapping.c','tools/options_menus/remap_input.c',
         'tools/options_menus/remap_policy.h',
         'decomp/controller_remapping/assets/remap_art.c','tools/options_menus/rivals_menu.c')

def record_import():
    p=Plan()
    payload=p.get('CE Options Menus',0x800A2000,0x1F00)
    RECEIPT.write_text(json.dumps(dict(schema=1,
        sources={n:hashlib.sha256((ROOT/n).read_bytes()).hexdigest() for n in SOURCES},
        allocation_sha256=hashlib.sha256(payload).hexdigest(),
        heading_sha256=hashlib.sha256(p.get('CE Options Menus',0x800A1000,0x1000)).hexdigest(),
        icons_sha256=hashlib.sha256(p.get('CE Options Menus',0x800A7AC0,0x540)).hexdigest(),
        rivals_sha256=hashlib.sha256(p.get('CE Options Menus',0x800A0A00,0x600)).hexdigest(),
        symbols=json.loads((WORK/'symbols.json').read_text())),indent=2)+'\n')

def compile_unit(source,base,bindings,first=''):
    WORK.mkdir(parents=True,exist_ok=True)
    tc=toolchain();stem=Path(source).stem
    obj=WORK/(stem+'.o');elf=WORK/(stem+'.linked');out=WORK/(stem+'.bin')
    ld=WORK/(stem+'.ld')
    ld.write_text('OUTPUT_ARCH(mips)\n'+''.join(f'PROVIDE({k} = 0x{v:X});\n' for k,v in bindings.items())+
        f'SECTIONS {{ .code 0x{base:X} : {{ '+(f'*({first}) ' if first else '')+'*(.text*) *(.rodata*) *(.data*) *(.bss*) } '
        '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    subprocess.run([str(tc['gcc']),'-march=r3000','-mtune=r3000','-mabi=32','-msoft-float',
        '-mno-abicalls','-fno-pic','-G0','-Os','-std=c11','-ffreestanding','-fno-builtin',
        '-fno-common','-fno-stack-protector','-fno-unwind-tables','-fno-asynchronous-unwind-tables',
        '-Wall','-Werror','-c',str(ROOT/source),'-o',str(obj)],check=True)
    subprocess.run([str(tc['ld']),'--no-undefined','-T',str(ld),'-o',str(elf),str(obj)],check=True)
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')),'-O','binary','-j','.code',str(elf),str(out)],check=True)
    listing=subprocess.check_output([str(tc['objdump']),'-t',str(elf)],text=True)
    symbols={f[-1]:int(f[0],16) for line in listing.splitlines() if len(f:=line.split())>=6 and len(f[0])==8 and all(c in '0123456789abcdefABCDEF' for c in f[0])}
    (WORK/(stem+'.dis.txt')).write_text(subprocess.check_output([str(tc['objdump']),'-dr',str(elf)],text=True))
    return out.read_bytes(),symbols

def make():
    p=Plan();name='CE Options Menus'
    def target(module,a):return (int.from_bytes(p.get(module,a,4),'little')&0x3FFFFFF)*4|0x80000000
    bindings=dict(BINDINGS,PreviousUpdate=target(name,0x800A0000),
        PreviousDispatch=target(name,0x800A0010),PreviousPopup=target('Title and Options',0x80092864),
        RetailUpdate=0x80092828)
    # Stop repeat imports from binding wrappers back to themselves.
    previous=None
    if bindings['PreviousUpdate']>=0x800A2000:
        previous=json.loads((WORK/'import_plan.json').read_text())
        bindings=json.loads((WORK/'symbols.json').read_text())['bindings']
    bindings.update(save=0x800A37E0,work=0x800A37E4,
        MemCard_ProbeRetry=0x80023D90,MemCard_SaveRetry=0x80023E3C,
        NativeHelpSprite=0x800A0100)
    code,symbols=compile_unit('tools/options_menus/remapping.c',0x800A2000,bindings)
    assert len(code)<=0x1600,len(code) # 800A3600 holds the Japanese selector TIM.
    expected=bytearray(0x1F00)
    if (WORK/'allocation.bin').exists():
        expected[:]=(WORK/'allocation.bin').read_bytes()
    elif previous and previous.get(name):
        for q in previous[name]:
            a=int(q['address'],16)
            if 0x800A2000<=a<0x800A3F00:
                expected[a-0x800A2000:a-0x800A2000+len(bytes.fromhex(q['new']))]=bytes.fromhex(q['new'])
    elif previous is not None:
        # One-time migration from the first import receipt, before allocation
        # snapshots were added. Only accept bytes from the successfully built
        # candidate's preserved Studio/prelink component, with exact equality.
        import ce_ghidra as g
        from bag2icons import child
        archive=(ROOT/'BAG2_build/candidate/prelink/BUST2.BIN').read_bytes()
        component=child(archive,2)[12:]
        expected[:]=component[0x800A2000-0x8008F6C0:0x800A3F00-0x8008F6C0]
    assert p.get(name,0x800A2000,0x1F00)==expected, 'Independent Studio allocation edit; reconcile it'
    resident,rs=compile_unit('tools/options_menus/remap_input.c',RESIDENT,{})
    assert len(resident)<=0x240,len(resident)
    transport=b'REMAP001'+struct.pack('<I',len(resident))+resident.hex().upper().encode()
    assert len(transport)<=0x700
    from c_assets import compile_source
    art=compile_source(ROOT/'decomp/controller_remapping/assets/remap_art.c')
    heading=art['controller_remap_tim'];icons=art['controller_remap_icons']
    selector=art['controller_remap_selector_arrows']
    assert heading==(ROOT/'tools/assets/options/controller_remap.tim').read_bytes()
    assert len(heading)<=0x1000 and len(icons)<=0x540
    assert len(selector)==208
    # New art allocations must be blank on first import and byte-identical to
    # their pinned receipt on subsequent imports. Never replace existing art.
    receipt=json.loads(RECEIPT.read_text())
    rivals,rv=compile_unit('tools/options_menus/rivals_menu.c',0x800A0A00,
        dict(NativeFrame=0x80096990,NativeCursor=0x80095E90,NativeText=0x8001F970),
        first='.text.rivals_frame')
    assert rv['CE_RivalsFrame']==0x800A0A00 and len(rivals)<=0x600
    current=p.get(name,0x800A0A00,0x600)
    if 'rivals_sha256' in receipt:
        assert hashlib.sha256(current).hexdigest()==receipt['rivals_sha256'], 'Independent Rivals edit; reconcile it'
    else:assert not any(current), 'Rivals allocation occupied'
    p.put(name,0x800A0A00,rivals+bytes(0x600-len(rivals)),'C Rivals top-alignment wrappers',True)
    # All native label/value paths share the same offset. The cursor wrapper
    # temporarily changes only the row read by the native cursor renderer.
    old_rv=receipt.get('symbols',{}).get('rivals',{})
    def guarded(module,address,old,new,why):
        if isinstance(old,int):old=struct.pack('<I',old)
        if isinstance(new,int):new=struct.pack('<I',new)
        current=p.get(module,address,len(new))
        assert current in (old,new), f'Independent Rivals edit {address:08X}: {current.hex()}'
        p.put(module,address,new,why,True)
    pages='CE Options Pages'
    current=int.from_bytes(p.get(pages,0x8009E618,4),'little')
    assert current in (0x8009E6A2,old_rv.get('CE_RepeatRivalsLabel'),rv['CE_RepeatRivalsLabel'])
    p.word(pages,0x8009E618,rv['CE_RepeatRivalsLabel'],'Repeat Rivals above Character Pool')
    guarded(pages,0x8009E61C,0x8009E6BE,0x8009E6A2,'Character Pool row 3')
    guarded(pages,0x8009E62F,b'\x02',b'\x03','Three Rivals rows')
    guarded(pages,0x8009E652,b'\0',b'\x20','Repeat Rivals saved toggle bit')
    guarded(pages,0x8009DF70,0x24080002,0x24080003,'Return from pool to row 3')
    guarded(pages,0x8009E0D0,0x240A0002,0x240A0003,'Launch pool from row 3')
    guarded(pages,0x8009E2A4,0x3C08800A,0,'Keep Repeat Rivals label when random is off')
    guarded(pages,0x8009E2A8,0x2508E6BE,0,'Keep Repeat Rivals label when random is off')
    guarded(pages,0x8009E2EC,0x8E840008,0x8E84000C,'Dim Character Pool row 3')
    guarded(pages,0x8009E2F4,0x24060076,0x24060092,'Dim Character Pool row 3 position')
    guarded(name,0x800A0894,0x30420010,0x24020010,'Repeat Rivals remains visible')
    hooks=[('CE Options Pages',0x8009E574,0x8001F970,'CE_RivalsText'),
           (name,0x800A01E4,0x8001F970,'CE_RivalsText'),
           (name,0x800A0858,0x8001F970,'CE_RivalsText')]
    base,live=p.data[name]
    # These exact old call sites are read from the preserved legacy allocation.
    for address in range(0x800A0100,0x800A0980,4):
        word=struct.unpack_from('<I',live,address-base)[0]
        if word>>26!=3:continue
        target=0x80000000|((word&0x3FFFFFF)<<2)
        for native,symbol in ((0x80095E90,'CE_RivalsCursor'),(0x80096990,'CE_RivalsFrame')):
            if target==native or target==old_rv.get(symbol):hooks.append((name,address,native,symbol))
    for module,address,native,symbol in hooks:
        word=struct.unpack('<I',p.get(module,address,4))[0]
        actual=0x80000000|((word&0x3FFFFFF)<<2)
        assert word>>26==3 and actual in (native,old_rv.get(symbol)), f'Independent Rivals hook {address:08X}'
        p.jump(module,address,rv[symbol],True,'Rivals row-relative text/cursor/frame')
    for address,length,key,data in [(0x800A1000,0x1000,'heading_sha256',heading),
                                    (0x800A7AC0,0x540,'icons_sha256',icons)]:
        current=p.get(name,address,length)
        if key in receipt:
            assert hashlib.sha256(current).hexdigest()==receipt[key], 'Independent art edit; reconcile it'
        else:assert not any(current), 'New art allocation occupied'
        padded=data+bytes(length-len(data))
        for off in range(0,length,2048):
            p.put(name,address+off,padded[off:off+2048],'Supplied Controller Remap heading / retail icons',True)
    desired=bytearray(0x1F00);desired[:len(code)]=code
    desired[0x1600:0x1600+len(selector)]=selector
    struct.pack_into('<II',desired,0x17E0,0x8004F650,0x801919F8)
    desired[0x1800:0x1800+len(transport)]=transport
    (WORK/'allocation.next.bin').write_bytes(desired)
    for offset in range(0,len(desired),2048):
        p.put(name,0x800A2000+offset,desired[offset:offset+2048],
            'Remapping C, retail icons, saved-base pointers and resident transport',True)
    p.jump(name,0x800A0000,symbols['CE_RemapUpdate'],why='Controller Remapping update')
    p.jump(name,0x800A0010,symbols['CE_RemapDispatch'],why='Controller Remapping drawing')
    p.jump('Title and Options',0x80092864,symbols['CE_RemapPopup'],True,'Controller Remapping dropdown')
    # TWEAKS row 1 since 2026-11-18 (row 2 before TWEAKS > SOUNDTRACK was removed; tools/options_menus/sound_soundtrack.py)
    p.word('CE Options Pages',0x8009E5AC+20+4,symbols['CE_RemapLabel'],'Tweaks row 1 label')
    p.put('CE Options Pages',0x8009E627,b'\x02','Tweaks navigation includes remapping',False)
    (WORK/'import_plan.json').write_text(json.dumps(p.changes,indent=2))
    (WORK/'symbols.json').write_text(json.dumps(dict(menu=symbols,resident=rs,bindings=bindings,rivals=rv),indent=2))
    return p

def install(exe,bodies):
    """Called after native_tables and save_block installation, never on inputs."""
    if 'CE Options Menus' not in bodies:return
    base,body=bodies['CE Options Menus'];at=TRANSPORT-base
    if body[at:at+8]!=b'REMAP001':return
    receipt=json.loads(RECEIPT.read_text())
    for name,digest in receipt['sources'].items():
        if hashlib.sha256((ROOT/name).read_bytes()).hexdigest()!=digest:
            raise ValueError('Remapping C changed since guarded Studio import: '+name)
    allocation=body[0x800A2000-base:0x800A3F00-base]
    if hashlib.sha256(allocation).hexdigest()!=receipt['allocation_sha256']:
        raise ValueError('Remapping Studio allocation differs from its C import receipt')
    for address,length,key in [(0x800A1000,0x1000,'heading_sha256'),(0x800A7AC0,0x540,'icons_sha256'),
                               (0x800A0A00,0x600,'rivals_sha256')]:
        if hashlib.sha256(body[address-base:address-base+length]).hexdigest()!=receipt[key]:
            raise ValueError('Remapping artwork differs from its guarded import receipt')
    import relayout,save_block
    if relayout.SHIFT!=0x14A0 or save_block.INSTANCES[0].new!=0x800548CC:
        raise ValueError('Remapping resident ABI requires reconciliation with the new global/save layout')
    size=int.from_bytes(body[at+8:at+12],'little')
    if not 0<size<=0x240:raise ValueError('Remapping resident size')
    code=bytes.fromhex(body[at+12:at+12+size*2].decode('ascii'))
    import native_tables as N
    N.layout()
    if any(t.new<RESIDENT+len(code) and RESIDENT<t.new+t.new_size for t in N.TABLES):
        raise ValueError('Remapping resident overlaps a relocated table')
    offset=0x800+RESIDENT-0x80010000
    exe[offset:offset+size]=code
    # Install this jump after data-flow analysis. Before relocation its target
    # contains the original table bytes, which are not executable instructions.
    hook=0x800+0x800229FC-0x80010000
    if exe[hook:hook+8]!=bytes.fromhex('0680083cf806028d'):
        # The original lhu/lw offset has already moved with BSS.
        if exe[hook:hook+8]!=bytes.fromhex('0680083c981b028d'):
            raise ValueError('Remapping input hook differs from reviewed original/relinked code')
    # The VBlank callback's native leaf touches only t0 among temporary
    # registers. Keep that live callback contract when calling compiled C,
    # which is allowed to use all t registers under the ordinary o32 ABI.
    from build_debug_menu import Assembler
    a=Assembler(0x800229FC)
    regs=['t0','t1','t2','t3','t4','t5','t6','t7','t8','t9','ra']
    lines=['addiu sp, sp, -48']
    lines += [f'sw {reg}, {i*4}(sp)' for i,reg in enumerate(regs)]
    lines += [f'jal {RESIDENT}','nop']
    lines += [f'lw {reg}, {i*4}(sp)' for i,reg in enumerate(regs)]
    lines += ['addiu sp, sp, 48','jr ra','nop']
    a.add('\n'.join(lines));bridge=a.finish()
    assert len(bridge)<=0xB8
    exe[hook:hook+len(bridge)]=bridge

if __name__=='__main__':
    p=make()
    if '--apply' in sys.argv:
        for name,changes in p.changes.items():
            path=next(c['project_path'] for c in p.m['components'] if c['name']==name)
            print(request('patch_bytes',project='BAG2CE_Studio',path=path,
                changes=json.dumps([{k:v for k,v in c.items() if k!='reason'} for c in changes])))
            import time
            for attempt in range(8):
                try:
                    print(request('save_program',project='BAG2CE_Studio',path=path));break
                except RuntimeError as e:
                    if 'PROGRAM_BUSY' not in str(e) or attempt==7:raise
                    time.sleep(.5)
        (WORK/'allocation.bin').write_bytes((WORK/'allocation.next.bin').read_bytes())
        # Export Studio before recording this receipt so Plan reads live edits.
        # The caller runs BAG2CE_ExportEdits, then record_import().
    print('Prepared',sum(map(len,p.changes.values())),'guarded edits')
