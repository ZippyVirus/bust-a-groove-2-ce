"""Relocate BAG1 Heat's stage (ST_HEAT.DFS, BAG1 stage 0) to the BAG2 stage-overlay ABI.

Recipe of gaso_stage.py / pinky_stage.py (same API: build() -> (package, slots, report)): his BAG1
body keeps its BAG1 load address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000), exe data
references and calls move to BAG2, and the stage-object/node fields that differ between the engines
are rewritten, each old value asserted. Evidence: notes/heat1_port/STAGE.md and the scripts in
notes/heat1_port/research/ (stage_inventory, stage_coverage, fieldflow, calls_map, stage_model_nodes,
stage_tims, sound_banks, exe_xrefs).

Layout (Pinky's/Gas-O's prefix convention; the package lives in the row the integration assigns):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart (8 sections: 26 B)
  BASE+0x100 stub / init wrapper / fixed-slot SFX wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714 / 800979D0)
  BASE+0x704 BAG1 game-flow flags word (80068704; bits 0x01 and 0x40 kept by the draw wrapper)
  BASE+0x708 the beat index the draw wrapper saw last (halfword)
  BASE+0x800 texture records (6 + terminator; BAG1 80057FA4 = per-stage table 80058F94[0])
  BASE+0x950 private copies of three BAG1 exe routines BAG2 lacks, then the camera block + the
             shared camera.c (in the gap before his body, which keeps its BAG1 address)
  801E17B0   his body + bss, the end of the package: 801E6944. A package must stay at or below
             Gas-O's end 801E9DA4: during the VS loading screen a call stack lives at about
             801EAD00..801EAEE0 inside the stage window (docs/PORTING_BAG1.md).

Differences from Gas-O's stage (all handled below):
  - no indirect calls or switch tables at all: DRAW + INIT reach every code word (asserted);
  - no stage-object matrix/position/scale and no character access: only the node list (+0x0C) and
    node 4's mesh pointer (a 76-point type-3 list: 64 floor/light points + 12 light-object anchors);
  - he reads BAG1's game-flow flags 80068704 (bit 0 = a beat passed this frame, bit 0x40 = the
    song's beat count was reached) which BAG2 does not have: the draw wrapper keeps both bits in a
    private word from BAG2's beat index 8005F7C0 and the chart's beat count;
  - one sound (bank-0 id 0x4000, BAG1 fixed-slot player 80034F40): id -> 0x5000 (BAG2's stage
    effects ids) in the code and in his SEDT before the shared stage_sound_bank, player -> a
    wrapper onto BAG2's first-free-slot 8002D230 (Frida's sfx_slot);
  - three BAG1 exe routines without a BAG2 twin are private copies (as Pinky's/Gas-O's billboard):
    80035A30 (billboard with the world matrix set), 80036AE8 (projected sprite, Frida's copy) and
    8004A86C (libgte LoadAverageShort12: BAG2 links none; its in-game twins at 800120EC/80022CF4
    read MAC instead of the saturated IR and keep the pad halfword).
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
OUT = ROOT/'BAG2_build/generated/heat1/stage'
SOURCE = 'STAGEE/ST_HEAT.DFS'
BAG1_ID = 0
STAGE_ID, ROW, NATIVE_ID = 17, 230, 23  # integration's assignment (documented, not used by the bytes)

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E358C, 0x801E4698     # BAG1 tables 80056D7C[0] / 80058FC4[0]
CODE = 0x801E17B4                       # 801E17B0 is a zero word (xor zero); first function 801E17B4
END_CODE = 0x801E48F0                   # code ends; light records / primitive templates follow
TEX = BASE+0x800
PRIVATE = TEX+7*48                      # copies + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
FLAGS, LAST_BEAT = BASE+0x704, BASE+0x708
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as Frida/Pinky/Gas-O
CHART = 0x8005118C                      # BAG1 USA chart table 800513DC[0]
TEX_RECORDS, TEX_COUNT = 0x80057FA4, 6  # BAG1 per-stage records 80058F94[0]: 6 TIMs + terminator
SCALE = 1536                            # BAG1 stage scale (BAG1 80059494)
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags (writers 800219CC..80021C60)
BAG2_BEAT_INDEX = 0x8005F7C0            # g_BeatIndex (BAG1 80068440)
FLAG_BITS = (0x01, 0x40)                # the only bits his stage tests (asserted in build())

# BAG1 exe routines with no BAG2 twin, copied after his bss (address, bytes). None has an absolute
# `j`; their data references and calls are all in the shared REMAP / CALLS (asserted).
SPRITE_WORLD = 0x80035A30, 628          # billboard + world matrix (BAG2 8002DB48 rescales the size)
SPRITE_PROJ = 0x80036AE8, 932           # projected sprite (Frida's private copy, frida_stage_ovl)
AVERAGE = 0x8004A86C, 136               # LoadAverageShort12 (pure GTE, no data, no calls)
COPIES = (SPRITE_WORLD, SPRITE_PROJ, AVERAGE)

# BAG1 fixed-slot SFX player (slot, id, a2, a3, [sp+16]) -> BAG2 first-free-slot player (id, a2, a3,
# [sp+16]) through the wrapper (frida_stage_ovl.hook_block sfx_slot, runtime-tested on Frida).
SFX_FIXED, BAG2_SFX = 0x80034F40, 0x8002D230
SFX_IDS = {0x4000: 0x5000}              # his bank-0 effect -> BAG2 stage-effects id space (0x50xx)
SFX_SITES = ((0x801E2234, 0x4000),)     # addiu a1, zero, 0x4000 before the only 80034F40 call

# BAG1 exe -> BAG2 calls not in the shared table, each checked by notes/heat1_port/research/calls_map.py
# and tools/test_heat1_stage.py.
CALLS = {**ov.CALLS,
         0x8001E1A4: 0x8001F278,   # 476 B, identical once s0<->s2 are swapped and one delay-slot move undone
         0x8004B56C: 0x8004619C}   # RotTransPers4, 120 B identical

# (pc, old immediate, new immediate, why). Found by notes/heat1_port/research/fieldflow.py (CFG tag
# flow from every 800979D4 load); the test requires the set to equal what the scan finds.
NODE4 = 4*0xB0+0x8C                     # BAG2 node stride 0xB0, mesh pointer +0x8C
FIELDS = [
    (0x801E1920, 0x0C, 0x20, 'stage object: nodes (light-object routine 801E18CC)'),
    (0x801E1928, 0x4DC, NODE4, 'node 4 mesh pointer (BAG1 0x100*4+0xDC), light-object anchors 64..75'),
    (0x801E470C, 0x0C, 0x20, 'stage object: nodes (INIT)'),
    (0x801E4714, 0x4DC, NODE4, 'node 4 mesh pointer (BAG1 0x100*4+0xDC), floor points 0..63'),
]
NOT_ADDRESSES = set()                   # no lui/lo constant pairs that are not addresses


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def dbi_body():
    """(body+bss bytes, code/data size, bss size) of his DBI_ child."""
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)           # size 0x3279 + bss 0x1F1B: ends at 801E6944
    return body, size, bss


def indirect_jumps(body):
    """Every jr/jalr in his code other than `jr ra` (none: the build asserts the empty list)."""
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def code_pointers(body):
    """In-code addresses his body forms with lui/addiu (a runtime-built call table would show here;
    the fixed point of Gas-O's jalr_targets). Returns (pointers, reached) from DRAW + INIT."""
    mem = ov.Mem(OLD, bytes(body)+bytes(4))
    uses, reached, _ = reloc.analyse(mem, [DRAW, INIT], CODE, END_CODE)
    return sorted({a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END_CODE}), reached


def flag_tests(body):
    """(pc of each 80068704 load, andi mask after it) - only bits 0x01 and 0x40 are tested."""
    out = []
    for pc in range(CODE, END_CODE, 4):
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        if w >> 26 == 35 and w & 0xFFFF == BAG1_FLAGS & 0xFFFF:
            nxt = struct.unpack_from('<I', body, pc-OLD+8)[0]
            assert nxt >> 26 == 12 and (nxt >> 21) & 31 == (w >> 16) & 31, hex(pc)
            out.append((pc, nxt & 0xFFFF))
    return out


def chart():
    e = (f.BAG1/'SCUS_942.63').read_bytes(); a = CHART-0x80010000+0x800
    start, frames, beats = struct.unpack_from('<3H', e, a); a += 6; sections = []
    while (v := struct.unpack_from('<H', e, a)[0]) != 65535:
        sections.append((v & 255, v >> 8)); a += 2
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
    """His effects bank (id 0x4000 -> 0x5000) + BAG2's complete announcers, by the shared policy."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(bfs.sedt_renumber(fk[1], SFX_IDS), heat_sedt)


def build():
    report = {}
    fk = source()
    assert len(fk) == 10 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:8]] == [b'\x10\0\0\0']*6
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from('<I', body, 0)[0] == 0x00000026        # xor zero, zero, zero (padding)
    assert indirect_jumps(body) == [], 'indirect jumps: list their targets as entries (Hamm hype 2)'
    pointers, reached0 = code_pointers(body)
    assert pointers == [], [hex(a) for a in pointers]
    assert len(reached0) == (END_CODE-CODE)//4
    tests = flag_tests(body)
    assert {m for _, m in tests} <= set(FLAG_BITS), tests
    report['flag_tests'] = {f'{pc:08X}': hex(m) for pc, m in tests}
    # Private copies before his body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV, BAG1_FLAGS: FLAGS,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in his stage body'
    # SFX ids (asserted) before the calls move.
    for pc, old in SFX_SITES:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w == 0x24050000 | old, (hex(pc), hex(w))
        struct.pack_into('<I', body, pc-OLD, 0x24050000 | SFX_IDS[old])
    ids = [pc for pc in range(CODE, END_CODE, 4)
           if (lambda w: w >> 26 in (9, 13) and (w & 0xFFFF) in SFX_IDS and (w >> 21) & 31 == 0)(
               struct.unpack_from('<I', body, pc-OLD)[0])]
    assert ids == [], 'an SFX id left unrenumbered'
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
sfx:
 move a0, a1
 move a1, a2
 move a2, a3
 lw a3, 16(sp)
 j {BAG2_SFX}
 nop
''')
    stub = a.finish()
    assert BASE+0x100+len(stub) <= BASE+0x500
    report['stage_call_map'] = retarget(body, OLD, CODE, END_CODE, lambda t: t,
                                        {**copies, SFX_FIXED: a.labels['sfx']})
    e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    blobs = []
    for old, n in COPIES:
        buf = bytearray(e[old-0x80010000:old-0x80010000+n])
        for pc in range(old, old+n, 4):
            assert struct.unpack_from('<I', buf, pc-old)[0] >> 26 != 2, f'{old:08X}: absolute j at {pc:08X}'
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
    # Shared camera policy (Frida/Hamm/Pinky/Gas-O): score-lead cap in the director, the C wrapper
    # (framing, Ready/Go, BAG1 intro and attack camera) after the block, and the director's pose
    # helper ('angle') jumping to the C one (solo floor).
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at_, old, new in score_limit_patches('Heat (BAG1) - Stage', camera_base):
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
    update = stage_bonus_bridge.install(prefix, BASE)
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
    assert (FLAGS-HYPE, LAST_BEAT-HYPE) == (4, 8)
    # Six TIM records (his ST_HEAT children 2..7) and BAG2's terminator.
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+(TEX_COUNT+1)*48] = record*TEX_COUNT+struct.pack('<I', 0x80010D50)+bytes(44)
    assert 0x800+(TEX_COUNT+1)*48 <= OLD-BASE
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
    model = f.conv.convert(fk[8])
    assert f.conv.M.parse_model(model)[2] == len(model)
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[9])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:8], model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), copies={f'{k:08X}': f'{v:08X}' for k, v in copies.items()},
                  sfx=hex(a.labels['sfx']), camera_base=hex(camera_base), chart=timing,
                  intro_frames=struct.unpack_from('<H', paths[0])[0], stage_paths=len(paths),
                  package_bytes=len(package), sound_bytes=len(sounds), model_bytes=len(model))
    return package, slots, report


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    package, slots, report = build()
    (OUT/'stage.dfs').write_bytes(package)
    (OUT/'stage_report.json').write_text(json.dumps(report, indent=1)+'\n')
    print(json.dumps({k: v for k, v in report.items()
                      if k not in ('camera',) and not k.endswith('_mapped')}, indent=1))
