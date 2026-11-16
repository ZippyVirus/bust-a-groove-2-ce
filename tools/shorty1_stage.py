"""Relocate BAG1 Shorty's stage (ST_SYOW.DFS, BAG1 stage/song id 5) to the BAG2 stage-overlay ABI.

NEW CE port tool (2026-11-09) for Shorty (1G) (roster id 34, roster stage 21). Recipe of kelly1_stage.py (same API:
build() -> (package, slots, report), same slot order), with Heat (BAG1)'s game-flow flag emulation (heat1_stage.py)
and Heat's private copy of BAG1 80036AE8. Her BAG1 body keeps its BAG1 load address 801E17B0 inside BAG2's stage
window (801DB1B8..801F0000); exe data references and calls move to BAG2; the stage-object and node fields that
differ between the engines are rewritten, each old value asserted. Evidence: notes/shorty1_port/STAGE.md; research
with tools/bag1_stage_research.py (inventory / coverage / fieldflow / calls / args SYOW).

Region: USA (user request 2026-11-08: port from the US version). ST_SYOW differs between JP and USA only in child 0
(the DBI_ stage code, a different compile); the SEDT, the thirteen TIMs, the model and the intro path are
byte-identical. The USA and JP charts are identical (USA 800513DC[5] = 800511FC, JP 8004D980[5] = 8004D7A0), so one
chart serves both of her songs.

Layout (the package lives in her roster stage row):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, +0x701 previous hype (BAG1 80068714 / 800979D0), +0x704 BAG1 game-flow flags word (80068704;
             bits 0x01 / 0x40 kept by the draw wrapper, heat1_stage's), +0x708 the beat index the wrapper saw last
  BASE+0x800 texture records: 13 + terminator (BAG1 800585A4 = per-stage table 80058F94[5]), 672 B to BASE+0xAA0.
             Kelly's layout put her private copy at +0x8F0 (room for 4 records): the copies now start after the
             records (PRIVATE), as Heat (BAG1)'s did for his 6;
  BASE+0xAA0 private copy of BAG1 80036AE8 (projected sprite, no BAG2 twin; Frida's / Heat (BAG1)'s copy), then the
             camera block + the shared camera.c, in the gap before her body
  801E17B0   her body + bss, the end of the package: 801E5C8C (below Gas-O's 801E9DA4, PACKAGE_LIMIT).

What her stage needs (each asserted below):
  - one indirect jump: the `jr v0` switch at 801E2C04 on her state byte 801E5BBD (bounded by sltiu 6) through the
    static table at the start of her body, 801E17B4 = {801E2C0C, 801E2D88, 801E2F24, 801E2F78, 801E2FD0, 801E3034}.
    The body keeps its load address, so the words stay valid; the six targets are relocation entries
    (STATIC_TARGETS). Code starts at 801E17CC; 801E17B0 is a padding word (sltu zero, zero, zero). No runtime-built
    call table (no other in-code lui pair). With DRAW, INIT and the six the analysis reaches all 3377 code words;
  - stage object (only through 800979D4 loads; no routine takes it as an argument: tools/bag1_stage_research.py args
    lists every a0..a3 access, all on her own bss struct 801E5BBC, her records or the OT): nodes +0x0C -> +0x20,
    per-object matrices +0x14 -> +0x28, positions +0x18 -> +0x2C; node 0's type +0xF0 -> +0xA0 (hide/show, as
    Frida's stage tr_node_hide / tr_node_show); nodes 12, 5, 2, 4, 3 addressed as BAG1 k*0x100 -> BAG2 k*0xB0. Each
    of those nodes then passes its +0x28 word (the node's matrix pointer) to RotMatrix 8001DED8 and RotMatrixX
    8004BF7C / ApplyMatrixSV-like 8004BA5C; BAG2 keeps that word at +0x28 (decomp model_nodes.c: the 40-byte
    transform + the +0x28 word; BAG2 Strike's own overlay at +0x1C80 does lw a1,0x28(node); jal 8001EEF8;
    lw a1,0x28(node); jal 80046AEC), so +0x28 stays;
  - BAG1 game-flow flags 80068704 (bits 0x01 = a beat passed this frame, 0x40 = the song's beat count reached; no
    other bit is tested): emulated as heat1_stage does; hype 80068714 / 800979D0 as every BAG1 stage;
  - INIT takes the stage heap in a0 and returns a0 + 0x7D00 (two 20 x 20 grids of 0x28-byte primitives, as Heat
    (BAG1)'s INIT: BAG2 80031E38 keeps v0 - a0, notes/strike1_port/STAGE.md s7);
  - no character access (no 80069390), no sound calls (her stage SEDT is replaced by the shared stage_sound_bank
    policy: ids 0x3000 x5, no effects bank, as Kelly's);
  - BAG1 exe calls: the shared table (frida_stage_ovl.CALLS, incl. 8001DED8 -> 8001EEF8 RotMatrix and 8004B4AC ->
    800460DC RotTransPers3: not the funcmap's 8004619C), plus 8004BF7C -> 80046AEC (RotMatrixX: 99 of 102 words
    identical; branch targets and the rcossin table address differ), 8004D044 -> 800482F4 (MoveImage, Kelly's/
    Gas-O's map), 8004FB2C -> 8004AE8C (20 B identical); 80036AE8 is a private copy.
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
OUT = ROOT/'BAG2_build/generated/shorty1/stage'
SOURCE = 'STAGEE/ST_SYOW.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_SYOW.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 5
STAGE_ID, ROSTER_ID = 21, 34            # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E3A58, 0x801E4C00     # BAG1 USA tables 80056D7C[5] / 80058FC4[5]
CODE = 0x801E17CC                       # after the padding word and the switch table 801E17B4..801E17CB
END_CODE = 0x801E4C90                   # the last `jr ra` is 801E4C88; light records follow
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x800585A4, 13  # BAG1 per-stage records 80058F94[5]: 13 TIMs + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copy + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
FLAGS, LAST_BEAT = BASE+0x704, BASE+0x708
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as every ported stage
CHART_TABLE, CHART = 0x800513DC, 0x800511FC   # USA table [BAG1_ID]
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D7A0   # JP table [BAG1_ID]: the same chart (asserted)
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags (writers 800219CC..80021C60)
BAG2_BEAT_INDEX = 0x8005F7C0            # g_BeatIndex (BAG1 80068440), heat1_stage
FLAG_BITS = (0x01, 0x40)                # the only bits her stage tests (asserted)
HEAP_USE = 0x7D00                       # INIT returns a0 + 0x7D00 (asserted: 801E39A0 addiu v0, a1, 0x7D00)

# BAG1 exe routine with no BAG2 twin, copied before her body (address, bytes). Its data references and calls are
# all in the shared REMAP / CALLS (asserted). Frida's / Heat (BAG1)'s copy of the same routine.
SPRITE_PROJ = 0x80036AE8, 932           # projected sprite, called once (801E2BA8)
COPIES = (SPRITE_PROJ,)

CALLS = {**ov.CALLS,
         0x8004BF7C: 0x80046AEC,   # RotMatrixX: 99 of 102 words identical (branch targets, rcossin table address)
         0x8004D044: 0x800482F4,   # MoveImage: Kelly's / Gas-O's / Hamm's map
         0x8004FB2C: 0x8004AE8C}   # 20 B identical

INDIRECT = (0x801E2C04,)                # jr v0 (the switch)
STATIC_TABLE, STATIC_COUNT = 0x801E17B4, 6
STATIC_TARGETS = (0x801E2C0C, 0x801E2D88, 0x801E2F24, 0x801E2F78, 0x801E2FD0, 0x801E3034)
SWITCH_BOUND = (0x801E2BE4, 0x2C620006)  # sltiu v0, v1, 6 before the jump

# (pc, old immediate, new immediate, why). Found by tools/bag1_stage_research.py fieldflow SYOW (CFG tag flow from
# every 800979D4 load, DRAW's a0 seeded as the object too, tags passed into callees through a0..a3); the test
# requires this set to equal what the scan finds.
OBJ_NODES = (0x801E20C0, 0x801E3124, 0x801E3170, 0x801E31C4, 0x801E31F0, 0x801E321C, 0x801E3248)
NODE_INDEX = ((0x801E20C8, 12), (0x801E31CC, 5), (0x801E31F8, 2), (0x801E3224, 4), (0x801E3250, 3))
NODE0_TYPE = (0x801E312C, 0x801E3178)   # sw zero / sw 1 to node 0 +0xF0 (hide / show)
OBJ_POSITIONS = (0x801E1E54, 0x801E1E70, 0x801E1E8C)
OBJ_MATRICES = (0x801E317C,)
NODE_MATRIX_READS = (0x801E20CC, 0x801E20E0, 0x801E31D0, 0x801E31DC, 0x801E31FC, 0x801E3208, 0x801E3228,
                     0x801E3234, 0x801E3254, 0x801E3260)   # lw 0x28(node): kept (same offset in BAG2)
FIELDS = [
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, k*0x100, k*0xB0, f'node {k} (BAG1 stride 0x100 -> BAG2 0xB0)') for pc, k in NODE_INDEX],
    *[(pc, 0xF0, 0xA0, 'node 0 type (BAG1 +0xF0 -> BAG2 +0xA0)') for pc in NODE0_TYPE],
    *[(pc, 0x18, 0x2C, 'stage object: positions') for pc in OBJ_POSITIONS],
    *[(pc, 0x14, 0x28, 'stage object: per-object matrices') for pc in OBJ_MATRICES],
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
    body += bytes(bss+(-size-bss) % 4)           # size 0x37FB + bss 0xCE1: ends at 801E5C8C
    return body, size, bss


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in her code other than `jr ra` (the build asserts INDIRECT)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def code_pointers(body):
    """In-code addresses her body forms with lui/addiu, iterated from DRAW/INIT/the switch targets to a fixed
    point (a runtime-built call table would show here). Returns (pointers, reached)."""
    mem = ov.Mem(OLD, bytes(body)+bytes(4))
    entries = {DRAW, INIT, *STATIC_TARGETS}
    while True:
        uses, reached, _ = reloc.analyse(mem, sorted(entries), CODE, END_CODE)
        new = {a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END_CODE} - entries
        if not new:
            return tuple(sorted(entries-{DRAW, INIT, *STATIC_TARGETS})), reached
        entries |= new


def flag_tests(body):
    """(pc of each 80068704 load, mask) for every `andi x, rt, mask` on the loaded register in the next ten words
    (801E2124's a0 is tested twice, 0x40 then 0x01). Every load must have at least one test."""
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 35 and w & 0xFFFF == BAG1_FLAGS & 0xFFFF:
            rt = (w >> 16) & 31
            found = []
            for k, n in enumerate(struct.unpack_from('<10I', body, pc-OLD+4)):
                if n >> 26 == 12 and (n >> 21) & 31 == rt:
                    found.append(n & 0xFFFF)
                if reloc.writes(n) == rt or (k and reloc.branch_info(struct.unpack_from(
                        '<I', body, pc-OLD+4*k)[0], pc+4*k)[0] in ('j', 'call')):
                    break                         # register overwritten, or past a jump's delay slot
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


def chart():
    """Her USA chart, which is the JP one too (asserted), packed as kelly1_stage packs Kelly's."""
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


def camera_c(base, camera_base, creport):
    """The shared BAG1 camera wrapper (decomp/frida_stage/readable/camera.c) compiled at `base`."""
    import bag1_stage_presentation
    return bag1_stage_presentation.compile_camera(base, camera_base, creport, OUT/'camera')


def sound_bank(fk, heat_sedt):
    """The shared policy: her stage bank (five banks, id 0x3000 each) has no 0x50xx id and nothing in BAG2 plays
    it, so stage_sound_bank supplies BAG2 Heat's effects bank 0 and BAG2's complete announcers (Kelly's case)."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(fk[1], heat_sedt)


def stage_model(fk):
    """Her model (child 15), type-2 nodes expanded (BAG2's stage draw skips them)."""
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[15]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    return model


def build():
    report = {}
    fk = source()
    assert len(fk) == 17 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:15]] == [b'\x10\0\0\0']*TEX_COUNT
    jk = jp_source()
    assert len(jk) == 17 and [i for i in range(17) if jk[i] != fk[i]] == [0], 'JP and USA differ in the DBI_ only'
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from('<I', body, 0)[0] == 0x0000002B        # sltu zero, zero, zero (padding word)
    assert struct.unpack_from(f'<{STATIC_COUNT}I', body, STATIC_TABLE-OLD) == STATIC_TARGETS
    assert STATIC_TABLE+4*STATIC_COUNT == CODE
    assert tuple(indirect_jumps(body)) == INDIRECT, 'indirect jumps: list their targets as entries (Hamm hype 2)'
    assert struct.unpack_from('<I', body, INDIRECT[0]-OLD)[0] == 0x00400008             # jr v0
    assert struct.unpack_from('<I', body, SWITCH_BOUND[0]-OLD)[0] == SWITCH_BOUND[1]
    assert struct.unpack_from('<I', body, END_CODE-8-OLD)[0] == 0x03E00008             # her last jr ra
    pointers, reached0 = code_pointers(body)
    assert pointers == (), [hex(a) for a in pointers]
    assert len(reached0) == (END_CODE-CODE)//4
    tests = flag_tests(body)
    assert {m for _, m in tests} == set(FLAG_BITS), tests
    report['flag_tests'] = [(f'{pc:08X}', hex(m)) for pc, m in tests]
    assert struct.unpack_from('<I', body, 0x801E39A0-OLD)[0] == 0x24A20000 | HEAP_USE  # INIT helper's heap use
    # Private copy before her body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, BAG1_FLAGS: FLAGS,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT, *STATIC_TARGETS], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in her stage body'
    report['static_targets'] = [hex(a) for a in STATIC_TARGETS]
    a = ExtAssembler(BASE+0x100)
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
            assert struct.unpack_from('<I', buf, pc-old)[0] >> 26 != 2, f'{old:08X}: absolute j at {pc:08X}'
        assert indirect_jumps(buf, old, old+n, old) == [], f'{old:08X}: indirect jump'
        name = f'copy_{old:08X}'
        r = adjust(buf, old, old, old+n, [old], {}, report, name)
        assert len(r) == n//4, name
        report[name+'_call_map'] = retarget(buf, old, old, old+n, lambda t, o=old: copies[o]+t-o)
        blobs.append(bytes(buf))
    for pc in NODE_MATRIX_READS:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w >> 26 == 35 and w & 0xFFFF == 0x28, (hex(pc), hex(w))
    for pc, old, new, why in FIELDS:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w & 0xFFFF == old, (hex(pc), hex(w), why)
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | new)
    report['fields'] = len(FIELDS)
    import frida_camera
    camera_base = (at+15) & ~15
    cb, timing = chart(); camera, frame, creport = frida_camera.build(camera_base, timing)
    # Shared camera policy (Frida/Hamm/Pinky/Gas-O/Heat (BAG1)/Kelly (BAG1)): score-lead cap in the director, the C
    # wrapper (framing, Ready/Go, BAG1 intro, attack camera, BAG1 Fever/win/lose shots through the director's kept
    # event handlers) after the block, and the director's pose helper ('angle') jumping to the C one (solo floor).
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Shorty (BAG1) - Stage', camera_base):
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
    _, tl = ov.heat_chart_timeline(); prefix[:28] = tl; prefix[0x40:0x80] = cb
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
    # Thirteen TIM records (her ST_SYOW children 2..14) and BAG2's terminator.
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
    model = stage_model(fk)
    nodes, _, _ = f.conv.M.parse_model(model)
    assert len(nodes) > max(k for _, k in NODE_INDEX), 'her code addresses nodes 0..12'
    assert nodes[0].get('type') == 1, 'node 0 is hidden/shown by writing its type (needs a mesh)'
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[16])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:15], model, camblock])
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
