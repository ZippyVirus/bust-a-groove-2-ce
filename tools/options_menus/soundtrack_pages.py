"""TWEAKS > SOUNDTRACK pages: compile tools/options_menus/soundtrack_ports.c and plan its guarded Studio edits.
NEW CE tool (2026-11-09, Shorty (1G) port; user request 2026-11-08: "add a paging feature. So page 1 at the
top, selecting lets you scroll with those yellow arrows visible. Add a new page when there is no more room").

Design: notes/shorty1_port/SOUNDTRACK.md. The rows come from the registry (soundtrack_rows.py), so a later
port with a second song needs only its registry record. Edits (every one guarded by its current bytes; a
repeat run changes nothing):

  CE Options Menus 800A6600..800A6DEF  the compiled C (the reservation Kelly (1G)'s single-row version used;
                                       the region must be zero or that receipt's exact allocation);
  CE Options Menus 800A0000 / 800A0010 the update/dispatch chain heads -> its wrappers (predecessors kept from
                                       the receipt on a repeat import: WIDESCREEN's entries);
  CE Options Pages 8009E5D8..8009E5E7  page 2's label pointers, rows 1..4 (COMET, SHORTY, KITTY-N, KELLY) ->
                                       the empty string 8009E6BE: the wrapper draws every SOUNDTRACK row;
  CE Options Pages 8009E642..8009E645  the packed controller's SOUNDTRACK bits, rows 1..4 (8, 4, 1, 2) -> 0:
                                       its value loop skips zero bits (8009E340), and its own popup open /
                                       store becomes a no-op; the wrapper opens and stores by song.
Unchanged and relied on: the six-entry row-y copy 8009E6E5 (62..202) the popup choices read (rows 1..5),
the Japanese selector-arrow TIM at 800A3600 (Controller Remap, sha256 619fedfc...), font 1's digits and
'(' ')' glyphs. The Kelly (1G) label string 8009E6DA stays in CE Options Pages, now unreferenced.

    python tools/options_menus/soundtrack_pages.py [REGISTRY.json]   # compile, plan and print sizes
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
import soundtrack_rows as R

ROOT = TOOLS.parent
WORK = ROOT / 'BAG2_build/generated/options_menus/soundtrack_pages'
MENUS, PAGES = 'CE Options Menus', 'CE Options Pages'
SOURCE = ROOT / 'tools/options_menus/soundtrack_ports.c'
RECEIPT = ROOT / 'decomp/options/soundtrack_ports_import.json'
MENU_BASE, MENU_LIMIT = 0x800A6600, 0x800A6DF0
CHAIN = (0x800A0000, 0x800A0010)
LABEL_POINTERS = 0x8009E5D8                    # CEOptionsPages[2][1..4]
EMPTY = 0x8009E6BE                             # "" in CE Options Pages
BITS = 0x8009E642                              # packed RowBit table: page 2, rows 1..4 (8009E637 + page*5 + row)
OLD_BITS = bytes((0x08, 0x04, 0x01, 0x02))
ROWY, ROWY_VALUES = 0x8009E6E5, bytes((62, 90, 118, 146, 174, 202))
POPUP_TABLE = 0x8009E3B4                       # addiu t1, t1, lo(ROWY) (kelly1_studio)
ARROW_TIM, ARROW_TIM_SHA = 0x800A3600, '619fedfc7ecb11a57e262fdb20ca73bbf9a3180bd35eba02a437b630d1d5476b'
FONT_TABLE = 0x800522BC                        # Options font 1 glyphs (u, v, width) from 0x20
BINDINGS = dict(Text=0x8001F970, Effect=0x8002D230, save=0x800A37E0, LoadImage=0x80048234,
                DrawScaled=0x800979C8, CE_SelectorArrowTim=ARROW_TIM,
                **{sym: addr for sym, (_, addr, _, _) in zip(
                    ('CE_SoundtrackComet', 'CE_SoundtrackShorty', 'CE_SoundtrackKittyN', 'CE_SoundtrackKelly'),
                    R.NATIVE)})


def compile_menu(previous, registry=None, work=WORK):
    """(code, symbols) of soundtrack_ports.c linked at MENU_BASE with the registry's rows."""
    from ce_c_functions import toolchain
    import widescreen
    tc = toolchain()
    work.mkdir(parents=True, exist_ok=True)
    (work / 'soundtrack_rows.h').write_text(R.header(registry), newline='\n')
    obj, elf, out, ld = (work / f'soundtrack_ports.{x}' for x in ('o', 'linked', 'bin', 'ld'))
    bindings = dict(BINDINGS, **previous)
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in bindings.items())
                  + f'SECTIONS {{ .code 0x{MENU_BASE:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) *(COMMON) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    subprocess.run([str(tc['gcc']), *widescreen.FLAGS, '-I', str(work), '-I', str(SOURCE.parent),
                    '-c', str(SOURCE), '-o', str(obj)], check=True)
    subprocess.run([str(tc['ld']), '--no-undefined', '-T', str(ld), '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', '.code',
                    str(elf), str(out)], check=True)
    (work / 'soundtrack_ports.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    code = out.read_bytes()
    if MENU_BASE + len(code) > MENU_LIMIT:
        raise ValueError(f'soundtrack_ports.c needs {len(code)} bytes; reservation is {MENU_LIMIT - MENU_BASE}')
    return code, symbols


def _target(p, a):
    w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
    assert w >> 26 == 2, f'{a:08X}: not a j'
    return (w & 0x3FFFFFF) * 4 | 0x80000000


def options_edits(p, registry=None, receipt_path=RECEIPT, work=WORK):
    """Add the SOUNDTRACK pages edits to hamm_studio.Plan p; return the import receipt."""
    old = json.loads(receipt_path.read_text()) if receipt_path.exists() else None
    previous = dict(PreviousUpdate=_target(p, CHAIN[0]), PreviousDispatch=_target(p, CHAIN[1]))
    if any(MENU_BASE <= v < MENU_LIMIT for v in previous.values()):     # repeat import: keep the chain
        if not old:
            raise ValueError('the chain enters the SOUNDTRACK reservation but there is no receipt')
        for key, entry in zip(('PreviousUpdate', 'PreviousDispatch'), CHAIN):
            symbol = 'CE_SoundtrackPortsUpdate' if key == 'PreviousUpdate' else 'CE_SoundtrackPortsDispatch'
            if previous[key] != int(old['symbols'][symbol], 16):
                raise ValueError(f'{entry:08X} -> {previous[key]:08X} is not the receipt\'s {symbol}; reconcile')
        previous = {k: int(v) for k, v in old['previous'].items()}
    widescreen = json.loads((ROOT / 'decomp/widescreen/menu_import.json').read_text())['symbols']
    if previous != dict(PreviousUpdate=int(widescreen['CE_WidescreenUpdate'], 16),
                        PreviousDispatch=int(widescreen['CE_WidescreenDispatch'], 16)):
        print('note: the chain head is no longer WIDESCREEN:', {k: hex(v) for k, v in previous.items()})

    # Resources the C relies on, unchanged.
    tim = p.get(MENUS, ARROW_TIM, 208)
    if hashlib.sha256(tim).hexdigest() != ARROW_TIM_SHA:
        raise ValueError(f'{MENUS} {ARROW_TIM:08X}: not the Japanese selector-arrow TIM')
    if p.get(PAGES, ROWY, len(ROWY_VALUES)) != ROWY_VALUES:
        raise ValueError(f'{PAGES} {ROWY:08X}: not the six-entry row-y table the popup choices use')
    lo = (ROWY - 0x800A0000) & 0xFFFF
    if struct.unpack('<I', p.get(PAGES, POPUP_TABLE, 4))[0] != 0x25290000 | lo:
        raise ValueError(f'{PAGES} {POPUP_TABLE:08X}: the popup choices do not read the six-entry table')
    for label, address, _, _ in R.NATIVE:
        if p.get(PAGES, address, len(label) + 1) != label.encode() + b'\0':
            raise ValueError(f'{PAGES} {address:08X}: not "{label}"')
    for label, _, _, _ in R.rows(registry):
        for ch in set(label) - {' '}:
            u, v, w = p.get('Main Executable', FONT_TABLE + 4 + 3 * (ord(ch) - 0x20), 3)
            if u == 0xFF or not w:
                raise ValueError(f'Options font 1 has no {ch!r} (label {label!r})')

    code, symbols = compile_menu(previous, registry, work)
    region = p.get(MENUS, MENU_BASE, MENU_LIMIT - MENU_BASE)
    if any(region) and (not old or region.hex() != old['allocation']):
        raise ValueError(f'{MENUS} {MENU_BASE:08X}..{MENU_LIMIT - 1:08X} has an independent edit; reconcile it')
    desired = code + bytes(MENU_LIMIT - MENU_BASE - len(code))

    pointers = p.get(PAGES, LABEL_POINTERS, 16)
    native = struct.pack('<4I', *(a for _, a, _, _ in R.NATIVE))
    empty = struct.pack('<4I', *[EMPTY] * 4)
    if pointers not in (native, empty):
        raise ValueError(f'{PAGES} {LABEL_POINTERS:08X}: SOUNDTRACK label pointers changed; reconcile')
    if p.get(PAGES, EMPTY, 1) != b'\0':
        raise ValueError(f'{PAGES} {EMPTY:08X} is not an empty string')
    bits = p.get(PAGES, BITS, 4)
    if bits not in (OLD_BITS, bytes(4)):
        raise ValueError(f'{PAGES} {BITS:08X}: SOUNDTRACK bit table changed; reconcile')

    # As code: canonical Studio lists these pointer words as instructions, and patch_bytes refuses a data change
    # over an instruction ("Memory change conflicts with instruction at 8009e5d8", integration 2026-11-10).
    p.put(PAGES, LABEL_POINTERS, empty, 'SOUNDTRACK rows are drawn by soundtrack_ports.c (pages)', True)
    p.put(PAGES, BITS, bytes(4), 'SOUNDTRACK bits are stored by soundtrack_ports.c (pages)', False)
    p.put(MENUS, MENU_BASE, desired, 'SOUNDTRACK pages C (soundtrack_ports.c)', True)
    p.jump(MENUS, CHAIN[0], symbols['CE_SoundtrackPortsUpdate'], why='SOUNDTRACK pages update wrapper')
    p.jump(MENUS, CHAIN[1], symbols['CE_SoundtrackPortsDispatch'], why='SOUNDTRACK pages drawing wrapper')
    rows = [dict(label=label, save=f'+0x{offset:02X}', bit=bit) for label, _, offset, bit in R.rows(registry)]
    return dict(schema=2, source='tools/options_menus/soundtrack_ports.c',
                source_sha256=hashlib.sha256(SOURCE.read_bytes().replace(b'\r\n', b'\n')).hexdigest(),
                rows=rows, previous=previous,
                symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())}, allocation=desired.hex())


def write_receipt(receipt, path=RECEIPT):
    path.write_text(json.dumps(receipt, indent=1) + '\n', encoding='utf-8', newline='\n')


if __name__ == '__main__':
    import hamm_studio as hs
    plan = hs.Plan()
    r = options_edits(plan, sys.argv[1] if len(sys.argv) > 1 else None)
    used = len(bytes.fromhex(r['allocation']).rstrip(b'\0'))
    print(json.dumps({k: len(v) for k, v in plan.changes.items()}),
          f'code {used} / {MENU_LIMIT - MENU_BASE} B', [x['label'] for x in r['rows']])
