"""Game Flow Extension: 16 KB more Game Flow code in high RAM. NEW CE (2026-11-23); Studio component since 2026-11-25.

On by default on the combat line (`ce_build.py build`; `--no-gf-extension` builds without it; environment
BAG2CE_GF_EXTENSION=1 for tools/build.py). Without it nothing here runs and every build byte is unchanged. Design,
evidence and limits: notes/code_space_20261123/HANDOFF.md; Studio registration: notes/gfx_studio_20261125/HANDOFF.md;
RAM layout: decomp/game_flow/extension/gfx_layout.h.

What it does
1. Pool variant (before the relink, tools/build.py): the timing pool is linked again from the default link script
   with meter_hud.c's sections replaced by same-size holes, so every other routine keeps its address (checked
   against the Studio receipt decomp/timing_display/imported.json). The loader gfx_pool.c goes into one hole;
   Hud_ResetMatchState's callers and native entry reach it through ld --wrap. Calls to meter_hud.c go to the
   extension's fixed entry table. Every changed pool word is checked to be one of: a hole, a call/jump whose old
   target was a moved routine, or the Hud_ResetMatchState veneer.
2. Extension (before the relink, install()): meter_hud.c and gfx_ext.c linked at GFX_BASE against Studio
   addresses, padded to the whole 16 KB and carried in the Game Flow overlay (BUST2.BIN entry 4) after its globals,
   at GFX_CARRY; the entry grows, its BSS count shrinks so the zeroed extent still ends at 801CC509, and it moves to
   the archive tail. The extension is the registered Studio component COMPONENT, so tools/relayout.py relinks it
   with the rest of the program and prelink/ holds it in Studio layout.
3. Check (after the relink, install_extension()): the relinked extension must equal the same code linked directly
   against FINAL addresses (exe globals through relayout.linked); receipt GFX_INSTALL.json (schema 2).
4. Gates (any failure stops the build): extension size; loader frame 0x19068 and the 50-sector stack staging;
   BSS end; no moved character table used by extension code; every model's lit-colour reach and every BPE texture
   record below GFX_GUARD_LO; the pool diff rule; relink equivalence; Studio registration present.

    python tools/game_flow_extension.py check BUST2.BIN    # static gates only (models, textures)
    python tools/game_flow_extension.py map-workspace      # register / refresh the Studio component (after C edits)
"""
import hashlib
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parents[1]
LAYOUT_H = ROOT / 'decomp/game_flow/extension/gfx_layout.h'
POOL_SRC = ROOT / 'decomp/game_flow/extension/gfx_pool.c'
EXT_SRC = ROOT / 'decomp/game_flow/extension/gfx_ext.c'
WORK = ROOT / 'BAG2_build/generated/game_flow_extension'
RECEIPT_NAME, ENTRY_NAME = 'GFX_INSTALL.json', 'GFX_ENTRY.bin'

_TEXT = LAYOUT_H.read_text()
L = {m[1]: int(m[2], 16) for m in re.finditer(r'#define (GFX_\w+)\s+0x([0-9A-Fa-f]+)u', _TEXT)}
E = {m[1]: int(m[2]) for m in re.finditer(r'#define GFX_E_(\w+)\s+(\d+)', _TEXT)}
EXT_SIZE = L['GFX_END'] - L['GFX_BASE']
ENTRY = lambda n: L['GFX_BASE'] + 8 * n
# The extension's public routines and their entry numbers (gfx_ext.c's table, gfx_layout.h GFX_E_*).
MOVED = {'Meter_Reset': E['METER_RESET'], 'Meter_HintLabel': E['HINT_LABEL'],
         'Meter_StockP1': E['STOCK_P1'], 'Meter_StockP2': E['STOCK_P2']}
WRAPPED = 'Hud_ResetMatchState'       # pool routine: its native entry veneer and its callers go to the loader
FRAME_WRAP = 'Exe_FrameUpdateA'       # exe 8001361C, every match frame: calls go to the diagnostics wrapper

GF_ENTRY, GF_BASE, GF_BODY, GF_BSS = 4, 0x8008F6C0, 0xF73B, 0x12D70E
GF_ZERO_END = GF_BASE + GF_BODY + GF_BSS              # 801CC509: unchanged by the growth
LOADER, LOADER_FRAME = 0x8002A6C0, 0x19068            # Mode_LoadOverlay; whole sectors + 16 + saved regs fit
# Studio registration (NEW CE 2026-11-25). Game Flow keeps its body as a mapped prefix (mapped_size GF_BODY); the
# extension is the overlay region at GFX_CARRY_DATA, mapped at GFX_BASE, always the whole 16 KB (zero padded) so the
# component's size never changes. Source-owned: Studio holds it for reading, names and comments; the build refuses
# Ghidra byte edits to it (ce_ghidra.apply_edits). Refresh after a C change: `game_flow_extension.py map-workspace`.
COMPONENT = 'Game Flow Extension'
PROJECT_PATH = '/CE Workspace/CE Additions/Game Flow/' + COMPONENT
LOCATOR = dict(kind='overlay_region', entry=GF_ENTRY, offset=L['GFX_CARRY_DATA'] - GF_BASE, size=EXT_SIZE)
ANNOTATIONS = ROOT / 'decomp/game_flow/extension/annotations.json'


def present(bust2):
    """True when BUST2.BIN's Game Flow entry carries the extension (its descriptor at GFX_CARRY)."""
    off, size = struct.unpack_from('<II', bust2, 8 + 8 * GF_ENTRY)
    at = 12 + L['GFX_CARRY'] - GF_BASE
    return size >= at + 32 and struct.unpack_from('<2I', bust2, off + at) == (L['GFX_MAGIC'], L['GFX_BASE'])


def components(manifest_components, bust2):
    """The manifest's components that have bytes in this BUST2.BIN: without the extension (a --no-gf-extension
    build, the shared candidate, any older disc) its Studio component is left out. Every loader that spans all
    components uses this (tools/relayout.py, tools/roster_scope.py, ce_ghidra.verified_candidate)."""
    if present(bust2):
        return list(manifest_components)
    return [c for c in manifest_components if c['name'] != COMPONENT]
EXE_LIB = dict(EnterCriticalSection=0x8004B6DC, ExitCriticalSection=0x8004B6EC, FlushCache=0x8004B60C)
EXT_GLOBALS = dict(g_DisplayBuffer=0x8006EE90, g_ArenaEnd=0x8008A2CC,
                   g_StagePreDraw=0x80052F44,   # 2026-11-27: Meter_SongTail (a ported stage: [0] = 801DB6B8)
                   # 2026-11-27: the BAG1 ports' floor clipper (decomp/ports/bag1_floor.c): view matrix, primitive
                   # cursor, the two primitive buffers, the buffer parity and the ordering table base
                   Floor_View=0x8005E4D0, Floor_PrimNext=0x80052E10, Floor_PrimBuffer=0x80080BA8,
                   Floor_Parity=0x8005E7C8, Floor_OT=0x8006EE88,
                   # 2026-11-27: FIRST GROOVE's campaign start (gfx_ext.c FirstGroove_Begin)
                   FirstGroove_RouteIndex=0x8005FB50, FirstGroove_RouteNode=0x8005FC7C,
                   FirstGroove_PlayerId=0x8005FB90, FirstGroove_Costume=0x8005FB58,
                   FirstGroove_ActiveSide=0x8005FBB8, FirstGroove_GameType=0x8005E6A4,
                   FirstGroove_StageId=0x8005FB56)
FLOOR_SRC = ROOT / 'decomp/ports/bag1_floor.c'
FLOOR_GLUE = ROOT / 'decomp/ports/bag1_floor_glue.S'
# Measured 2026-11-23 (notes/code_space_20261123/litbase_*.json, timtable_bases.json): highest lit-colour table
# base of any draw work area (stage node list 801F6268; dancers 801F6150/801F6238; Comet, Tsutomu, Chichi & Sally
# overlay drawers 801F6148) and highest TimTable buffer base (801EAF20, Character Select). Margins cover call depth.
LIT_BASE_MAX, LIT_MARGIN = 0x801F6268, 0x400
TIM_BASE_MAX, TIM_MARGIN = 0x801EAF20, 0x1000
# Absolute bounds, independent of call depth: a stack frame can never start above the initial stack pointer
# (exe header s_addr 801FFFF0). Draw work areas: frame >= 0x15060, work at sp+0x10, lit table at work+0xB400.
# TimTable: frame 0x15058, buffer at sp+0x10. The gates use these; the measured bases above are for reports.
STACK_TOP = 0x801FFFF0
LIT_BASE_ABS = STACK_TOP - 0x15060 + 0x10 + 0xB400        # 801F63A0
TIM_BASE_ABS = STACK_TOP - 0x15058 + 0x10                 # 801EAFA8
# Every stack frame of 2 KB or more on the disc (2026-11-23 inventory: size -> count; overlays counted once per unique
# body). The extension's stack margin rests on the measured deepest stack (sp 801FEDE0, the 1P Robo-Z Gold boss intro:
# retail Robo-Z stage overlay 0xF88 frame) and on the big draw/load frames analysed in HANDOFF.md. A new or additional
# big frame fails the build until its depth and lifetime are measured and this list is updated.
FRAME_MIN = 0x800
FRAME_BASELINE = {('exe', 0x820): 2, ('exe', 0x828): 1, ('exe', 0x830): 1, ('exe', 0x848): 1, ('exe', 0x1888): 1,
                  ('exe', 0x15058): 1, ('exe', 0x15060): 2, ('exe', 0x15068): 1, ('exe', 0x19068): 1,
                  ('overlay', 0xF88): 1, ('overlay', 0x15058): 1, ('overlay', 0x15068): 10, ('overlay', 0x15070): 2}
STAGE_OVERLAY, DRAW_FRAME_LOW = 0x801DB1B8, 0x801EA290   # lowest draw-frame bottom measured (dancer chain)
STAGE_LIMIT = DRAW_FRAME_LOW - 0x290                      # 801EA000: room for deeper call chains

BASE_FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-Oz',
              '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector', '-fno-unwind-tables',
              '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections', '-fno-ipa-sra', '-Wall',
              '-Werror']


def sha(data):
    return hashlib.sha256(data).hexdigest()


def enabled():
    import os
    return os.environ.get('BAG2CE_GF_EXTENSION') == '1'


def _tc():
    from ce_c_functions import toolchain
    return toolchain()


def _run(args, **kw):
    subprocess.run([str(a) for a in args], check=True, **kw)


def _symbols(tc, elf):
    text = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    return {f[-1]: int(f[0], 16) for line in text.splitlines()
            if len(f := line.split()) >= 5 and re.fullmatch('[0-9a-fA-F]{8}', f[0])}   # ld script symbols: 5 fields


def _undefined(tc, obj):
    text = subprocess.check_output([str(tc['objdump']), '-t', str(obj)], text=True)
    return sorted({f[-1] for line in text.splitlines() if len(f := line.split()) >= 4 and '*UND*' in line})


def _sections(tc, obj):
    listing = subprocess.check_output([str(tc['objdump']), '-h', str(obj)], text=True)
    return [(m[1], (int(m[2], 16) + 3) & ~3)
            for m in re.finditer(r'\d+ (\.(?:text|rodata|data|bss)\.\S+)\s+([0-9a-f]+)', listing)]


def _unit_flags():
    import timing_display as T
    return BASE_FLAGS + [f'-DROSTER_STATE=0x{T.roster_state():08X}u']


# ---------------------------------------------------------------------------------------------------------------
# 1. Pool variant
# ---------------------------------------------------------------------------------------------------------------
def compile_pool():
    """Default compile (must reproduce the Studio receipt), then the variant link. Returns a dict with both."""
    import timing_display as T
    tc = _tc(); work = WORK / 'pool'; work.mkdir(parents=True, exist_ok=True)
    default_blobs, default_syms = T.compile_code(work=work / 'default')
    receipt = json.loads(T.RECEIPT.read_text())
    if {k: v for k, v in default_syms.items()} != receipt['symbols']:
        raise SystemExit('game_flow_extension: the default pool compile does not reproduce the Studio receipt '
                         '(decomp/timing_display/imported.json); re-import timing_display before an extension build')
    regions = {int(a, 16): bytes.fromhex(h) for a, h in receipt['regions'].items()}
    for a, b in default_blobs.items():
        if regions.get(a, b) != b and a != 0x8009EBFC:
            raise SystemExit(f'game_flow_extension: default compile differs from the receipt at {a:08X}')
    ld_text = (work / 'default' / 'timing.ld').read_text()
    meter_obj = work / 'default' / (T.METER_HUD.stem + '.o')
    meter_sections = dict(_sections(tc, meter_obj))
    # the loader
    pool_obj = work / 'gfx_pool.o'
    _run([tc['gcc'], *_unit_flags(), *T.REBUILT, '-c', POOL_SRC, '-o', pool_obj])
    pool_size = sum(n for _, n in _sections(tc, pool_obj))
    # the hole that hosts the loader: the largest meter_hud section placed in the pool
    host = max(meter_sections, key=lambda s: meter_sections[s])
    if meter_sections[host] < pool_size:
        raise SystemExit(f'game_flow_extension: no meter_hud hole of {pool_size} bytes for the loader')
    holes = []
    def hole(m):
        name = m[1]; size = meter_sections[name]; k = len(holes); holes.append((k, name, size))
        if name == host:
            return (f'__gfx_hole{k} = .; *gfx_pool.o(.text* .rodata* .data* .sdata* .bss* .sbss*) '
                    f'. = __gfx_hole{k} + 0x{size:X};')
        return f'__gfx_hole{k} = .; . += 0x{size:X};'
    stem = T.METER_HUD.stem + '.o'
    variant, n = re.subn(r'\*' + re.escape(stem) + r'\(([^)]+)\) \. = ALIGN\(4\);', hole, ld_text)
    if n != len(meter_sections):
        raise SystemExit(f'game_flow_extension: {n} of {len(meter_sections)} meter_hud sections found in the link script')
    variant, k = re.subn(r'\(\(' + WRAPPED + r' >> 2\)', f'((__wrap_{WRAPPED} >> 2)', variant)
    if k != 1:
        raise SystemExit('game_flow_extension: Hud_ResetMatchState veneer not found')
    provide = {**{name: ENTRY(i) for name, i in MOVED.items()}, 'Gfx_Init': ENTRY(E['INIT']),
               'Gfx_Frame': ENTRY(E['FRAME']), **EXE_LIB}
    variant = variant.replace('SECTIONS {', ''.join(f'PROVIDE({n} = 0x{a:X});\n' for n, a in provide.items()) +
                              'SECTIONS {', 1)
    (work / 'variant.ld').write_text(variant, newline='\n')
    objects = [work / 'default' / Path(o).name for o in re.findall(r'\*([\w.]+\.o)\(', ld_text)]
    objects = sorted({o for o in objects if o.name != stem} | {work / 'default' / 'timing.o'}, key=str)
    objects = [o for o in objects if o.exists()] + [pool_obj]
    elf = work / 'variant.elf'
    _run([tc['ld'], '--no-undefined', '--fatal-warnings', f'--wrap={WRAPPED}', f'--wrap={FRAME_WRAP}',
          '-T', work / 'variant.ld',
          '-Map', work / 'variant.map', '-o', elf, *objects])
    syms = _symbols(tc, elf)
    objcopy = Path(str(tc['gcc'])).with_name('mipsel-none-elf-objcopy.exe')
    blobs = {}
    for i, (_, address, size) in enumerate(T.SLOTS):
        out = work / f'slot{i}.bin'
        _run([objcopy, '-O', 'binary', '-j', f'.slot{i}', elf, out])
        b = out.read_bytes()
        if len(b) > size:
            raise SystemExit('game_flow_extension: variant escaped a slot')
        blobs[address] = b + bytes(size - len(b))
    blobs[0x8009EBFC] = default_blobs[0x8009EBFC]
    blobs.update(T.hooks(syms))
    main = {a: struct.pack('<I', 0x0C000000 | ((syms[t] >> 2) & 0x3FFFFFF)) for a, (_, t) in T.MAIN_CALLS.items()}
    # --- the pool diff rule -------------------------------------------------------------------------------------
    moved_syms = {s for s in default_syms if s in _symbols(tc, meter_obj)} | {WRAPPED}
    for s, a in default_syms.items():
        if s not in moved_syms and syms.get(s) != a:
            raise SystemExit(f'game_flow_extension: pool symbol {s} moved {a:08X} -> {syms.get(s)}')
    hole_ranges = [(syms[f'__gfx_hole{k}'], syms[f'__gfx_hole{k}'] + size) for k, _, size in holes]
    old_targets = {default_syms[s] for s in moved_syms} | {T.BINDINGS[FRAME_WRAP]}
    new_targets = {ENTRY(i) for i in MOVED.values()} | {syms[f'__wrap_{WRAPPED}'], syms[f'__wrap_{FRAME_WRAP}']}
    changes = []
    for a, b in blobs.items():
        d = default_blobs[a]
        if len(b) % 4:                                    # 8009EBFC name colours: data, copied from the default
            if b != d:
                raise SystemExit(f'game_flow_extension: unexpected pool change in {a:08X}')
            continue
        for o in range(0, len(b), 4):
            w0, w1 = struct.unpack_from('<I', d, o)[0], struct.unpack_from('<I', b, o)[0]
            if w0 == w1:
                continue
            at = a + o
            if any(lo <= at < hi for lo, hi in hole_ranges):
                continue
            tgt = lambda w: 0x80000000 | (w & 0x3FFFFFF) << 2
            if w0 >> 26 in (2, 3) and w1 >> 26 == w0 >> 26 and tgt(w0) in old_targets and tgt(w1) in new_targets:
                changes.append((at, tgt(w0), tgt(w1)))
                continue
            raise SystemExit(f'game_flow_extension: unexpected pool change at {at:08X}: {w0:08X} -> {w1:08X}')
    for a, w in main.items():
        if bytes.fromhex(receipt['main_regions'][f'{a:08X}']) != w:
            raise SystemExit(f'game_flow_extension: an executable hook moved ({a:08X})')
    return dict(blobs=blobs, symbols=syms, default=default_blobs, receipt=receipt, holes=hole_ranges,
                loader=(syms[f'__gfx_hole{[k for k, s, _ in holes if s == host][0]}'], pool_size),
                redirected=changes, freed=sum(n for _, _, n in holes) - pool_size)


def install_pool(copies, log=print):
    """Before the relink: replace the imported pool with the variant (guarded by the Studio receipt bytes)."""
    import ce_ghidra as g
    p = compile_pool()
    data = bytearray(Path(copies['BUST2.BIN']).read_bytes())
    off, size = g.span(data, dict(kind='overlay', entry=GF_ENTRY))
    if size != GF_BODY:
        raise SystemExit(f'game_flow_extension: Game Flow body is {size} bytes, expected {GF_BODY}')
    regions = {int(a, 16): bytes.fromhex(h) for a, h in p['receipt']['regions'].items()}
    for a, b in regions.items():
        cur = bytes(data[off + a - GF_BASE: off + a - GF_BASE + len(b)])
        if cur != b:
            raise SystemExit(f'game_flow_extension: Game Flow {a:08X} is not the imported pool; reconcile first')
    for a, b in p['blobs'].items():
        data[off + a - GF_BASE: off + a - GF_BASE + len(b)] = b
    Path(copies['BUST2.BIN']).write_bytes(data)
    (WORK / 'pool_variant.json').write_text(json.dumps(dict(
        symbols=p['symbols'], holes=[[f'{a:08X}', f'{b:08X}'] for a, b in p['holes']],
        loader=[f'{p["loader"][0]:08X}', p['loader'][1]], redirected=[[f'{a:08X}', f'{o:08X}', f'{n:08X}']
                                                                    for a, o, n in p['redirected']],
        freed_pool_bytes=p['freed'], regions={f'{a:08X}': b.hex() for a, b in p['blobs'].items()}), indent=1) + '\n',
        newline='\n')
    log(f'  gf-extension: pool variant installed (meter_hud.c moved out, loader {p["loader"][1]} bytes at '
        f'{p["loader"][0]:08X}, {len(p["redirected"])} calls redirected, {p["freed"]} pool bytes freed)')
    return p


# ---------------------------------------------------------------------------------------------------------------
# 2. Extension
# ---------------------------------------------------------------------------------------------------------------
def compile_extension(pool_symbols, linked):
    """meter_hud.c + gfx_ext.c at GFX_BASE. linked=True binds executable globals at their final addresses."""
    import timing_display as T
    import relayout as R
    import native_tables as N
    N.layout()
    tc = _tc(); work = WORK / ('ext_linked' if linked else 'ext_prelink'); work.mkdir(parents=True, exist_ok=True)
    meter_o, ext_o = work / 'meter_hud.o', work / 'gfx_ext.o'
    # -DCE_GFX_EXTENSION (2026-11-23, combat feedback): code that exists only in the extension (meter_hud.c #ifdef)
    _run([tc['gcc'], *_unit_flags(), *T.SOURCES[T.METER_HUD], '-DCE_GFX_EXTENSION', '-c', T.METER_HUD, '-o', meter_o])
    _run([tc['gcc'], *_unit_flags(), *T.REBUILT, '-c', EXT_SRC, '-o', ext_o])
    floor_o, glue_o = work / 'bag1_floor.o', work / 'bag1_floor_glue.o'
    _run([tc['gcc'], *_unit_flags(), '-c', FLOOR_SRC, '-o', floor_o])
    _run([tc['gcc'], '-march=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-c', FLOOR_GLUE,
          '-o', glue_o])
    need = set(_undefined(tc, meter_o)) | set(_undefined(tc, ext_o)) | set(_undefined(tc, floor_o))
    bind = {**T.BINDINGS, **EXE_LIB, **EXT_GLOBALS}
    provide, problems = {}, []
    for n in sorted(need):
        if n in bind:
            a = bind[n]
            for t in N.TABLES:
                if t.module == 'Main Executable' and t.old <= a < t.old + t.size:
                    problems.append(f'{n} @ {a:08X} is in the moved character table {t.name}')
            provide[n] = R.linked(a) if linked else a
        elif n in pool_symbols:
            provide[n] = pool_symbols[n]
    if problems:
        raise SystemExit('game_flow_extension: ' + '; '.join(problems))
    ld = work / 'gfx.ld'
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({n} = 0x{a:X});\n' for n, a in provide.items()) +
                  f'SECTIONS {{\n .gfx 0x{L["GFX_BASE"]:X} : {{ *(.gfx_entries) *(.text*) *(.rodata*) '
                  '. = ALIGN(4); __gfx_text_end = .; *(.data*) *(.sdata*) *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); }\n'
                  f' ASSERT(SIZEOF(.gfx) <= 0x{EXT_SIZE:X}, "Game Flow Extension overflow")\n'
                  ' /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug*) }\n}\n',
                  newline='\n')
    elf = work / 'gfx.elf'
    _run([tc['ld'], '--no-undefined', '--fatal-warnings', '-T', ld, '-Map', work / 'gfx.map', '-o', elf,
          ext_o, meter_o, floor_o, glue_o])
    objcopy = Path(str(tc['gcc'])).with_name('mipsel-none-elf-objcopy.exe')
    _run([objcopy, '-O', 'binary', '-j', '.gfx', elf, work / 'gfx.bin'])
    body = (work / 'gfx.bin').read_bytes()
    syms = _symbols(tc, elf)
    for name, i in [('Gfx_Init', E['INIT']), ('Meter_Reset', E['METER_RESET']), ('Meter_HintLabel', E['HINT_LABEL']),
                    ('Meter_StockP1', E['STOCK_P1']), ('Meter_StockP2', E['STOCK_P2']), ('Gfx_Frame', E['FRAME']),
                    ('Floor_Depth', E['FLOOR']), ('Floor_DepthB', E['FLOOR_B']), ('Floor_DepthC', E['FLOOR_C'])]:
        w = struct.unpack_from('<I', body, 8 * i)[0]
        if w != 0x08000000 | ((syms[name] >> 2) & 0x3FFFFFF):
            raise SystemExit(f'game_flow_extension: entry {i} is not j {name}')
    (work / 'gfx.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    return body, syms, provide


def padded(image):
    """The component's bytes: the image and zeros to the whole 16 KB."""
    if len(image) > EXT_SIZE:
        raise SystemExit(f'game_flow_extension: image of {len(image)} bytes exceeds {EXT_SIZE}')
    return image + bytes(EXT_SIZE - len(image))


def grow_entry(bust2, image):
    """BUST2.BIN with entry 4 grown to carry `image` padded to 16 KB (descriptor + image after the Game Flow
    globals). The descriptor's size is the whole component; its fifth word is the first 32 bits of the padded
    Studio-address image's SHA-256 (informational: the relink changes the image, nothing reads the word)."""
    image = padded(image)
    data = bytearray(bust2)
    off, size = struct.unpack_from('<II', data, 8 + 8 * GF_ENTRY)
    old = bytes(data[off:off + size])
    body, bss = struct.unpack_from('<II', old, 4)
    if old[:4] != b'DBI_' or (body, bss) != (GF_BODY, GF_BSS) or len(old) != 12 + body:
        raise SystemExit(f'game_flow_extension: entry {GF_ENTRY} is not the expected Game Flow DBI_ ({body:#x}, {bss:#x})')
    desc = struct.pack('<8I', L['GFX_MAGIC'], L['GFX_BASE'], len(image), 1, int(sha(image)[:8], 16), 0, 0, 0)
    payload = bytes(old[12:]) + bytes(L['GFX_CARRY'] - GF_BASE - body) + desc + image
    new_body = len(payload)
    new_bss = body + bss - new_body
    grown = b'DBI_' + struct.pack('<II', new_body, new_bss) + payload
    if GF_BASE + new_body + new_bss != GF_ZERO_END:
        raise SystemExit('game_flow_extension: the zeroed extent moved')
    sectors = (len(grown) + 2047) // 2048
    if sectors * 2048 + 16 > LOADER_FRAME - 16:
        raise SystemExit(f'game_flow_extension: {sectors} sectors exceed Mode_LoadOverlay\'s stack staging')
    data += bytes((-len(data)) % 2048)
    new_off = len(data)
    struct.pack_into('<II', data, 8 + 8 * GF_ENTRY, new_off, len(grown))
    data += grown + bytes((-len(grown)) % 2048)
    return bytes(data), dict(old_offset=off, old_size=size, old_sha256=sha(old), offset=new_off, size=len(grown),
                             body=new_body, bss=new_bss, sectors=sectors, old_sectors=(size + 2047) // 2048,
                             entry_sha256=sha(grown))


def check_loader(exe):
    """Mode_LoadOverlay must still allocate the CE frame (lui t4,1 / ori t4,t4,0x9068 / subu sp,sp,t4)."""
    o = LOADER - 0x80010000 + 0x800
    words = struct.unpack_from('<3I', exe, o)
    if words != (0x3C0C0001, 0x358C9068, 0x03ACE823):
        raise SystemExit(f'game_flow_extension: Mode_LoadOverlay frame is not 0x19068 ({words})')


def registered():
    """The Studio component record; the build stops if the workspace manifest does not register the extension
    exactly as LOCATOR with Game Flow as a mapped prefix (python tools/game_flow_extension.py map-workspace)."""
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    names = {c['name']: c for c in m['components']}
    c, gf = names.get(COMPONENT), names.get('Game Flow')
    if (c is None or c['locator'] != LOCATOR or int(c['base'], 16) != L['GFX_BASE'] or c['size'] != EXT_SIZE
            or gf is None or gf['locator'].get('mapped_size') != GF_BODY):
        raise SystemExit(f'game_flow_extension: {COMPONENT} is not registered in the Studio workspace '
                         f'({g.MANIFEST}); run `python tools/game_flow_extension.py map-workspace` first')
    return c


def install(copies, log=print):
    """Before the relink, after install_pool(): carry the Studio-address extension in Game Flow (entry 4), so the
    relink (tools/relayout.py) translates it with the rest of the program and prelink/ holds the Studio layout."""
    component = registered()
    pool = json.loads((WORK / 'pool_variant.json').read_text())
    image, _, _ = compile_extension(pool['symbols'], linked=False)
    if sha(padded(image)) != component['baseline_sha256']:
        raise SystemExit('game_flow_extension: the extension C (meter_hud.c, gfx_ext.c, the pool it calls) changed '
                         f'since its Studio registration; run `python tools/game_flow_extension.py map-workspace` '
                         'to refresh the Studio component (then `... studio` to re-import the program)')
    import port_floor                    # 2026-11-27: Floor_Hook's table = every BAG1 floor routine on this disc
    port_floor.check(Path(copies['BUST2.BIN']).read_bytes(), log=log)
    grown, info = grow_entry(Path(copies['BUST2.BIN']).read_bytes(), image)
    Path(copies['BUST2.BIN']).write_bytes(grown)
    (WORK / 'prelink_install.json').write_text(json.dumps(dict(used=len(image), studio_sha256=sha(padded(image)),
                                                                entry=info), indent=1) + '\n', newline='\n')
    log(f'  gf-extension: Studio component carried in Game Flow ({len(image)} of {EXT_SIZE} bytes, entry '
        f'{info["old_sectors"]} -> {info["sectors"]} sectors before the relink)')
    return info


def install_extension(copies, prelink, out_dir, log=print):
    """After the relink: the relinked extension must equal the same code linked directly at final addresses."""
    import ce_ghidra as g
    pool = json.loads((WORK / 'pool_variant.json').read_text())
    pre = json.loads((WORK / 'prelink_install.json').read_text())
    image, syms, provide = compile_extension(pool['symbols'], linked=True)
    import archive_dir
    bust2 = archive_dir.expanded(Path(copies['BUST2.BIN']).read_bytes())   # rows decoded (LZB, 2026-11-27)
    off, size = g.span(bust2, LOCATOR)
    relinked, want = bust2[off:off + size], padded(image)
    if relinked != want:
        diff = [L['GFX_BASE'] + o for o in range(0, size, 4) if relinked[o:o + 4] != want[o:o + 4]]
        raise SystemExit(f'game_flow_extension: relink equivalence failed at {[f"{d:08X}" for d in diff[:8]]}')
    studio = Path(prelink, 'BUST2.BIN').read_bytes()
    so, ss = g.span(studio, LOCATOR)
    relinked_words = sum(1 for o in range(0, size, 4) if studio[so + o:so + o + 4] != relinked[o:o + 4])
    exe = Path(copies['SLUS_011.59']).read_bytes()
    check_loader(exe)
    gates = static_gates(bust2, exe)
    e_off, e_size = struct.unpack_from('<II', bust2, 8 + 8 * GF_ENTRY)
    entry = bust2[e_off:e_off + e_size]
    if (e_size + 2047) // 2048 * 2048 + 16 > LOADER_FRAME - 16:
        raise SystemExit('game_flow_extension: the relinked Game Flow entry exceeds Mode_LoadOverlay\'s staging')
    Path(out_dir, ENTRY_NAME).write_bytes(entry)
    info = dict(pre['entry'], offset=e_off, size=e_size, sectors=(e_size + 2047) // 2048, entry_sha256=sha(entry))
    code_end = syms['__gfx_text_end']
    receipt = dict(schema=2, studio_component=COMPONENT, layout={k: f'{v:08X}' for k, v in L.items()},
                   extension=dict(base=f'{L["GFX_BASE"]:08X}', capacity=EXT_SIZE, used=len(image),
                                  free=EXT_SIZE - len(image), code_and_rodata=code_end - L['GFX_BASE'],
                                  image_sha256=sha(image), studio_sha256=pre['studio_sha256'],
                                  diag=f'{syms["gfx_diag"]:08X}',
                                  symbols={k: f'{v:08X}' for k, v in syms.items() if not k.startswith('.')}),
                   entry=info, pool=dict(freed_bytes=pool['freed_pool_bytes'], loader=pool['loader'],
                                         redirected=pool['redirected']),
                   relink_equivalence=dict(words_translated=relinked_words, result='equal'),
                   bindings={k: f'{v:08X}' for k, v in sorted(provide.items())}, gates=gates)
    Path(out_dir, RECEIPT_NAME).write_text(json.dumps(receipt, indent=1) + '\n', newline='\n')
    log(f'  gf-extension: {len(image)} of {EXT_SIZE} bytes at {L["GFX_BASE"]:08X} ({EXT_SIZE - len(image)} free); '
        f'Game Flow entry {info["old_sectors"]} -> {info["sectors"]} sectors (limit 50); relinked as a Studio '
        f'component, equal to the direct link ({relinked_words} words translated); lit reach '
        f'{gates["lit"]["reach"]} < guard {L["GFX_GUARD_LO"]:08X}')
    for o in gates['stage_overlays']['past_draw_frame']:
        reach = 'the measured draw frame overwrites its tail' if int(o['end'], 16) > DRAW_FRAME_LOW else \
                'inside the draw-frame safety margin'
        log(f'  gf-extension WARNING (pre-existing, not the extension): stage overlay {o["entry"]} ends {o["end"]}, '
            f'{o["overlap"]} bytes past {gates["stage_overlays"]["limit"]}: {reach}')
    return receipt


def replay(files, receipt_path):
    """Port gate: repeat the recorded growth on a fresh relink of the prelink files. Schema 2 (Studio component,
    2026-11-25): prelink/ already carries the extension and the relink translates it, so nothing is repeated."""
    receipt = json.loads(Path(receipt_path).read_text())
    if receipt.get('schema', 1) >= 2:
        return
    entry = Path(receipt_path).with_name(ENTRY_NAME).read_bytes()
    if sha(entry) != receipt['entry']['entry_sha256']:
        raise ValueError('GFX_ENTRY.bin does not match its receipt')
    data = bytearray(Path(files['BUST2.BIN']).read_bytes())
    off, size = struct.unpack_from('<II', data, 8 + 8 * GF_ENTRY)
    if sha(bytes(data[off:off + size])) != receipt['entry']['old_sha256']:
        raise ValueError('Game Flow entry before the extension differs from the recorded one')
    data += bytes((-len(data)) % 2048)
    if len(data) != receipt['entry']['offset']:
        raise ValueError('archive tail differs from the recorded extension build')
    struct.pack_into('<II', data, 8 + 8 * GF_ENTRY, len(data), len(entry))
    data += entry + bytes((-len(entry)) % 2048)
    Path(files['BUST2.BIN']).write_bytes(data)


# ---------------------------------------------------------------------------------------------------------------
# 3. Static gates on the disc's data
# ---------------------------------------------------------------------------------------------------------------
def big_frames(body):
    W = struct.unpack_from('<%dI' % (len(body) // 4), body)
    out = []
    for i, w in enumerate(W):
        if w >> 16 == 0x27BD and w & 0x8000 and 0x10000 - (w & 0xFFFF) >= FRAME_MIN:
            out.append((4 * i, 0x10000 - (w & 0xFFFF)))
        if i >= 2 and w == 0x03ACE823 and W[i - 1] >> 16 == 0x358C and W[i - 2] >> 16 == 0x3C0C:
            out.append((4 * (i - 2), ((W[i - 2] & 0xFFFF) << 16) | (W[i - 1] & 0xFFFF)))
    return out


def frame_gate(bust2, exe, rows):
    import collections
    count, where = collections.Counter(), collections.defaultdict(list)
    for o, f in big_frames(exe[0x800:]):
        count[('exe', f)] += 1; where[('exe', f)].append(f'{0x80010000 + o:08X}')
    seen = set()
    for p, k, n, b in rows:
        if k != 'DBI_':
            continue
        body = b[12:12 + struct.unpack_from('<I', b, 4)[0]]
        h = sha(body)
        if h in seen:
            continue
        seen.add(h)
        for o, f in big_frames(body):
            count[('overlay', f)] += 1; where[('overlay', f)].append(f'{p}+{o:X}')
    new = {k: v for k, v in count.items() if v > FRAME_BASELINE.get(k, 0)}
    if new:
        raise SystemExit('game_flow_extension: new stack frame(s) of 2 KB or more '
                         + '; '.join(f'{k[0]} {k[1]:#x} x{v} at {where[k]}' for k, v in new.items())
                         + ': measure their depth and lifetime (notes/code_space_20261123/tools/stack_walk.py) '
                           'and update FRAME_BASELINE')
    return dict(count={f'{k[0]} {k[1]:#x}': v for k, v in sorted(count.items())})


def static_gates(bust2, exe=None):
    import bag2gltf as G
    import bag2model as M
    import bust2inv as inv
    rows = []
    inv.walk(bust2, '', rows)
    worst, models = (0, ''), 0
    for p, k, s, b in rows:
        if b is None or len(b) < 8:
            continue
        try:
            n = struct.unpack_from('<i', b, 0)[0]
            if not 0 < n < 400:
                continue
            r = M.parse_model(b)
        except Exception:
            continue
        nodes = r[0] if isinstance(r, tuple) else r
        meshes = [nd['mesh'] for nd in nodes if nd.get('mesh') and nd['mesh'].get('type') == 1]
        if not meshes:
            continue
        models += 1
        top = max(m['x98'] + sum(len(ns) for col, ns in m['normal_groups']) for m in meshes)
        worst = max(worst, (top, p))
    limit = (L['GFX_GUARD_LO'] - LIT_BASE_ABS) // 4
    reach = LIT_BASE_ABS + 4 * worst[0]
    if worst[0] > limit:
        raise SystemExit(f'game_flow_extension: model {worst[1]} uses lit-colour index {worst[0]} > {limit}: the draw '
                         f'work area would reach {reach:08X}, past the guard band {L["GFX_GUARD_LO"]:08X}')
    bpe_kids = [(n, p) for p, k, n, b in rows if '/bpe/' in p and p.count('/') == p.split('/bpe')[0].count('/') + 2]
    tim = max(bpe_kids) if bpe_kids else (0, '')
    tim_reach = TIM_BASE_ABS + tim[0]
    if tim_reach > L['GFX_GUARD_LO']:
        raise SystemExit(f'game_flow_extension: BPE record {tim[1]} ({tim[0]} bytes) would reach {tim_reach:08X}')
    # Stage overlays (installed at 801DB1B8) must end below the lowest draw frame. Measured 2026-11-23: the dancer
    # draw chain's frame bottom reaches 801EA290; entries 49 and 210 run past it and are overwritten (VS stages 21
    # and 23 crash with Heat vs Kitty-N on image combat-rebalance-n). Pre-existing, so reported, not fatal here.
    import overlays as ov
    stage_rows = []
    for p, k, n, b in rows:
        if k != 'DBI_' or p.count('/') != 2 or not p.endswith('/0'):
            continue
        body, bss = struct.unpack_from('<II', b, 4)
        base, score, _ = ov.detect_base(b[12:12 + body], lo=0x801C0000, hi=0x80200000)
        if base == STAGE_OVERLAY:
            stage_rows.append((STAGE_OVERLAY + body + bss, p, body, bss))
    over = [dict(entry=p, body=body, bss=bss, end=f'{end:08X}', overlap=end - STAGE_LIMIT)
            for end, p, body, bss in sorted(stage_rows, reverse=True) if end > STAGE_LIMIT]
    frames = frame_gate(bust2, exe, rows) if exe is not None else None
    return dict(frames=frames, lit=dict(models=models, largest_index=worst[0], model=worst[1], limit=limit,
                         reach=f'{reach:08X}', margin_entries=limit - worst[0], base_bound=f'{LIT_BASE_ABS:08X}',
                         base_measured=f'{LIT_BASE_MAX:08X}'),
                bpe=dict(records=len(bpe_kids), largest=tim[0], record=tim[1], reach=f'{tim_reach:08X}'),
                stage_overlays=dict(count=len(stage_rows), limit=f'{STAGE_LIMIT:08X}',
                                    largest_end=f'{max(stage_rows)[0]:08X}' if stage_rows else None,
                                    past_draw_frame=over))


# ---------------------------------------------------------------------------------------------------------------
# 4. Studio registration (NEW CE 2026-11-25)
# ---------------------------------------------------------------------------------------------------------------
def _typed(tc, path):
    """{name: (address, kind)} of an object or ELF: kind 'F' function, 'O' object, '' other."""
    out = {}
    for line in subprocess.check_output([str(tc['objdump']), '-t', str(path)], text=True).splitlines():
        f = line.split()
        if len(f) >= 5 and re.fullmatch('[0-9a-fA-F]{8}', f[0]) and f[-3] != '*UND*':
            out[f[-1]] = (int(f[0], 16), 'F' if 'F' in f[1:-3] else 'O' if 'O' in f[1:-3] else '')
    return out


def annotations(tc):
    """Names for the Studio program from the Studio-address link (decomp/game_flow/extension/annotations.json)."""
    import timing_display as T
    work = WORK / 'ext_prelink'
    syms = _typed(tc, work / 'gfx.elf')
    owner = {}
    for src, obj in ((EXT_SRC, 'gfx_ext.o'), (Path(T.METER_HUD), 'meter_hud.o'), (FLOOR_SRC, 'bag1_floor.o')):
        src = Path(src).resolve().relative_to(ROOT).as_posix()
        for n, (_, k) in _typed(tc, work / obj).items():
            if k:
                owner[n] = src
    lo, hi = L['GFX_BASE'], L['GFX_END']
    entries = {ENTRY(i): n for n, i in [('Gfx_Init', E['INIT']), ('Meter_Reset', E['METER_RESET']),
                                        ('Meter_HintLabel', E['HINT_LABEL']), ('Meter_StockP1', E['STOCK_P1']),
                                        ('Meter_StockP2', E['STOCK_P2']), ('Gfx_Frame', E['FRAME']),
                    ('Floor_Depth', E['FLOOR']), ('Floor_DepthB', E['FLOOR_B']), ('Floor_DepthC', E['FLOOR_C'])]}
    functions = [dict(entry=f'{a:08X}', name='Gfx_Entry_' + n, confidence='Confirmed',
                      comment=f'Fixed entry table slot (j {n}; nop): pool code calls only these addresses.',
                      evidence='gfx_layout.h GFX_E_*; gfx_ext.c .gfx_entries') for a, n in sorted(entries.items())]
    labels = []
    for n, (a, k) in sorted(syms.items(), key=lambda s: s[1][0]):
        if not lo <= a < hi or n.startswith(('.', '$')) or a in entries:
            continue
        src = owner.get(n, 'the extension link')
        if k == 'F':
            functions.append(dict(entry=f'{a:08X}', name=n, confidence='Confirmed',
                                  comment=f'NEW CE compiled code from {src} (Game Flow Extension, source-owned: '
                                          'edit the C, not these bytes).',
                                  evidence='Studio-address link symbols (tools/game_flow_extension.py map-workspace)'))
        elif k == 'O' or n.startswith('__gfx'):
            labels.append(dict(at=f'{a:08X}', name=n, confidence='Confirmed',
                               comment=f'NEW CE data from {src} (Game Flow Extension).',
                               **({'type': 'GfxDiag'} if n == 'gfx_diag' else {})))
    # types_header/types_category: required by older installed copies of BAG2CE_ApplyAnnotations.java too.
    doc = dict(schema=1, about='Game Flow Extension (NEW CE): names generated from the Studio-address link by '
                               '`python tools/game_flow_extension.py map-workspace`; do not edit by hand.',
               types_header='gfx_types.h', types_category='/BAG2CE_GameFlowExtension',
               sections=[dict(component=COMPONENT, program=PROJECT_PATH, functions=functions, labels=labels,
                              flow_overrides=[], comments=[])])
    ANNOTATIONS.write_text(json.dumps(doc, indent=1) + '\n', newline='\n')
    return len(functions), len(labels)


def map_workspace(log=print):
    """Register (or refresh after a C change) the Studio component in this checkout's workspace manifest: Game
    Flow becomes a mapped prefix of its own body, the extension's baseline is its Studio-address image."""
    import ce_ghidra as g
    m = json.loads(g.MANIFEST.read_text())
    gf = next(c for c in m['components'] if c['name'] == 'Game Flow')
    if gf['size'] != GF_BODY or gf['locator'].get('entry') != GF_ENTRY or gf['base'] != f'{GF_BASE:08X}':
        raise SystemExit('game_flow_extension: the Game Flow component is not the expected entry 4 body')
    p = compile_pool()
    image, _, _ = compile_extension(p['symbols'], linked=False)
    body = padded(image)
    baseline = g.WORK / 'baseline' / f'{COMPONENT}.bin'
    record = dict(name=COMPONENT, file='BUST2.BIN', locator=LOCATOR, base=f'{L["GFX_BASE"]:08X}', size=EXT_SIZE,
                  baseline_sha256=sha(body), baseline=str(baseline), project_path=PROJECT_PATH,
                  mapping_evidence='tools/game_flow_extension.py carries this image in the Game Flow overlay (entry 4) '
                  'after its globals, at 8009F3E0 behind a 32-byte descriptor; the timing pool loader (gfx_pool.c) '
                  'copies it to 801FA000 at the first Hud_ResetMatchState after each Game Flow install. Linked at '
                  'Studio addresses; tools/relayout.py relinks it with the program.',
                  address_status='801FA000..801FDFFF in Game Flow only (measured free during matches: '
                  'notes/code_space_20261123/HANDOFF.md). Entry table at +0, then code, read-only data, data. '
                  'Source-owned (meter_hud.c, gfx_ext.c): Ghidra byte edits are refused by the build.')
    old = next((c for c in m['components'] if c['name'] == COMPONENT), None)
    tc = _tc()
    funcs, labels = annotations(tc)
    if old == record and gf['locator'].get('mapped_size') == GF_BODY and baseline.exists() \
            and sha(baseline.read_bytes()) == record['baseline_sha256']:
        log(f'{COMPONENT}: already registered and current ({len(image)} bytes used)')
        return False
    baseline.parent.mkdir(parents=True, exist_ok=True)
    baseline.write_bytes(body)
    gf['locator']['mapped_size'] = GF_BODY
    if old is None:
        m['components'].append(record)
    else:
        m['components'][m['components'].index(old)] = record
    g.MANIFEST.write_text(json.dumps(m, indent=2) + '\n')
    log(f'{COMPONENT}: {"registered" if old is None else "refreshed"} in {g.MANIFEST} ({len(image)} of {EXT_SIZE} '
        f'bytes used, baseline {record["baseline_sha256"][:12]}); Game Flow mapped_size {GF_BODY:#x}; '
        f'{funcs} functions, {labels} labels in {ANNOTATIONS.relative_to(ROOT)}. '
        f'Import into this checkout\'s Studio: python tools/game_flow_extension.py studio')
    return True


def studio(log=print):
    """Import (or replace a stale copy of) the component program into this checkout's BAG2CE_Studio project
    (BAG2_ghidra/), then apply the generated names. Ghidra must not have that project open."""
    import ce_ghidra as g
    import os
    registered()
    # Ghidra refuses a project location with a path element starting with '.' (.claude/worktrees/...): point
    # BAG2CE_STUDIO_PROJECT at a dot-free junction to this checkout's BAG2_ghidra (2026-11-25).
    project = Path(os.environ.get('BAG2CE_STUDIO_PROJECT', ROOT / 'BAG2_ghidra'))
    if any(part.startswith('.') for part in project.parts):
        raise SystemExit(f'game_flow_extension: Ghidra cannot open a project under {project} (a folder name starts '
                         'with "."); make a junction without one (mklink /J C:\\workspace\\<name> <that folder>) '
                         'and set BAG2CE_STUDIO_PROJECT to it')
    if (project / 'BAG2CE_Studio.lock').exists() and (project / 'BAG2CE_Studio.lock~').exists():
        log('  note: BAG2CE_Studio.lock present; close Ghidra on this project first if it is open')
    primary = Path(json.loads(g.MANIFEST.read_text())['root'])       # worktrees use the primary's Ghidra
    launcher = next((p for p in (ROOT / 'ghidra_12.1.4_PUBLIC', primary / 'ghidra_12.1.4_PUBLIC')
                     if (p / 'support/analyzeHeadless.bat').exists()), None)
    if launcher is None:
        raise SystemExit('game_flow_extension: Ghidra 12.1.4 (ghidra_12.1.4_PUBLIC) not found')
    head = [str(launcher / 'support/analyzeHeadless.bat'), str(project), 'BAG2CE_Studio',
            '-scriptPath', str(ROOT / 'ghidra/scripts')]
    _run(head + ['-preScript', 'BAG2CE_RefreshComponent.java', str(ROOT), COMPONENT,
                 '-preScript', 'BAG2CE_Setup.java', str(ROOT), '-noanalysis'])
    folder, name = PROJECT_PATH.rsplit('/', 1)
    report = WORK / 'studio_annotations.txt'
    report.unlink(missing_ok=True)
    out = subprocess.run([str(launcher / 'support/analyzeHeadless.bat'), str(project), 'BAG2CE_Studio' + folder,
                          '-process', name, '-scriptPath', str(ROOT / 'ghidra/scripts'),
                          '-postScript', 'BAG2CE_ApplyAnnotations.java', str(ANNOTATIONS), 'linked', str(report),
                          '-noanalysis'], capture_output=True, text=True)
    text = out.stdout + out.stderr
    # analyzeHeadless exits 0 after a script error; the script's own report file is written only on success.
    if out.returncode or 'SCRIPT ERROR' in text or not report.exists():
        raise SystemExit(f'game_flow_extension: naming the Studio program failed:\n{text[-3000:]}')
    log(f'{COMPONENT}: Studio program imported and named in {project}: '
        + report.read_text().strip().splitlines()[-1])


if __name__ == '__main__':
    if sys.argv[1:2] == ['check']:                    # check BUST2.BIN [SLUS_011.59]
        exe = Path(sys.argv[3]).read_bytes() if len(sys.argv) > 3 else None
        print(json.dumps(static_gates(Path(sys.argv[2]).read_bytes(), exe), indent=1))
    elif sys.argv[1:2] == ['map-workspace']:
        map_workspace()
    elif sys.argv[1:2] == ['studio']:
        studio()
    else:
        print(__doc__)
