"""Relocate BAG1 Kelly's stage (ST_KERY.DFS, BAG1 stage/song id 4) to the BAG2 stage-overlay ABI.

NEW CE port tool (2026-11-07). Recipe of strike1_stage.py (same API: build() -> (package, slots, report)),
with Gas-O's stage-object field rewrites (gaso_stage.py): her BAG1 body keeps its BAG1 load address
801E17B0 inside BAG2's stage window (801DB1B8..801F0000); exe data references and calls move to BAG2;
the stage-object and node fields that differ between the engines are rewritten, each old value asserted.
Evidence: notes/kelly1_port/STAGE.md and the scripts in notes/kelly1_port/research/ (stage_inventory,
stage_coverage, fieldflow, calls_map).

Region: USA (her default song is the USA one, user request 2026-11-07). ST_KERY differs between JP and USA
in child 0 (the DBI_ stage code, a different compile) and child 6 (the stage model); the SEDT, the four TIMs
and the intro path are byte-identical. The USA chart and the JP chart are identical (USA 800513DC[4] =
800511E8, JP 8004D980[4] = 8004D78C: start 558, 6633 frames, 192 beats, same sections), so one chart serves
both of her songs (XA track 16 USA, 19 JP; tools/build_kelly1.py).

Layout (Strike (BAG1)'s; the package lives in her roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714 / 800979D0; her draw compares them)
  BASE+0x800 texture records (4 + terminator; BAG1 800584B4 = per-stage table 80058F94[4])
  BASE+0x8F0 private copy of BAG1 80035F10 (billboard, no BAG2 twin; Pinky's/Gas-O's copy), then the camera
             block + the shared camera.c, in the gap before her body
  801E17B0   her body + bss, the end of the package: 801E5870 (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What her stage needs (each asserted below):
  - two `jalr v0` sites: 801E2494 on a two-entry table her code builds in bss at 801E3A20 (801E273C,
    801E3170, indexed by BAG1's pause byte 800674A4 -> BAG2 8005E7C4), found as lui/addiu pairs; and
    801E2854 on a static four-entry table at 801E39E0 in her data (801E286C, 801E293C, 801E2B8C, 801E2DF4,
    indexed by her bss halfword 801E5860). The body keeps its load address, so the table's words stay
    valid; its targets are relocation entries (STATIC_TARGETS), read from the body and asserted;
  - stage object: nodes +0x0C -> +0x20, per-object matrices +0x14 -> +0x28, positions +0x18 -> +0x2C;
    node 13's mesh pointer (BAG1 0x100*13+0xDC -> 13*0xB0+0x8C; a point list her lights read) and node 1's
    transform scale (BAG1 node 1 = +0x100, BAG2 +0xB0; the 40-byte transform is the same in both:
    bag2_assets.h Bag2NodeTransform, scale at +0x08..+0x10);
  - her per-frame light routine 801E1E78 (a0 != 0: 801E2080..801E21FB) takes the stage object as an argument (a2)
    and writes the transform scale of nodes 3..6 through BAG1's node list (+0x0C) at BAG1's node stride (index << 8,
    +0x308..+0x310). A shift cannot become BAG2's 0xB0 stride, so that branch is replaced by NODE_SCALE_FIX, the
    same logic on BAG2's nodes (*(obj + 0x20), node 3 at +0x210, stride 0xB0), assembled into the private gap and
    entered by a jump at 801E2080 (runtime 2026-11-07: without it the first frame built a broken GPU packet and
    DrawSync never returned; native Kelly on this stage hung the same way). The field analysis only seeds from
    800979D4 loads, so it did not see this argument-borne object;
  - no character access, no BAG1 game-flow flags, no beat index, no sound calls (her stage SEDT is
    replaced by the shared stage_sound_bank policy);
  - BAG1 exe calls all have BAG2 twins (calls_map.py): the shared table plus Gas-O's 8004B50C, 8004C11C,
    8004D044; 80035F10 is a private copy.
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
OUT = ROOT/'BAG2_build/generated/kelly1/stage'
SOURCE = 'STAGEE/ST_KERY.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_KERY.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 4
STAGE_ID, ROSTER_ID, MARKER, XA_TRACK, XA_TRACK_JP = 20, 33, 0x94, 16, 19   # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E2220, 0x801E3548     # BAG1 USA tables 80056D7C[4] / 80058FC4[4]
CODE = 0x801E17B4                       # 801E17B0 is a padding word; first function 801E17B4 (texture anim)
END_CODE = 0x801E3800                   # code ends; light records and the static call table follow
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x800584B4, 4  # BAG1 per-stage records 80058F94[4]: 4 TIMs + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copy + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as Frida/Pinky/Gas-O/Heat (BAG1)
CHART_TABLE, CHART = 0x800513DC, 0x800511E8   # USA table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D78C   # JP table [BAG1_ID]: the same chart (asserted)
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
COMMON_SPRITES = 0x80058FF4             # BAG1 kyotu00..view1 records (7 x 48)
BAG2_HUD_SPRITES = 0x80055FCC           # BAG2 g_HudSprites (Gas-O: same +0x16 / +0xA4 reads at 80019878)
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags: her stage never reads them (asserted)

# BAG1 exe routine with no BAG2 twin, copied before her body (address, bytes); its data references
# and calls are all in the shared REMAP / CALLS (asserted). Heat (BAG1)'s copy of the same routine.
SPRITE1 = 0x80035F10, 600               # billboard (Pinky's / Gas-O's private copy)
COPIES = (SPRITE1,)

# BAG1 exe -> BAG2 calls not in the shared table, checked by notes/strike1_port/research/calls_map.py
# and tools/test_strike1_stage.py.
CALLS = {**ov.CALLS,
         0x8004B50C: 0x8004613C,   # 40 B identical (Gas-O's map)
         0x8004C11C: 0x80046C8C,   # identical apart from its rcossin table address (Pinky's/Gas-O's map)
         0x8004D044: 0x800482F4}   # MoveImage: Gas-O's/Hamm's map (same code, libgpu-internal addresses differ)

# Every runtime-built call target (none: no jalr, no in-code pointer; build() re-derives and asserts).
JALR_SITES = (0x801E2494, 0x801E2854)
JALR_TARGETS = (0x801E273C, 0x801E3170)  # the bss table 801E3A20 (pause byte -> draw routine)
STATIC_TABLE, STATIC_COUNT = 0x801E39E0, 4
STATIC_TARGETS = (0x801E286C, 0x801E293C, 0x801E2B8C, 0x801E2DF4)
# (pc, old immediate, new immediate, why). Found by notes/kelly1_port/research/fieldflow.py (CFG tag flow
# from every 800979D4 load, entries DRAW, INIT and all call-table targets); every access it lists is here or
# is inside node 13's point list (same mesh layout after bag1conv, as Gas-O's node 16 and Heat (BAG1)'s node 4).
OBJ_NODES = (0x801E1EA8, 0x801E2ACC, 0x801E2D2C, 0x801E2F48, 0x801E35C4)
NODE13_MESH = (0x801E1EB0, 0x801E2AD4, 0x801E2D34, 0x801E2F50)
OBJ_POSITIONS = (0x801E2370, 0x801E2388, 0x801E23A0)
OBJ_MATRICES = (0x801E23C4, 0x801E23DC, 0x801E23EC, 0x801E23FC, 0x801E240C, 0x801E241C, 0x801E242C, 0x801E243C)
FIELDS = [
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, 0xDDC, 13*0xB0+0x8C, 'node 13 mesh pointer (BAG1 0x100*13+0xDC)') for pc in NODE13_MESH],
    *[(pc, 0x18, 0x2C, 'stage object: positions') for pc in OBJ_POSITIONS],
    *[(pc, 0x14, 0x28, 'stage object: per-object matrices') for pc in OBJ_MATRICES],
    (0x801E35CC, 0x100, 0xB0, 'node 1 (BAG1 stride 0x100): its transform scale y/z follow at +0x0C/+0x10'),
    (0x801E35D8, 0x108, 0xB0+0x08, 'node 1 transform scale x (BAG1 0x100+0x08)'),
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
    body += bytes(bss+(-size-bss) % 4)           # size 0x130B + bss 0xC13: ends at 801E36CE, word-aligned 801E36D0
    return body, size, bss


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in her code other than `jr ra` (the build asserts JALR_SITES)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def jalr_targets(body):
    """Every code address her body forms with lui/addiu (a runtime-built call table would show here),
    iterated from DRAW/INIT to a fixed point as gaso_stage.jalr_targets. Returns (targets, reached)."""
    mem = ov.Mem(OLD, bytes(body)+bytes(4))
    entries = {DRAW, INIT, *STATIC_TARGETS}
    while True:
        uses, reached, _ = reloc.analyse(mem, sorted(entries), CODE, END_CODE)
        new = {a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END_CODE} - entries
        if not new:
            return tuple(sorted(entries-{DRAW, INIT, *STATIC_TARGETS})), reached
        entries |= new


def flag_tests(body):
    """(pc, mask) of every 80068704 load (none in her stage)."""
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
    """Her USA chart, which is the JP one too (asserted), packed as heat1_stage packs Heat's."""
    start, frames, beats, sections = raw_chart(f.BAG1/'SCUS_942.63', CHART_TABLE, CHART)
    assert raw_chart(JP_EXE, JP_CHART_TABLE, JP_CHART) == (start, frames, beats, sections), 'JP chart differs'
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


# BAG1 801E2080..801E21FB rewritten for BAG2's node layout (see the module docstring). Register use, the 801E3A00 /
# 801E39F8 / 801E3A10 private tables and the arithmetic are BAG1's own; only the node addressing differs.
NODE_SCALE_BRANCH, NODE_SCALE_END = 0x801E2080, 0x801E21FC
NODE_SCALE_FIX = """
    .set noreorder
    lui   $v0, 0x801e
    lhu   $v0, 0x39f0($v0)
    nop
    mult  $v0, $a1
    move  $a1, $zero
    lui   $v0, 0x801e
    addiu $v1, $v0, 0x3a00
    mflo  $t1
    srl   $a3, $t1, 12
1:  andi  $v0, $a1, 0xff
    addiu $v0, $v0, 1
    sll   $v0, $v0, 1
    addu  $v0, $v0, $v1
    lhu   $v0, 0($v0)
    nop
    sltu  $v0, $v0, $a3
    beqz  $v0, 2f
    andi  $t0, $a1, 0xff
    addiu $a1, $a1, 1
    andi  $v0, $a1, 0xff
    sltiu $v0, $v0, 3
    bnez  $v0, 1b
    nop
    andi  $t0, $a1, 0xff
2:  sll   $a0, $t0, 1
    addu  $v0, $a0, $v1
    lhu   $v1, 0($v0)
    lui   $v0, 0x801e
    addiu $v0, $v0, 0x39f8
    addu  $a0, $a0, $v0
    lhu   $v0, 0($a0)
    subu  $v1, $a3, $v1
    sll   $v1, $v1, 12
    divu  $zero, $v1, $v0
    mflo  $a3
    lw    $t2, 0x20($a2)
    nop
    addiu $t2, $t2, 0x210
    move  $s2, $zero
    beqz  $t0, 4f
    li    $a0, 0x1000
3:  sw    $a0, 8($t2)
    sw    $a0, 12($t2)
    sw    $a0, 16($t2)
    addiu $s2, $s2, 1
    sltu  $v0, $s2, $t0
    bnez  $v0, 3b
    addiu $t2, $t2, 0xb0
4:  lui   $v0, 0x801e
    addiu $v0, $v0, 0x3a10
    andi  $a1, $a1, 0xff
    sll   $v1, $a1, 2
    addu  $t3, $v1, $v0
    li    $v0, 0x1000
    lw    $v1, 0($t3)
    subu  $v0, $v0, $a3
    mult  $v1, $v0
    sll   $a0, $a3, 12
    mflo  $t1
    addu  $a0, $t1, $a0
    srl   $a0, $a0, 12
    sw    $a0, 8($t2)
    sw    $a3, 12($t2)
    sw    $a0, 16($t2)
    addiu $s2, $a1, 1
    sltiu $v0, $s2, 4
    beqz  $v0, 6f
    nop
5:  addiu $t2, $t2, 0xb0
    lw    $v1, 0($t3)
    nop
    sw    $v1, 8($t2)
    sw    $zero, 12($t2)
    sw    $v1, 16($t2)
    addiu $s2, $s2, 1
    sltiu $v0, $s2, 4
    bnez  $v0, 5b
    nop
6:  j     0x801e21fc
    nop
"""


def assemble(source, base, name):
    """GNU as + ld (the project's PSn00bSDK toolchain) at base; returns the bytes."""
    import subprocess
    from ce_c_functions import toolchain
    tc = toolchain()
    tool = lambda n: str(tc['gcc']).replace('gcc.exe', n + '.exe')
    OUT.mkdir(parents=True, exist_ok=True)
    src, obj, elf, blob = (OUT/f'{name}.{x}' for x in ('s', 'o', 'elf', 'bin'))
    src.write_text(source)
    subprocess.run([tool('as'), '-march=r3000', '-EL', '-no-mips16', str(src), '-o', str(obj)], check=True)
    subprocess.run([tool('ld'), '-Ttext', f'0x{base:08X}', '-e', f'0x{base:08X}', str(obj), '-o', str(elf)], check=True)
    subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.text', str(elf), str(blob)], check=True)
    return blob.read_bytes()


def camera_c(base, camera_base, creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c) compiled at `base`."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base, camera_base, creport, OUT/'camera')


def sound_bank(fk, heat_sedt):
    """The shared policy: her stage bank (ids 0x3000) has no 0x50xx id and nothing in BAG2
    plays it, so stage_sound_bank supplies BAG2 Heat's effects bank 0 and BAG2's complete announcers."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(fk[1], heat_sedt)


def build():
    report = {}
    fk = source()
    assert len(fk) == 8 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:6]] == [b'\x10\0\0\0']*4
    jk = jp_source()
    assert len(jk) == 8 and [i for i in range(8) if jk[i] != fk[i]] == [0, 6], 'JP and USA differ in the DBI_ and model'
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from("<I", body, 0)[0] == 0x0000002A        # slt zero, zero, zero (padding word)
    assert tuple(indirect_jumps(body)) == JALR_SITES, 'indirect jumps: list their targets as entries (Hamm hype 2)'
    for pc in JALR_SITES:
        assert struct.unpack_from('<I', body, pc-OLD)[0] == 0x0040F809, hex(pc)   # jalr v0
    assert struct.unpack_from(f'<{STATIC_COUNT}I', body, STATIC_TABLE-OLD) == STATIC_TARGETS
    targets, reached0 = jalr_targets(body)
    assert targets == JALR_TARGETS, [hex(a) for a in targets]
    assert len(reached0) == (END_CODE-CODE)//4
    assert flag_tests(body) == [], 'her stage reads BAG1 game-flow flags: emulate them as heat1_stage'
    # Private copy before her body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)},
                 **{COMMON_SPRITES+i: BAG2_HUD_SPRITES+i for i in range(7*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT, *JALR_TARGETS, *STATIC_TARGETS], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in her stage body'
    report['jalr_targets'] = [hex(a) for a in JALR_TARGETS]
    report['static_targets'] = [hex(a) for a in STATIC_TARGETS]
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
    import frida_camera
    camera_base = (at+15) & ~15
    cb, timing = chart(); camera, frame, creport = frida_camera.build(camera_base, timing)
    # Shared camera policy (Frida/Hamm/Pinky/Gas-O/Heat (BAG1)): score-lead cap in the director, the C
    # wrapper (framing, Ready/Go, BAG1 intro, attack camera, BAG1 Fever/win/lose shots through the
    # director's kept event handlers) after the block, and the director's pose helper ('angle')
    # jumping to the C one (solo floor).
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Kelly (BAG1) - Stage', camera_base):
        assert camera[at_-camera_base:at_-camera_base+4] == old, hex(at_)
        camera[at_-camera_base:at_-camera_base+4] = new
    c_base = (camera_base+len(camera)+15) & ~15
    ccode, csym = camera_c(c_base, camera_base, creport)
    angle = int(creport['angle'], 16)
    struct.pack_into('<II', camera, angle-camera_base, 0x08000000 | (csym['FridaCamera_Angle'] >> 2) & 0x3FFFFFF, 0)
    frame = csym['FridaCamera_Update']
    camera = bytes(camera)+bytes(c_base-camera_base-len(camera))+ccode
    fix_base = (c_base+len(ccode)+15) & ~15
    fix = assemble(NODE_SCALE_FIX, fix_base, 'node_scale_fix')
    camera = camera+bytes(fix_base-c_base-len(ccode))+fix
    for pc in range(NODE_SCALE_BRANCH, NODE_SCALE_END, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert not (w >> 26 == 0x23 and w & 0xFFFF == 0x0C and (w >> 21) & 31 == 6) or pc in (
            0x801E2118, 0x801E2128, 0x801E2138, 0x801E2178, 0x801E2194, 0x801E21A4, 0x801E21C4, 0x801E21D4, 0x801E21E4)
    assert struct.unpack_from('<I', body, NODE_SCALE_BRANCH-OLD)[0] == 0x3C02801E    # lui v0, 0x801e
    struct.pack_into('<II', body, NODE_SCALE_BRANCH-OLD, 0x08000000 | (fix_base >> 2) & 0x3FFFFFF, 0)
    report['node_scale_fix'] = {'base': hex(fix_base), 'bytes': len(fix)}
    report['camera_c'] = {'base': hex(c_base), 'bytes': len(ccode),
                          **{k: hex(v) for k, v in csym.items() if k.startswith(('FridaCamera', 'Bag1Stage'))}}
    prefix = bytearray(OLD-BASE)
    update = stage_bonus_bridge.install(prefix, BASE)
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
    # Four TIM records (her ST_KERY children 2, 3, 4, 5) and BAG2's terminator.
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+(TEX_COUNT+1)*48] = record*TEX_COUNT+struct.pack('<I', 0x80010D50)+bytes(44)
    assert TEX+(TEX_COUNT+1)*48 <= PRIVATE
    private = b''.join(blobs)+bytes(camera_base-at)+camera
    assert PRIVATE+len(private) <= OLD, hex(PRIVATE+len(private))
    prefix[PRIVATE-BASE:PRIVATE-BASE+len(private)] = private
    full = prefix+body
    assert BASE+len(full) <= PACKAGE_LIMIT, hex(BASE+len(full))
    slots = {0x80052F10: update, 0x80052F44: d.labels['draw'], 0x80052F78: a.labels['stub'],
             0x80055F98: a.labels['init'], 0x8004F280: BASE+0x40,
             0x80052E50: BASE, 0x80052E80: BASE+4, 0x80052EB0: BASE+0xC, 0x80052EE0: BASE+0x14,
             0x8005674C: SCALE, 0x80056750: SCALE, 0x80056754: SCALE,
             0x80013E18: 0x0C000000 | (frame >> 2) & 0x3FFFFFF, 0x80055F64: TEX}
    # type-2 nodes reuse another node's mesh, which BAG2's stage draw skips (bag1conv.expand_reused_meshes)
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[6]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[7])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:6], model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  camera_base=hex(camera_base), chart=timing, solo_ticks=creport['solo_ticks'],
                  intro_frames=struct.unpack_from('<H', paths[0])[0], stage_paths=len(paths),
                  package_bytes=len(package), sound_bytes=len(sounds), model_bytes=len(model))
    return package, slots, report


def gaso_comparison():
    """Indices of host slots whose value differs from Gas-O's (the shared added-stage list stores only
    a per-frame call per entry, so only slot 12, Main 80013E18, may differ: added_stages.heat1_call)."""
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
