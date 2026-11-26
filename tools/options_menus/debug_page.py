"""Options > DEBUG paged page (UNLOCK ALL, STAGE SKIP, CPU LEVEL): compile debug_page.c and plan guarded Studio edits.
NEW CE tool (2026-11-18; user request: "Create a debug option to unlock everything in game, and a separate option
for enabling the stage skip code for arcade. enable paging within the debug menu if the options become too large").
Supersedes the menu half of tools/options_menus/cpu_level.py (its Game Flow CPU LEVEL edits are unchanged and are
only checked here). Design and evidence: notes/debug_menu_unlock_skip_20261118/HANDOFF.md.

Edits (each guarded by its current bytes; a repeat run changes nothing):
  CE Options Menus 800A5700..800A60BF  the C body (unused tail of the 47x25 heading TIM's slot, TIM ends 800A56BE;
                                       must be zero or this receipt's allocation)
  CE Options Menus 800A7800..800A7ABF  cpu_level.c's reservation -> the two entries at the addresses WIDESCREEN
                                       chains to (800A7800 update, 800A7970 dispatch), the rest zero (must be the
                                       cpu_level.c allocation of decomp/options/cpu_level_import.json or this
                                       receipt's)
  CE Options Pages 8009E5E8..8009E5FB  DEBUG label pointers rows 0..4 -> the empty string (the C draws every row)
  Game Flow        8009732C..8009735F  GameFlow_Init clear-flag loop: STAGE SKIP byte 800527FE set -> keep
                                       g_StageSkipEnabled = 1 (retail loop otherwise, see flow_pause_sound_gauge.c)
Resident byte: tools/native_tables.py STRINGS installs FF FF 00 00 at 800527FC (CPU LEVEL P1/P2 OFF, STAGE SKIP OFF,
COMBAT RULES REBALANCE; the last since 2026-11-20, the combat rebalance's switch on page 2).

    python tools/options_menus/debug_page.py             # compile and plan, print sizes
    python tools/options_menus/debug_page.py --offline   # write into this checkout's patches/ghidra/edits.json
    python tools/options_menus/debug_page.py --apply     # live Studio transactions (ghidra lock), then receipt
"""
import hashlib
import json
import struct
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / 'options_menus'))

ROOT = TOOLS.parent
WORK = ROOT / 'BAG2_build/generated/options_menus/debug_page'
MENUS, PAGES, FLOW = 'CE Options Menus', 'CE Options Pages', 'Game Flow'
SOURCE = ROOT / 'tools/options_menus/debug_page.c'
RECEIPT = ROOT / 'decomp/options/debug_page_import.json'
CPU_RECEIPT = ROOT / 'decomp/options/cpu_level_import.json'
BODY, BODY_LIMIT = 0x800A5700, 0x800A60C0
ENTRY, ENTRY_LIMIT = 0x800A7800, 0x800A7AC0          # 800A7AC0.. is the remapping icon TIM
UPDATE, DISPATCH = 0x800A7800, 0x800A7970            # WIDESCREEN's PreviousUpdate / PreviousDispatch
REMAP_RANGE = (0x800A2000, 0x800A3600)                # Controller Remap code (remapping.c)
LABELS, EMPTY = 0x8009E5AC + 3 * 20, 0x8009E6BE       # CEOptionsPages[3][0..4]; "" in CE Options Pages
STAGE_SELECT, ENDING_VIEWER = 0x8009E672, 0x8009E67F
TIM_47 = 0x800A4D50                                   # heading TIM whose slot tail holds the body
ARROW_TIM, ARROW_TIM_SHA = 0x800A3600, '619fedfc7ecb11a57e262fdb20ca73bbf9a3180bd35eba02a437b630d1d5476b'
BINDINGS = dict(Text=0x8001F970, Effect=0x8002D230, save=0x800A37E0, LoadImage=0x80048234,
                DrawScaled=0x800979C8, CE_SelectorArrowTim=ARROW_TIM,
                CE_DebugStageSelect=STAGE_SELECT, CE_DebugEndingViewer=ENDING_VIEWER)

# GameFlow_Init (Game Flow 800972BC) clear-flag loop, retail bytes (USA BUST2.BIN overlay; unchanged in Studio).
# Here a0 = 0x801D0000 (g_StageSkipEnabled 801CC4D4 = a0 - 0x3B2C, already 1 from 80097328), a1 = 0x80050000
# (g_Save 8004F650 = a1 - 0x9B0), t2 must leave as 0x80060000 (80097378 stores g_GlobalState through it).
SKIP_LOOP, SKIP_LOOP_END = 0x8009732C, 0x80097360
SKIP_LOOP_RETAIL = bytes.fromhex(
    '1f004390d35c020806800a3c1200c22c0800401050f6a224211046001f004390'
    '00000000f9ff60140100c624ffffc624d4c480a0')
SKIP_LOOP_ASM = '''
    lui   $t2, 0x8006              # kept from the retail loop (g_GlobalState base for 80097378)
    lui   $v1, 0x8005              # STAGE SKIP byte 800527FE, addressed from 80052840 like CPU LEVEL
    addiu $v1, $v1, 0x2840
    lbu   $v1, -0x42($v1)
    addiu $v0, $a1, -0x991         # &g_Save.cleared[0] (8004F66F; the relink moves it with g_Save)
    bnez  $v1, done                # ON: g_StageSkipEnabled stays 1
    li    $a2, 18
loop:
    lbu   $v1, 0($v0)
    addiu $a2, $a2, -1
    beqz  $v1, done
    sb    $v1, -0x3B2C($a0)        # g_StageSkipEnabled = cleared[i]: 0 ends the loop, otherwise nonzero
    bnez  $a2, loop
    addiu $v0, $v0, 1
done:
'''


def run(*args):
    subprocess.run([str(a) for a in args], check=True)


def assemble_skip_loop(tc, work=WORK):
    work.mkdir(parents=True, exist_ok=True)
    stem = work / 'gameflow_skip_loop'
    Path(f'{stem}.s').write_text('.set noreorder\n.set noat\n.text\n' + SKIP_LOOP_ASM + '\n', newline='\n')
    run(tc['gcc'].with_name('mipsel-none-elf-as.exe'), '-march=r3000', '-mabi=32', '-mno-shared', '-call_nonpic',
        '-O0', f'{stem}.s', '-o', f'{stem}.o')
    Path(f'{stem}.ld').write_text(f'SECTIONS {{ .text 0x{SKIP_LOOP:X} : {{ *(.text) }} '
                                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .gnu.attributes) } }', newline='\n')
    run(tc['ld'], '-T', f'{stem}.ld', '-o', f'{stem}.linked', f'{stem}.o')
    run(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe'), '-O', 'binary', '-j', '.text', f'{stem}.linked',
        f'{stem}.bin')
    code = Path(f'{stem}.bin').read_bytes()
    if len(code) != SKIP_LOOP_END - SKIP_LOOP:
        raise ValueError(f'GameFlow_Init loop: {len(code)} bytes, slot {SKIP_LOOP_END - SKIP_LOOP}')
    return code


def compile_page(previous, work=WORK):
    """(body, entries, symbols, toolchain): debug_page.c linked with its entries at 800A7800/800A7970 and its body
    at 800A5700, wrapping `previous` (PreviousUpdate / PreviousDispatch)."""
    from ce_c_functions import toolchain
    import widescreen
    tc = toolchain()
    work.mkdir(parents=True, exist_ok=True)
    obj, elf, ld = work / 'debug_page.o', work / 'debug_page.linked', work / 'debug_page.ld'
    bindings = dict(BINDINGS, **previous)
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in bindings.items())
                  + f'SECTIONS {{ .entry_update 0x{UPDATE:X} : {{ *(.text.entry_update) }} '
                  f'.entry_dispatch 0x{DISPATCH:X} : {{ *(.text.entry_dispatch) }} '
                  f'.code 0x{BODY:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) *(COMMON) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }', newline='\n')
    run(tc['gcc'], *widescreen.FLAGS, '-I', SOURCE.parent, '-c', SOURCE, '-o', obj)
    run(tc['ld'], '--no-undefined', '-T', ld, '-o', elf, obj)
    objcopy = tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')
    pieces = {}
    for section in ('.entry_update', '.entry_dispatch', '.code'):
        out = work / f'debug_page{section}.bin'
        run(objcopy, '-O', 'binary', '-j', section, elf, out)
        pieces[section] = out.read_bytes()
    (work / 'debug_page.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    if symbols['CE_DebugPageUpdate'] != UPDATE or symbols['CE_DebugPageDispatch'] != DISPATCH:
        raise ValueError('debug_page.c entries are not at 800A7800 / 800A7970')
    if UPDATE + len(pieces['.entry_update']) > DISPATCH:
        raise ValueError(f'CE_DebugPageUpdate needs {len(pieces[".entry_update"])} bytes; room {DISPATCH - UPDATE}')
    if DISPATCH + len(pieces['.entry_dispatch']) > ENTRY_LIMIT:
        raise ValueError(f'CE_DebugPageDispatch needs {len(pieces[".entry_dispatch"])} bytes')
    if BODY + len(pieces['.code']) > BODY_LIMIT:
        raise ValueError(f'debug_page.c body needs {len(pieces[".code"])} bytes; room {BODY_LIMIT - BODY}')
    entries = bytearray(ENTRY_LIMIT - ENTRY)
    entries[0:len(pieces['.entry_update'])] = pieces['.entry_update']
    entries[DISPATCH - ENTRY:DISPATCH - ENTRY + len(pieces['.entry_dispatch'])] = pieces['.entry_dispatch']
    body = pieces['.code'] + bytes(BODY_LIMIT - BODY - len(pieces['.code']))
    return body, bytes(entries), symbols, tc


def _target(p, a):
    w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
    assert w >> 26 == 2, f'{a:08X}: not a j'
    return (w & 0x3FFFFFF) * 4 | 0x80000000


def remap_entries():
    """Controller Remap's current update/dispatch entries, or None: from its committed receipt
    (decomp/controller_remapping/imported.json symbols), else its importer's generated symbols. 2026-11-20: the
    generated BAG2_build/generated/controller_remapping/symbols.json of a worktree whose generated folder was copied
    from an older checkout still held the pre-candidate entries (800A2338 / 800A2C48 instead of 800A2360 /
    800A2C6C); the DEBUG page then chained to the middle of Remap's code and Options crashed on entry."""
    try:
        symbols = json.loads((ROOT / 'decomp/controller_remapping/imported.json').read_text())['symbols']['menu']
        return dict(PreviousUpdate=symbols['CE_RemapUpdate'], PreviousDispatch=symbols['CE_RemapDispatch'])
    except (OSError, KeyError, ValueError):
        pass
    try:
        import controller_remapping as CR
        menu = json.loads((CR.WORK / 'symbols.json').read_text())['menu']
        return dict(PreviousUpdate=menu['CE_RemapUpdate'], PreviousDispatch=menu['CE_RemapDispatch'])
    except (OSError, KeyError, ValueError):
        return None


def plan(work=WORK, p=None):
    """(hamm_studio.Plan with the edits, receipt). p: an existing plan to add to (default: a new one)."""
    import hamm_studio as hs
    import cpu_level
    import native_tables as N
    p = p or hs.Plan()
    old = json.loads(RECEIPT.read_text()) if RECEIPT.exists() else None

    # Resident bytes and the chain this page sits in.
    if N.STRINGS.get(0x800527FC) != b'\xff\xff\x00\x00':
        raise ValueError('native_tables.STRINGS must install FF FF 00 00 at 800527FC (CPU LEVEL OFF x2, STAGE SKIP OFF, '
                         'COMBAT RULES REBALANCE)')
    cpu_level.check_storage()
    ws = json.loads((ROOT / 'decomp/widescreen/menu_import.json').read_text())
    if ws['previous'] != dict(PreviousUpdate=UPDATE, PreviousDispatch=DISPATCH):
        raise ValueError('WIDESCREEN no longer chains to 800A7800 / 800A7970; reconcile the Options chain')
    cpu = json.loads(CPU_RECEIPT.read_text())
    region = p.get(MENUS, ENTRY, ENTRY_LIMIT - ENTRY)
    if old and region.hex() == old['allocation']['entries']:          # repeat import: keep the chain
        previous = {k: int(v, 16) for k, v in old['previous'].items()}
    else:
        # cpu_level.c's allocation. The 2026-10-28 evening re-chain (OPTIONS_TWEAKS_IMPLEMENTATION.md, CPU LEVEL
        # follow-up) and later Controller Remap imports re-pointed two of its words, j PreviousUpdate (800A78F0)
        # and jal PreviousDispatch (800A798C); everything else must be the receipt's bytes.
        words = [struct.unpack_from('<I', region, a - ENTRY)[0] for a in (0x800A78F0, 0x800A798C)]
        if [w >> 26 for w in words] != [2, 3]:
            raise ValueError(f'{MENUS} 800A78F0 / 800A798C: not CPU LEVEL\'s j / jal to its predecessors')
        previous = dict(zip(('PreviousUpdate', 'PreviousDispatch'),
                            ((w & 0x3FFFFFF) * 4 | 0x80000000 for w in words)))
        expected = bytearray.fromhex(next(e['new'] for e in cpu['studio_edits'][MENUS]
                                          if e['address'] == f'{ENTRY:08X}'))[:ENTRY_LIMIT - ENTRY]
        for a, w in zip((0x800A78F0, 0x800A798C), words):
            struct.pack_into('<I', expected, a - ENTRY, w)
        if region != expected:
            raise ValueError(f'{MENUS} {ENTRY:08X}..{ENTRY_LIMIT - 1:08X} is neither CPU LEVEL\'s nor this receipt\'s')
    # 2026-11-18: Controller Remap's entries can move when it is re-imported (its TWEAKS row moved from 2 to 1 and its
    # dispatch entry from 800A2C70 to 800A2C6C); the page wraps whatever Remap's importer recorded last.
    follow = remap_entries()
    if follow and follow != previous and all(REMAP_RANGE[0] <= v < REMAP_RANGE[1] for v in follow.values()):
        previous = follow
    if not all(REMAP_RANGE[0] <= v < REMAP_RANGE[1] for v in previous.values()):
        raise ValueError(f'DEBUG page predecessors {previous} are not Controller Remap\'s entries; reconcile')
    import timing_display as TD                           # compiled C makes the edits inside its slots (2026-11-18)
    compiled = [(a, a + n) for _, a, n in TD.SLOTS]
    for edit in cpu.get('studio_edits', {}).get(FLOW, []):   # the CPU LEVEL Game Flow edits stay as imported (none
                                                          # left on the combat rebalance branch: compiled C)
        if any(s <= int(edit['address'], 16) < e for s, e in compiled):
            continue
        if p.get(FLOW, int(edit['address'], 16), len(edit['new']) // 2).hex() != edit['new']:
            raise ValueError(f'Game Flow {edit["address"]}: CPU LEVEL edit missing; run cpu_level.py first')

    # Resources the C relies on, unchanged.
    if hashlib.sha256(p.get(MENUS, ARROW_TIM, 208)).hexdigest() != ARROW_TIM_SHA:
        raise ValueError(f'{MENUS} {ARROW_TIM:08X}: not the Japanese selector-arrow TIM')
    for address, label in ((STAGE_SELECT, b'STAGE SELECT'), (ENDING_VIEWER, b'ENDING VIEWER'), (EMPTY, b'')):
        if p.get(PAGES, address, len(label) + 1) != label + b'\0':
            raise ValueError(f'{PAGES} {address:08X}: not "{label.decode()}"')
    tim = p.get(MENUS, TIM_47, 0x40)
    if struct.unpack_from('<II', tim) != (0x10, 8) or TIM_47 + 8 + sum(struct.unpack_from('<I', tim, o)[0]
                                                                     for o in (8, 8 + struct.unpack_from('<I', tim, 8)[0])) > BODY:
        raise ValueError(f'{MENUS} {TIM_47:08X}: the heading TIM no longer ends before {BODY:08X}')

    body, entries, symbols, tc = compile_page(previous, work)
    region = p.get(MENUS, BODY, BODY_LIMIT - BODY)
    if any(region) and not (old and region.hex() == old['allocation']['body']):
        raise ValueError(f'{MENUS} {BODY:08X}..{BODY_LIMIT - 1:08X} has an independent edit; reconcile it')
    labels = p.get(PAGES, LABELS, 20)
    cpu_labels = struct.pack('<5I', STAGE_SELECT, ENDING_VIEWER, int(cpu['symbols']['CE_CpuLevelLabelP1'], 16),
                             int(cpu['symbols']['CE_CpuLevelLabelP2'], 16), EMPTY)
    if labels not in (cpu_labels, struct.pack('<5I', *[EMPTY] * 5)):
        raise ValueError(f'{PAGES} {LABELS:08X}: DEBUG label pointers changed; reconcile')
    loop = p.get(FLOW, SKIP_LOOP, SKIP_LOOP_END - SKIP_LOOP)
    skip = assemble_skip_loop(tc, work)
    if loop not in (SKIP_LOOP_RETAIL, skip):
        raise ValueError(f'{FLOW} {SKIP_LOOP:08X}: GameFlow_Init loop is neither retail nor this edit')

    p.put(MENUS, BODY, body, 'DEBUG page C body (debug_page.c)', True)
    p.put(MENUS, ENTRY, entries, 'DEBUG page entries (debug_page.c; was cpu_level.c)', True)
    # As code, like SOUNDTRACK's: canonical Studio lists these pointer words as instructions.
    p.put(PAGES, LABELS, struct.pack('<5I', *[EMPTY] * 5), 'DEBUG rows are drawn by debug_page.c (pages)', True)
    p.put(FLOW, SKIP_LOOP, skip, 'GameFlow_Init: Options DEBUG STAGE SKIP keeps the arcade skip enabled', True)
    receipt = dict(schema=1, source='tools/options_menus/debug_page.c',
                   source_sha256=hashlib.sha256(SOURCE.read_bytes().replace(b'\r\n', b'\n')).hexdigest(),
                   previous={k: f'{v:08X}' for k, v in previous.items()},
                   ram=dict(cpu_level_p1='800527FC', cpu_level_p2='800527FD', stage_skip='800527FE',
                            addressing_base='80052840'),
                   game_flow=dict(address=f'{SKIP_LOOP:08X}', retail=SKIP_LOOP_RETAIL.hex(), new=skip.hex()),
                   symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())},
                   allocation=dict(body=body.hex(), entries=entries.hex()))
    return p, receipt


def write_receipt(receipt, path=RECEIPT):
    path.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')


if __name__ == '__main__':
    p, receipt = plan()
    body = bytes.fromhex(receipt['allocation']['body']).rstrip(b'\0')
    print(json.dumps({k: len(v) for k, v in p.changes.items()}), f'body {len(body)} / {BODY_LIMIT - BODY} B',
          {k: v for k, v in receipt['symbols'].items() if k.startswith('CE_')})
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
        write_receipt(receipt)
        print('wrote', ', '.join(p.changes), 'into patches/ghidra/edits.json (this checkout only)')
    elif '--apply' in sys.argv:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
        write_receipt(receipt)
