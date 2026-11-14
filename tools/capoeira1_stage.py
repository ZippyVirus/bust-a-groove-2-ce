"""Relocate BAG1 Capoeira's stage (ST_KAPO.DFS, BAG1 stage/song id 10, the round UFO interior) to the BAG2 stage ABI.

NEW CE port tool (2026-11-13) for Capoeira (1G) (roster id 37, roster stage 24, archive stage row 623). Recipe of
kittyn1_stage.py / shorty1_stage.py (same API: build() -> (package, slots, report), same slot order), with Shorty's node
rotation map (RotMatrix 8001DED8 / RotMatrixX 8004BF7C on +0x28 of indexed nodes), Heat (BAG1)'s stage-effect sound
renumbering (BAG1 stage bank ids -> BAG2's 0x50xx stage-effects ids) and one new BAG1 global: the BAG1 camera
director's phase word 800613B0, read from the shared camera block's shadow state. Her BAG1 body keeps its load address
801E17B0 inside BAG2's stage window (801DB1B8..801F0000); exe data references and calls move to BAG2; the stage-object
fields that differ between the engines are rewritten, each old value asserted. Evidence: notes/capoeira1_port/STAGE.md;
research with tools/bag1_stage_research.py (inventory / coverage / fieldflow / calls / args KAPO) and
notes/capoeira1_port/stage/ (lst.py -> usa_kapo_stage.lst, the listing at 801E17B0).

Region: USA (notes/capoeira1_port/PLAN.md). ST_KAPO differs between JP and USA in child 0 (the DBI_, a different
compile) and child 2 (a 4-bit 256x256 TIM at VRAM (512,0): JP redrew the lower-right 128x128 hexagon floor tile and its
CLUT rows, no lettering; notes/capoeira1_port/stage/child2_usa.png / child2_jp.png). The SEDT, the other five TIMs,
the model and the intro path are byte-identical. ONE chart: USA 800513DC[10] = 80051274 and JP 8004D980[10] = 8004D818
are equal (first beat 650, 8355 frames, 256 beats), so both songs (USA track 179, JP track 182) play the same chart and
the init needs no track test (unlike Kitty-N (1G)'s).

Layout (Shorty's; the package lives in her roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, +0x701 previous hype (BAG1 80068714 / 800979D0; her DRAW compares them), +0x704 flags word and
             +0x708 last beat (the shared draw wrapper's; her body reads neither)
  BASE+0x800 texture records: 6 + terminator (BAG1 80058C94 = per-stage table 80058F94[10]), 336 B to BASE+0x950
  BASE+0x950 private copy of BAG1 8004B5EC (176 B, a GTE perspective-transform helper with no BAG2 twin), then the
             camera block + the shared camera.c, in the gap before her body (the bonus callback stays at 801E1780)
  801E17B0   her body + bss, the end of the package: 801E4CC4 (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What her stage needs (each asserted below):
  - no indirect jump, no static or runtime-built call table: DRAW, INIT and the jal targets reach every code word
    (801E17B4..801E43EC; 801E17B0 is a padding word 0x30; INIT's light records follow);
  - stage object (only through the two 800979D4 loads; no routine takes the object as an argument: args KAPO lists
    every a0..a3 access, all on her bss, her point copies, primitives or the OT): nodes +0x0C -> +0x20; node 0's mesh
    pointer (BAG1 +0xDC -> BAG2 +0x8C; a type-3 list of 18 points her init copies, 801E17B4); the spin loop 801E2DA8
    walks nodes 35, 32, .., 2 by an index register: BAG1 0x2300 step -0x300 -> BAG2 35*0xB0 = 0x1810 step -0x210, and
    passes each node and its +0x28 matrix pointer to RotMatrix 8001DED8 / RotMatrixX 8004BF7C (Shorty's pattern;
    BAG2 keeps the matrix pointer at +0x28);
  - no character access (no 80069390), no actor field, no BAG1 game-flow flags (80068704);
  - hype 80068714 / 800979D0 as every BAG1 stage: a hype change to 2 (801E2EF4) sets 801E46D2 = (beat index < 161)
    from BAG1's beat index 80068440 -> BAG2 g_BeatIndex 8005F7C0 (Gas-O's map), starts the spin (801E2CF0(8): spin
    speed, the stage sound) and loads one of two light presets into BAG1's light-fade block; hype > 0 starts the
    801E191C effect (801E46D5);
  - one stage sound: 801E2CF0 plays bank-0 id 0x4A00 (spin start; 0x4A01 for a negative speed, never requested) through
    BAG1 800350E4 -> BAG2 8002D230 (shared map); ids -> 0x5000 / 0x5001 in the code and in her SEDT before the shared
    stage_sound_bank (Heat (BAG1)'s recipe: host stage 0 opens bank 0 as stage effects);
  - background clear: DRAW's tail writes BAG1 80061570 (-> BAG2 8005E6B4, the DRAWENV isbg/rgb word BAG2's frame
    update copies into both draw environments, 8001EABC / 8001EE64): 0 while BAG1's director phase 800613B0 < 2
    (intro), 0xC0C0C001 (clear to light grey) at hype 2 with 801E46D2 clear, else 1 (clear to black). The phase word
    is the frida_camera block's shadow of 800613B0 (DIRECTOR 8001859C sets 1 then 2; the intro start 8001988C clears
    it), so the ported director drives it as BAG1's does;
  - INIT takes the stage heap in a0 and returns a0 + 0x7D00 (two 20 x 20 grids of 0x28-byte primitives, as Shorty's /
    Heat (BAG1)'s; 801E2C40 addiu v0, a3, 0x7D00 with a3 = the saved a0);
  - BAG1 exe calls: the shared table plus Shorty's 8004BF7C -> 80046AEC (RotMatrixX), Gas-O's 8004B50C -> 8004613C,
    Kelly's 8004D044 -> 800482F4 (MoveImage, her CLUT animation), Hiro's 8004FA6C -> 8004ADCC and Shorty's
    8004FB2C -> 8004AE8C (exact twins); 8004B5EC is a private copy.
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
OUT = ROOT/'BAG2_build/generated/capoeira1/stage'
SOURCE = 'STAGEE/ST_KAPO.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_KAPO.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 10
STAGE_ID, ROSTER_ID, ROW = 24, 37, 623  # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E2EBC, 0x801E438C     # BAG1 USA tables 80056D7C[10] / 80058FC4[10]
CODE = 0x801E17B4                       # 801E17B0 is a padding word (0x30); first function 801E17B4 (point copy)
END_CODE = 0x801E43EC                   # her last `jr ra` is 801E43E4 (INIT); INIT's light records follow
CHILDREN = 10                           # DBI_, SEDT, 6 TIMs, model, camera paths
TIM_CHILDREN = range(2, 8)
MODEL_CHILD, PATHS_CHILD = 8, 9
REGION_DIFF = [0, 2]                    # children that differ USA vs JP (DBI_ compile; TIM child 2's floor tile)
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x80058C94, 6  # BAG1 per-stage records 80058F94[10]: 6 TIMs (children 2..7) + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copy + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
FLAGS, LAST_BEAT = BASE+0x704, BASE+0x708
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as every ported stage
CHART_TABLE, CHART = 0x800513DC, 0x80051274   # USA table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D818   # JP table [BAG1_ID]: the same chart (asserted)
CHART_TIMING = (650, 8355, 256)
SECTIONS = [(64, 0), (16, 1), (16, 2), (32, 0), (16, 2), (16, 1), (8, 2), (8, 1)]
CHART_AT = BASE+0x40                    # host slot 8004F280
TRACK, ALT_TRACK = 179, 182             # USA (default) / JP XA tracks (BUST2E19 ch 3 / 6): both use this one chart
CHART_SLOT = 0x8004F280                 # g_ChartTable[0]
SOLO_TICKS = 522                        # 16*8355/256 = 522.2
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags: not read by her stage (asserted)
BEAT_INDEX, BAG2_BEAT_INDEX = 0x80068440, 0x8005F7C0   # g_BeatIndex (Gas-O's map; same table[i-1] use)
DIRECTOR_PHASE = 0x800613B0             # BAG1 camera director phase (0 intro, 1 set-up, 2 running): camera shadow
HEAP_USE = 0x7D00                       # INIT returns a0 + 0x7D00 (asserted at 801E2C40)
HEAP_SITES = ((0x801E2B18, 0xAFA40040), (0x801E2C14, 0x8FA70040), (0x801E2C40, 0x24E27D00),
              (0x801E4394, 0x00808021), (0x801E43BC, 0x02002021), (0x801E43C4, 0x00408021),
              (0x801E43D8, 0x02001021))
# sw a0, 0x40(sp) / lw a3, 0x40(sp) / addiu v0, a3, 0x7d00; INIT: move s0, a0 / jal 801E2AD4 with a0 = s0 /
# move s0, v0 / return v0 = s0 (the helper's result)

# Her stage-effects sounds (bank 0 of her SEDT, ids 0x4A00 / 0x4A01) -> BAG2's stage-effects id space.
SFX_IDS = {0x4A00: 0x5000, 0x4A01: 0x5001}
SFX_SITES = ((0x801E2D20, 0x4A00), (0x801E2D24, 0x4A01))   # addiu a0, zero, id before the 800350E4 call
SFX_CALL = (0x801E2D30, 0x800350E4)

# BAG1 exe routine with no BAG2 twin, copied before her body (address, bytes); no data reference, no call.
PERSP3 = 0x8004B5EC, 176                # GTE RTPT + NCLIP helper with depth/flag outputs (801E24BC)
COPIES = (PERSP3,)

CALLS = {**ov.CALLS,
         0x8004B50C: 0x8004613C,   # 40 B identical (Gas-O's / Kelly's / Hiro's map)
         0x8004BF7C: 0x80046AEC,   # RotMatrixX: 99 of 102 words identical (Shorty's map)
         0x8004D044: 0x800482F4,   # MoveImage (Gas-O's / Hamm's / Kelly's / Hiro's map)
         0x8004FA6C: 0x8004ADCC,   # 20 B identical (Hiro's map)
         0x8004FB2C: 0x8004AE8C}   # 20 B identical (Shorty's map)
EXTRA_CALLS = (0x8004B50C, 0x8004BF7C, 0x8004D044, 0x8004FA6C, 0x8004FB2C)   # beyond frida_stage_ovl.CALLS

# (pc, old immediate, new immediate, why). Found by tools/bag1_stage_research.py fieldflow KAPO (CFG tag flow from
# every 800979D4 load); test_capoeira1_stage requires this set to equal what the scan finds, apart from the kept
# point-list accesses (mesh +4 / points x/y/z) and the kept node matrix pointer reads (+0x28).
OBJ_NODES = (0x801E17D8, 0x801E2DBC)
NODE0_MESH = (0x801E17E4,)
SPIN_FIRST, SPIN_STEP = 0x801E2DB0, 0x801E2DE0           # addiu s1, zero, 0x2300 / addiu s1, s1, -0x300
SPIN_NODES = tuple(range(35, 1, -3))                     # 35, 32, .., 2 (12 nodes; the loop counts 12)
NODE_MATRIX_READS = (0x801E2DC8, 0x801E2DD8)             # lw a1, 0x28(node): kept (same offset in BAG2)
FIELDS = [
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, 0xDC, 0x8C, 'node 0 mesh pointer (BAG1 +0xDC, BAG2 +0x8C): 18-point type-3 list') for pc in NODE0_MESH],
    (SPIN_FIRST, 35*0x100, 35*0xB0, 'spin loop: first node 35 (BAG1 stride 0x100 -> BAG2 0xB0)'),
    (SPIN_STEP, -3*0x100 & 0xFFFF, -3*0xB0 & 0xFFFF, 'spin loop: every third node (-3 x stride)'),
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
    body += bytes(bss+(-size-bss) % 4)           # size 0x2F1D + bss 0x5F7: ends at 801E4CC4
    return body, size, bss


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in the code other than `jr ra` (none)."""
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


def flag_loads(body):
    """pcs of every load of the BAG1 game-flow flags 80068704 (none in her stage)."""
    return [pc for pc in range(CODE, END_CODE, 4)
            if (lambda w: w >> 26 in (32, 33, 35, 36, 37) and w & 0xFFFF == BAG1_FLAGS & 0xFFFF)(
                struct.unpack_from('<I', body, pc-OLD)[0])]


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
    """Her chart (both regions' songs), packed: (0x40 bytes, timing). The JP table entry is asserted equal."""
    raw = raw_chart(f.BAG1/'SCUS_942.63', CHART_TABLE, CHART)
    assert raw[:3] == CHART_TIMING and raw[3] == SECTIONS, raw
    assert raw_chart(JP_EXE, JP_CHART_TABLE, JP_CHART) == raw, 'USA and JP charts differ'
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


def camera_state(camera_base):
    """frida_camera.build()'s shadow-state base for a block at camera_base (asserted against its report)."""
    import frida_camera
    return camera_base+frida_camera.END-frida_camera.START


def phase_shadow(camera_base):
    import frida_camera
    return camera_state(camera_base)+DIRECTOR_PHASE-frida_camera.STATE_START


def camera_c(base, camera_base, creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c) compiled at `base`."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base, camera_base, creport, OUT/'camera')


def sound_bank(fk, heat_sedt):
    """Her effects bank (ids 0x4A00 / 0x4A01 -> 0x5000 / 0x5001) + BAG2's complete announcers, by the shared policy
    (Heat (BAG1)'s case: her bank 0 holds the stage effects her code plays)."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(bfs.sedt_renumber(fk[1], SFX_IDS), heat_sedt)


def stage_model(fk):
    """Her model (child 8, 43 nodes), type-2 nodes expanded (BAG2's stage draw skips them; she has none)."""
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[MODEL_CHILD]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    return model


def build():
    report = {}
    fk = source()
    assert len(fk) == CHILDREN and fk[1][:4] == b'SEDT'
    assert [fk[i][:4] for i in TIM_CHILDREN] == [b'\x10\0\0\0']*TEX_COUNT
    jk = jp_source()
    assert len(jk) == CHILDREN and [i for i in range(CHILDREN) if jk[i] != fk[i]] == REGION_DIFF
    body, size, bss = dbi_body()
    orig = bytes(body)
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from('<I', body, 0)[0] == 0x00000030                          # padding word
    assert indirect_jumps(body) == [], 'indirect jumps: list their targets as entries (Hamm hype 2)'
    assert struct.unpack_from('<I', body, END_CODE-8-OLD)[0] == 0x03E00008             # her last jr ra
    pointers, reached0 = code_pointers(body)
    assert pointers == (), [hex(a) for a in pointers]
    assert len(reached0) == (END_CODE-CODE)//4, (len(reached0), (END_CODE-CODE)//4)
    assert flag_loads(body) == [], 'her stage reads the BAG1 game-flow flags: emulate them (heat1_stage)'
    for pc, word in HEAP_SITES:
        assert struct.unpack_from('<I', body, pc-OLD)[0] == word, hex(pc)
    # Private copy + camera before her body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    camera_base = (at+15) & ~15
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, BEAT_INDEX: BAG2_BEAT_INDEX,
                 DIRECTOR_PHASE: phase_shadow(camera_base),
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in her stage body'
    # Stage-effect sounds: the id immediates (the SEDT is renumbered alike in sound_bank()).
    assert struct.unpack_from('<I', body, SFX_CALL[0]-OLD)[0] == 0x0C000000 | (SFX_CALL[1] >> 2) & 0x3FFFFFF
    for pc, old in SFX_SITES:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w == 0x24040000 | old, (hex(pc), hex(w))
        struct.pack_into('<I', body, pc-OLD, 0x24040000 | SFX_IDS[old])
    left = [pc for pc in range(CODE, END_CODE, 4)
            if (lambda w: w >> 26 in (9, 13) and (w & 0xFFFF) in SFX_IDS and (w >> 21) & 31 == 0)(
                struct.unpack_from('<I', body, pc-OLD)[0])]
    assert left == [], 'an SFX id left unrenumbered'
    a = ExtAssembler(BASE+0x100)
    # The init entry clears the wrapper's state (Shorty's) and enters BAG1's INIT with the heap in a0, untouched.
    a.add(f'''stub:
 jr ra
 nop
init:
 la t0, {HYPE}
 sw zero, 0(t0)
 sw zero, 4(t0)
 j {INIT}
 sw zero, 8(t0)
''')
    stub = a.finish()
    assert BASE+0x100+len(stub) <= BASE+0x500
    report['stage_call_map'] = retarget(body, OLD, CODE, END_CODE, lambda t: t, copies)
    e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    blobs = []
    for old, n in COPIES:
        buf = bytearray(e[old-0x80010000:old-0x80010000+n])
        for pc in range(old, old+n, 4):
            assert struct.unpack_from('<I', buf, pc-old)[0] >> 26 not in (2, 3), f'{old:08X}: absolute j/jal at {pc:08X}'
        assert indirect_jumps(buf, old, old+n, old) == [], f'{old:08X}: indirect jump'
        assert struct.unpack_from('<I', buf, n-8)[0] == 0x03E00008, f'{old:08X}: ends with jr ra'
        name = f'copy_{old:08X}'
        r = adjust(buf, old, old, old+n, [old], {}, report, name)
        assert len(r) == n//4, name
        assert report[name+'_mapped'] == {}, f'{name}: data references'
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
    cb, timing = chart()
    camera, frame, creport = frida_camera.build(camera_base, timing)
    assert creport['solo_ticks'] == SOLO_TICKS, creport['solo_ticks']
    assert int(creport['state'], 16) == camera_state(camera_base), (creport['state'], hex(camera_state(camera_base)))
    # Shared camera policy (every ported stage): score-lead cap in the director, the C wrapper (framing, Ready/Go,
    # BAG1 intro, attack camera, BAG1 Fever/win/lose shots through the director's kept event handlers) after the
    # block, and the director's pose helper ('angle') jumping to the C one.
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Capoeira (BAG1) - Stage', camera_base):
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
    prefix[0x100:0x100+len(stub)] = stub
    beats = timing[2]
    # The shared draw wrapper (Kitty-N (1G)'s / Shorty's): hype from the leading score into HYPE, previous hype after
    # BAG1's DRAW; the flags word and last beat are kept for the shared layout although her body reads neither.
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
    # Six TIM records (her ST_KAPO children 2..7) and BAG2's terminator.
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
    assert len(nodes) > max(SPIN_NODES), 'the spin loop reaches node 35'
    assert nodes[0].get('type') == 3, 'node 0 is the point list her init copies'
    assert struct.unpack_from('<i', model, nodes[0]['mesh']['off']+8)[0] == 18, 'node 0 holds 18 points'
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[PATHS_CHILD])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *[fk[i] for i in TIM_CHILDREN],
                     model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  camera_base=hex(camera_base), phase_shadow=hex(phase_shadow(camera_base)), chart=timing,
                  chart_at=hex(CHART_AT), solo_ticks=creport['solo_ticks'],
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
