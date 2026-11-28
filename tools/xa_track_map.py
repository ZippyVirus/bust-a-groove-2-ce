"""XA track map: logical track -> (file, channel) for every track (NEW CE, 2026-11-12; full map 2026-11-18).

Retail Xa_Play (80035760) finds a track on disc by arithmetic on the number alone (decomp/main_executable/readable/
xa_track_map.c): file = track >> 3 (g_XaFilePos 80038988, 28 CdlLOC words filled at boot by Xa_Init's CdSearchFile loop
over BUST2_01..04, BUST2E01..E24), channel = track & 7. Everything else keyed by a track (the length table 80048CB0, the
level table 80048E70, the ending music lists, the song registry, titles, charts, g_XaTrack) stays the *logical* track.

The final link installs decomp/main_executable/c_build/xa_map.c (install(), called by tools/relayout.py apply):
  XaMap        8004BBC8  224 bytes, one per logical track: its physical track (file << 3 | channel); identity unless a
                         placement below moved it
  hooks        800357D0 / 80035810 (Xa_Play channel and file), 80035960 (Xa_SeekFile file): j to 5-word stubs that
                         read XaMap, at 80056B78 (the retail XA length/level/name tables, unread since the CE tables)
  Xa_Init      80035670..800356BC rewritten in place: each name is built by XaName (80010E00) in a template
                         (80056BB4) instead of read from the pointer table 80048F50 and its 28 strings, so those
                         strings (8004BBC8.., 8001F720.., 80010E00..) and the table are free RAM (PLAN.md s6.5);
                         the template and the chart track list sit after the stubs in block D
The freed blocks are shared out here (BLOCKS); every block is guarded by its current bytes and checked unreferenced by
tools/test_xa_track_map.py. B (8001F720) holds Song_Table (tools/soundtrack_pick.py), C (80048F50) and the tail of A
the chart switch (tools/song_charts.py), the tail of F its track list.

MOVES: the eleven short clips that sat in song-length channels move into silent channels of short ending files whose own
track numbers no ending list requests (zero disc growth; each destination holds the clip's sectors plus the 150 guard
rows, tools/xa_extend.rows_for). The clips keep their logical numbers (the ending lists ask for 176..201), so the map
sends those numbers to the new channels and the vacated channels take the arcade songs (tools/arcade_songs.py) under
free logical numbers. 22/28/30 come from frida_model's BUST2_03/04 (Fever themes, announcer); the others are retail
ending clips of BUST2E19/E21/E22.

    python tools/xa_track_map.py        # print the map, the moves and the code sizes
"""
import hashlib
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

TRACKS = 224
SILENT = 223                    # BUST2E24 channel 7: silent in retail and in every build, requested by no ending list;
                                # where a logical track goes whose own channel received moved audio (it stays silent)
SRC = ROOT / 'decomp/main_executable/c_build/xa_map.c'
WORK = ROOT / 'BAG2_build/generated/xa_track_map_code'
GENERATED = ROOT / 'BAG2_build/generated/frida_model'
CLEARED = Path(os.environ.get('BAG2_XA_GENERATED') or ROOT / 'BAG2_build/generated') / 'xa_track_map'
RETAIL = ROOT / 'extracted/USA/XA'

# Freed blocks (linked addresses, end exclusive). Owner modules in brackets.
BLOCKS = dict(
    A=(0x8004BBC8, 0x8004BD0C),   # strings BUST2E01..E18: XaMap [xa_track_map], then ChartRead [song_charts]
    B=(0x8001F720, 0x8001F7E0),   # strings BUST2E19..E24 (..8001F78C) and the rest of the retail dead range they were put
                                  # in (hamm_studio CAVES 8001F720+192: three retail functions, no reference of any kind in
                                  # the build, checked 2026-11-19): Song_Table [soundtrack_pick]
    C=(0x80048F50, 0x80048FC0),   # the 28-pointer name table: ChartFor [song_charts]
    D=(0x80056B78, 0x80056BE8),   # retail name pointers (4) + retail XA length/level tables: the three stubs, the name
                                  # template [here], ChartTracks [song_charts]
    E=(0x80010E00, 0x80010E50),   # strings BUST2_01..04: XaName
)
# (The 2026-11-12 map used the tail of widescreen's .ws_poly slot, 8004F518..8004F53C; widescreen's code fills it now.)
MAP_AT = BLOCKS['A'][0]
MAP_END = MAP_AT + TRACKS                       # 8004BCA8: ChartRead follows
STUBS_SIZE = 76                                 # XaMap_Channel 9 words (file-number parity, 2026-11-27) + two 5-word stubs
TEMPLATE_AT, TEMPLATE_SIZE = BLOCKS['D'][0] + STUBS_SIZE, 18
NAME_TABLE = BLOCKS['C'][0]
# Where file k's name string sits (the name table's word k): BUST2_01..04 at 80010E3C, E28, E14, E00 (reverse order),
# BUST2E01..E18 every 18 bytes from 8004BBC8, BUST2E19..E24 every 18 bytes from 8001F720.
NAME_ADDRESSES = tuple([0x80010E3C - 20 * i for i in range(4)] + [0x8004BBC8 + 18 * i for i in range(18)]
                       + [0x8001F720 + 18 * i for i in range(6)])
LOOP, LOOP_END = 0x80035670, 0x800356C0          # Xa_Init's search loop
SITES = {   # address: (expected word, stub section)
    0x800357D0: (0x32230007, 'XaMap_Channel'),   # Xa_Play     andi v1, s1, 7
    0x80035810: (0x06210002, 'XaMap_File'),      # Xa_Play     bgez s1, 8003581C
    0x80035960: (0x04A10002, 'XaMap_Seek'),      # Xa_SeekFile bgez a1, 8003596C
}
LOOP_WORDS = (0x24528988, 0x3C038005, 0x24718F50, 0x2410001B, 0x8E250000, 0x0C0103F3, 0x27A40010, 0x24420001,
              0x2C420002, 0x1440FFFA, 0x00000000, 0x8BA20013, 0x9BA20010, 0x00000000, 0xAA420003, 0xBA420000,
              0x26520004, 0x2610FFFF, 0x0601FFF1, 0x26310004)
SYMBOLS = dict(CdSearchFile=0x80040FCC)
REGIONS = (('loop', LOOP, LOOP_END, ('.text.XaInit_Loop',)),
           ('name', BLOCKS['E'][0], BLOCKS['E'][1], ('.text.XaName',)),
           ('template', TEMPLATE_AT, TEMPLATE_AT + TEMPLATE_SIZE, ('.data.XaNameTemplate',)),
           ('stubs', BLOCKS['D'][0], BLOCKS['D'][0] + STUBS_SIZE, ('.text.XaMap_Channel', '.text.XaMap_File', '.text.XaMap_Seek')),
           ('map', MAP_AT, MAP_END, ('.rodata.XaMap',)))
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-ffunction-sections', '-fdata-sections',
         '-Wall', '-Werror']

# (logical track, file that holds it now, channel there, destination file, destination channel, label)
MOVES = (
    (28, 'BUST2_04.XA', 4, 'BUST2E01.XA', 6, 'BAG2 Fever Time'),
    (22, 'BUST2_03.XA', 6, 'BUST2E02.XA', 4, 'BAG1 Fever Time theme (ported stages)'),
    (176, 'BUST2E19.XA', 0, 'BUST2E02.XA', 5, 'ending clip'),
    (201, 'BUST2E22.XA', 1, 'BUST2E02.XA', 6, 'ending clip'),
    (197, 'BUST2E21.XA', 5, 'BUST2E02.XA', 7, 'ending clip'),
    (199, 'BUST2E21.XA', 7, 'BUST2E04.XA', 4, 'ending clip'),
    (177, 'BUST2E19.XA', 1, 'BUST2E04.XA', 5, 'ending clip'),
    (192, 'BUST2E21.XA', 0, 'BUST2E04.XA', 6, 'ending clip'),
    (181, 'BUST2E19.XA', 5, 'BUST2E04.XA', 7, 'ending clip'),
    (183, 'BUST2E19.XA', 7, 'BUST2E05.XA', 6, 'ending clip'),
    (30, 'BUST2_04.XA', 6, 'BUST2E06.XA', 3, 'announcer clip'),
)
SOURCES = sorted({m[1] for m in MOVES})


def _xa():
    import xa_extend
    return xa_extend


def placements():
    """[(logical, physical)] of every placement whose logical track is not its slot (clips here, port and arcade songs
    in their modules), from tools/xa_extend.PORT_SONGS."""
    import importlib
    X = _xa()
    out = []
    for module in X.PORT_SONGS:
        for p in importlib.import_module(module).song_placements():
            phys = X.track_of(p['file'], p['channel'])
            if p.get('track') is not None and p['track'] != phys:
                out.append((p['track'], phys))
    return out


def map_bytes(pairs=None):
    """The 224 map bytes: identity, then every moved logical track -> its physical track. Checks that no logical track
    moves twice and that no physical slot is reached by two logical tracks."""
    pairs = placements() if pairs is None else pairs
    m = list(range(TRACKS))
    seen = {}
    for logical, phys in pairs:
        if not 0 < logical < TRACKS or not 0 <= phys < TRACKS:
            raise ValueError(f'map entry {logical} -> {phys}')
        if logical in seen:
            raise ValueError(f'track {logical} is mapped twice')
        seen[logical] = phys
        m[logical] = phys
    # A track whose own channel now holds moved audio was silent there (eligible_physical): it stays silent
    occupied = set(seen.values())
    for logical in range(TRACKS):
        if logical not in seen and logical in occupied:
            m[logical] = SILENT
    if SILENT in occupied:
        raise ValueError(f'slot {SILENT} (the silent slot) holds moved audio')
    reached = {}
    for logical, phys in enumerate(m):
        if phys in occupied and phys in reached:
            raise ValueError(f'slot {phys} is reached by tracks {reached[phys]} and {logical}')
        reached.setdefault(phys, logical)
    return bytes(m)


def final_table():
    """The 224 XaMap bytes the build links: map_bytes() composed with the XA regroup (tools/xa_regroup.py), which
    repacks every channel and alternates the XA file number by file parity. The build regroups before the final link;
    a missing or stale plan is an error, because XaMap_Channel's parity rule only holds for regrouped files."""
    import xa_regroup
    table = map_bytes()
    plan = xa_regroup.plan_for(table)
    if plan is None:
        raise ValueError('XA regroup plan missing or made for another track map: run tools/xa_regroup.py '
                         '(tools/build.py does before the final link)')
    return bytes(plan['final'])


def lookup(track, pairs=None):
    return map_bytes(pairs)[track]


def moved_away():
    """Natural track numbers whose logical track the map sends elsewhere (their own slot is free for new audio)."""
    return {m[0] for m in MOVES}


# ------------------------------------------------------------------------------------------------
# Code
def name_bytes():
    """The 28 names in the order Xa_Init searches them (file index 0..27)."""
    X = _xa()
    return [f'\\XA\\{X.file_name(n)};1'.encode() for n in range(28)]


def strings_image():
    """{address: bytes}: what the three string sites hold in the relinked executable (each string NUL-terminated)."""
    return {a: s + b'\0' for a, s in zip(NAME_ADDRESSES, name_bytes())}


def compile_code(table=None, work=WORK):
    """({region: bytes}, {symbol: address})."""
    from ce_c_functions import toolchain
    tc = toolchain()
    tool = lambda name: str(tc['gcc']).replace('gcc.exe', name + '.exe')
    work.mkdir(parents=True, exist_ok=True)
    table = map_bytes() if table is None else table
    (work / 'xa_map_table.h').write_text('#define XA_MAP_BYTES ' + ', '.join(str(b) for b in table) + '\n', newline='\n')
    obj, elf, script = work / 'xa_map.o', work / 'xa_map.elf', work / 'xa_map.ld'
    subprocess.run([str(tc['gcc']), *FLAGS, '-I', str(work), '-c', str(SRC), '-o', str(obj)], check=True)
    body = ''.join(f' .{n} 0x{lo:08X} : {{ ' + ' '.join(f'*({s})' for s in secs) + ' }\n' for n, lo, _, secs in REGIONS)
    script.write_text(''.join(f'{k} = 0x{v:08X};\n' for k, v in SYMBOLS.items()) + 'SECTIONS {\n' + body
                      + ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n',
                      newline='\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'XaName', str(obj), '-o', str(elf)], check=True)
    out = {}
    for n, lo, hi, _ in REGIONS:
        blob = work / f'{n}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', f'.{n}', str(elf), str(blob)], check=True)
        out[n] = blob.read_bytes() if blob.exists() else b''
        if len(out[n]) > hi - lo:
            raise ValueError(f'xa_map: {n} needs {len(out[n])} bytes, room {hi - lo} at {lo:08X}')
    if len(out['loop']) != LOOP_END - LOOP:
        raise ValueError(f"xa_map: the Xa_Init loop must stay {LOOP_END - LOOP} bytes ({len(out['loop'])})")
    (work / 'xa_map.dis.txt').write_text(subprocess.check_output([tool('objdump'), '-dr', str(elf)], text=True),
                                         newline='\n')
    listing = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    syms = {p[2]: int(p[0], 16) & 0xFFFFFFFF for p in (l.split() for l in listing.splitlines()) if len(p) == 3}
    return out, syms


def j(target):
    return 0x08000000 | (target >> 2) & 0x3FFFFFF


def off(a):
    return 0x800 + a - 0x80010000


def check_blocks(exe):
    """Raise unless every freed block holds what the relink leaves there: the 28 strings, the pointer table, the
    retail tables slot and the retail dead code after the strings in block B (this tool guards all five blocks)."""
    retail = (ROOT / 'extracted/USA/SLUS_011.59').read_bytes()
    for a, s in strings_image().items():
        if exe[off(a):off(a) + len(s)] != s:
            raise ValueError(f'{a:08X}: not the XA name string {s!r}')
    tail = 0x8001F78C                                  # block B after the strings: retail dead code, unchanged
    if exe[off(tail):off(BLOCKS['B'][1])] != retail[off(tail):off(BLOCKS['B'][1])]:
        raise ValueError('block B (8001F78C..) is not the retail dead code it was')
    if struct.unpack_from('<28I', exe, off(NAME_TABLE)) != NAME_ADDRESSES:
        raise ValueError('80048F50 is not the 28-entry XA name table')
    lo, hi = BLOCKS['D']
    if exe[off(lo):off(lo) + 16] != struct.pack('<4I', *NAME_ADDRESSES[:4]):
        raise ValueError('80056B78: not the retail name pointers')
    if exe[off(lo + 16):off(hi)] != retail[off(lo + 16):off(hi)]:
        raise ValueError(f'block D ({lo:08X}) was changed by something else')


def install(exe):
    """Write the map, the stubs, XaName, the template and the new Xa_Init loop; hook the three sites. Every word
    replaced is guarded. exe: the relinked executable image (bytearray). Returns the code's symbols."""
    check_blocks(exe)
    if struct.unpack_from(f'<{len(LOOP_WORDS)}I', exe, off(LOOP)) != LOOP_WORDS:
        raise ValueError('80035670: not the retail Xa_Init search loop')
    for site, (old, _) in SITES.items():
        if struct.unpack_from('<I', exe, off(site))[0] != old:
            raise ValueError(f'{site:08X}: expected {old:08X}, found {struct.unpack_from("<I", exe, off(site))[0]:08X}')
    code, syms = compile_code(final_table())
    for n, lo, hi, _ in REGIONS:
        if n in ('loop', 'map'):
            exe[off(lo):off(lo) + len(code[n])] = code[n]
        else:
            exe[off(lo):off(hi)] = code[n].ljust(hi - lo, b'\0')
    for site, (_, stub) in SITES.items():
        struct.pack_into('<I', exe, off(site), j(syms[stub]))
    # what the code above does not own of the freed blocks is cleared: nothing reads the old strings or table
    for name in ('B', 'C'):
        lo, hi = BLOCKS[name]
        exe[off(lo):off(hi)] = bytes(hi - lo)
    exe[off(MAP_END):off(BLOCKS['A'][1])] = bytes(BLOCKS['A'][1] - MAP_END)
    exe[off(TEMPLATE_AT + TEMPLATE_SIZE):off(BLOCKS['D'][1])] = bytes(BLOCKS['D'][1] - TEMPLATE_AT - TEMPLATE_SIZE)
    return syms


# ------------------------------------------------------------------------------------------------
# The moved clips as XA placements and the vacated channels
def source_path(name):
    """The build's copy of a file before songs: frida_model's BUST2_03/04 (Frida's song is in BUST2_04), else retail."""
    p = GENERATED / name
    return p if p.exists() else RETAIL / name


def clip_sectors(source_file, channel):
    return _xa().channel_audio(source_path(source_file).read_bytes(), channel)


def song_placements():
    """xa_extend.PORT_SONGS hook: the moved clips. `track` is the logical track the map redirects."""
    return [dict(file=dest, channel=ch, label=f'track {logical} ({label})', track=logical,
                 sectors=clip_sectors(src, src_ch), kind='clip')
            for logical, src, src_ch, dest, ch, label in MOVES]


def write_cleared():
    """The source files with the moved clips' channels emptied: each moved audio sector becomes that channel's own first
    non-audio slot sector (as the retail files fill the rest of a channel), else the file's silent-slot filler.
    Written to CLEARED; tools/xa_extend.base_path reads them. Returns {name: sha256}."""
    X = _xa()
    CLEARED.mkdir(parents=True, exist_ok=True)
    out = {}
    for name in SOURCES:
        data = bytearray(source_path(name).read_bytes())
        sectors = X.sectors_of(bytes(data))
        for _, src, ch, _, _, _ in MOVES:
            if src != name:
                continue
            idx = [i for i in range(ch, len(sectors), 8) if sectors[i][1] == ch and X.is_audio(sectors[i])]
            filler = next((sectors[i] for i in range(ch, len(sectors) - 1, 8) if not X.is_audio(sectors[i])), None)
            if filler is None:
                filler = X.filler_of(sectors)
            for i in idx:
                data[i * X.SECTOR:(i + 1) * X.SECTOR] = filler
        (CLEARED / name).write_bytes(data)
        out[name] = hashlib.sha256(data).hexdigest()
    return out


def main():
    pairs = placements()
    print('remapped logical -> physical:', sorted(pairs))
    code, syms = compile_code()
    for n, lo, hi, _ in REGIONS:
        print(f'{n:9} {lo:08X} {len(code[n]):4} / {hi - lo} B')
    print({k: hex(v) for k, v in syms.items() if k[0].isupper()})


if __name__ == '__main__':
    main()
