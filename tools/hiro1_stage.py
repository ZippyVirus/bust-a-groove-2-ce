"""Relocate BAG1 Hiro's stage (ST_HIRO.DFS, BAG1 stage/song id 8, the disco) to the BAG2 stage-overlay ABI.

NEW CE port tool (2026-11-13) for Hiro (1G) (roster id 35, roster stage 22). Recipe of kelly1_stage.py (same API:
build() -> (package, slots, report), same slot order) with Kelly's private billboard copy. His BAG1 body keeps its
BAG1 load address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000); exe data references and calls move to
BAG2; the stage-object, node and character fields that differ between the engines are rewritten, each old value
asserted. Evidence: notes/hiro1_port/STAGE.md; research with tools/bag1_stage_research.py (inventory / coverage /
fieldflow / calls / args HIRO) and notes/hiro1_port/stage/*.py.

Region: USA (notes/hiro1_port/PLAN.md). ST_HIRO differs between JP and USA in child 0 (the DBI_, a different compile
against each region's executable) and child 4, the floor-logo TIM: JP "BUST A MOVE", USA "BUST A GROOVE" (the series
name CE uses). Everything else (SEDT, the other TIMs, the model, the intro path) is byte-identical. One chart serves
both regions (USA 800513DC[8] = 8005124C, JP 8004D980[8] = 8004D7F0: 750 / 7628 / 244).

Layout (Kelly's; the package lives in his roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714 / 800979D0; his draw compares them)
  BASE+0x800 texture records (5 + terminator; BAG1 80058AB4 = per-stage table 80058F94[8])
  BASE+0x920 private copy of BAG1 80035F10 (billboard, no BAG2 twin; Pinky's / Gas-O's / Kelly's copy), the emblem
             table (EMBLEMS, 256 B), then the camera block + the shared camera.c, in the gap before his body
  801E17B0   his body + bss, the end of the package: 801E4780 (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What his stage needs (each asserted below):
  - no indirect jump, no static or runtime-built call table: DRAW, INIT and the jal targets reach every code word
    (801E17C8..801E45C4; 801E17B4..801E17C7 is data: a vector (0, 4096, 0, 0) and the word 0xC0C0 his draw copies);
  - stage object (only through 800979D4 loads): nodes +0x0C -> +0x20; node 1's mesh pointer (BAG1 0x100+0xDC ->
    BAG2 0xB0+0x8C; a type-3 list of 20 points: 16 spotlight anchors and 4 floor corners); per-object matrices
    +0x14 -> +0x28; the stage light matrix +0x20..+0x3C -> +0x5C..+0x78 and colour matrix +0x40..+0x5C ->
    +0x7C..+0x98 (BAG1 8003A690..8003A72C copies 80059374 / 80059394 there and 80037A18 / 80037C48 use them;
    BAG2 800328D4..8003299C copies 8005659C / 800565BC to +0x7C / +0x5C and 8002F238 / 8002F46C use them: the
    same block 0x3C higher, back colour 0x60 -> 0x9C too);
  - characters (80069390 -> 80060E30, all four actor slots): position +0x36F4 / +0x36FC -> +0x810 / +0x818;
    colour-matrix column 2 (light 2 = the floor colour under the dancer) +0x4424/+0x442A/+0x4430 -> +0x1580/
    +0x1586/+0x158C (Gas-O's / Pinky's char+0x4420 -> +0x157C map); INIT's light matrix +0x4400..+0x441C ->
    +0x155C..+0x1578 (BAG1 80031084 / BAG2 8002BFC0 take the light pointer at those offsets; BAG1 8003A950.. / BAG2
    80032E44.. write the defaults; BAG2 Scene_LoadStep calls 80032AC0 (defaults) before 800329B4 (stage INIT), so
    his values stay, as in BAG1); the actor id +0x2 -> +0x4 for the floor emblem;
  - the floor emblem: case 3 of his floor-pattern machine (801E25C0) picks a random dancer and indexes the 14-byte
    table 801E461C by BAG1 id (0..13) for one of the twelve 64x64 emblems of TIM child 6 (texture record 4). BAG2
    ids differ (and reach 26, roster slots), so the lookup reads EMBLEMS, a 256-entry table indexed by BAG2 id in
    the private gap (EMBLEM_OF); ids without a BAG1 emblem show his own (6, "I love ME"), as BAG1's own table does
    for nothing (every BAG1 id has one);
  - BAG1 globals: hype 80068714 / 800979D0 as every BAG1 stage; the main loop's frame counter 800673A0 ->
    8005E6C4 and frame parity 800674A8 -> g_FrameParity 8005E7C8 (BAG1 8001DA84..8001DAA8 vs BAG2
    8001EA48..8001EA70: the same increments, stores and neighbouring fields; 800674A4 -> 8005E7C4 is the shared
    pause byte next to it); his texture records 80058AB4..;
  - INIT takes the stage heap in a0 and returns a0 + 0x2D00 (two 12 x 12 grids of 0x28-byte floor primitives;
    801E1CA0 addiu v0, a1, 0x2D00 with a1 = the saved a0);
  - no BAG1 game-flow flags (80068704) and no sound calls (his stage SEDT is replaced by the shared
    stage_sound_bank policy);
  - BAG1 exe calls: the shared table plus Kelly's/Gas-O's 8004B50C, 8004C11C, 8004D044, 80019D0C, 800500EC, Heat
    (BAG1)'s 8001E1A4 and 8004B56C, and four byte-identical libgte/libgpu twins (EXTRA_CALLS); 80035F10 is a private
    copy.
"""
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import frida_stage_ovl as ov
import stage_bonus_bridge
import frida_reloc as reloc
from frida_extasm import ExtAssembler
import build_frida_model as f

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/hiro1/stage'
SOURCE = 'STAGEE/ST_HIRO.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_HIRO.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 8
STAGE_ID, ROSTER_ID = 22, 35            # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E3B54, 0x801E4330     # BAG1 USA tables 80056D7C[8] / 80058FC4[8]
DATA_HEAD = (0x801E17B4, 0x801E17C8)    # vector (0, 4096, 0, 0) + one word, copied by his draw (801E3C6C / 801E3CE8)
CODE = 0x801E17C8                       # first function (GTE helper, called from 801E1958)
END_CODE = 0x801E45C4                   # his last `jr ra` is 801E45BC; data (light/colour matrices, tables) follows
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x80058AB4, 5  # BAG1 per-stage records 80058F94[8]: 5 TIMs (children 2..6) + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copy + emblem table + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as every ported stage
CHART_TABLE, CHART = 0x800513DC, 0x8005124C   # USA table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D7F0   # JP table [BAG1_ID]: the same chart (asserted)
CHART_TIMING = (750, 7628, 244)
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags: his stage never reads them (asserted)
HEAP_USE = 0x2D00                       # INIT returns a0 + 0x2D00 (asserted at 801E1CA0)
FRAME_COUNTER, FRAME_PARITY = (0x800673A0, 0x8005E6C4), (0x800674A8, 0x8005E7C8)

SPRITE1 = 0x80035F10, 600               # billboard (Pinky's / Gas-O's / Kelly's private copy)
COPIES = (SPRITE1,)

CALLS = {**ov.CALLS,
         0x80019D0C: 0x80035C48,   # 84 B identical (Gas-O's map)
         0x8001E1A4: 0x8001F278,   # Heat (BAG1)'s map: identical once s0<->s2 are swapped (test_heat1_stage)
         0x8004B50C: 0x8004613C,   # 40 B identical (Gas-O's / Kelly's map)
         0x8004B53C: 0x8004616C,   # NormalClip, 36 B identical (Pinky's overlay map)
         0x8004B56C: 0x8004619C,   # RotTransPers4, 120 B identical (Heat (BAG1)'s map)
         0x8004C11C: 0x80046C8C,   # identical apart from its rcossin table address (Pinky's/Gas-O's/Kelly's map)
         0x8004D044: 0x800482F4,   # MoveImage (Gas-O's / Hamm's / Kelly's map)
         0x800500EC: 0x8004B5CC,   # BIOS A0:2B stub (memset), 12 B identical (Gas-O's map)
         }
EXTRA_CALLS = {                    # new in this port; each a single exact twin (bag1_stage_research.py calls HIRO)
    0x8004F96C: 0x8004ACFC,        # 60 B identical
    0x8004FA6C: 0x8004ADCC,        # 20 B identical (libgpu setter)
    0x8004FAEC: 0x8004AE4C,        # 20 B identical (Pinky's stage map too)
    0x8004FB2C: 0x8004AE8C,        # 20 B identical (Shorty (BAG1)'s map)
    0x8004FB8C: 0x8004AEEC,        # 20 B identical
}
CALLS.update(EXTRA_CALLS)

# Floor emblems: TIM child 6 (texture record 4) holds twelve 64x64 emblems, BAG1's table 801E461C maps BAG1 id ->
# emblem (read at 801E2628): Heat 0, Strike 2, Frida 1, Hamm 3, Kelly 4, Shorty 5, Pinky 7, Kitty-N 9, Hiro 6
# ("I love ME"), Gas-O 8, Capoeira 10, Robo-Z 11, Columbo 5 (Shorty's), Burger Dog 3 (Hamm's).
BAG1_EMBLEMS = (0, 2, 1, 3, 4, 5, 7, 9, 6, 8, 10, 11, 5, 3)
OWN_EMBLEM = 6
# BAG2 id -> emblem: BAG2 characters that BAG1 has (Heat 0, Strike 1, Kelly 4, Shorty 5, Kitty-N 7, Hiro 8,
# Capoeira 10, Robo-Z Gold 11, Columbo 12 (BAG1 gives Columbo Shorty's)), the native-id ports Pinky 21, Gas-O 22,
# Heat (BAG1) 23, Strike (BAG1) 24 (tools/bag2_moves.NAMES). Id 0 also covers Frida / Hamm (Heat costumes 2..5), and
# the two roster slots 25/26 carry no identity in the actor, so they and every BAG2-only character (Comet, Tsutomu,
# Pander, Bi-O, Sushi Boy, Chichi & Sally, Michael Doi, McLoad, Hustle Kong) show his own emblem.
EMBLEM_OF = {0: 0, 1: 2, 4: 4, 5: 5, 7: 9, 8: 6, 10: 10, 11: 11, 12: 5, 21: 7, 22: 8, 23: 0, 24: 2}
EMBLEM_SITE = (0x801E2618, 0x801E2620)  # lui v0, 0x801e / addiu v0, v0, 0x461c: the table address
BAG1_EMBLEM_TABLE = 0x801E461C

# (pc, old immediate, new immediate, why). Found by tools/bag1_stage_research.py fieldflow HIRO (CFG tag flow from
# every 800979D4 / 80069390 load, DRAW's a0 seeded as the object too); test_hiro1_stage requires this set to equal
# what the scan finds, apart from the kept MATRIX / point elements.
OBJ_NODES = (0x801E3D5C, 0x801E44C4)
NODE1_MESH = (0x801E3D64, 0x801E44CC)
OBJ_MATRICES = (0x801E3E98,)
OBJ_LIGHT = tuple(0x801E3BEC+i for i in (0, 4, 8, 0x18, 0x1C, 0x20, 0x2C, 0x30))     # sw 0x20..0x3C
OBJ_COLOUR = tuple(0x801E3B94+i for i in (0, 4, 8, 0x18, 0x1C, 0x20, 0x2C, 0x30))    # sw 0x40..0x5C
OBJ_COLOUR_COL2 = ((0x801E1E64, 0x44), (0x801E1E74, 0x4A), (0x801E1E88, 0x50))
CHAR_POSITION = ((0x801E1D2C, 0x36F4, 0x810), (0x801E1D3C, 0x36FC, 0x818))
CHAR_COLOUR_COL2 = ((0x801E1DC8, 0x4424), (0x801E1DCC, 0x442A), (0x801E1DD4, 0x4430))
CHAR_LIGHT_BLOCKS = (0x801E4394, 0x801E43E8, 0x801E4430, 0x801E4484)               # 8 stores each
CHAR_LIGHT = tuple(b+i for b in CHAR_LIGHT_BLOCKS for i in (0, 4, 8, 0x18, 0x1C, 0x20, 0x2C, 0x30))
CHAR_ID = (0x801E25E4, 0x801E261C)
STAGE_BLOCK_SHIFT = 0x3C                # BAG1 stage object +0x20.. (light, colour, back colour) -> BAG2 +0x5C..
FIELDS = [
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, 0x1DC, 0xB0+0x8C, 'node 1 mesh pointer (BAG1 0x100+0xDC): 20-point type-3 list') for pc in NODE1_MESH],
    *[(pc, 0x14, 0x28, 'stage object: per-object matrices') for pc in OBJ_MATRICES],
    *[(pc, 0x20+4*k, 0x20+4*k+STAGE_BLOCK_SHIFT, 'stage light matrix (BAG1 +0x20, BAG2 +0x5C)')
      for k, pc in enumerate(OBJ_LIGHT)],
    *[(pc, 0x40+4*k, 0x40+4*k+STAGE_BLOCK_SHIFT, 'stage colour matrix (BAG1 +0x40, BAG2 +0x7C)')
      for k, pc in enumerate(OBJ_COLOUR)],
    *[(pc, old, old+STAGE_BLOCK_SHIFT, 'stage colour matrix column 2') for pc, old in OBJ_COLOUR_COL2],
    *[(pc, old, new, 'character position (Gas-O / Frida map)') for pc, old, new in CHAR_POSITION],
    *[(pc, old, old-0x4420+0x157C, 'character colour matrix column 2 (BAG1 +0x4420, BAG2 +0x157C)')
      for pc, old in CHAR_COLOUR_COL2],
    *[(pc, 0x4400+4*(k % 8), 0x155C+4*(k % 8), 'character light matrix (BAG1 +0x4400, BAG2 +0x155C)')
      for k, pc in enumerate(CHAR_LIGHT)],
    *[(pc, 2, 4, 'actor id (BAG1 +2, BAG2 +4)') for pc in CHAR_ID],
]
NOT_ADDRESSES = set()                   # no lui/lo constant pairs inside 80010000..80100000 that are not addresses

# Spilled hi half (runtime fix 2026-11-13: stage 22 froze before the first beat with an instruction bus error at
# 040001A0). His floor-letter routine 801E23EC sets `lui t8, 0x8005` once (801E2A9C), keeps it on the stack across its
# calls (sw/lw t8, 0x60(sp)) and forms BAG1's packet pointer 80056D48 as 0x6D48(t8) at six sites. reloc.analyse does
# not follow a register through a stack slot, so those lo halves kept BAG1's 0x6D48: BAG2 80056D48 is not the packet
# pointer (80052E10), the floor letters wrote primitives through a wrong pointer and the game crashed. The hi half is
# the same in both (0x8005), so only the six lo halves change; each word is asserted, and test_hiro1_stage scans the
# relocated body for any other lo half of a mapped address left unchanged.
SPILLED_HI = (0x801E2A9C, 0x3C188005)  # lui t8, 0x8005
SPILLED_LO = (0x801E2B18, 0x801E2C78, 0x801E2CF4, 0x801E2D08, 0x801E2F18, 0x801E2F28)   # 0x6D48(t8)

# The frame-buffer TV (NEW CE preset, 2026-11-25; notes/hiro1_port/STAGE.md s9, decomp/hiro1/stage/tv_monitor.c).
# His floor machine 801E23EC draws the monitor as a POLY_FT4 textured from the previous frame (801E294C..801E2A40):
# GetTPage(16-bit, 0, x, parity ? 0 : 256) with x = the halfword at TV_RECT, UVs (u, v)..(u+w-1, v+h-1) from the
# halfwords u/x, v, w, h at TV_RECT. Only case 0 of the machine (floor mode 0 entered from another mode, at a 512-frame
# boundary) stores them (u = 0 or 256 at random, v 0x47, w 0x100, h 0x61: rows 71..167). Until then they are bss
# zero, so u+w-1 and v+h-1 wrap to 0xFF and the TV samples all 256 rows of the page. Rows 240..255 below each
# 240-line buffer hold CE's song-title text (tools/song_title.py band A), which showed as a stripe of glyphs along
# the bottom of the TV through the intro. The preset keeps BAG1's whole-frame picture, cut to the 240 visible rows.
TV_RECT = 0x801E4692
TV_RECT_STORES = (0x801E24C0, 0x801E24CC, 0x801E24D8, 0x801E24E8)   # sh v0, 0x4692/94/96/98(v1)
TV_RECT_PRESET = (0, 0, 0x100, 0xF0)                                 # u/x, v, width, height: rows 0..239
VISIBLE_ROWS = 240
SPILLED_ADDRESS = 0x80056D48


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def jp_source():
    return f.kids(JP_SOURCE.read_bytes())


def dbi_body():
    """(body+bss bytes, code/data size, bss size) of his USA DBI_ child."""
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)           # size 0x2ED4 + bss 0xFC: ends at 801E4780
    return body, size, bss


def tv_rect_stores(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every sb/sh/sw in his code whose immediate falls in the TV rectangle's low halves (0x4692..0x4699)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 in (40, 41, 43) and TV_RECT & 0xFFFF <= w & 0xFFFF < (TV_RECT & 0xFFFF)+8:
            out.append(pc)
    return out


def preset_tv_rect(body, size, bss):
    """Write TV_RECT_PRESET into his zero-filled bss (NEW CE; see TV_RECT). Returns the report entry."""
    assert OLD+size <= TV_RECT and TV_RECT+8 <= OLD+size+bss, 'the TV rectangle is in his bss'
    at = TV_RECT-OLD
    assert body[at:at+8] == bytes(8), 'bss starts zero'
    assert tv_rect_stores(body) == list(TV_RECT_STORES), [hex(pc) for pc in tv_rect_stores(body)]
    for i, pc in enumerate(TV_RECT_STORES):                  # sh v0, 0x4692+2i(v1), v1 = lui 0x801e
        assert struct.unpack_from('<I', body, pc-OLD)[0] == 0xA4620000 | (TV_RECT+2*i) & 0xFFFF, hex(pc)
    u, v, w, h = TV_RECT_PRESET
    assert (u & 0xFF)+(w & 0xFF)-1 & 0xFF == 0xFF and v+h <= VISIBLE_ROWS, 'whole width, visible rows only'
    struct.pack_into('<4H', body, at, *TV_RECT_PRESET)
    return {'address': f'{TV_RECT:08X}', 'preset': list(TV_RECT_PRESET), 'stores': [f'{pc:08X}' for pc in TV_RECT_STORES]}


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in his code other than `jr ra` (none)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def code_pointers(body):
    """In-code addresses his body forms with lui/addiu, iterated from DRAW/INIT to a fixed point (a runtime-built
    call table would show here). Returns (pointers, reached)."""
    mem = ov.Mem(OLD, bytes(body)+bytes(4))
    entries = {DRAW, INIT}
    while True:
        uses, reached, _ = reloc.analyse(mem, sorted(entries), CODE, END_CODE)
        new = {a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END_CODE} - entries
        if not new:
            return tuple(sorted(entries-{DRAW, INIT})), reached
        entries |= new


def flag_tests(body):
    """(pc, mask) of every 80068704 load (none in his stage)."""
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 35 and w & 0xFFFF == BAG1_FLAGS & 0xFFFF:
            out.append((pc, struct.unpack_from('<I', body, pc-OLD+8)[0] & 0xFFFF))
    return out


def raw_chart(exe, table, address):
    """(start, frames, beats, sections) of a BAG1 chart; table[BAG1_ID] must point at address."""
    e = exe.read_bytes()
    taddr = struct.unpack_from('<I', e, 0x18)[0]
    off = lambda a: a-taddr+0x800
    assert struct.unpack_from('<I', e, off(table+4*BAG1_ID))[0] == address
    a = off(address)
    start, frames, beats = struct.unpack_from('<3H', e, a); a += 6; sections = []
    while (v := struct.unpack_from('<H', e, a)[0]) != 65535:
        sections.append((v & 255, v >> 8)); a += 2
    return start, frames, beats, sections


def chart():
    """His USA chart, which is the JP one too (asserted), packed as kelly1_stage packs Kelly's."""
    start, frames, beats, sections = raw_chart(f.BAG1/'SCUS_942.63', CHART_TABLE, CHART)
    assert raw_chart(JP_EXE, JP_CHART_TABLE, JP_CHART) == (start, frames, beats, sections), 'JP chart differs'
    assert (start, frames, beats) == CHART_TIMING, (start, frames, beats)
    tail = beats-sum(n for n, t in sections)
    if tail:
        sections.append((tail, 0))
    from build_frida_song import _pack
    data = _pack(start, frames, beats, [(n, 3 if t == 0 else t) for n, t in sections], intro_beats=0)
    assert len(data) <= 0x40
    return data+bytes(0x40-len(data)), (start, frames, beats, sections)


def adjust(buf, base, start, end, entries, variables, report, name):
    uses, reached, _ = reloc.analyse(ov.Mem(base, bytes(buf)+bytes(4)), entries, start, end)
    mapping = {}
    for k, pc, d, a, op in uses:
        if k == 'memoff' or not 0x80010000 <= a < 0x80100000 or a in NOT_ADDRESSES:
            continue
        mapping[a] = variables.get(a, ov.remap(a))
    missing = {hex(a) for a, v in mapping.items() if v is None}
    assert not missing, f'{name}: unmapped {missing}'
    ov.relocate(buf, base, start, end, entries, mapping, report, name)
    report[name+'_mapped'] = {f'{a:08X}': f'{v:08X}' for a, v in sorted(mapping.items())}
    return reached


def retarget(buf, base, lo, hi, local, extra={}):
    """Retarget j/jal; returns {BAG1 target: new} for exe calls."""
    used = {}
    for pc in range(lo, hi, 4):
        off = pc-base; w = struct.unpack_from('<I', buf, off)[0]
        if w >> 26 not in (2, 3):
            continue
        target = 0x80000000 | (w & 0x3FFFFFF) << 2
        if base <= target < base+len(buf):
            new = local(target)
        else:
            new = extra.get(target, CALLS.get(target))
            assert new is not None, (hex(pc), hex(target))
            used[f'{target:08X}'] = f'{new:08X}'
        struct.pack_into('<I', buf, off, (w & 0xFC000000) | (new >> 2) & 0x3FFFFFF)
    return used


def emblems():
    """The 256-entry BAG2-id emblem table (EMBLEM_OF, else his own emblem)."""
    table = bytes(EMBLEM_OF.get(i, OWN_EMBLEM) for i in range(256))
    assert all(v < 12 for v in table)                # 801E2E40: values + 3 must stay below 0xF to draw
    return table


def camera_c(base, camera_base, creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c) compiled at `base`."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base, camera_base, creport, OUT/'camera')


def sound_bank(fk, heat_sedt):
    """The shared policy: his stage bank has no 0x50xx id and nothing in BAG2 plays it, so stage_sound_bank supplies
    BAG2 Heat's effects bank 0 and BAG2's complete announcers (Kelly's case)."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(fk[1], heat_sedt)


def stage_model(fk):
    """His model (child 7), type-2 nodes expanded (BAG2's stage draw skips them)."""
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[7]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    return model


def build():
    report = {}
    fk = source()
    assert len(fk) == 9 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:7]] == [b'\x10\0\0\0']*TEX_COUNT
    jk = jp_source()
    assert len(jk) == 9 and [i for i in range(9) if jk[i] != fk[i]] == [0, 4], 'JP and USA differ in the DBI_ and logo'
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from('<I', body, 0)[0] == 0x0000002E                         # padding word
    assert struct.unpack_from('<5I', body, DATA_HEAD[0]-OLD) == (0, 0x1000, 0, 0, 0xC0C0)
    assert indirect_jumps(body) == [], 'indirect jumps: list their targets as entries (Hamm hype 2)'
    assert struct.unpack_from('<I', body, END_CODE-8-OLD)[0] == 0x03E00008             # his last jr ra
    pointers, reached0 = code_pointers(body)
    assert pointers == (), [hex(a) for a in pointers]
    assert len(reached0) == (END_CODE-CODE)//4, (len(reached0), (END_CODE-CODE)//4)
    assert flag_tests(body) == [], 'his stage reads BAG1 game-flow flags: emulate them as heat1_stage'
    assert struct.unpack_from('<I', body, 0x801E1CA0-OLD)[0] == 0x24A20000 | HEAP_USE  # INIT helper's heap use
    assert struct.unpack_from('<I', body, 0x801E1C74-OLD)[0] == 0x8FA50038               # a1 = the saved a0
    assert tuple(body[BAG1_EMBLEM_TABLE-OLD:BAG1_EMBLEM_TABLE-OLD+14]) == BAG1_EMBLEMS
    # Private copy, then the emblem table, before his body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    emblem_table = at = (at+3) & ~3
    at += 256
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, FRAME_COUNTER[0]: FRAME_COUNTER[1],
                 FRAME_PARITY[0]: FRAME_PARITY[1], **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in his stage body'
    a = ExtAssembler(BASE+0x100)
    a.add(f'''stub:
 jr ra
 nop
init:
 la t0, {HYPE}
 sb zero, 0(t0)
 j {INIT}
 sb zero, 1(t0)
''')
    stub = a.finish()
    assert BASE+0x100+len(stub) <= BASE+0x500
    report['stage_call_map'] = retarget(body, OLD, CODE, END_CODE, lambda t: t, copies)
    e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    blobs = []
    for old, n in COPIES:
        buf = bytearray(e[old-0x80010000:old-0x80010000+n])
        for pc in range(old, old+n, 4):
            assert struct.unpack_from('<I', buf, pc-old)[0] >> 26 != 2, f'{old:08X}: absolute j at {pc:08X}'
        assert indirect_jumps(buf, old, old+n, old) == [], f'{old:08X}: indirect jump'
        name = f'copy_{old:08X}'
        r = adjust(buf, old, old, old+n, [old], {}, report, name)
        assert len(r) == n//4, name
        report[name+'_call_map'] = retarget(buf, old, old, old+n, lambda t, o=old: copies[o]+t-o)
        blobs.append(bytes(buf))
    for pc, old, new, why in FIELDS:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w & 0xFFFF == old, (hex(pc), hex(w), why)
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | new)
    report['fields'] = len(FIELDS)
    new = ov.remap(SPILLED_ADDRESS)
    assert struct.unpack_from('<I', body, SPILLED_HI[0]-OLD)[0] == SPILLED_HI[1]
    assert (new+0x8000) >> 16 == SPILLED_HI[1] & 0xFFFF and SPILLED_ADDRESS >> 16 == SPILLED_HI[1] & 0xFFFF
    for pc in SPILLED_LO:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w >> 26 in (35, 43) and (w >> 21) & 31 == 24 and w & 0xFFFF == SPILLED_ADDRESS & 0xFFFF, (hex(pc), hex(w))
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | new & 0xFFFF)
    report['spilled_lo'] = {f'{pc:08X}': f'{SPILLED_ADDRESS:08X} -> {new:08X}' for pc in SPILLED_LO}
    report['tv_rect'] = preset_tv_rect(body, size, bss)
    # The emblem lookup reads the BAG2-id table (lui v0, hi / addiu v0, v0, lo; both words asserted).
    lui, addiu = (struct.unpack_from('<I', body, pc-OLD)[0] for pc in EMBLEM_SITE)
    assert (lui, addiu) == (0x3C02801E, 0x2442461C), (hex(lui), hex(addiu))
    hi, lo = (emblem_table+0x8000) >> 16, emblem_table & 0xFFFF
    struct.pack_into('<I', body, EMBLEM_SITE[0]-OLD, 0x3C020000 | hi)
    struct.pack_into('<I', body, EMBLEM_SITE[1]-OLD, 0x24420000 | lo)
    report['emblems'] = {'table': hex(emblem_table), 'of': {str(k): v for k, v in EMBLEM_OF.items()}}
    import frida_camera
    camera_base = (at+15) & ~15
    cb, timing = chart(); camera, frame, creport = frida_camera.build(camera_base, timing)
    # Shared camera policy (Frida/Hamm/Pinky/Gas-O/Heat (BAG1)/Kelly (BAG1)/Shorty (BAG1)): score-lead cap in the
    # director, the C wrapper (framing, Ready/Go, BAG1 intro, attack camera, BAG1 Fever/win/lose shots through the
    # director's kept event handlers) after the block, and the director's pose helper ('angle') jumping to the C one.
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Hiro (BAG1) - Stage', camera_base):
        assert camera[at_-camera_base:at_-camera_base+4] == old, hex(at_)
        camera[at_-camera_base:at_-camera_base+4] = new
    c_base = (camera_base+len(camera)+15) & ~15
    ccode, csym = camera_c(c_base, camera_base, creport)
    angle = int(creport['angle'], 16)
    struct.pack_into('<II', camera, angle-camera_base, 0x08000000 | (csym['FridaCamera_Angle'] >> 2) & 0x3FFFFFF, 0)
    frame = csym['FridaCamera_Update']
    camera = bytes(camera)+bytes(c_base-camera_base-len(camera))+ccode
    report['camera_c'] = {'base': hex(c_base), 'bytes': len(ccode),
                          **{k: hex(v) for k, v in csym.items() if k.startswith(('FridaCamera', 'Bag1Stage'))}}
    prefix = bytearray(OLD-BASE)
    update = stage_bonus_bridge.install(prefix, BASE)   # the lamp/lottery bonus callback
    _, tl = ov.heat_chart_timeline(); prefix[:28] = tl; prefix[0x40:0x80] = cb
    prefix[0x100:0x100+len(stub)] = stub
    d = ExtAssembler(BASE+0x500)
    d.add(f'''draw:
 addiu sp, sp, -24
 sw ra, 16(sp)
 la t0, 0x8005fbe8
 lw t1, 0(t0)
 lw t2, 4(t0)
 nop
 slt t3, t1, t2
 beq t3, zero, maximum
 nop
 move t1, t2
maximum:
 la t0, {HYPE}
 lbu t4, 0(t0)
 bne t1, zero, rise
 nop
 move t4, zero
rise:
 slti t3, t1, {HYPE1}
 bne t3, zero, second
 nop
 bne t4, zero, second
 nop
 li t4, 1
second:
 li t3, {HYPE2}
 slt t3, t3, t1
 beq t3, zero, store
 nop
 li t4, 2
store:
 jal {DRAW}
 sb t4, 0(t0)
 la t0, {HYPE}
 lbu t1, 0(t0)
 lw ra, 16(sp)
 sb t1, 1(t0)
 jr ra
 addiu sp, sp, 24
''')
    draw = d.finish()
    prefix[0x500:0x500+len(draw)] = draw
    assert BASE+0x500+len(draw) <= HYPE
    # Five TIM records (his ST_HIRO children 2..6; child 5 is a CLUT-only TIM) and BAG2's terminator.
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+(TEX_COUNT+1)*48] = record*TEX_COUNT+struct.pack('<I', 0x80010D50)+bytes(44)
    assert TEX+(TEX_COUNT+1)*48 <= PRIVATE
    private = b''.join(blobs)
    private += bytes(emblem_table-PRIVATE-len(private))+emblems()
    private += bytes(camera_base-PRIVATE-len(private))+camera
    assert PRIVATE+len(private) <= OLD, hex(PRIVATE+len(private))
    assert int(report['camera_c']['base'], 16)+len(ccode) <= OLD
    prefix[PRIVATE-BASE:PRIVATE-BASE+len(private)] = private
    full = prefix+body
    assert BASE+len(full) <= PACKAGE_LIMIT, hex(BASE+len(full))
    slots = {0x80052F10: update, 0x80052F44: d.labels['draw'], 0x80052F78: a.labels['stub'],
             0x80055F98: a.labels['init'], 0x8004F280: BASE+0x40,
             0x80052E50: BASE, 0x80052E80: BASE+4, 0x80052EB0: BASE+0xC, 0x80052EE0: BASE+0x14,
             0x8005674C: SCALE, 0x80056750: SCALE, 0x80056754: SCALE,
             0x80013E18: 0x0C000000 | (frame >> 2) & 0x3FFFFFF, 0x80055F64: TEX}
    model = stage_model(fk)
    nodes, _, _ = f.conv.M.parse_model(model)
    assert nodes[1].get('type') == 3, 'node 1 is the point list his spotlights and floor read'
    assert struct.unpack_from('<i', model, nodes[1]['mesh']['off']+8)[0] >= 20, 'node 1 holds at least 20 points'
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[8])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:7], model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  camera_base=hex(camera_base), chart=timing, solo_ticks=creport['solo_ticks'],
                  intro_frames=struct.unpack_from('<H', paths[0])[0], stage_paths=len(paths),
                  package_bytes=len(package), sound_bytes=len(sounds), model_bytes=len(model),
                  model_nodes=len(nodes), private_end=hex(PRIVATE+len(private)))
    return package, slots, report


def gaso_comparison():
    """Indices of host slots whose value differs from Gas-O's (only slot 12, Main 80013E18, may differ)."""
    import gaso_stage
    mine, gaso = list(build()[1].values()), list(gaso_stage.build()[1].values())
    return [i for i in range(len(mine)) if mine[i] != gaso[i]]


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    package, slots, report = build()
    (OUT/'stage.dfs').write_bytes(package)
    (OUT/'stage_report.json').write_text(json.dumps(report, indent=1)+'\n')
    print(json.dumps({k: v for k, v in report.items()
                      if k not in ('camera',) and not k.endswith('_mapped')}, indent=1))
