"""Relocate BAG1 Robo-Z's stage (ST_ROBO.DFS, BAG1 stage/song id 11, the night city) to the BAG2 stage-overlay ABI,
with BAG1's stage-11 boss (1P) / versus rules.

NEW CE port tool (2026-11-14) for Robo-Z (1G) (roster id 38, roster stage 25, archive stage row 631). Recipe of
kittyn1_stage.py (same API: build() -> (package, slots, report), same slot order). His BAG1 body keeps its BAG1 load
address 801E17B0 inside BAG2's stage window; exe data references and calls move to BAG2; stage-object, node and
character fields that differ between the engines are rewritten, each old value asserted. Evidence:
notes/robo1_port/STAGE.md, notes/robo1_port/research/STAGE11_BAG1.md (every BAG1 stage-11 site, 1P vs VS), runtime
samples notes/robo1_port/runtime/bag1/ (boss_1p_actors.json, vs_proxy_actors.json).

Region: USA (one song, "FLY'N TO YOUR SOUL", track 198, one chart: USA 800513DC[11] = 8005128C).

Layout (Kitty-N (1G)'s, the package lives in his roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart
  BASE+0x100 stub / init wrapper / roster reader / fixed-slot SFX wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, +0x701 previous hype, +0x704 BAG1 game-flow flags word (80068704), +0x708 last beat (Kitty's)
  BASE+0x70C ROBO_STATE (boss side, giant mask, depth flag, landed flags, giant actor, giant +0x43A0), BASE+0x728 second giant,
             BASE+0x72C shake count seen (2026-11-19), BASE+0x718 emulated BAG1 bytes (80061560,
             80067498, 8006872A), BASE+0x720 the director's fake stage pointer, BASE+0x730 the fake stage object
             (byte 0 = 11, +0x68 = ROBO_PATHS), BASE+0x7A0 ROBO_PATHS (17 words, filled per frame)
  BASE+0x800 texture records (8 + terminator; BAG1 80058DE4 = per-stage table 80058F94[11])
  BASE+0x9B0 private copy of BAG1 80035A30, node-type hooks, trampolines, then the camera block, camera.c and
             decomp/robo1/stage/robo1_stage.c, in the gap before his body (the bonus callback stays at 801E1780)
  801E17B0   his body + bss, the end of the package: 801E7020 (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What his stage needs (each asserted below):
  - TWO runtime jump tables (Hamm hype-2 pitfall): 801E17B4[5] (object types, jr at 801E3184) and 801E17CC[7] (floor
    UV rotation, jr at 801E49A4); all twelve targets are relocation entries; with DRAW and INIT they reach every code
    word 801E17E8..801E5974 (801E17B0 padding, 801E17C8 a zero word);
  - stage object (three 800979D4 loads, DRAW's a0 unused): nodes +0x0C -> +0x20 with the node stride 0x100 -> 0xB0
    (three `sll 8` sites, Kelly's pitfall: hooks) and node type +0xF0 -> +0xA0; per-object matrices +0x14 -> +0x28;
  - characters (80069390 -> 80060E30): the giant search 801E3030..801E3134 (id 11 and CPU flag, his position and
    +0x43A0) -> Robo1_GiantQuery (C); INIT's preset test and the flash side test (side 0 +5) -> a trampoline "the
    boss is side 0"; the flash's colour matrix +0x4420.. -> +0x157C.. (Gas-O / Pinky / Hiro map) and back colour
    +0x4440 -> +0x159C;
  - BAG1 globals: hype 80068714, flags 80068704 (bits asserted, Kitty's draw wrapper), game mode 80061560 and the
    Dance View side 8006872A (private zeros: the 1P/VS preset rule only), 80067498 (== 100 mutes his sounds; private
    zero), texture records 80058DE4..;
  - sounds: bank-0 effects 0x4B00..0x4B05 -> 0x5000..0x5005 (code table 801E5BA4 and the SEDT, then the shared
    stage_sound_bank policy); BAG1 fixed-slot player 80034F40 -> Heat (BAG1)'s / Frida's sfx_slot wrapper;
  - BAG1 exe calls: the shared table plus Kelly's/Gas-O's 8004D044, Heat (BAG1)'s 8004B56C and 8004B53C (exact twin
    8004616C); 80035A30 is a private copy (Heat (BAG1)'s / Kitty-N's).

Stage 11 (BAG1 USA; the one predicate is Robo1_GiantMask in decomp/robo1/stage/robo1_stage.c; since 2026-11-14 every
side holding a Robo-Z is a giant in 1P and VS, user request, superseding BAG1's "CPU Robo-Z in 1P"):
  - placement / scale / rise: robo1_stage.c (Bag1Stage_ApplyFraming replaced on this stage); two giants: side 0 at
    GIANT2_X/Z with the left building (node 37 + 38..40) hidden, its two neighbours' hidden walls textured
    (HIDDEN_WALLS, texture_hidden_wall);
  - camera: the shared BAG1 director (tools/frida_camera.py) built with 800979D4 -> a fake stage object (byte 0 = 11:
    BAG1's S11 branches always; +0x68 = ST_ROBO's 17 paths) and its GIANT/HUMAN actor tests -> trampolines
    comparing the actor with the boss actor (MIRROR_SITES) or either giant (every other site, DIRECTOR_SITES);
  - BAG1 800379D8's stage-11 OT offset: every stage node's OT bias + 0x24 once per load (robo1_stage.c);
  - Fever/win/lose shots: the shared camera.c (ported paths 22..27 kept; ST_ROBO's paths 1..16 follow at 28..43).
"""
import json
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import frida_stage_ovl as ov
import stage_bonus_bridge
import frida_reloc as reloc
from frida_extasm import ExtAssembler
import build_frida_model as f
import kittyn1_stage as kitty

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'BAG2_build/generated/robo1/stage'
C_SOURCE = ROOT/'decomp/robo1/stage/robo1_stage.c'
SOURCE = 'STAGEE/ST_ROBO.DFS'
BAG1_ID = 11
STAGE_ID, ROSTER_ID, ROW = 25, 38, 631  # ROSTER_ID is compiled into the predicate; the others are documented
SLOT_FIRST = 25                         # tools/roster.py

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E4C84, 0x801E5870     # BAG1 USA tables 80056D7C[11] / 80058FC4[11]
TYPE_TABLE, UV_TABLE = 0x801E17B4, 0x801E17CC   # runtime jump tables (5 and 7 code words)
TYPE_JUMP, UV_JUMP = 0x801E3184, 0x801E49A4
CODE = 0x801E17E8
END_CODE = 0x801E5974                   # INIT's last word 801E5970; light presets follow
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x80058DE4, 8  # BAG1 80058F94[11]: 8 TIMs (children 2..9) + terminator
PACKAGE_LIMIT = 0x801E9DA4
# The scene loader reads the stage row into the shared load buffer (800DDF98 at runtime, trace 2026-11-14); a row larger
# than every native stage overran live memory there (an interrupt storm: the game froze at the first frame). Keep the
# file within the largest native stage row (rows 238..240, 517,844 B).
FILE_LIMIT = 517844
COUNTERPART_ROW = 241                   # BAG2 Robo-Z Gold's stage (stage 11)
HYPE, HYPE_PREV, FLAGS, LAST_BEAT = BASE+0x700, BASE+0x701, BASE+0x704, BASE+0x708
STATE = BASE+0x70C                      # robo1_stage.c ROBO_STATE: +0 boss side, +4 giant actor, +8 giant +0x43A0
MODE, SOUND_MODE, PRACTICE_SIDE = BASE+0x718, BASE+0x71C, BASE+0x71A   # emulated 80061560 / 80067498 / 8006872A
FAKE_PTR, FAKE_STAGE, PATHS = BASE+0x720, BASE+0x730, BASE+0x7A0
TINY = BASE+0x724                       # u8[4]: tiny dancer per actor slot (for a root-motion edit in the exe)
GIANT2 = BASE+0x728                     # u32: side 0's giant actor when both sides are giants (NEW CE 2026-11-14)
SHAKE_SEEN = BASE+0x72C                 # s32: g_CameraShake as the stage frame left it (robo1_stage.c Robo1_ReapplyShake, NEW CE 2026-11-19)
GIANTS = STATE+1                        # u8: giant sides mask (robo1_stage.c ROBO_GIANTS)
LEFT_BUILDING = 37                      # stage model node 37 (+ children 38..40): the left building, hidden for two giants
HYPE1, HYPE2 = 5000, 14999
CHART_TABLE, CHART = 0x800513DC, 0x8005128C
CHART_TIMING = (818, 6768, 264)
SECTIONS = [(32, 0), (16, 1), (16, 2), (8, 1), (8, 2), (8, 1), (8, 2), (64, 0), (8, 2), (8, 1), (8, 2), (8, 1),
            (32, 0), (16, 1), (16, 2)]
CHART_AT = BASE+0x40
CHART_SLOT = 0x8004F280
TRACK = 198                             # BUST2E21 channel 6 (notes/robo1_port/PLAN.md)
SOLO_TICKS = 410                        # round(16*6768/264) = 410.2
SCALE = 1536
COMMON_SPRITES, BAG2_HUD_SPRITES = 0x80058FF4, 0x80055FCC
BAG1_FLAGS = 0x80068704
BAG2_BEAT_INDEX = 0x8005F7C0
SFX_FIXED, BAG2_SFX = 0x80034F40, 0x8002D230
SFX_IDS = {0x4B00+i: 0x5000+i for i in range(6)}   # his bank-0 effects -> BAG2's stage-effects id space
SFX_TABLE = (0x801E5BA4, 5)             # halfword table 0x4B00..0x4B04, 0 (the walkers' and crowd sounds)
ROSTER_STATE_NAME = 'RosterState'       # native_tables.reserved: g_Roster[2] (final address, read as built)
ROBO_PATHS_AT = 28                      # ST_ROBO paths 1..HEAP_PATHS follow the 28-entry list's terminator (same child)
# Memory (runtime 2026-11-14): the stage's kept data (model + camera child) has about 1.3 KB of slack before the
# allocations that follow it (800C4000..800DDF98, then player 1's model buffer); 40 KB more froze the game at the
# first frame. So: the BAG1 director on this stage always takes its stage-11 branches (fake stage object byte 11), which
# read the common "global bank" (paths+1) only at entries 0..5 and 10 (BAG1 800190B0 events 0..2, 80018E10 attacks
# 3..5, 800194BC entry 10; solos 80018A70/80018BAC and the 0x200 sequence 80019654 read the stage's own shots there):
# the other 14 common entries become 1-frame stubs. ST_ROBO paths 1..10 follow the list in the heap, path 11 is path
# 8 (byte-identical), paths 12..16 live in the stage window after the body (DBI_PATHS).
S11_GLOBAL_USED = (0, 1, 2, 3, 4, 5, 10)
HEAP_PATHS = 10
DBI_PATHS = 0x801E7020                  # = the body's end (asserted): 5 pointers, then ST_ROBO paths 12..16
KEPT_LIMIT = 102208                     # model + camera child of the first build that ran (runtime 2026-11-14)
NODE12_POINTS = 2                       # node 12 of his model: the two rooftop points BAG1 places tiny dancers on

SPRITE_WORLD = 0x80035A30, 628          # billboard + world matrix (801E47AC), Heat (BAG1)'s / Kitty-N's copy
COPIES = (SPRITE_WORLD,)
EXTRA_CALLS = {0x8004D044: 0x800482F4,  # MoveImage (Gas-O's / Kelly's / Kitty-N's map)
               0x8004B56C: 0x8004619C,  # RotTransPers4, 120 B identical (Heat (BAG1)'s map)
               0x8004B53C: 0x8004616C}  # 36 B identical (bag1_stage_research calls: exact twin)
CALLS = {**ov.CALLS, **EXTRA_CALLS}

# Stage-object fields (pc, old imm, new imm, why); the three node-type stores are rebuilt by NODE_HOOKS.
FIELDS = [(0x801E434C, 0x14, 0x28, 'stage object: per-object matrices (BAG1 +0x14, BAG2 +0x28)')]
# BAG1 node index * 0x100 + nodes (+0x0C), store at node +0xF0: (site, expected words, register stored, return).
NODE_HOOKS = (
    (0x801E1E70, (0x8C63000C, 0x00021200, 0x00431021, 0xAC4000F0), 'zero', 0x801E1E80),   # INIT spawner reset: hide
    (0x801E4334, (0x8C83000C, 0x00021200, 0x00431021, 0x24030001, 0xAC4300F0), 'v1', 0x801E4348),   # show
    (0x801E43AC, (0x8C63000C, 0x00021200, 0x00431021, 0xAC4000F0), 'zero', 0x801E43BC),   # hide
)
# The giant search of the crowd updater 801E3000: replaced by Robo1_GiantQuery (s1 = distance, s0 = +0x43A0).
GIANT_SEARCH = (0x801E3030, 0x801E3138)
# Spilled hi half (Hiro (1G)'s stage-22 freeze class): 801E228C `lui t0, 0x8005`, t0 kept at 0x48(sp) across the
# RotTransPers4 call (801E2308 / 801E2318), then BAG1's packet pointer 80056D48 as 0x6D48(t0) twice. BAG2's is
# 80052E10 (frida_stage_ovl REMAP), the same hi half, so only the lo halves change.
SPILLED_HI = (0x801E228C, 0x3C088005)
SPILLED_LO = ((0x801E2334, 0x8D026D48), (0x801E2344, 0xAD026D48))
SPILLED_ADDRESS, SPILLED_NEW = 0x80056D48, 0x80052E10
SIDE0_CPU_SITES = ((0x801E58A0, 0x90420005), (0x801E5548, 0x90700005))   # INIT preset / flash side: lbu x, 5(side 0)
FLASH = (0x801E54EC, 0x801E57F4)        # colour-matrix rewrites are confined to this routine
COLOUR_SITES = 31

# The BAG1 director's actor tests (BAG1 addresses in 80016EA8..80019774; frida_camera rewrote +2 -> +4, +5 -> +7):
# 'id' = GIANT's id compare (11 for the boss actor), 'cpu' = the CPU flag (1 for the boss actor: HUMAN = not boss).
DIRECTOR_SITES = {
    0x800174FC: 'id', 0x8001750C: 'cpu', 0x80017524: 'id', 0x80017534: 'cpu',      # lean camera: BOSS
    0x80017B5C: 'id', 0x80017B6C: 'cpu', 0x80017C7C: 'id', 0x80017C8C: 'cpu',      # spline: MIRROR
    0x800185F8: 'id', 0x80018608: 'cpu', 0x80018620: 'id', 0x80018630: 'cpu',      # new-shot reset: BOSS
    0x80018750: 'id', 0x80018760: 'cpu',                                            # reset: MIRROR
    0x80018A0C: 'cpu', 0x80018AAC: 'id', 0x80018ABC: 'cpu',                         # side-0 solo: HUMAN, GIANT
    0x80018B4C: 'cpu', 0x80018BEC: 'id', 0x80018BFC: 'cpu',                         # side-1 solo
    0x80018D64: 'cpu', 0x80018D84: 'cpu',                                           # attack: attacker CPU / victim
}
# MIRROR tests (BAG1 GIANT(side0): mirror the boss camera) compare with the camera's boss only ('bid'/'bcpu'); every
# other test accepts either giant (NEW CE 2026-11-14: Robo-Z is a giant on either side, two giants possible; the
# camera's boss is side 1 then, so two giants keep BAG1's unmirrored boss camera while both get boss solo shots).
MIRROR_SITES = (0x80017B5C, 0x80017B6C, 0x80017C7C, 0x80017C8C, 0x80018750, 0x80018760)


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def dbi_body():
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)
    return body, size, bss


def table_targets(body):
    """The two jump tables' code words."""
    w = lambda a: struct.unpack_from('<I', body, a-OLD)[0]
    return [w(TYPE_TABLE+4*i) for i in range(5)], [w(UV_TABLE+4*i) for i in range(7)]


def entries(body):
    types, uvs = table_targets(body)
    return [DRAW, INIT, *types, *uvs]


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    return kitty.indirect_jumps(body, lo, hi, base)


def chart():
    raw = raw_chart()
    assert raw[:3] == CHART_TIMING and raw[3] == SECTIONS, raw
    return kitty.pack_chart(raw)


def raw_chart():
    e = (f.BAG1/'SCUS_942.63').read_bytes()
    off = lambda a: a-0x80010000+0x800
    assert struct.unpack_from('<I', e, off(CHART_TABLE+4*BAG1_ID))[0] == CHART
    a = off(CHART)
    start, frames, beats = struct.unpack_from('<3H', e, a); a += 6; sections = []
    while (v := struct.unpack_from('<H', e, a)[0]) != 65535:
        sections.append((v & 255, v >> 8)); a += 2
    return start, frames, beats, sections


def adjust(buf, base, start, end, ents, variables, report, name):
    uses, reached, _ = reloc.analyse(ov.Mem(base, bytes(buf)+bytes(4)), ents, start, end)
    mapping = {}
    for k, pc, d, a, op in uses:
        if k == 'memoff' or not 0x80010000 <= a < 0x80100000:
            continue
        mapping[a] = variables.get(a, ov.remap(a))
    missing = {hex(a) for a, v in mapping.items() if v is None}
    assert not missing, f'{name}: unmapped {missing}'
    ov.relocate(buf, base, start, end, ents, mapping, report, name)
    report[name+'_mapped'] = {f'{a:08X}': f'{v:08X}' for a, v in sorted(mapping.items())}
    return reached


def retarget(buf, base, lo, hi, local, extra={}):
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


def flag_tests(body):
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 35 and w & 0xFFFF == BAG1_FLAGS & 0xFFFF:
            rt = (w >> 16) & 31
            found = []
            for n in struct.unpack_from('<10I', body, pc-OLD+4):
                if n >> 26 == 12 and (n >> 21) & 31 == rt:
                    found.append(n & 0xFFFF)
                if reloc.writes(n) == rt:
                    break
            assert found, f'{pc:08X}: flags load without a mask test'
            out += [(pc, m) for m in found]
    return out


def sfx_halfwords(body):
    """(address, value) of every halfword 0x4B00..0x4B05 in his data and every immediate in his code."""
    out = []
    for a in range(END_CODE, OLD+len(body), 2):
        v = struct.unpack_from('<H', body, a-OLD)[0]
        if v in SFX_IDS:
            out.append((a, v))
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 in (9, 13) and w & 0xFFFF in SFX_IDS:
            out.append((pc, w & 0xFFFF))
    return out


def colour_sites(body):
    """Character colour matrix / back colour accesses in the flash routine: (pc, old imm)."""
    out = []
    for pc in range(*FLASH, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 in (9, 37, 41) and 0x4420 <= (w & 0xFFFF) <= 0x4440:
            out.append((pc, w & 0xFFFF))
    return out


def is_branch(w):
    op = w >> 26
    return op in (1, 2, 3, 4, 5, 6, 7) or (op == 0 and (w & 63) in (8, 9))


def check_call_site(code, base, pc, reg):
    """A jal may replace the word at pc: not in a delay slot, its own delay slot neither branches nor writes `reg`,
    at or ra."""
    prev, nxt = (struct.unpack_from('<I', code, pc-base+d)[0] for d in (-4, 4))
    assert not is_branch(prev), f'{pc:08X}: in a delay slot'
    assert not is_branch(nxt) and reloc.writes(nxt) not in (reg, 1, 31), f'{pc:08X}: delay slot {nxt:08X}'


def saves_ra(exe_code, exe_base, pc):
    """The BAG1 function holding pc keeps ra on its stack (prologue `sw ra`), so a jal inside it is harmless."""
    a = pc
    while True:
        a -= 4
        w = struct.unpack_from('<I', exe_code, a-exe_base)[0]
        if w >> 16 == 0x27BD and w & 0x8000:
            break
    return any(struct.unpack_from('<I', exe_code, a-exe_base+4*i)[0] >> 16 == 0xAFBF for i in range(1, 24))


ROSTER_READ = BASE+0x13C                 # the asm `roster:` reader's lui/lbu/lbu (checked by build())


def linked_ranges(base=BASE):
    """Body byte ranges the global relink keeps as built (native_tables.linked_ranges): the roster reader's
    lui/lbu/lbu address g_Roster (native_tables.reserved 'RosterState') at its final address, which has no Studio
    (pre-relink) address; shifting them (relayout.SHIFT) read 8005F6B0 + 0x14A0 (runtime evidence: the first test
    build's test_robo1_port.test_shipped_stage_reads_the_roster)."""
    return [(ROSTER_READ - base, ROSTER_READ - base + 12)]


def roster_state():
    import native_tables
    return native_tables.reserved(ROSTER_STATE_NAME)


def toolchain():
    import bag1_stage_presentation as p
    return p.toolchain()


CFLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-Os',
          '-ffreestanding', '-fno-builtin', '-ffunction-sections', '-fno-unwind-tables',
          '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']


def compile_c(base, camera_base, creport, symbols):
    """camera.c (shared, -DBAG1_PRESENTATION_EXTERNAL) + robo1_stage.c linked at `base`. Returns (code, symbols)."""
    from frida_camera import START, DIRECTOR
    work = OUT/'c'
    work.mkdir(parents=True, exist_ok=True)
    tc = toolchain(); tool = lambda n: str(tc['gcc']).replace('gcc.exe', n+'.exe')
    state = int(creport['state'], 16); extras = int(creport['extras'], 16)
    shadow = lambda old: state+old-0x800612B0
    defs = [f'-DBAG1_CAMERA_STATE={state:#x}u', f'-DBAG1_CAMERA_EXTRA={extras:#x}u',
            f'-DBAG1_SOLO_TICKS={creport["solo_ticks"]}', f'-DROBO_STATE={STATE:#x}u', f'-DROBO_PATHS={PATHS:#x}u',
            f'-DROBO_PATHS_AT={ROBO_PATHS_AT}', f'-DROBO_HEAP_PATHS={HEAP_PATHS}', f'-DROBO_DBI_PATHS={DBI_PATHS:#x}u', f'-DROBO_TINY={TINY:#x}u', f'-DROBO_GIANT2={GIANT2:#x}u', f'-DROBO_SHAKE_SEEN={SHAKE_SEEN:#x}u', f'-DROBO_ROSTER={ROSTER_ID}', f'-DSLOT_FIRST={SLOT_FIRST}',
            f'-DROBO_EYE={shadow(0x80061418):#x}u', f'-DROBO_TARGET={shadow(0x80061398):#x}u']
    objs = []
    for src, extra in ((ROOT/'decomp/frida_stage/readable/camera.c', ['-DBAG1_PRESENTATION_EXTERNAL', '-DBAG1_SCALE_EXTERNAL']),
                       (C_SOURCE, [])):
        obj = work/(src.stem+'.o')
        subprocess.run([str(tc['gcc']), *CFLAGS, *extra, *defs, '-c', str(src), '-o', str(obj)], check=True)
        objs.append(str(obj))
    script = work/'robo1.ld'
    script.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'{k} = {v:#x};\n' for k, v in {
        'Bag1Camera_Decode': camera_base, 'Bag1Camera_Direct': camera_base+DIRECTOR-START,
        'Camera_LookAt': 0x80017998, 'Camera_BuildMatrix': 0x80017A50, 'Hud_DrawBanner_80092A10': 0x80092A10,
        'Hud_DrawBanner_80092B28': 0x80092B28, 'Math_SquareRoot': 0x800452DC, 'Sfx_Play': 0x8002D230, **symbols}.items()) + f'''SECTIONS {{
 .text {base:#x} : {{ *(.text.Robo1Stage_Frame) KEEP(*(.text.Robo1Stage_InitState)) KEEP(*(.text.Robo1_GiantQuery))
   *(.text*) *(.rodata*) }}
 .data : {{ *(.data*) *(.bss*) *(.sbss*) *(COMMON) }}
 /DISCARD/ : {{ *(.reginfo .MIPS.* .pdr .comment .note* .gnu.attributes) }}
 ASSERT(SIZEOF(.data) == 0, "the stage C must not use data")
}}
''')
    elf, out = work/'robo1.elf', work/'robo1.bin'
    subprocess.run([tool('ld'), '--no-undefined', '--fatal-warnings', '--gc-sections', '-T', str(script),
                    '-e', 'Robo1Stage_Frame', *objs, '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(out)], check=True)
    names = subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True, text=True).stdout
    syms = {n: int(a, 16) & 0xFFFFFFFF for a, _, n in (l.split() for l in names.splitlines() if len(l.split()) == 3)}
    return out.read_bytes(), syms


def tramp_source(kinds):
    """Trampolines: bid/bcpu (R, D) compare R with the boss actor (ROBO_GIANT, 0 = none); id/cpu also accept the
    second giant (GIANT2, 0 = none); side0 returns BOSS == 0."""
    giant, boss, giant2 = STATE+4, STATE, GIANT2
    hi = lambda a: (a+0x8000) >> 16 & 0xFFFF
    lo = lambda a: a & 0xFFFF if a & 0xFFFF < 0x8000 else (a & 0xFFFF)-0x10000
    src = []
    for kind, r, d in sorted(kinds):
        if kind == 'side0':
            src.append(f'''t_{kind}_{d}:
 lui at, {hi(boss)}
 lbu at, {lo(boss)}(at)
 nop
 jr ra
 sltiu {d}, at, 1''')
            continue
        value = 11 if kind in ('id', 'bid') else 1
        second = '' if kind.startswith('b') else f'''
 lui at, {hi(giant2)}
 lw at, {lo(giant2)}(at)
 nop
 beq at, zero, n_{kind}_{r}_{d}
 nop
 beq at, {r}, y_{kind}_{r}_{d}
 nop'''
        src.append(f'''t_{kind}_{r}_{d}:
 lui at, {hi(giant)}
 lw at, {lo(giant)}(at)
 nop
 beq at, zero, n_{kind}_{r}_{d}
 nop
 beq at, {r}, y_{kind}_{r}_{d}
 nop{second}
n_{kind}_{r}_{d}:
 jr ra
 addu {d}, zero, zero
y_{kind}_{r}_{d}:
 jr ra
 addiu {d}, zero, {value}''')
    return '\n'.join(src)


REGNAMES = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()


def director_sites(camera, camera_base, exe):
    """(BAG1 site, kind, R, D) for every director actor test, checked against the BAG1 bytes."""
    from frida_camera import START
    out = []
    for site, kind in sorted(DIRECTOR_SITES.items()):
        orig = struct.unpack_from('<I', exe, site-0x80010000)[0]
        assert orig >> 26 == 36 and orig & 0xFFFF == (2 if kind == 'id' else 5), (hex(site), hex(orig))
        w = struct.unpack_from('<I', camera, site-START)[0]
        assert w == (orig & 0xFFFF0000) | (4 if kind == 'id' else 7), (hex(site), hex(w))
        r, d = REGNAMES[(w >> 21) & 31], REGNAMES[(w >> 16) & 31]
        out.append((site, 'b'+kind if site in MIRROR_SITES else kind, r, d))
    return out


def build():
    report = {}
    fk = source()
    assert len(fk) == 12 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:10]] == [b'\x10\0\0\0']*TEX_COUNT
    body, size, bss = dbi_body()
    orig = bytes(body)
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    types, uvs = table_targets(body)
    assert indirect_jumps(body) == [TYPE_JUMP, UV_JUMP]
    assert all(CODE <= t < END_CODE for t in types+uvs)
    assert struct.unpack_from('<I', body, END_CODE-8-OLD)[0] == 0x03E00008
    tests = flag_tests(body)
    report['flag_tests'] = [(f'{pc:08X}', hex(m)) for pc, m in tests]
    assert {m for _, m in tests} <= {0x01, 0x40}, tests
    # Private copy and the gap layout.
    at = TEX+(TEX_COUNT+1)*48
    PRIVATE = at
    copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, BAG1_FLAGS: FLAGS,
                 0x80061560: MODE, 0x80067498: SOUND_MODE, 0x8006872A: PRACTICE_SIDE,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)},
                 **{COMMON_SPRITES+i: BAG2_HUD_SPRITES+i for i in range(7*48)}}
    ents = entries(body)
    reached = adjust(body, OLD, CODE, END_CODE, ents, variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in his stage body'
    # SFX ids (asserted), before the calls move.
    sfx = sfx_halfwords(orig)
    assert sfx == [(SFX_TABLE[0]+2*i, 0x4B00+i) for i in range(SFX_TABLE[1])], sfx
    for a, v in sfx:
        struct.pack_into('<H', body, a-OLD, SFX_IDS[v])
    for pc, old, new, why in FIELDS:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w & 0xFFFF == old, (hex(pc), hex(w), why)
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | new)
    colours = colour_sites(orig)
    # the back-colour addiu (+0x4440) and 30 halves: column 2 of side X (3 loads + 3 stores) and all three columns of
    # the other side (9 loads + 9 stores) plus column 2 again (801E5760..801E57C8)
    assert len(colours) == COLOUR_SITES and colours[0][1] == 0x4440 and all(o % 2 == 0 for _, o in colours), colours
    for pc, old in colours:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | (old-0x4420+0x157C))
    report['colour_sites'] = len(colours)
    assert struct.unpack_from('<I', orig, SPILLED_HI[0]-OLD)[0] == SPILLED_HI[1]
    assert ov.remap(SPILLED_ADDRESS) == SPILLED_NEW and SPILLED_NEW >> 16 == SPILLED_ADDRESS >> 16
    for pc, word in SPILLED_LO:
        assert struct.unpack_from('<I', body, pc-OLD)[0] == word, hex(pc)
        struct.pack_into('<I', body, pc-OLD, (word & 0xFFFF0000) | SPILLED_NEW & 0xFFFF)
    left = kitty.unrelocated_lo_halves(body, orig, [int(k, 16) for k in report['stage_mapped']], CODE, END_CODE)
    assert left == [], [hex(pc) for pc in left]
    # Stub, init, roster reader, SFX wrapper (BASE+0x100).
    rs = roster_state()
    a = ExtAssembler(BASE+0x100)
    a.add(f'''stub:
 jr ra
 nop
init:
 la t0, {HYPE}
 sw zero, 0(t0)
 sw zero, 4(t0)
 sw zero, 8(t0)
 addiu sp, sp, -24
 sw ra, 16(sp)
 jal 0x80000000
 sw a0, 20(sp)
 lw a0, 20(sp)
 lw ra, 16(sp)
 j {INIT}
 addiu sp, sp, 24
roster:
 lui t0, {(rs+0x8000) >> 16}
 lbu v1, {(rs+1) & 0xFFFF if (rs+1) & 0xFFFF < 0x8000 else ((rs+1) & 0xFFFF)-0x10000}(t0)
 lbu v0, {rs & 0xFFFF if rs & 0xFFFF < 0x8000 else (rs & 0xFFFF)-0x10000}(t0)
 sll v1, v1, 8
 jr ra
 or v0, v0, v1
sfx:
 move a0, a1
 move a1, a2
 move a2, a3
 lw a3, 16(sp)
 j {BAG2_SFX}
 nop
''')
    stub = a.finish()
    labels = dict(a.labels)
    assert BASE+0x100+len(stub) <= BASE+0x500
    init_call = labels['init']+0x1C                       # the jal 0x80000000 placeholder (InitState, below)
    report['stage_call_map'] = retarget(body, OLD, CODE, END_CODE, lambda t: t, {**copies, SFX_FIXED: labels['sfx']})
    e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    blobs = []
    for old, n in COPIES:
        buf = bytearray(e[old-0x80010000:old-0x80010000+n])
        name = f'copy_{old:08X}'
        r = adjust(buf, old, old, old+n, [old], {}, report, name)
        assert len(r) == n//4, name
        report[name+'_call_map'] = retarget(buf, old, old, old+n, lambda t, o=old: copies[o]+t-o)
        blobs.append(bytes(buf))
    # Node-type hooks (BAG2 node stride 0xB0, type +0xA0): j hook / lw v1, 0x20(base) in place of the first two words.
    h = ExtAssembler(at)
    hooks_src = []
    for i, (site, words, reg, ret) in enumerate(NODE_HOOKS):
        got = struct.unpack_from(f'<{len(words)}I', orig, site-OLD)
        assert got == words, (hex(site), [hex(x) for x in got])
        hooks_src.append(f'''node{i}:
 sll at, v0, 2
 addu at, at, v0
 sll at, at, 1
 addu at, at, v0
 sll at, at, 4
 addu v0, at, v1
{'' if reg == 'zero' else ' addiu v1, zero, 1'}
 j {ret}
 sw {reg}, 0xA0(v0)''')
    sources = '\n'.join(hooks_src)
    # Trampolines: the director's actor tests and the two side-0 CPU tests.
    import frida_camera
    from frida_camera import START
    kinds = {('side0', None, REGNAMES[(w >> 16) & 31]) for _, w in SIDE0_CPU_SITES}
    exe = e
    # Camera block with 800979D4 -> the fake stage pointer (BAG1 S11 branches + stage+0x68 tables).
    cb, timing = chart()
    real_remap = ov.remap
    ov.remap = lambda old: FAKE_PTR if 0x800979D4 <= old < 0x800979D8 else real_remap(old)
    try:
        h.add(sources)
        hooks_len = len(h.finish())
        # The camera base depends on the trampolines' size: assemble them once with any kinds, then for real.
        probe, _, preport = frida_camera.build(0x801DC000, timing)
        sites = director_sites(probe, 0x801DC000, exe)
        kinds |= {(k, r, d) for _, k, r, d in sites}
        tramp_at = (at+hooks_len+3) & ~3
        t = ExtAssembler(tramp_at)
        t.add(tramp_source(kinds))
        tramps = t.finish()
        camera_base = (tramp_at+len(tramps)+15) & ~15
        camera, frame, creport = frida_camera.build(camera_base, timing)
    finally:
        ov.remap = real_remap
    assert creport['solo_ticks'] == SOLO_TICKS, creport['solo_ticks']
    h = ExtAssembler(at); h.add(sources); hooks = h.finish()
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Robo-Z (BAG1) - Stage', camera_base):
        assert camera[at_-camera_base:at_-camera_base+4] == old, hex(at_)
        camera[at_-camera_base:at_-camera_base+4] = new
    # The director's 800979D4 loads now read FAKE_PTR (asserted: every one is a byte-0 or +0x68 read).
    report['fake_stage_reads'] = fake_stage_reads(camera, camera_base)
    for site, kind, r, d in sites:
        pc = camera_base+site-START
        assert saves_ra(exe, 0x80010000, site), hex(site)
        check_call_site(camera, camera_base, pc, REGNAMES.index(r))
        target = t.labels[f't_{kind}_{r}_{d}']
        struct.pack_into('<I', camera, pc-camera_base, 0x0C000000 | (target >> 2) & 0x3FFFFFF)
    report['director_sites'] = {f'{s:08X}': f'{k} {r}->{d}' for s, k, r, d in sites}
    for site, word in SIDE0_CPU_SITES:
        assert struct.unpack_from('<I', orig, site-OLD)[0] == word
        check_call_site(body, OLD, site, (word >> 21) & 31)
        target = t.labels[f't_side0_{REGNAMES[(word >> 16) & 31]}']
        struct.pack_into('<I', body, site-OLD, 0x0C000000 | (target >> 2) & 0x3FFFFFF)
    c_base = (camera_base+len(camera)+15) & ~15
    assert labels['roster'] == ROSTER_READ, hex(labels['roster'])      # linked_ranges() keeps these words
    syms_in = {'Robo1_RosterOf': labels['roster']}
    ccode, csym = compile_c(c_base, camera_base, creport, syms_in)
    angle = int(creport['angle'], 16)
    struct.pack_into('<II', camera, angle-camera_base, 0x08000000 | (csym['FridaCamera_Angle'] >> 2) & 0x3FFFFFF, 0)
    frame = csym['Robo1Stage_Frame']
    report['camera_c'] = {'base': hex(c_base), 'bytes': len(ccode),
                          **{k: hex(v) for k, v in csym.items() if k.startswith(('FridaCamera', 'Bag1Stage', 'Robo1'))}}
    # Giant search -> Robo1_GiantQuery.
    g = ExtAssembler(GIANT_SEARCH[0])
    g.add(f'''sw ra, 0x5c(sp)
 sw s6, 0x58(sp)
 sw s5, 0x54(sp)
 sw s4, 0x50(sp)
 sw s1, 0x44(sp)
 sw s0, 0x40(sp)
 jal {csym['Robo1_GiantQuery']}
 move a0, s3
 move s1, v0
 lui t0, {(STATE+8+0x8000) >> 16}
 lw s0, {(STATE+8) & 0xFFFF if (STATE+8) & 0xFFFF < 0x8000 else ((STATE+8) & 0xFFFF)-0x10000}(t0)
 j {GIANT_SEARCH[1]}
 nop
''')
    gs = g.finish()
    n = GIANT_SEARCH[1]-GIANT_SEARCH[0]
    assert len(gs) <= n
    body[GIANT_SEARCH[0]-OLD:GIANT_SEARCH[1]-OLD] = gs+bytes(n-len(gs))
    for i, (site, words, reg, ret) in enumerate(NODE_HOOKS):
        base_reg = (words[0] >> 21) & 31
        struct.pack_into('<II', body, site-OLD, 0x08000000 | (h.labels[f'node{i}'] >> 2) & 0x3FFFFFF,
                         0x8C000020 | base_reg << 21 | 3 << 16)         # lw v1, 0x20(base)
    # Prefix.
    prefix = bytearray(OLD-BASE)
    update = stage_bonus_bridge.install(prefix, BASE)
    _, tl = ov.heat_chart_timeline(); prefix[:28] = tl
    assert not any(prefix[0x40:0x100])
    prefix[CHART_AT-BASE:CHART_AT-BASE+0x40] = cb
    stub = bytearray(stub)
    struct.pack_into('<I', stub, init_call-(BASE+0x100), 0x0C000000 | (csym['Robo1Stage_InitState'] >> 2) & 0x3FFFFFF)
    prefix[0x100:0x100+len(stub)] = stub
    beats = timing[2]
    d = ExtAssembler(BASE+0x500)
    d.add(kitty_draw_source(beats))
    draw = d.finish()
    prefix[0x500:0x500+len(draw)] = draw
    assert BASE+0x500+len(draw) <= HYPE
    # Static state: fake stage object (byte 0 = 11, +0x68 = PATHS) and its pointer; zero emulated BAG1 bytes.
    struct.pack_into('<I', prefix, FAKE_PTR-BASE, FAKE_STAGE)
    prefix[FAKE_STAGE-BASE] = 11
    struct.pack_into('<I', prefix, FAKE_STAGE+0x68-BASE, PATHS)
    struct.pack_into('<B', prefix, STATE-BASE, 2)
    struct.pack_into('<i', prefix, STATE+8-BASE, 0x7FFFFFFF)
    assert PATHS+17*4 <= TEX and FAKE_STAGE+0x6C <= PATHS
    assert GIANT2+4 <= SHAKE_SEEN and SHAKE_SEEN+4 <= FAKE_STAGE and TINY+4 <= GIANT2
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+(TEX_COUNT+1)*48] = record*TEX_COUNT+struct.pack('<I', 0x80010D50)+bytes(44)
    private = b''.join(blobs)+hooks
    private += bytes(tramp_at-PRIVATE-len(private))+tramps
    private += bytes(camera_base-PRIVATE-len(private))+bytes(camera)
    private += bytes(c_base-PRIVATE-len(private))+ccode
    assert PRIVATE+len(private) <= stage_bonus_bridge.ADDRESS, hex(PRIVATE+len(private))
    prefix[PRIVATE-BASE:PRIVATE-BASE+len(private)] = private
    full = prefix+body
    assert BASE+len(full) == DBI_PATHS, hex(BASE+len(full))
    robo_paths = bfs_paths(fk)
    assert robo_paths[11] == robo_paths[8]
    blobs_at, extra = DBI_PATHS + 4*5, b''
    pointers = []
    for k in range(12, 17):
        pointers.append(blobs_at + len(extra))
        extra += robo_paths[k]
        assert len(extra) % 4 == 0
    full = full + b''.join(struct.pack('<I', a) for a in pointers) + extra
    assert BASE+len(full) <= PACKAGE_LIMIT, hex(BASE+len(full))
    slots = {0x80052F10: update, 0x80052F44: d.labels['draw'], 0x80052F78: labels['stub'],
             0x80055F98: labels['init'], CHART_SLOT: CHART_AT,
             0x80052E50: BASE, 0x80052E80: BASE+4, 0x80052EB0: BASE+0xC, 0x80052EE0: BASE+0x14,
             0x8005674C: SCALE, 0x80056750: SCALE, 0x80056754: SCALE,
             0x80013E18: 0x0C000000 | (frame >> 2) & 0x3FFFFFF, 0x80055F64: TEX}
    model = stage_model(fk)
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[11])
    assert len(paths) == 17
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == ROBO_PATHS_AT == 28
    cams = [stub_path(c) if 1 <= i <= 21 and i - 1 not in S11_GLOBAL_USED else c for i, c in enumerate(cams)]
    # The 28-slot camera list (native result paths at 22..27, check_port_compatibility.py), its terminator, then
    # ST_ROBO's paths 1..16 in the same encoding: Robo1Stage_Frame walks past the terminator to find them.
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    camblock += b''.join(struct.pack('<I', len(c))+c for c in paths[1:HEAP_PATHS+1])+bytes(4)
    assert len(model)+len(camblock) <= KEPT_LIMIT, (len(model), len(camblock))
    assert all(len(c) % 4 == 0 for c in cams + paths[1:])
    counterpart = f.kids(f.kids(f.BAG2_BIN.read_bytes())[COUNTERPART_ROW])
    sounds = sound_bank(fk, counterpart[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:10], model, camblock])
    assert len(package) <= FILE_LIMIT, (len(package), FILE_LIMIT)
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  private=hex(PRIVATE), hooks={f'node{i}': hex(h.labels[f'node{i}']) for i in range(3)},
                  trampolines={k: hex(v) for k, v in t.labels.items()}, roster_state=hex(rs),
                  roster_reads=[hex(labels['roster']+4), hex(labels['roster']+8)],
                  camera_base=hex(camera_base), chart=timing, chart_at=hex(CHART_AT), solo_ticks=creport['solo_ticks'],
                  intro_frames=struct.unpack_from('<H', paths[0])[0], stage_paths=len(cams),
                  package_bytes=len(package), sound_bytes=len(sounds), model_bytes=len(model),
                  private_end=hex(PRIVATE+len(private)), node12=node12_points(model))
    return package, slots, report


def bfs_paths(fk):
    import build_frida_stage as bfs
    return bfs.clip_list(fk[11])


def stub_path(path):
    """A 1-frame copy of a BAG1 camera path (header: frames, flags; 12 bytes per frame, 14 with flag 0x8000): a common
    entry the stage-11 director never reads here (S11_GLOBAL_USED), kept as a valid path."""
    frames, flags = struct.unpack_from('<HH', path)
    size = 14 if flags & 0x8000 else 12
    assert len(path) == 4 + frames*size, (len(path), frames, flags)
    return struct.pack('<HH', 1, flags) + path[4:4+size] + bytes(-(4+size) % 4)


def fake_stage_reads(camera, camera_base):
    """Every load from FAKE_PTR in the camera block, then the fake object's reads: only byte 0 and +0x68."""
    out = []
    lo = FAKE_PTR & 0xFFFF
    for off in range(0, len(camera), 4):
        w = struct.unpack_from('<I', camera, off)[0]
        if w >> 26 == 35 and w & 0xFFFF == lo:
            rt = (w >> 16) & 31
            uses = []
            for k in range(1, 40):
                n = struct.unpack_from('<I', camera, off+4*k)[0]
                if n >> 26 in (32, 33, 35, 36, 37) and (n >> 21) & 31 == rt:
                    uses.append(n & 0xFFFF)
                if reloc.writes(n) == rt:
                    break
            assert uses and set(uses) <= {0, 0x68}, (hex(camera_base+off), uses)
            out.append(camera_base+off)
    return len(out)


def kitty_draw_source(beats):
    """Kitty-N (1G)'s draw wrapper: hype bytes from the scores, flags 0x01 (beat passed) / 0x40 (song over)."""
    import inspect
    src = inspect.getsource(kitty.build)
    body = src[src.index("d.add(f'''draw:")+len("d.add(f'''"):]
    body = body[:body.index("''')")]
    return body.replace('{HYPE}', str(HYPE)).replace('{HYPE1}', str(HYPE1)).replace('{HYPE2}', str(HYPE2)) \
               .replace('{BAG2_BEAT_INDEX}', str(BAG2_BEAT_INDEX)).replace('{beats}', str(beats)) \
               .replace('{DRAW}', str(DRAW))


def stage_model(fk):
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[10]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    for wall in HIDDEN_WALLS:
        model = texture_hidden_wall(model, **wall)
    assert f.conv.M.parse_model(model)[2] == len(model)
    return model


# NEW CE (2026-11-14, two giants): with the left building (node 37) hidden, two neighbouring walls that face its
# footprint show their lowest two storeys, which BAG1 left as flat untextured polygons (F3/F4, drawn near black)
# because node 37 always covered them: the front of the tall building behind it (node 28, plane z -8837, storeys of
# 694) and the side of the building to its left (node 21, plane x -8678, storeys of about 1057). Each flat polygon is
# replaced by window quads (FT4), one per column and storey, copied from the quad two storeys above in the same
# column (same texture cell and palette) and moved down; corners snap to the wall's existing vertices (node 21's grid
# is irregular by a unit or two), so no seam opens. Invisible in every other match (node 37 covers them).
# axis: the wall's plane axis (0 = x, 2 = z) at `plane`; `along`: the other horizontal axis; `rows`: the source rows'
# bottom y, lowest first (two storeys above the replaced ones); `drop`: their distance down; `flat` and `quads`: the
# counts the assertions expect.
HIDDEN_WALLS = (
    dict(node=28, axis=2, plane=-8837, rows=(1387, 2081), drop=1387, span=(-7862, -3897), flat=5, quads=8),
    dict(node=21, axis=0, plane=-8678, rows=(2112, 3169), drop=2114, span=(-7962, -4010), flat=6, quads=8),
)


def texture_hidden_wall(model, node, axis, plane, rows, drop, span, flat, quads):
    import bag2_model_edit as E
    M = f.conv.M
    along = 2 - axis
    nodes, _, _ = M.parse_model(model)
    nd = nodes[node]
    m = nd['mesh']
    start, end = m['off'], M.parse_mesh1(model, m['off'])[1]
    t = struct.unpack_from('<3i', nd['xform'], 24)
    assert struct.unpack_from('<4h3i', nd['xform'], 0) == (0, 0, 0, 0, 4096, 4096, 4096)      # no rotation, unit scale
    assert not m['copy_in'] and not m['copy_out']
    verts = [tuple(v) for v in m['verts']]
    world = lambda i: tuple(verts[i][k] + t[k] for k in range(3))
    shifts = {11: (24, 0, 16, 8), 16: (8, 16, 24), 17: (24, 0, 16, 8)}
    corners = lambda k, r: [(struct.unpack_from('<I', r, 0)[0] >> s) & 0xFF for s in shifts[k]]
    on_wall = lambda p, lo=span[0] - 30, hi=span[1] + 30: abs(p[axis] - plane) <= 25 and lo <= p[along] <= hi
    old = [(k, r) for k in (16, 17) for r in m['prims'].get(k, [])]
    assert len(old) == flat and all(on_wall(world(i)) and world(i)[1] <= rows[0] + 3
                                    for k, r in old for i in corners(k, r)), f'node {node}: flat wall polygons changed'
    wall_quads = [r for r in m['prims'][11] if all(on_wall(world(i)) for i in corners(11, r))]
    levels = sorted({world(i)[1] for r in wall_quads for i in corners(11, r)} |
                    {world(i)[1] for k, r in old for i in corners(k, r)})

    def snap(p):
        y = min(levels, key=lambda v: abs(v - p[1]))
        best = [i for i in range(len(verts)) if abs(world(i)[1] - y) <= 2 and abs(world(i)[along] - p[along]) <= 25
                and abs(world(i)[axis] - p[axis]) <= 25]
        if best:
            return min(best, key=lambda i: sum(abs(world(i)[k] - p[k]) for k in range(3)))
        verts.append(tuple(p[k] - t[k] if k != 1 else y - t[1] for k in range(3)))
        return len(verts) - 1

    new = []
    for r in wall_quads:
        ys = [world(i)[1] for i in corners(11, r)]
        if min(abs(min(ys) - y) for y in rows) > 3 or not span[0] - 30 <= min(world(i)[along] for i in corners(11, r)) \
                or max(world(i)[along] for i in corners(11, r)) > span[1] + 30:
            continue
        rec = bytearray(r)
        w = struct.unpack_from('<I', rec, 0)[0]
        for s in shifts[11]:
            p = list(world((w >> s) & 0xFF)); p[1] -= drop
            w = w & ~(0xFF << s) | snap(p) << s
        struct.pack_into('<I', rec, 0, w)
        new.append(bytes(rec))
    assert len(new) == quads and len(verts) < 256, (node, len(new), len(verts))
    m = dict(m, verts=verts, prims={k: v for k, v in m['prims'].items() if k not in (16, 17)})
    m['prims'][11] = m['prims'][11] + new
    return model[:start] + E.mesh_bytes(m) + model[end:]


def node12_points(model):
    """Node 12's point list (BAG1 800307AC reads [side]) and the BAG1 world places (*1536 >> 12, toward zero)."""
    nodes, _, _ = f.conv.M.parse_model(model)
    n = nodes[12]
    assert n.get('type') == 3, n.get('type')
    m = n['mesh']['off']
    count = struct.unpack_from('<i', model, m+8)[0]
    assert count >= NODE12_POINTS
    pts = []
    for k in range(NODE12_POINTS):
        p = struct.unpack_from('<3h', model, point_offset(model, m, k))
        pts.append([(v*1536 + (0xFFF if v < 0 else 0)) >> 12 for v in p])
    return pts


def point_offset(model, mesh, k):
    """A type-3 mesh is {type 3, points pointer (0 on disc, set at load), count}, the points (x, y, z, pad) follow."""
    assert struct.unpack_from('<3I', model, mesh) [0::2] == (3, struct.unpack_from('<I', model, mesh+8)[0])
    assert struct.unpack_from('<I', model, mesh+4)[0] == 0
    return mesh+12+8*k


def sound_bank(fk, counterpart_sedt):
    """His effects bank (ids renumbered into BAG2's stage-effects space) and the announcer banks of his BAG2 counterpart
    stage, Robo-Z Gold's (row 241: two announcer banks; native stages carry two to six). Heat's four (the other ports'
    policy) made the package 537,104 B, past FILE_LIMIT, and the stage froze (notes/robo1_port/STAGE.md)."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(bfs.sedt_renumber(fk[1], SFX_IDS), counterpart_sedt)


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    package, slots, report = build()
    (OUT/'stage.dfs').write_bytes(package)
    (OUT/'stage_report.json').write_text(json.dumps(report, indent=1)+'\n')
    print(json.dumps({k: v for k, v in report.items() if k not in ('camera',) and not k.endswith('_mapped')},
                     indent=1))
