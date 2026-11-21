"""Options > SOUND OPTION > SOUNDTRACK, and TWEAKS without its SOUNDTRACK row. NEW CE tool (2026-11-18).

User request 2026-11-18 (notes/soundtrack_menu_20261118/PLAN.md s1, s4.4): TWEAKS > SOUNDTRACK (US/JP pages) is removed;
SOUND OPTION gets a SOUNDTRACK row in place of BGM TEST that opens the SOUNDTRACK character select (CE marker 5).
Compiles tools/options_menus/sound_soundtrack.c and plans these guarded Studio edits (each checked against its current
bytes; a repeat run changes nothing):

  CE Options Menus 800A6600..800A6DEF  the row's C (the retired soundtrack_ports.c reservation: must be zero, that
                                       receipt's allocation, or this receipt's)
  CE Options Menus 800A0000 / 800A0010 update chain head -> CE_SoundtrackRowUpdate; dispatch chain head -> WIDESCREEN's
                                       dispatch (this row draws nothing; was soundtrack_ports.c's wrappers)
  Title and Options 8008F7A8           "BGM TEST" -> "SOUNDTRACK" (the row label, font 1; 12-byte slot before "SE VOLUME")
  Title and Options 80093D98 / 80093DA0 the BGM TEST song-name sprite's size 192 x 20 -> 0 x 0 (SoundOptions_Update draws
                                       it every frame; a zero-size SPRT draws nothing, and the registers it sets up stay
                                       as before for the code after it; decomp/options/readable/sound_options.c)
  CE Options Pages 8009E5C0..8009E5D3  TWEAKS labels rows 0..4: SOUNDTRACK, RIVALS, REMAP, WIDESCREEN, "" ->
                                       RIVALS, REMAP, WIDESCREEN, "", "" (rows 1/2 are written by the Controller Remap and
                                       WIDESCREEN importers, tools/controller_remapping.py and tools/widescreen.py menu,
                                       whose rows moved from 2/3 to 1/2 the same day)
  CE Options Pages 8009E627            TWEAKS last row 3 -> 2
  CE Options Pages 8009E63B            RIVALS' parent row (Triangle back to TWEAKS) 1 -> 0
  CE Options Pages 8009E0A8            Cross on TWEAKS row 0 enters page 5 (RIVALS) instead of page 2 (SOUNDTRACK):
                                       li a0, 2 -> li a0, 5 (rows 1/2 are taken by their wrappers before this code)
The packed controller's page 2 (SOUNDTRACK) keeps its empty labels and zero bits and is no longer reachable.

    python tools/options_menus/sound_soundtrack.py             # plan, print sizes
    python tools/options_menus/sound_soundtrack.py --offline   # this checkout's patches/ghidra/edits.json + receipts
    python tools/options_menus/sound_soundtrack.py --apply     # live Studio (ghidra lock), then export + receipts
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
WORK = ROOT / 'BAG2_build/generated/options_menus/sound_soundtrack'
MENUS, PAGES, TITLE = 'CE Options Menus', 'CE Options Pages', 'Title and Options'
SOURCE = ROOT / 'tools/options_menus/sound_soundtrack.c'
RECEIPT = ROOT / 'decomp/options/sound_soundtrack_import.json'
OLD_RECEIPT = ROOT / 'decomp/options/soundtrack_ports_import.json'      # retired TWEAKS > SOUNDTRACK pages
MENU_BASE, MENU_LIMIT = 0x800A6600, 0x800A6DF0
CHAIN = (0x800A0000, 0x800A0010)
BINDINGS = dict(Effect=0x8002D230, TransitionStart=0x8009636C, TransitionPeak=0x8009638C, CloseAudio=0x800927F4,
                PrepareMode=0x8002C9CC, ResetMode=0x8001FE24)
LABEL, LABEL_SLOT = 0x8008F7A8, 12
OLD_LABEL, NEW_LABEL = b'BGM TEST'.ljust(LABEL_SLOT, b'\0'), b'SOUNDTRACK'.ljust(LABEL_SLOT, b'\0')
NEXT_LABEL = (0x8008F7B4, b'SE VOLUME\0')
SPRITE = ((0x80093D98, 0x240300C0, 0x24030000), (0x80093DA0, 0x24020014, 0x24020000))   # li v1,192 / li v0,20 -> 0
TWEAKS_LABELS, TWEAKS_LAST_ROW, RIVALS_PARENT_ROW = 0x8009E5AC + 20, 0x8009E627, 0x8009E63B
TWEAKS_ENTER, ENTER_SOUNDTRACK, ENTER_RIVALS = 0x8009E0A8, 0x24040002, 0x24040005
SOUNDTRACK_STR, RIVALS_STR, EMPTY = 0x8009E667, 0x8009E68D, 0x8009E6BE


def compile_row(previous, work=WORK):
    from ce_c_functions import toolchain
    import widescreen
    tc = toolchain()
    work.mkdir(parents=True, exist_ok=True)
    obj, elf, out, ld = (work / f'sound_soundtrack.{x}' for x in ('o', 'linked', 'bin', 'ld'))
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in dict(BINDINGS, **previous).items())
                  + f'SECTIONS {{ .code 0x{MENU_BASE:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) *(COMMON) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }', newline='\n')
    subprocess.run([str(tc['gcc']), *widescreen.FLAGS, '-c', str(SOURCE), '-o', str(obj)], check=True)
    subprocess.run([str(tc['ld']), '--no-undefined', '-T', str(ld), '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', '.code', str(elf),
                    str(out)], check=True)
    (work / 'sound_soundtrack.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)],
                                                                           text=True), newline='\n')
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines() if len(f := line.split()) >= 6 and len(f[0]) == 8}
    code = out.read_bytes()
    if MENU_BASE + len(code) > MENU_LIMIT:
        raise ValueError(f'sound_soundtrack.c needs {len(code)} bytes; reservation is {MENU_LIMIT - MENU_BASE}')
    return code, symbols


def _target(p, a):
    w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
    if w >> 26 != 2:
        raise ValueError(f'{MENUS} {a:08X}: not a j')
    return (w & 0x3FFFFFF) * 4 | 0x80000000


def source_sha256():
    return hashlib.sha256(SOURCE.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def plan(p):
    """Add the edits to hamm_studio.Plan p (after the Controller Remap and WIDESCREEN plans); return the receipt."""
    old = json.loads(RECEIPT.read_text()) if RECEIPT.exists() else None
    ports = json.loads(OLD_RECEIPT.read_text()) if OLD_RECEIPT.exists() else None
    ws = json.loads((ROOT / 'decomp/widescreen/menu_import.json').read_text())['symbols']
    previous = dict(PreviousUpdate=int(ws['CE_WidescreenUpdate'], 16))
    widescreen_dispatch = int(ws['CE_WidescreenDispatch'], 16)
    if ports and int(ports['previous']['PreviousUpdate']) != previous['PreviousUpdate']:
        raise ValueError('the retired SOUNDTRACK pages did not wrap WIDESCREEN; reconcile the Options chain')

    code, symbols = compile_row(previous)
    region = p.get(MENUS, MENU_BASE, MENU_LIMIT - MENU_BASE)
    known = [bytes(len(region))] + [bytes.fromhex(r['allocation']) for r in (ports, old) if r]
    if region not in known:
        raise ValueError(f'{MENUS} {MENU_BASE:08X}..{MENU_LIMIT - 1:08X} has an independent edit; reconcile it')
    desired = code + bytes(MENU_LIMIT - MENU_BASE - len(code))

    # Chain heads: whatever led before (the retired pages, this row, or Controller Remap / WIDESCREEN after their own
    # importers ran in this plan), the update head is this row and the dispatch head WIDESCREEN's.
    leaders_u = {previous['PreviousUpdate']} | {int(r['symbols'][k], 16) for r, k in (
        (ports, 'CE_SoundtrackPortsUpdate'), (old, 'CE_SoundtrackRowUpdate')) if r}
    leaders_d = {widescreen_dispatch} | ({int(ports['symbols']['CE_SoundtrackPortsDispatch'], 16)} if ports else set())
    try:
        import controller_remapping as CR
        rs = json.loads((CR.WORK / 'symbols.json').read_text())['menu']
        leaders_u.add(rs['CE_RemapUpdate'])
        leaders_d.add(rs['CE_RemapDispatch'])
    except (OSError, KeyError, ValueError):
        pass
    if _target(p, CHAIN[0]) not in leaders_u | {symbols['CE_SoundtrackRowUpdate']}:
        raise ValueError(f'{MENUS} {CHAIN[0]:08X} -> {_target(p, CHAIN[0]):08X}: unknown chain head; reconcile')
    if _target(p, CHAIN[1]) not in leaders_d:
        raise ValueError(f'{MENUS} {CHAIN[1]:08X} -> {_target(p, CHAIN[1]):08X}: unknown chain head; reconcile')

    # Sound Options row 2
    if p.get(TITLE, LABEL, LABEL_SLOT) not in (OLD_LABEL, NEW_LABEL):
        raise ValueError(f'{TITLE} {LABEL:08X}: not the BGM TEST label slot')
    a, s = NEXT_LABEL
    if p.get(TITLE, a, len(s)) != s:
        raise ValueError(f'{TITLE} {a:08X}: "SE VOLUME" does not follow the BGM TEST label')
    for address, retail, new in SPRITE:
        if struct.unpack('<I', p.get(TITLE, address, 4))[0] not in (retail, new):
            raise ValueError(f'{TITLE} {address:08X}: not the BGM TEST sprite size')

    # TWEAKS rows 0..4
    labels = struct.unpack('<5I', p.get(PAGES, TWEAKS_LABELS, 20))
    ws_label = int(ws['CE_WidescreenLabel'], 16)
    if labels[0] not in (SOUNDTRACK_STR, RIVALS_STR) or labels[3] not in (EMPTY, ws_label) or labels[4] != EMPTY:
        raise ValueError(f'{PAGES} {TWEAKS_LABELS:08X}: TWEAKS labels changed; reconcile')
    if labels[2] != ws_label:
        raise ValueError('TWEAKS row 2 is not WIDESCREEN: run the WIDESCREEN menu plan (tools/widescreen.py) first')
    if p.get(PAGES, TWEAKS_LAST_ROW, 1) not in (b'\x02', b'\x03') or p.get(PAGES, RIVALS_PARENT_ROW, 1) not in (b'\x00', b'\x01'):
        raise ValueError(f'{PAGES}: TWEAKS row range / RIVALS parent row changed; reconcile')
    if struct.unpack('<I', p.get(PAGES, TWEAKS_ENTER, 4))[0] not in (ENTER_SOUNDTRACK, ENTER_RIVALS):
        raise ValueError(f'{PAGES} {TWEAKS_ENTER:08X}: not the TWEAKS row 0 page choice')

    p.put(MENUS, MENU_BASE, desired, 'SOUND OPTION > SOUNDTRACK row C (sound_soundtrack.c)', True)
    p.jump(MENUS, CHAIN[0], symbols['CE_SoundtrackRowUpdate'], why='SOUNDTRACK row update wrapper (chain head)')
    p.jump(MENUS, CHAIN[1], widescreen_dispatch, why='dispatch chain head: WIDESCREEN (the SOUNDTRACK row draws nothing)')
    p.put(TITLE, LABEL, NEW_LABEL, 'SOUND OPTION row 2 label: SOUNDTRACK (was BGM TEST)', False)
    for address, _, new in SPRITE:
        p.put(TITLE, address, struct.pack('<I', new), 'BGM TEST song-name sprite size 0 (SOUNDTRACK row)', True)
    # As code, like the other label-pointer edits: canonical Studio lists these words as instructions.
    p.put(PAGES, TWEAKS_LABELS, struct.pack('<I', RIVALS_STR), 'TWEAKS row 0: RIVALS (SOUNDTRACK removed)', True)
    p.put(PAGES, TWEAKS_LABELS + 12, struct.pack('<2I', EMPTY, EMPTY), 'TWEAKS rows 3, 4: empty', True)
    p.put(PAGES, TWEAKS_LAST_ROW, b'\x02', 'TWEAKS last row 2', False)
    p.put(PAGES, RIVALS_PARENT_ROW, b'\x00', 'RIVALS returns to TWEAKS row 0', False)
    p.put(PAGES, TWEAKS_ENTER, struct.pack('<I', ENTER_RIVALS), 'TWEAKS row 0 enters RIVALS (page 5)', True)
    return dict(schema=1, source='tools/options_menus/sound_soundtrack.c', source_sha256=source_sha256(),
                previous={k: f'{v:08X}' for k, v in dict(previous, PreviousDispatch=widescreen_dispatch).items()},
                symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())}, allocation=desired.hex())


def make():
    """The whole Options change in one hamm_studio.Plan: Controller Remap (row 1), WIDESCREEN (row 2), this row.
    Returns (plan, {receipt path: receipt or None (recorded after the export)})."""
    import controller_remapping as CR
    import widescreen
    import debug_page
    p = CR.make()                                   # Controller Remap with REMAP_ROW 1 (re-points the chain heads)
    p, debug_receipt = debug_page.plan(p=p)         # the DEBUG page follows Remap's entries (its dispatch moved)
    p, ws_receipt = widescreen.plan_menu(p)         # WIDESCREEN row 2, keeps its predecessors (the DEBUG page)
    receipt = plan(p)                               # this row leads the chain again
    return p, {RECEIPT: receipt, widescreen.MENU_RECEIPT: ws_receipt, debug_page.RECEIPT: debug_receipt, CR.RECEIPT: None}


def write_receipts(receipts):
    import controller_remapping as CR
    import debug_page
    for path, receipt in receipts.items():
        if receipt is not None:
            Path(path).write_text(json.dumps(receipt, indent=1 if path in (RECEIPT, debug_page.RECEIPT) else 2) + '\n',
                                  encoding='utf-8', newline='\n')
    # Its receipt hashes the source files' raw bytes, and the committed receipt fixes each file's line endings (most
    # CRLF, remap_policy.h LF). A worktree checks them all out LF, so record each file with the line endings its
    # committed digest used (HEAD receipt against the HEAD blob; CRLF for a file new to the receipt) and put the
    # worktree files back.
    import hashlib
    import subprocess

    def git_show(spec):
        r = subprocess.run(['git', 'show', spec], cwd=ROOT, capture_output=True)
        return r.stdout if r.returncode == 0 else None
    committed = json.loads(git_show('HEAD:decomp/controller_remapping/imported.json') or b'{}').get('sources', {})
    saved = {}
    for name in CR.SOURCES:
        path = ROOT / name
        data = path.read_bytes()
        blob = git_show('HEAD:' + name)
        lf_digest = blob is not None and hashlib.sha256(blob.replace(b'\r\n', b'\n')).hexdigest() == committed.get(name)
        if b'\r\n' not in data and not lf_digest:
            saved[path] = data
            path.write_bytes(data.replace(b'\n', b'\r\n'))
    # its --apply flow keeps the imported allocation as the snapshot its next run compares with
    (CR.WORK / 'allocation.bin').write_bytes((CR.WORK / 'allocation.next.bin').read_bytes())
    try:
        CR.record_import()                          # reads the exported edits (Plan), as its own --apply flow does
    finally:
        for path, data in saved.items():
            path.write_bytes(data)


if __name__ == '__main__':
    p, receipts = make()
    body = bytes.fromhex(receipts[RECEIPT]['allocation']).rstrip(b'\0')
    print(json.dumps({k: len(v) for k, v in p.changes.items()}), f'row C {len(body)} / {MENU_LIMIT - MENU_BASE} B')
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / 'plan.json').write_text(json.dumps(p.changes, indent=1) + '\n', newline='\n')
    if '--offline' in sys.argv:
        import widescreen
        widescreen.write_offline(p)
        write_receipts(receipts)
        print('wrote', ', '.join(p.changes), 'into patches/ghidra/edits.json (this checkout only)')
    elif '--apply' in sys.argv:
        from hamm_studio import request
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(request('patch_bytes', project='BAG2CE_Studio', path=path,
                          changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            print(request('save_program', project='BAG2CE_Studio', path=path))
        print('export the Studio edits (BAG2CE_ExportEdits), then: write_receipts')
