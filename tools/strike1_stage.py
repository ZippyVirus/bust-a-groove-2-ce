"""Relocate BAG1 Strike's stage (ST_STRI.DFS, BAG1 stage/song id 1) to the BAG2 stage-overlay ABI.

Recipe of heat1_stage.py / gaso_stage.py (same API: build() -> (package, slots, report)): his BAG1
body keeps its BAG1 load address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000), exe data
references and calls move to BAG2. Evidence: notes/strike1_port/STAGE.md and the scripts in
notes/strike1_port/research/ (stage_inventory, stage_region_diff, stage_region_compare, stage_coverage,
fieldflow, calls_map, sound_banks, stage_tims, common_sprites).

Region (user decision 2026-11-02: Japanese song and model). ST_STRI differs between JP and USA only in
child 0, the DBI_ stage code; SEDT, the three TIMs, the model and the camera path are byte-identical.
The two DBI_ bodies are different compiles of the same source (JP loads stages at 801DCDF8 and
references JP exe addresses; USA loads at 801E17B0): the same 13 functions in the same order with the
same call graph, constants, struct offsets and byte-identical literal data (591 B); only register
allocation, scheduling, address materialisation and the bss order differ (stage_region_compare.py).
So the USA body is ported (the shared REMAP/CALLS are keyed on the USA exe) and behaves as the JP one.
The chart is the JP one (the song is BAG1 JP DANCEXA1.XA channel 1): JP table 8004D980[1] = 8004D748.

Layout (Pinky's/Gas-O's prefix convention; the package lives in archive row 508):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart (10 sections: 30 B)
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714 / 800979D0; his draw compares them)
  BASE+0x800 texture records (3 + terminator; BAG1 800580F4 = per-stage table 80058F94[1])
  BASE+0x8C0 private copy of BAG1 80035A30 (billboard + world matrix, as Heat (BAG1)), then the
             camera block + the shared camera.c (in the gap before his body, as heat1_stage)
  801E17B0   his body + bss, the end of the package: 801E36D0 (below Gas-O's 801E9DA4, the
             PACKAGE_LIMIT of docs/PORTING_BAG1.md: the VS loading stack lives above it).

What his stage needs (all handled below, each asserted):
  - no indirect calls, no switch table, no in-code pointers: DRAW + INIT reach every code word;
  - no stage-object, node or character access at all (fieldflow finds no 800979D4/80069390 load), so
    there are no struct rewrites; no BAG1 game-flow flags (80068704) and no beat index;
  - no sound calls (his SEDT bank 0x4100..0x4102 is played only by the BAG1 exe, which swaps some
    dancers' move sounds for it on stage 1 (BAG1 80031AE0..80031BF4); BAG2 has no such path);
  - BAG1 common sprite records 80058FF4 (smoke puffs, +0x16 tpage / +0xA4 CLUT) -> BAG2 g_HudSprites
    80055FCC, as Gas-O; record 1's runtime pixel rect (+0x28/+0x2A, a VRAM MoveImage animation) is
    filled by BAG2's loader too (TimTable_LoadCore 8002FF80 via 80032884);
  - one BAG1 exe routine without a BAG2 twin, 80035A30, is a private copy (Heat (BAG1)'s);
  - 8004D044 (MoveImage) -> BAG2 800482F4 (Gas-O's map).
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
OUT = ROOT/'BAG2_build/generated/strike1/stage'
SOURCE = 'STAGEE/ST_STRI.DFS'
JP_SOURCE = ROOT/'extracted/BAG1_JPN/STAGE/ST_STRI.DFS'
JP_EXE = ROOT/'extracted/BAG1_JPN/SLPS_012.32'
BAG1_ID = 1
STAGE_ID, ROW, NATIVE_ID, MARKER, XA_TRACK = 18, 508, 24, 0x92, 17   # documented, not used by the bytes

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E25DC, 0x801E2810     # BAG1 USA tables 80056D7C[1] / 80058FC4[1]
CODE = 0x801E17B4                       # 801E17B0 is a zero word; first function 801E17B4 (texture anim)
END_CODE = 0x801E286C                   # code ends; light records and the sprite UV table follow
JP_BASE, JP_DRAW, JP_INIT, JP_END_CODE = 0x801DCDF8, 0x801DDC60, 0x801DDED8, 0x801DDF3C  # JP 80052AA8[1] / 80054CDC[1]
TEX = BASE+0x800
TEX_RECORDS, TEX_COUNT = 0x800580F4, 3  # BAG1 per-stage records 80058F94[1]: 3 TIMs + terminator
PRIVATE = TEX+(TEX_COUNT+1)*48          # copy + camera, in the gap before OLD
PACKAGE_LIMIT = 0x801E9DA4              # Gas-O's end: nothing above it is proven safe in VS
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as Frida/Pinky/Gas-O/Heat (BAG1)
JP_CHART_TABLE, JP_CHART = 0x8004D980, 0x8004D748   # JP table [BAG1_ID]; USA 800513DC[1] = 800511A4
SCALE = 1536                            # BAG1 stage scale vector 80059494 (1536, 1536, 1536), all stages
COMMON_SPRITES = 0x80058FF4             # BAG1 kyotu00..view1 records (7 x 48)
BAG2_HUD_SPRITES = 0x80055FCC           # BAG2 g_HudSprites (Gas-O: same +0x16 / +0xA4 reads at 80019878)
BAG1_FLAGS = 0x80068704                 # BAG1 game-flow flags: his stage never reads them (asserted)

# BAG1 exe routine with no BAG2 twin, copied before his body (address, bytes); its data references
# and calls are all in the shared REMAP / CALLS (asserted). Heat (BAG1)'s copy of the same routine.
SPRITE_WORLD = 0x80035A30, 628          # billboard + world matrix (BAG2 8002DB48 rescales the size)
COPIES = (SPRITE_WORLD,)

# BAG1 exe -> BAG2 calls not in the shared table, checked by notes/strike1_port/research/calls_map.py
# and tools/test_strike1_stage.py.
CALLS = {**ov.CALLS,
         0x8004D044: 0x800482F4}   # MoveImage: Gas-O's/Hamm's map (same code, libgpu-internal addresses differ)

# Every runtime-built call target (none: no jalr, no in-code pointer; build() re-derives and asserts).
JALR_TARGETS = ()
FIELDS = []                             # no stage-object/node/character access (fieldflow: empty)
NOT_ADDRESSES = set()                   # no lui/lo constant pairs inside 80010000..80100000 that are not addresses


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def jp_source():
    return f.kids(JP_SOURCE.read_bytes())


def dbi_body():
    """(body+bss bytes, code/data size, bss size) of his USA DBI_ child."""
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)           # size 0x130B + bss 0xC13: ends at 801E36CE, word-aligned 801E36D0
    return body, size, bss


def indirect_jumps(body, lo=CODE, hi=END_CODE, base=OLD):
    """Every jr/jalr in his code other than `jr ra` (none: the build asserts the empty list)."""
    out = []
    for pc in range(lo, hi, 4):
        w = struct.unpack_from('<I', body, pc-base)[0]
        if w >> 26 == 0 and w & 63 in (8, 9) and not (w & 63 == 8 and (w >> 21) & 31 == 31):
            out.append(pc)
    return out


def jalr_targets(body):
    """Every code address his body forms with lui/addiu (a runtime-built call table would show here),
    iterated from DRAW/INIT to a fixed point as gaso_stage.jalr_targets. Returns (targets, reached)."""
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


def chart():
    """His JP chart (the song is the JP DANCEXA1 channel 1), packed as heat1_stage packs Heat's USA one."""
    e = JP_EXE.read_bytes()
    taddr = struct.unpack_from('<I', e, 0x18)[0]
    off = lambda a: a-taddr+0x800
    assert struct.unpack_from('<I', e, off(JP_CHART_TABLE+4*BAG1_ID))[0] == JP_CHART
    a = off(JP_CHART)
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
    """The shared policy: his only effects bank (0x4100..0x4102) has no 0x50xx id and nothing in BAG2
    plays it, so stage_sound_bank supplies BAG2 Heat's effects bank 0 and BAG2's complete announcers."""
    import build_frida_stage as bfs
    return bfs.stage_sound_bank(fk[1], heat_sedt)


def build():
    report = {}
    fk = source()
    assert len(fk) == 7 and fk[1][:4] == b'SEDT' and [c[:4] for c in fk[2:5]] == [b'\x10\0\0\0']*3
    jk = jp_source()
    assert len(jk) == 7 and jk[1:] == fk[1:] and jk[0] != fk[0], 'JP and USA differ only in the DBI_'
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    assert struct.unpack_from("<I", body, 0)[0] == 0x00000027        # nor zero, zero, zero (padding word)
    assert indirect_jumps(body) == [], 'indirect jumps: list their targets as entries (Hamm hype 2)'
    targets, reached0 = jalr_targets(body)
    assert targets == JALR_TARGETS, [hex(a) for a in targets]
    assert len(reached0) == (END_CODE-CODE)//4
    assert flag_tests(body) == [], 'his stage reads BAG1 game-flow flags: emulate them as heat1_stage'
    # Private copy before his body.
    at = PRIVATE; copies = {}
    for old, n in COPIES:
        copies[old] = at; at += n
    variables = {0x80068714: HYPE, 0x800979D0: HYPE_PREV,
                 **{TEX_RECORDS+i: TEX+i for i in range((TEX_COUNT+1)*48)},
                 **{COMMON_SPRITES+i: BAG2_HUD_SPRITES+i for i in range(7*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT, *JALR_TARGETS], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in his stage body'
    report['jalr_targets'] = [hex(a) for a in JALR_TARGETS]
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
    for at_, old, new in score_limit_patches('Strike (BAG1) - Stage', camera_base):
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
    # Three TIM records (his ST_STRI children 2, 3, 4) and BAG2's terminator.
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
    # 30 of his 44 nodes reuse another node's mesh, which BAG2's stage draw skips (bag1conv.expand_reused_meshes)
    model = f.conv.expand_reused_meshes(f.conv.convert(fk[5]))
    assert f.conv.M.parse_model(model)[2] == len(model)
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[6])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = sound_bank(fk, heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, *fk[2:5], model, camblock])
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
