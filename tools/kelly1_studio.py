"""Guarded Studio edits for Kelly (BAG1) ("Kelly (1G)", roster id 33): her two songs and the Soundtrack row.

NEW CE port tool (2026-11-07). Like tools/strike1_studio.py, every change carries the current bytes as its
guard, so a second run changes nothing (and stops at its first guard). A roster character needs no ring,
remap or row edits (tools/stage_ring.py and tools/roster.py derive those at link), so only data the link
does not own is here:

Main Executable (CE 224-entry XA tables):
  80048CD0 XA duration of track 16 (BUST2_03.XA channel 0, her USA song, BAG1 USA DANCEXA1.XA channel 4,
           2349 sectors): 1 -> ceil(2349 / 18.75) = 126 s (chart: first beat 558 + 6633 frames = 119.9 s).
  80048CD6 XA duration of track 19 (BUST2_03.XA channel 3, her JP song, BAG1 JP DANCEXA1.XA channel 4,
           2349 sectors): 1 -> 126 s.
  80048E80 XA level of track 16: 200 -> 165. The USA song measures -11.95 dBFS RMS over 10..70 s, the native
           median -11.85 (notes/song_volume_20261026/analyze.py), so the native default 165; peak -0.06 dBFS.
  80048E83 XA level of track 19: 165 -> 255. The JP song measures -15.70 dBFS (3.85 dB below the median:
           165 * 10^(3.85/20) = 257, capped at 255 as Pinky's and Hamm's); peak -0.63 dBFS. Not checked by ear.

TWEAKS > SOUNDTRACK row 5 "Kelly (1G)" (tools/options_menus/soundtrack_ports.c):
  CE Options Pages 8009E6DA  the label string, in the unused tail of the page strings (8009E6DA..8009E704
                             are zero since the RIVALS strings were shortened; nothing references them);
  CE Options Pages 8009E6E5  a six-entry copy of the row-y table (62, 90, 118, 146, 174, 202) after it;
  CE Options Pages 8009E3B4  the popup-choice draw's table address (addiu t1, t1, lo(8009E655)) -> the copy,
                             so the US/JP choices of row 5 draw inside its popup (the old table's sixth byte
                             is the 'T' of TWEAKS). The value-column loop and DrawItem keep the old table
                             (rows 1..4 only);
  CE Options Menus 800A6600..800A6DEF  the compiled C (the unused tail of the DEBUG heading's original TIM
                             slot: the reviewed TIM ends 800A6582, the next one starts 800A6DF4, and a scan
                             of CE Options Menus, CE Options Pages and Title and Options finds no reference);
  CE Options Menus 800A0000 / 800A0010  the update/dispatch chain heads -> its wrappers (previous: WIDESCREEN).

    python tools/kelly1_studio.py              # plan and print
    python tools/kelly1_studio.py --offline    # write the plan into this checkout's patches/ghidra/edits.json
    python tools/kelly1_studio.py --apply      # canonical Studio (integration only, under the Studio lock)
"""
import argparse
import hashlib
import json
import math
import struct
import subprocess
from pathlib import Path

import hamm_studio as hs

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT/'BAG2_build/generated/kelly1/studio'
MAIN, MENUS, PAGES = 'Main Executable', 'CE Options Menus', 'CE Options Pages'
TRACKS = {16: ('USA', 200, 165), 19: ('JP', 165, 255)}     # track: (version, old level, new level)
SECTORS, CHART_END = 2349, 558 + 6633
DURATION = lambda t: 0x80048CB0 + 2 * t
LEVEL = lambda t: 0x80048E70 + t
# user request 2026-11-07: "Kelly (1G)". Options font 1 has no lowercase (it letters every row in capitals) and had
# no parentheses; tools/font_parens.py adds those two glyphs, entered in its table here.
LABEL = 'KELLY (1G)'
LABEL_AT, ROWY_AT = 0x8009E6DA, 0x8009E6E5
ROWY = bytes((62, 90, 118, 146, 174, 202))
POPUP_TABLE = 0x8009E3B4                                    # addiu t1, t1, -0x19AB (8009E655)
OLD_ROWY = 0x8009E655
STRING_TAIL = (0x8009E6DA, 0x8009E705)                      # zero up to the end of the unpacked image
MENU_SOURCE = ROOT/'tools/options_menus/soundtrack_ports.c'
MENU_BASE, MENU_LIMIT = 0x800A6600, 0x800A6DF0
MENU_RECEIPT = ROOT/'decomp/options/soundtrack_ports_import.json'
WIDESCREEN = dict(PreviousUpdate=None, PreviousDispatch=None)


def compile_menu(bindings):
    from ce_c_functions import toolchain
    import widescreen
    tc = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, out, ld = (WORK/f'soundtrack_ports.{x}' for x in ('o', 'linked', 'bin', 'ld'))
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({k} = 0x{v:X});\n' for k, v in bindings.items())
                  + f'SECTIONS {{ .code 0x{MENU_BASE:X} : {{ *(.text*) *(.rodata*) *(.data*) *(.bss*) }} '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes) } }')
    subprocess.run([str(tc['gcc']), *widescreen.FLAGS, '-c', str(MENU_SOURCE), '-o', str(obj)], check=True)
    subprocess.run([str(tc['ld']), '--no-undefined', '-T', str(ld), '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', '.code',
                    str(elf), str(out)], check=True)
    (WORK/'soundtrack_ports.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 6 and len(f[0]) == 8}
    code = out.read_bytes()
    if MENU_BASE + len(code) > MENU_LIMIT:
        raise ValueError(f'soundtrack_ports.c needs {len(code)} bytes; reservation is {MENU_LIMIT - MENU_BASE}')
    return code, symbols


def songs(p):
    seconds = math.ceil(SECTORS / 18.75)
    assert seconds * 60 > CHART_END, 'XA must outlast her chart'
    for track, (version, old, new) in TRACKS.items():
        if struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0] != seconds:
            assert struct.unpack('<H', p.get(MAIN, DURATION(track), 2))[0] == 1, f'track {track} duration in use'
            p.put(MAIN, DURATION(track), struct.pack('<H', seconds), f'XA track {track} (Kelly (BAG1), {version}) lasts {seconds} s', False)
        if p.get(MAIN, LEVEL(track), 1)[0] != new:
            assert p.get(MAIN, LEVEL(track), 1)[0] == old, f'track {track} level is not {old}'
            p.put(MAIN, LEVEL(track), bytes([new]), f'XA track {track} (Kelly (BAG1), {version}) level {new}', False)


def soundtrack_row(p):
    def target(a):
        w = struct.unpack('<I', p.get(MENUS, a, 4))[0]
        return (w & 0x3FFFFFF) * 4 | 0x80000000
    previous = dict(PreviousUpdate=target(0x800A0000), PreviousDispatch=target(0x800A0010))
    if MENU_BASE <= previous['PreviousUpdate'] < MENU_LIMIT:            # repeat import: keep the chain
        previous = json.loads(MENU_RECEIPT.read_text())['previous']
    widescreen = json.loads((ROOT/'decomp/widescreen/menu_import.json').read_text())['symbols']
    if previous != dict(PreviousUpdate=int(widescreen['CE_WidescreenUpdate'], 16),
                        PreviousDispatch=int(widescreen['CE_WidescreenDispatch'], 16)):
        print('note: the chain head is no longer WIDESCREEN:', {k: hex(v) for k, v in previous.items()})
    label = LABEL.encode() + b'\0'
    tail = p.get(PAGES, STRING_TAIL[0], STRING_TAIL[1] - STRING_TAIL[0])
    mine = label + ROWY
    if tail[:len(mine)] != mine and any(tail):
        raise ValueError(f'{PAGES} {STRING_TAIL[0]:08X}..: not free; reconcile')
    assert LABEL_AT + len(label) == ROWY_AT and ROWY_AT + len(ROWY) <= STRING_TAIL[1]
    word = struct.unpack('<I', p.get(PAGES, POPUP_TABLE, 4))[0]
    lo = lambda a: (a - 0x800A0000) & 0xFFFF
    if word != 0x25290000 | lo(ROWY_AT):
        assert word == 0x25290000 | lo(OLD_ROWY), f'{POPUP_TABLE:08X}: {word:08X} is not addiu t1, t1, lo(8009E655)'
        assert struct.unpack('<I', p.get(PAGES, POPUP_TABLE - 4, 4))[0] == 0x3C09800A, 'lui t1, 0x800A expected'
    bindings = dict(previous, Text=0x8001F970, Effect=0x8002D230, save=0x800A37E0, CE_SoundtrackKelly1Label=LABEL_AT)
    code, symbols = compile_menu(bindings)
    region = p.get(MENUS, MENU_BASE, MENU_LIMIT - MENU_BASE)
    receipt_alloc = bytes.fromhex(json.loads(MENU_RECEIPT.read_text())['allocation']) if MENU_RECEIPT.exists() else None
    if region != bytes(len(region)) and region != receipt_alloc:
        raise ValueError(f'{MENUS} {MENU_BASE:08X}..{MENU_LIMIT - 1:08X} has an independent edit; reconcile it')
    desired = code + bytes(MENU_LIMIT - MENU_BASE - len(code))
    p.put(PAGES, LABEL_AT, mine, 'SOUNDTRACK row 5 label "Kelly (1G)" and the six-entry row-y table', False)
    p.put(PAGES, POPUP_TABLE, struct.pack('<I', 0x25290000 | lo(ROWY_AT)), 'popup choices read the six-entry row-y table', True)
    p.put(MENUS, MENU_BASE, desired, 'SOUNDTRACK row 5 C (soundtrack_ports.c)', True)
    p.jump(MENUS, 0x800A0000, symbols['CE_SoundtrackPortsUpdate'], why='SOUNDTRACK ports update wrapper')
    p.jump(MENUS, 0x800A0010, symbols['CE_SoundtrackPortsDispatch'], why='SOUNDTRACK ports drawing wrapper')
    receipt = dict(schema=1, source='tools/options_menus/soundtrack_ports.c',
                   source_sha256=hashlib.sha256(MENU_SOURCE.read_bytes()).hexdigest(), previous=previous,
                   label=LABEL, symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())}, allocation=desired.hex())
    return receipt


def parens(p):
    import font_parens as F
    for address, entry in F.entries().items():
        if p.get(MAIN, address, 3) != bytes(entry):
            assert p.get(MAIN, address, 1) == bytes((0xFF,)), f'{address:08X}: font 1 already has this glyph'
            p.put(MAIN, address, bytes(entry), 'Options font 1 glyph for "(" / ")" (tools/font_parens.py)', False)


def make():
    """Kelly's song and glyph edits. Her SOUNDTRACK row 5 (soundtrack_row, kept for the record) was superseded on
    2026-11-09 by the paged SOUNDTRACK of tools/options_menus/soundtrack_pages.py (tools/shorty1_studio.options_edits),
    which owns soundtrack_ports.c and its receipt now; this returns that plan's receipt when it is built."""
    p = hs.Plan()
    songs(p)
    parens(p)
    receipt = json.loads(MENU_RECEIPT.read_text()) if MENU_RECEIPT.exists() else None
    return p, receipt


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--offline', action='store_true', help="write into this checkout's patches/ghidra/edits.json")
    ap.add_argument('--apply', action='store_true', help='canonical Studio (integration, Studio lock)')
    a = ap.parse_args()
    p, receipt = make()
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK/'plan.json').write_text(json.dumps(p.changes, indent=2) + '\n')
    print(json.dumps({k: len(v) for k, v in p.changes.items()}))
    if a.offline:
        import widescreen
        widescreen.write_offline(p)
        print('wrote patches/ghidra/edits.json (offline)')
    if a.apply:
        import time
        for name, changes in p.changes.items():
            path = next(c['project_path'] for c in p.m['components'] if c['name'] == name)
            print(name, hs.request('patch_bytes', project='BAG2CE_Studio', path=path,
                                   changes=json.dumps([{k: v for k, v in c.items() if k != 'reason'} for c in changes])))
            for attempt in range(40):
                try:
                    print(hs.request('save_program', project='BAG2CE_Studio', path=path))
                    break
                except RuntimeError as error:
                    if 'PROGRAM_BUSY' not in str(error) or attempt == 39:
                        raise
                    time.sleep(0.5)


if __name__ == '__main__':
    main()
