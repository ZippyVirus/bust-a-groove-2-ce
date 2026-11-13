"""Relocate BAG1 Kitty-N's stage (ST_KITY.DFS, BAG1 stage/song id 7, the rooftop) to the BAG2 stage-overlay ABI.

NEW CE port tool (2026-11-13) for Kitty-N (1G) (roster id 36, roster stage 23, archive stage row 615). Recipe of
hiro1_stage.py / shorty1_stage.py (same API: build() -> (package, slots, report), same slot order), with Shorty
(BAG1)'s / Heat (BAG1)'s game-flow flag emulation and Heat (BAG1)'s private copies of BAG1 80035A30 / 80036AE8 plus
Kelly's / Hiro's copy of 80035F10, and Kelly's / Gas-O's common-sprite record map. Her BAG1 body keeps its BAG1 load
address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000); exe data references and calls move to BAG2; the
stage-object fields that differ between the engines are rewritten, each old value asserted. Evidence:
notes/kittyn1_port/STAGE.md; research with tools/bag1_stage_research.py (inventory / coverage / fieldflow / calls /
args KITY) and notes/kittyn1_port/stage/ (lst.py -> usa_kity_stage.lst, the listing at 801E17B0).

Region: USA (notes/kittyn1_port/PLAN.md). ST_KITY differs between JP and USA only in child 0 (the DBI_, a different
compile against each region's executable); the SEDT, the nine TIMs, the model and the intro path are byte-identical.
TWO charts (new for a port): USA 800513DC[7] = 80051230 (first beat 870, 7397 frames, 272 beats) and JP 8004D980[7] =
8004D7D4 (first beat 1065, 7393 frames, 272 beats), the same ten listed sections. The package carries both: the USA
chart at BASE+0x40 (host slot 8004F280, as every roster stage) and the JP chart at ALT_CHART = BASE+0x80 (the free
0x40 bytes between the USA chart and the stub). Her init entry (host slot 80055F98, NEW CE code at BASE+0x108) stores
ALT_CHART to g_ChartTable[0] 8004F280 when g_AddedStageTrack 80052684 is the JP track 195, else BASE+0x40, before
BAG1's INIT; Chart_Load reads that word later (Match_Prepare step 3; the init runs from the scene loader 80032A9C via
80031DE0 and from Match_ReplayReset 80032220). Camera solo ticks are 435 for both (16*7397/272 = 435.0,
16*7393/272 = 434.9): the camera is built from the USA timing.

Layout (Shorty's; the package lives in her roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 USA chart   BASE+0x080 JP chart (ALT_CHART)
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, +0x701 previous hype (BAG1 80068714 / 800979D0; her DRAW compares them), +0x704 BAG1 game-flow
             flags word (80068704; bits 0x01 / 0x40 kept by the draw wrapper, heat1_stage's), +0x708 the beat index
             the wrapper saw last
  BASE+0x800 texture records: 9 + terminator (BAG1 800588D4 = per-stage table 80058F94[7]), 480 B to BASE+0x9E0
  BASE+0x9E0 private copies of BAG1 80035A30 / 80035F10 / 80036AE8 (no BAG2 twins), then the camera block + the
             shared camera.c, in the gap before her body (the bonus callback stays at 801E1780)
  801E17B0   her body + bss, the end of the package: 801E6BEC (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What her stage needs (each asserted below):
  - no indirect jump, no static or runtime-built call table: DRAW, INIT and the jal targets reach every code word
    (801E17B4..801E4858; 801E17B0 is a padding word 0x2D, light records / UV tables / particle tables follow);
  - stage object (only through the one 800979D4 load in DRAW; DRAW's a0 is never read, and no routine takes the
    object as an argument: bag1_stage_research.py args KITY lists every a0..a3 access, all on her bss particle
    pools, her records, the OT or primitives): nodes +0x0C -> +0x20; node 0's mesh pointer (BAG1 +0xDC -> BAG2 +0x8C;
    a type-3 list of 48 points her DRAW puts two flashing billboards on, 801E30BC..801E321C);
  - no character access (no 80069390), no actor field;
  - BAG1 game-flow flags 80068704: one load (801E3078), bit 0x01 only (a beat passed this frame: the billboards'
    CLUT row 9 -> 1 for that frame, table 801E4B58): emulated as heat1_stage / shorty1_stage do;
  - hype 80068714 / 800979D0 as every BAG1 stage: hype > 0 starts the rising-sparkle sequence (801E1D4C, state
    801E6BCC), hype >= 2 spawns the projected particles (801E2800 / 801E28F8), and a hype change loads one of two
    light presets into BAG1's light-fade block (hype 1: 801E4918 / 801E4978; 0 and 2: 801E49CC / 801E4A2C) and runs
    the fade (8002A2B8 -> 80022D48, Frida's map);
  - the BAG1 common sprite records 80058FF4 (kyotu00: record 0's CLUT row = particle frame, its tpage) -> BAG2
    g_HudSprites 80055FCC (Kelly's / Gas-O's map; the same TIM at the same VRAM place, CLUT rows 0..15 identical,
    the 16 frames her UV table 801E4A88 names differ by 0..85 retouched texels);
  - INIT takes the stage heap in a0 and returns a0 + 0x5A00 (two 16 x 18 grids of 0x28-byte floor primitives;
    801E2E60 addiu v0, t4, 0x5A00 with t4 = the saved a0);
  - no sound calls (her stage SEDT is replaced by the shared stage_sound_bank policy);
  - BAG1 exe calls: the shared table plus Kelly's/Gas-O's 8004D044 (MoveImage, her CLUT animation), Hiro's
    8004F96C, Pinky's 8004FAAC / 8004FBAC (all exact twins); 80035A30, 80035F10, 80036AE8 are private copies.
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
OUT = ROOT/'BAG2_build/generated/kittyn1/stage'
SOURCE = 'STAGEE/ST_KITY.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_KITY.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 7
STAGE_ID, ROSTER_ID, ROW = 23, 36, 615  # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E2FC4, 0x801E47FC     # BAG1 USA tables 80056D7C[7] / 80058FC4[7]
CODE = 0x801E17B4                       # 801E17B0 is a padding word (0x2D); first function 801E17B4 (CLUT anim)
END_CODE = 0x801E4858                   # her last `jr ra` is 801E4850; INIT's light records follow
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x800588D4, 9  # BAG1 per-stage records 80058F94[7]: 9 TIMs (children 2..10) + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copies + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
FLAGS, LAST_BEAT = BASE+0x704, BASE+0x708
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as every ported stage
CHART_TABLE, CHART = 0x800513DC, 0x80051230   # USA table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D7D4   # JP SLPS_012.32 table [BAG1_ID]: a different chart
CHART_TIMING = (870, 7397, 272)
JP_CHART_TIMING = (1065, 7393, 272)
CHART_AT, ALT_CHART = BASE+0x40, BASE+0x80      # USA (host slot 8004F280) / JP chart, 0x40 bytes each
TRACK, ALT_TRACK = 193, 195             # USA (default) / JP XA tracks (tools/build_kittyn1.py, asserted by the test)
ADDED_STAGE_TRACK = 0x80052684          # g_AddedStageTrack (byte, absolute; tools/added_stages.py TRACK)
TRACK_READ = 0x801DB2D8                 # init's lbu of g_AddedStageTrack: native_tables.EXCLUDE keeps it out of the
                                        # BaseCharacter relink (80052684 is that table's vacated slot; runtime 2026-11-13)
CHART_SLOT = 0x8004F280                 # g_ChartTable[0] (HammSlots; host slot 8004F280, absolute)
SOLO_TICKS = 435                        # 16*7397/272 = 435.0 (USA), 16*7393/272 = 434.9 (JP)
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
COMMON_SPRITES = 0x80058FF4             # BAG1 kyotu00..view1 records (7 x 48)
BAG2_HUD_SPRITES = 0x80055FCC           # BAG2 g_HudSprites (Gas-O: same +0x14 / +0x16 fields, the same TIM)
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags (writers 800219CC..80021C60)
BAG2_BEAT_INDEX = 0x8005F7C0            # g_BeatIndex (BAG1 80068440), heat1_stage
FLAG_BITS = (0x01,)                     # the only bit her stage tests (asserted)
HEAP_USE = 0x5A00                       # INIT returns a0 + 0x5A00 (asserted at 801E2E60)
HEAP_SITES = ((0x801E2C90, 0xAFA40048), (0x801E2E34, 0x8FAC0048), (0x801E2E60, 0x25825A00),
              (0x801E4804, 0x00808021), (0x801E482C, 0x02002021), (0x801E4844, 0x02001021))
# sw a0, 0x48(sp) / lw t4, 0x48(sp) / addiu v0, t4, 0x5a00; INIT: move s0, a0 / jal 801E2C48 with a0 = s0 /
# return v0 = s0 (the helper's result)

# BAG1 exe routines with no BAG2 twin, copied before her body (address, bytes). Their data references and calls are
# all in the shared REMAP / CALLS (asserted). Heat (BAG1)'s copies of 80035A30 / 80036AE8, Kelly's / Hiro's of
# 80035F10.
SPRITE_WORLD = 0x80035A30, 628          # billboard + world matrix: her hype-1 sparkles (801E27E8)
SPRITE1 = 0x80035F10, 600               # billboard: two per node-0 point (801E31B8, 801E3208)
SPRITE_PROJ = 0x80036AE8, 932           # projected sprite: her hype-2 particles (801E2BA0)
COPIES = (SPRITE_WORLD, SPRITE1, SPRITE_PROJ)

CALLS = {**ov.CALLS,
         0x8004D044: 0x800482F4,   # MoveImage (Gas-O's / Hamm's / Kelly's / Hiro's map)
         0x8004F96C: 0x8004ACFC,   # 60 B identical (Hiro's map)
         0x8004FAAC: 0x8004AE0C,   # 20 B identical (Pinky's stage map)
         0x8004FBAC: 0x8004AF0C}   # 20 B identical (Pinky's stage map)
EXTRA_CALLS = (0x8004D044, 0x8004F96C, 0x8004FAAC, 0x8004FBAC)   # beyond frida_stage_ovl.CALLS (all used)

# (pc, old immediate, new immediate, why). Found by tools/bag1_stage_research.py fieldflow KITY (CFG tag flow from
# every 800979D4 load, DRAW's a0 seeded as the object too); test_kittyn1_stage requires this set to equal what the
# scan finds, apart from the kept point-list accesses (mesh +4 / +8 and the points' x/y/z).
OBJ_NODES = (0x801E307C,)
NODE0_MESH = (0x801E3084,)
FIELDS = [
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, 0xDC, 0x8C, 'node 0 mesh pointer (BAG1 +0xDC, BAG2 +0x8C): 48-point type-3 list') for pc in NODE0_MESH],
]
NOT_ADDRESSES = set()                   # no lui/lo constant pairs inside 80010000..80100000 that are not addresses


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def jp_source():
    return f.kids(JP_SOURCE.read_bytes())


def dbi_body():
    """(body+bss bytes, code/data size, bss size) of her USA DBI_ child."""
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)           # size 0x340C + bss 0x2030: ends at 801E6BEC
    return body, size, bss


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in her code other than `jr ra` (none)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def code_pointers(body):
    """In-code addresses her body forms with lui/addiu, iterated from DRAW/INIT to a fixed point (a runtime-built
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
    """(pc of each 80068704 load, mask) for every `andi x, rt, mask` on the loaded register in the next ten words
    (shorty1_stage's scan). Every load must have at least one test."""
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 35 and w & 0xFFFF == BAG1_FLAGS & 0xFFFF:
            rt = (w >> 16) & 31
            found = []
            for k, n in enumerate(struct.unpack_from('<10I', body, pc-OLD+4)):
                if n >> 26 == 12 and (n >> 21) & 31 == rt:
                    found.append(n & 0xFFFF)
                if reloc.writes(n) == rt:
                    break                         # register overwritten
            assert found, f'{pc:08X}: flags load without a mask test'
            out += [(pc, m) for m in found]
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


def pack_chart(raw):
    """A BAG1 chart as BAG2 reads it (hiro1_stage.chart): BAG1 type 0 -> BAG2 type 3, the implicit tail section,
    intro_beats = 0; 0x40 bytes."""
    start, frames, beats, sections = raw
    sections = list(sections)
    tail = beats-sum(n for n, t in sections)
    if tail:
        sections.append((tail, 0))
    from build_frida_song import _pack
    data = _pack(start, frames, beats, [(n, 3 if t == 0 else t) for n, t in sections], intro_beats=0)
    assert len(data) <= 0x40
    return data+bytes(0x40-len(data)), (start, frames, beats, sections)


def chart():
    """Her USA chart (the default track's), packed: (0x40 bytes, timing)."""
    raw = raw_chart(f.BAG1/'SCUS_942.63', CHART_TABLE, CHART)
    assert raw[:3] == CHART_TIMING, raw[:3]
    return pack_chart(raw)


def jp_chart():
    """Her JP chart (the JP track's "Aozora no Knife"): same sections, first beat 1065, 7393 frames."""
    raw = raw_chart(JP_EXE, JP_CHART_TABLE, JP_CHART)
    assert raw[:3] == JP_CHART_TIMING, raw[:3]
    return pack_chart(raw)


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


def unrelocated_lo_halves(new, old, mapped, lo=CODE, hi=END_CODE):
    """pcs whose load/store/addiu is unchanged and still carries the lo half of a BAG1 address the relocation mapped
    (Hiro (1G)'s stage-22 freeze: a lui base spilled to the stack). Stack accesses (sp) are skipped."""
    los = {a & 0xFFFF for a in mapped}
    out = []
    for pc in range(lo, hi, 4):
        w, o = (struct.unpack_from('<I', b, pc-OLD)[0] for b in (new, old))
        if w >> 26 in (9, 32, 33, 35, 36, 37, 40, 41, 43) and w == o and w & 0xFFFF in los and (w >> 21) & 31 != 29:
            out.append(pc)
    return out


def camera_c(base, camera_base, creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c) compiled at `base`."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base, camera_base, creport, OUT/'camera')


def sound_bank(fk, heat_sedt):
    """The shared policy: her stage code plays no sound, so stage_sound_bank supplies BAG2 Heat's effects bank 0 and
    BAG2's complete announcers when her SEDT has no 0x50xx effects (Kelly's / Shorty's / Hiro's case)."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(fk[1], heat_sedt)


def stage_model(fk):
    """Her model (child 11), type-2 nodes expanded (BAG2's stage draw skips them; she has none)."""
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[11]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    return model


def build():
    report = {}
    fk = source()
    assert len(fk) == 13 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:11]] == [b'\x10\0\0\0']*TEX_COUNT
    jk = jp_source()
    assert len(jk) == 13 and [i for i in range(13) if jk[i] != fk[i]] == [0], 'JP and USA differ in the DBI_ only'
    body, size, bss = dbi_body()
    orig = bytes(body)
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from('<I', body, 0)[0] == 0x0000002D                         # padding word
    assert indirect_jumps(body) == [], 'indirect jumps: list their targets as entries (Hamm hype 2)'
    assert struct.unpack_from('<I', body, END_CODE-8-OLD)[0] == 0x03E00008             # her last jr ra
    pointers, reached0 = code_pointers(body)
    assert pointers == (), [hex(a) for a in pointers]
    assert len(reached0) == (END_CODE-CODE)//4, (len(reached0), (END_CODE-CODE)//4)
    tests = flag_tests(body)
    assert {m for _, m in tests} == set(FLAG_BITS), tests
    report['flag_tests'] = [(f'{pc:08X}', hex(m)) for pc, m in tests]
    for pc, word in HEAP_SITES:
        assert struct.unpack_from('<I', body, pc-OLD)[0] == word, hex(pc)
    # Private copies before her body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, BAG1_FLAGS: FLAGS,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)},
                 **{COMMON_SPRITES+i: BAG2_HUD_SPRITES+i for i in range(7*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in her stage body'
    a = ExtAssembler(BASE+0x100)
    # NEW CE logic (2026-11-13): the init entry picks the chart by the track Roster_StageLoad chose (g_AddedStageTrack,
    # set before the stage loads); Chart_Load reads 8004F280 later (Match_Prepare step 3), so the JP song gets the JP
    # chart. Then BAG1's INIT with the heap in a0, untouched.
    a.add(f'''stub:
 jr ra
 nop
init:
 la t0, {HYPE}
 sw zero, 0(t0)
 sw zero, 4(t0)
 sw zero, 8(t0)
 lui t1, {ADDED_STAGE_TRACK + 0x8000 >> 16}
 lbu t2, {ADDED_STAGE_TRACK & 0xFFFF}(t1)
 li t3, {ALT_TRACK}
 la t4, {CHART_AT}
 bne t2, t3, chosen
 nop
 la t4, {ALT_CHART}
chosen:
 la t1, {CHART_SLOT}
 j {INIT}
 sw t4, 0(t1)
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
    # Hiro (1G)'s pitfall: a lui base kept on the stack hides lo halves from reloc.analyse. None here (asserted).
    left = unrelocated_lo_halves(body, orig, [int(k, 16) for k in report['stage_mapped']])
    assert left == [], [hex(pc) for pc in left]
    import frida_camera
    camera_base = (at+15) & ~15
    cb, timing = chart(); jcb, jtiming = jp_chart()
    assert [n for n, _ in timing[3]] == [n for n, _ in jtiming[3]] and timing[2] == jtiming[2], 'sections differ'
    camera, frame, creport = frida_camera.build(camera_base, timing)
    assert creport['solo_ticks'] == SOLO_TICKS, creport['solo_ticks']
    # Shared camera policy (Frida/Hamm/Pinky/Gas-O/Heat (BAG1)/Kelly/Shorty/Hiro (BAG1)): score-lead cap in the
    # director, the C wrapper (framing, Ready/Go, BAG1 intro, attack camera, BAG1 Fever/win/lose shots through the
    # director's kept event handlers) after the block, and the director's pose helper ('angle') jumping to the C one.
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Kitty-N (BAG1) - Stage', camera_base):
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
    update = stage_bonus_bridge.install(prefix, BASE)   # the lamp/lottery bonus callback (801E1780)
    _, tl = ov.heat_chart_timeline(); prefix[:28] = tl
    assert not any(prefix[0x40:0x100])
    prefix[CHART_AT-BASE:CHART_AT-BASE+0x40] = cb
    prefix[ALT_CHART-BASE:ALT_CHART-BASE+0x40] = jcb
    assert ALT_CHART+0x40 <= BASE+0x100
    prefix[0x100:0x100+len(stub)] = stub
    beats = timing[2]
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
 beq t3, zero, flags
 nop
 li t4, 2
flags:
 la t5, {BAG2_BEAT_INDEX}
 lh t6, 0(t5)
 lh t7, 8(t0)
 move t8, zero
 slt t9, t7, t6
 beq t9, zero, ended
 nop
 ori t8, t8, 1
ended:
 slti t9, t6, {beats}
 bne t9, zero, store
 nop
 ori t8, t8, 64
store:
 sh t6, 8(t0)
 sw t8, 4(t0)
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
    assert (FLAGS-HYPE, LAST_BEAT-HYPE) == (4, 8) and LAST_BEAT+2 <= TEX
    # Nine TIM records (her ST_KITY children 2..10; child 10 is a 256-byte TIM) and BAG2's terminator.
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+(TEX_COUNT+1)*48] = record*TEX_COUNT+struct.pack('<I', 0x80010D50)+bytes(44)
    assert TEX+(TEX_COUNT+1)*48 <= PRIVATE
    private = b''.join(blobs)+bytes(camera_base-at)+camera
    assert PRIVATE+len(private) <= stage_bonus_bridge.ADDRESS, hex(PRIVATE+len(private))
    prefix[PRIVATE-BASE:PRIVATE-BASE+len(private)] = private
    full = prefix+body
    assert BASE+len(full) <= PACKAGE_LIMIT, hex(BASE+len(full))
    slots = {0x80052F10: update, 0x80052F44: d.labels['draw'], 0x80052F78: a.labels['stub'],
             0x80055F98: a.labels['init'], CHART_SLOT: CHART_AT,
             0x80052E50: BASE, 0x80052E80: BASE+4, 0x80052EB0: BASE+0xC, 0x80052EE0: BASE+0x14,
             0x8005674C: SCALE, 0x80056750: SCALE, 0x80056754: SCALE,
             0x80013E18: 0x0C000000 | (frame >> 2) & 0x3FFFFFF, 0x80055F64: TEX}
    model = stage_model(fk)
    nodes, _, _ = f.conv.M.parse_model(model)
    assert nodes[0].get('type') == 3, 'node 0 is the point list her billboards read'
    assert struct.unpack_from('<i', model, nodes[0]['mesh']['off']+8)[0] == 48, 'node 0 holds 48 points'
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[12])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:11], model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  camera_base=hex(camera_base), chart=timing, chart_at=hex(CHART_AT),
                  alt_chart=hex(ALT_CHART), alt_chart_timing=jtiming, solo_ticks=creport['solo_ticks'],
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
