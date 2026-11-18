"""WIDESCREEN (Options > TWEAKS): build, receipt and final-link install. New CE feature, 2026-11-01.

    python tools/widescreen.py compile              # assemble tools/widescreen/resident.S, write the receipt
    python tools/widescreen.py check                # receipt matches the sources
    python tools/widescreen.py menu                 # plan the Options row (guarded Studio edits)
    python tools/widescreen.py menu --apply         # ... import into canonical Studio (Studio lock!)
    python tools/widescreen.py menu --offline       # ... or write only this checkout's edits.json

Design and evidence: notes/widescreen_20261101/HANDOFF.md.

Resident part. It runs every frame in every game mode, so it must live in the executable.
It is linked at FINAL (relinked) addresses into vacated character-table slots and installed
by tools/relayout.py after native_tables/save_block/remapping, like the Controller Remap
resident routine: Studio still holds the original tables at these addresses, and the
relink's data-flow analysis must never see references into them. The exe instruction edits
that point at it are installed at the same time, each guarded by the expected relinked bytes.
The assembled bytes are committed in decomp/widescreen/resident.json with the source hash,
so a build needs no assembler; a changed source without a new receipt stops the build.

Menu part. tools/options_menus/widescreen_menu.c is ordinary Studio-mapped code in CE Options
Menus, imported like DEBUG > CPU LEVEL (tools/options_menus/cpu_level.py).
"""
import hashlib
import json
import struct
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCES = (ROOT / 'tools/widescreen/resident.S',)
RECEIPT = ROOT / 'decomp/widescreen/resident.json'
WORK = ROOT / 'BAG2_build/generated/widescreen'

# Vacated slots (tools/native_tables.py moves these tables to the new data area; checked
# against every other re-use by notes/widescreen_20261101/vacated_slots.py).
SLOTS = {
    '.ws_data': (0x800527D0, 0x800527F4, 'HitReactionClip'),
    '.ws_sx': (0x8005279C, 0x800527C0, 'WinnerVoiceId'),
    '.ws_frame': (0x8005663C, 0x8005674C, 'CharOverlay_Event tail + CharOverlay_HandlerC + CharAnimBlock'),
    '.ws_hud': (0x8003B8BC, 0x8003B9DC, 'CharModelRows'),
    '.ws_rect': (0x800448CC, 0x800449EC, 'CharOverlayRows'),
    '.ws_poly': (0x8004F4C8, 0x8004F53C, 'CharDanceBytes tail (after added_stages, 8004F4C8)'),
    '.ws_tile': (0x80056990, 0x800569D8, 'LoadPortraits'),
    '.ws_cull': (0x8004BD18, 0x8004BD90, 'dead PsyQ routine FUN_8004BD18'),
}
# Slots that are not vacated tables but unreferenced library code: install checks the retail bytes.
DEAD_SLOTS = {'.ws_cull': 'b35bde426de4e1b19238a6bc06a601db2535aeac07de29c5a45461dd62283c01'}
LIBGPU = dict(PutDispEnv=0x800487B8, DrawOTagEnv=0x800486AC)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls',
         '-fno-pic', '-G0', '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common',
         '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables',
         '-Wall', '-Werror']


def source_digest():
    h = hashlib.sha256()
    for path in SOURCES:
        # Independent of checkout line endings.
        h.update(path.read_bytes().replace(bytes((13, 10)), bytes((10,))))
    return h.hexdigest()


def compile_resident():
    from ce_c_functions import toolchain
    tc = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    objs, elf, ld = [WORK / (p.stem + '.o') for p in SOURCES], WORK / 'resident.linked', WORK / 'resident.ld'
    regions = ''.join(f'  {s[4:].upper()} (rwx) : ORIGIN = 0x{lo:X}, LENGTH = {hi - lo}\n'
                      for s, (lo, hi, _) in SLOTS.items())
    sections = ''.join(f'  {s} : {{ *({s}) }} > {s[4:].upper()}\n' for s in SLOTS)
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in LIBGPU.items())
                  + f'MEMORY {{\n{regions}}}\nSECTIONS {{\n{sections}'
                  '  /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) }\n}\n')
    for src, obj in zip(SOURCES, objs):
        subprocess.run([str(tc['gcc']), *FLAGS, '-c', str(src), '-o', str(obj)], check=True)
        # Anything outside the named sections (an un-sectioned helper, rodata, bss) would be
        # dropped silently by this script, so require that they are empty.
        heads = subprocess.check_output([str(tc['objdump']), '-h', str(obj)], text=True)
        for line in heads.splitlines():
            f = line.split()
            if len(f) >= 3 and f[1].startswith('.') and f[1] not in SLOTS and int(f[2], 16) \
                    and not f[1].startswith(('.reginfo', '.MIPS', '.pdr', '.comment', '.note', '.gnu')):
                raise ValueError(f'{src.name}: section {f[1]} ({int(f[2], 16)} bytes) has no slot')
    subprocess.run([str(tc['ld']), '--no-undefined', '-T', str(ld), '-o', str(elf), *map(str, objs)], check=True)
    (WORK / 'resident.dis.txt').write_text(
        subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 5 and len(f[0]) == 8 and f[-1][0] != '.'}
    objcopy = tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')
    pieces = {}
    for s, (lo, hi, _) in SLOTS.items():
        out = WORK / f'resident{s.replace(".", "_")}.bin'
        subprocess.run([str(objcopy), '-O', 'binary', '-j', s, str(elf), str(out)], check=True)
        pieces[s] = out.read_bytes()
    return pieces, symbols


def write_receipt(pieces, symbols):
    RECEIPT.parent.mkdir(parents=True, exist_ok=True)
    RECEIPT.write_text(json.dumps(dict(
        schema=1, sources=[p.relative_to(ROOT).as_posix() for p in SOURCES],
        source_sha256=source_digest(),
        slots={s: dict(address=f'{lo:08X}', end=f'{hi:08X}', vacated=why, size=len(pieces[s]),
                       code=pieces[s].hex().upper()) for s, (lo, hi, why) in SLOTS.items()},
        symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())}), indent=2) + '\n')


def receipt():
    data = json.loads(RECEIPT.read_text())
    if data['source_sha256'] != source_digest():
        raise ValueError('tools/widescreen sources changed since their receipt; run '
                         '`python tools/widescreen.py compile` and commit decomp/widescreen/resident.json')
    return data


def _li(op, rs, rt, imm):
    return struct.pack('<I', op << 26 | rs << 21 | rt << 16 | imm & 0xFFFF)


V0, V1, A0, AT, S0 = 2, 3, 4, 1, 16
LUI, ORI, ADDIU, LW, LHU, SW, SH = 0x0F, 0x0D, 0x09, 0x23, 0x25, 0x2B, 0x29


def exe_edits(symbols):
    """(address, expected relinked bytes, new bytes, why) for every instruction edit.
    Retail meaning of each site: decomp/widescreen/README.md."""
    aspect, magic = symbols['g_ViewAspectX'], symbols['g_BillboardMagic']
    hi = lambda a: (a + 0x8000) >> 16
    jal = lambda a: struct.pack('<I', 0x0C000000 | (a >> 2) & 0x3FFFFFF)
    edits = [
        (0x8001EAC8, jal(0x800487B8), jal(symbols['CE_WsPutDispEnv']),
         'Game_Main frame end: PutDispEnv through the widescreen display/HUD step'),
        # Camera_BuildView 80017A50: the view matrix's x row and x translation are scaled by
        # the value stored at 1F800000 (retail li 0x199A = 1.6, the 512-dot pixel aspect).
        # Same nine slots: the scale comes from g_ViewAspectX, the redundant lui at's go,
        # and the MATRIX pad (s0 = the camera MATRIX, +12h) marks "3D this frame".
        (0x80017CDC,
         _li(ADDIU, 0, V0, 0x199A) + _li(ADDIU, 0, V1, 0x1000) + _li(LUI, 0, AT, 0x1F80)
         + _li(SW, AT, V0, 0) + _li(LUI, 0, V0, 0x1F80) + _li(LUI, 0, AT, 0x1F80)
         + _li(SW, AT, V1, 4) + _li(LUI, 0, AT, 0x1F80) + _li(SW, AT, V1, 8),
         _li(LUI, 0, V0, hi(aspect)) + _li(LHU, V0, V0, aspect) + _li(ADDIU, 0, V1, 0x1000)
         + _li(LUI, 0, AT, 0x1F80) + _li(SW, AT, V0, 0) + _li(SW, AT, V1, 4) + _li(SW, AT, V1, 8)
         + _li(LUI, 0, V0, 0x1F80) + _li(SH, S0, V1, 0x12),
         'Camera_BuildView: horizontal scale from g_ViewAspectX; 3D-frame mark'),
    ]
    # Exe_FrameUpdateB 8002F1EC stage object visibility. Retail: lw v0,84h(sp) (the GTE FLAG);
    # nop; bltz v0,8002F378 (reject on any error bit); nop. The jal returns v0 for the same bltz,
    # which now sits one word later: its delay slot is the divu that already followed it.
    # Evidence and measurements: notes/widescreen_edges_20261113/HANDOFF.md.
    edits.append((0x8002F314,
                  struct.pack('<III', 0, 0x04400017, 0),
                  jal(symbols['CE_WsCullFlag']) + struct.pack('<II', 0, 0x04400016),
                  'stage object visibility: widescreen rejects on divide overflow only, not x/y saturation'))
    # The five billboard routines (Sprite3D_DrawFT4 8002DDE4 and its four siblings) divide
    # (w * k) << 5 by 5 with the magic 0x66666667 (lui/ori around one mflo); the magic now
    # comes from g_BillboardMagic (lw in the ori's place: its user is two instructions on).
    for lui, ori, reg in ((0x8002DC28, 0x8002DC30, V0), (0x8002DEA8, 0x8002DEB0, V0),
                          (0x8002E128, 0x8002E130, V0), (0x8002E3C4, 0x8002E3CC, V0),
                          (0x8002E6AC, 0x8002E6B0, A0)):
        edits.append((lui, _li(LUI, 0, reg, 0x6666), _li(LUI, 0, reg, hi(magic)),
                      'billboard width: magic from g_BillboardMagic'))
        edits.append((ori, _li(ORI, reg, reg, 0x6667), _li(LW, reg, reg, magic),
                      'billboard width: magic from g_BillboardMagic'))
    return edits


def install(exe):
    """Called by tools/relayout.py on the relinked executable image, after the native tables,
    save block and Controller Remap are installed (never on Studio inputs)."""
    import native_tables as N
    import relayout
    import save_block
    if relayout.SHIFT != 0x14A0 or save_block.INSTANCES[0].new != 0x800548CC:
        raise ValueError('WIDESCREEN resident addresses assume relink shift 14A0 and g_Save at '
                         '800548CC; update tools/widescreen/resident.S and recompile')
    data = receipt()
    off = lambda a: 0x800 + a - 0x80010000
    N.layout()
    homes = [(t.new, t.new + t.new_size) for t in N.TABLES if t.home is not None]
    homes += [(s.new, s.new + save_block.NEW_SIZE) for s in save_block.INSTANCES]
    homes += [(a, a + len(d)) for a, d in N.STRINGS.items()]
    homes += [(0x8004EDCC, 0x8004EDCC + 0x240)]                  # Controller Remap resident
    import added_stages as A                                     # loader, stage list, Gas-O values
    homes += [(A.LOAD, A.LOAD_END), (A.LIST, A.LIST_END), (A.GASO_VALUES, A.GASO_VALUES_END)]
    for s, (lo, hi, why) in SLOTS.items():
        slot = data['slots'][s]
        code = bytes.fromhex(slot['code'])
        if int(slot['address'], 16) != lo or len(code) > hi - lo:
            raise ValueError(f'WIDESCREEN {s}: receipt does not match slot {lo:08X}')
        if s in DEAD_SLOTS:
            if hashlib.sha256(bytes(exe[off(lo):off(hi)])).hexdigest() != DEAD_SLOTS[s]:
                raise ValueError(f'WIDESCREEN {s}: {lo:08X}..{hi:08X} is not the expected unreferenced library routine')
            at = hi
        else:
            at = lo                 # adjacent vacated slots may together hold one piece
            for t in sorted(N.TABLES, key=lambda t: t.old):
                if t.home is None and t.module == 'Main Executable' and t.old <= at < t.old + t.size:
                    at = t.old + t.size
        if at < hi:
            raise ValueError(f'WIDESCREEN {s}: {at:08X} is not inside a vacated table slot')
        if any(a < hi and lo < b for a, b in homes):
            raise ValueError(f'WIDESCREEN {s}: {lo:08X}..{hi:08X} overlaps another relocated object')
        exe[off(lo):off(lo) + len(code)] = code
    symbols = {k: int(v, 16) for k, v in data['symbols'].items()}
    for address, old, new, why in exe_edits(symbols):
        if exe[off(address):off(address) + len(old)] != old:
            raise ValueError(f'WIDESCREEN edit at {address:08X} ({why}): unexpected bytes '
                             f'{exe[off(address):off(address) + len(old)].hex()}')
        exe[off(address):off(address) + len(new)] = new


MENUS, PAGES = 'CE Options Menus', 'CE Options Pages'
MENU_SOURCE = ROOT / 'tools/options_menus/widescreen_menu.c'
MENU_BASE, MENU_LIMIT = 0x800A7500, 0x800A7800     # free after the last heading TIM (ends 800A7410)
MENU_RECEIPT = ROOT / 'decomp/widescreen/menu_import.json'
# TWEAKS rows since 2026-11-18 (TWEAKS > SOUNDTRACK removed, rows below moved up; tools/options_menus/sound_soundtrack.py):
# WIDESCREEN is row 2 (was 3) and TWEAKS' last row is 2 (was 3).
TWEAKS_LABEL_ROW2 = 0x8009E5AC + 1 * 20 + 2 * 4     # CEOptions_PageRows labels[page 1][row 2]
TWEAKS_LABEL_ROW3 = 0x8009E5AC + 1 * 20 + 3 * 4     # labels[page 1][row 3]: WIDESCREEN until 2026-11-18
TWEAKS_LAST_ROW = 0x8009E624 + 1 * 2 + 1            # {first, last} row per page; Tweaks last row 2


def compile_menu(bindings):
    from ce_c_functions import toolchain
    tc = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out, ld = (WORK / f'widescreen_menu.{x}' for x in ('o', 'linked', 'bin', 'ld'))
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in bindings.items())
                  + f'SECTIONS {{ .code 0x{MENU_BASE:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    subprocess.run([str(tc['gcc']), *FLAGS, '-c', str(MENU_SOURCE), '-o', str(obj)], check=True)
    subprocess.run([str(tc['ld']), '--no-undefined', '-T', str(ld), '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', '.code',
                    str(elf), str(out)], check=True)
    (WORK / 'widescreen_menu.dis.txt').write_text(
        subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    code = out.read_bytes()
    if MENU_BASE + len(code) > MENU_LIMIT:
        raise ValueError(f'widescreen_menu.c needs {len(code)} bytes; reservation is {MENU_LIMIT - MENU_BASE}')
    return code, symbols


def plan_menu(p=None):
    """Plan the WIDESCREEN row (into hamm_studio.Plan p, a new one by default); returns (plan, receipt).
    A repeat import keeps its receipt's predecessors and leaves the chain heads 800A0000/10 alone (2026-11-18: the
    SOUND OPTION > SOUNDTRACK row, tools/options_menus/sound_soundtrack.py, leads the chain now)."""
    from hamm_studio import Plan
    p = p or Plan()

    def target(a):
        w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
        return (w & 0x3FFFFFF) * 4 | 0x80000000
    previous = dict(PreviousUpdate=target(0x800A0000), PreviousDispatch=target(0x800A0010))
    repeat = MENU_RECEIPT.exists()
    if repeat:                                                      # repeat import: keep the chain
        previous = json.loads(MENU_RECEIPT.read_text())['previous']
    if previous != dict(PreviousUpdate=0x800A7800, PreviousDispatch=0x800A7970):
        print('note: the chain head is no longer DEBUG CPU LEVEL:', {k: hex(v) for k, v in previous.items()})
    old_label = struct.unpack('<I', p.get(PAGES, TWEAKS_LABEL_ROW2, 4))[0]
    if p.get(PAGES, TWEAKS_LAST_ROW, 1) not in (b'\x02', b'\x03'):
        raise ValueError('Tweaks last row is not 2 (Controller Remap) or 3; reconcile the Tweaks rows')
    bindings = dict(previous, Text=0x8001F970, Effect=0x8002D230, save=0x800A37E0)
    code, symbols = compile_menu(bindings)
    region = p.get(MENUS, MENU_BASE, MENU_LIMIT - MENU_BASE)
    mine = bytes.fromhex(json.loads(MENU_RECEIPT.read_text())['allocation']) if MENU_RECEIPT.exists() else None
    if region != bytes(len(region)) and region != mine:
        raise ValueError(f'{MENUS} {MENU_BASE:08X}..{MENU_LIMIT - 1:08X} has an independent edit; reconcile it')
    desired = code + bytes(MENU_LIMIT - MENU_BASE - len(code))
    p.put(MENUS, MENU_BASE, desired, 'TWEAKS > WIDESCREEN C (widescreen_menu.c)', True)
    if not repeat:
        p.jump(MENUS, 0x800A0000, symbols['CE_WidescreenUpdate'], why='WIDESCREEN update wrapper')
        p.jump(MENUS, 0x800A0010, symbols['CE_WidescreenDispatch'], why='WIDESCREEN drawing wrapper')
    p.word(PAGES, TWEAKS_LABEL_ROW2, symbols['CE_WidescreenLabel'], 'TWEAKS row 2 label (row 3 until 2026-11-18)')
    p.put(PAGES, TWEAKS_LAST_ROW, b'\x02', 'TWEAKS navigation last row 2 (WIDESCREEN)', False)
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'menu_plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    receipt = dict(schema=1, source='tools/options_menus/widescreen_menu.c',
                   source_sha256=hashlib.sha256(MENU_SOURCE.read_bytes()).hexdigest(),
                   previous=previous, replaced_label=f'{old_label:08X}',
                   symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())}, allocation=desired.hex())
    return p, receipt


def write_offline(p):
    """Write the plan into this checkout's patches/ghidra/edits.json only (no Studio)."""
    import ce_ghidra as g
    doc = json.loads(g.EDITS.read_text())
    m = json.loads(g.MANIFEST.read_text())
    for name in p.changes:
        c = next(x for x in m['components'] if x['name'] == name)
        base, old = int(c['base'], 16), Path(c['baseline']).read_bytes()
        new = bytes(p.data[name][1])
        comp = next(x for x in doc['components'] if x['name'] == name)
        keys = set(comp['changes'][0]) if comp['changes'] else {'offset', 'old', 'new'}
        runs, i = [], 0
        while i < len(old):
            if old[i] == new[i]:
                i += 1
                continue
            j = i
            while j < len(old) and old[j] != new[j]:
                j += 1
            q = dict(offset=i, old=old[i:j].hex(), new=new[i:j].hex())
            if 'address' in keys:
                q['address'] = f'{base + i:08X}'
            runs.append(q)
            i = j
        comp['changes'] = runs
    import time
    for attempt in range(10):           # another program can hold the file open briefly (EINVAL)
        try:
            g.EDITS.write_text(json.dumps(doc, indent=2) + '\n', encoding='utf-8', newline='\n')
            break
        except OSError:
            if attempt == 9:
                raise
            time.sleep(0.5)


if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'check'
    if cmd == 'menu':
        plan, menu_receipt = plan_menu()
        print('Prepared', sum(map(len, plan.changes.values())), 'guarded edits:', WORK / 'menu_plan.json')
        if '--apply' in sys.argv:
            from hamm_studio import request
            for name, changes in plan.changes.items():
                path = next(c['project_path'] for c in plan.m['components'] if c['name'] == name)
                print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                              changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
                for attempt in range(40):       # a patch's transaction can still be closing
                    try:
                        print(request('save_program', project='BAG2CE_Studio', path=path))
                        break
                    except RuntimeError as error:
                        if 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                            raise
                        time.sleep(.5)
        elif '--offline' in sys.argv:
            write_offline(plan)
            print('wrote', ', '.join(plan.changes), 'into patches/ghidra/edits.json (this checkout only)')
        if '--apply' in sys.argv or '--offline' in sys.argv:
            MENU_RECEIPT.parent.mkdir(parents=True, exist_ok=True)
            MENU_RECEIPT.write_text(json.dumps(menu_receipt, indent=2) + '\n')
    elif cmd == 'compile':
        pieces, symbols = compile_resident()
        write_receipt(pieces, symbols)
        for s, (lo, hi, why) in SLOTS.items():
            print(f'{s:10} {lo:08X} {len(pieces[s]):4d}/{hi - lo} bytes ({why})')
        print({k: hex(v) for k, v in symbols.items() if not k.startswith('.')})
    else:
        receipt()
        print('widescreen receipt matches its source')
