"""Relocate Gas-O's BAG1 stage (ST_GAS.DFS) to the BAG2 stage-overlay ABI.

Recipe of pinky_stage.py (same API: build() -> (package, slots, report)): his BAG1 body keeps its
BAG1 load address 801E17B0 inside BAG2's stage window (801DB1B8..801F0000), exe data references
and calls move to BAG2, and the stage-object/node/character fields that differ between the
engines are rewritten, each old value asserted. Evidence: notes/gaso_port/STAGE.md and the
scripts in notes/gaso_port/research/ (stage_inventory, stage_coverage, fieldflow, calls_map,
common_tims, stage_model_nodes).

Layout (Pinky's prefix convention; the package lives in the row the integration assigns):
  BASE+0x000 timeline (28 B, Heat's)  BASE+0x040 chart (7 sections: 24 B)
  BASE+0x100 stub / init wrapper   BASE+0x500 draw wrapper
  BASE+0x700 hype, BASE+0x701 previous hype (BAG1 80068714; his stage never reads 800979D0)
  BASE+0x800 texture records (3 + terminator; BAG1 80058BD4 = per-stage table 80058F94[9])
  CAMERA_C   the shared camera.c (801DBAC0, in the zero gap before the stage bonus bridge 801E1780)
  801E17B0   his body + bss, then the private sprite routine, then the camera block: the end of the
             package, 801E94F0. Until 2026-11-23 camera.c followed the camera block; it grew to 3,596
             bytes and the package to 801EA2FC, past the per-frame draw work area (VS stage 23 bus error;
             tools/stage_overlay_limit.py).

Differences from Pinky's stage (all handled below):
  - no switch table, but five `jalr` sites on tables his code builds at run time in its bss
    (801E5510.. hype-2 state machine). Their 14 targets are relocation entries (JALR_TARGETS);
    build() re-derives them from the body and asserts the list, then asserts full coverage.
  - the dancer colour matrix column 0 (BAG1 char+0x4420/26/2C), not column 1;
  - node 16 (a 34-point type-3 list: the four floor quads that light a dancer) instead of node 2;
  - the BAG1 common sprite records 80058FF4 (kyotu00/kyotu12: smoke puffs) -> BAG2 g_HudSprites
    80055FCC, and the beat index 80068440 -> 8005F7C0.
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
OUT = ROOT/'BAG2_build/generated/gaso/stage'
SOURCE = 'STAGEE/ST_GAS.DFS'
BAG1_ID = 9

BASE, OLD = 0x801DB1B8, 0x801E17B0
DRAW, INIT = 0x801E22C8, 0x801E41E0     # BAG1 tables 80056D7C[9] / 80058FC4[9]
CODE = 0x801E1808                       # 0x58 bytes of data (light/matrix constants) precede the code
END_CODE = 0x801E5388                   # code ends; literal data (light records, UV table) follows
TEX = BASE+0x800
HYPE, HYPE_PREV = BASE+0x700, BASE+0x701
HYPE1, HYPE2 = 5000, 14999              # BAG1 15000/45000 divided by 3, as Frida/Pinky
CHART = 0x80051260                      # BAG1 USA chart table 800513DC[9]
TEX_RECORDS = 0x80058BD4                # BAG1 per-stage records 80058F94[9]: gasst1/2/3 + terminator
SPRITE1, SPRITE1_SIZE = 0x80035F10, 600  # BAG1 billboard routine, no BAG2 twin: private copy (Pinky's)
SCALE = 1536                            # BAG1 stage scale (his code also scales node 16 by 3/8 = 1536/4096)
CAMERA_C = 0x801DBAC0                   # camera.c: after the texture records, before the bonus bridge (NEW 2026-11-23)
PACKAGE_LIMIT = 0x801E9DA4              # the ported stages' package limit (heat1_stage.PACKAGE_LIMIT)

# The five indirect calls (all `jalr v0` on a table built in bss just before) and every target
# those tables can hold. Derived from the body in build() (lui/addiu code pointers); a change
# in the derivation fails the build instead of silently dropping an entry (Hamm's hype-2 crash).
JALR_SITES = (0x801E266C, 0x801E29CC, 0x801E2A2C, 0x801E2F8C, 0x801E31D0)
JALR_TARGETS = (0x801E296C, 0x801E29E4, 0x801E29EC, 0x801E2A44, 0x801E2C5C, 0x801E2ED0,
                0x801E2F48, 0x801E2FA4, 0x801E3128, 0x801E3178, 0x801E31E8, 0x801E37FC,
                0x801E3AF8, 0x801E3F30)

# BAG1 exe -> BAG2 calls not in the shared table, each checked byte for byte by
# notes/gaso_port/research/calls_map.py (exact unless noted).
CALLS = {**ov.CALLS,
         0x80019D0C: 0x80035C48,   # 84 B identical
         0x80019DC0: 0x80035CFC,   # 192 B identical except its call to 80019D60 = BAG2 80035C9C (96 B identical)
         0x8004ACCC: 0x8004588C,   # 352 B identical
         0x8004B408: 0x80047B4C,   # 88 B identical
         0x8004B50C: 0x8004613C,   # 40 B identical
         0x8004C11C: 0x80046C8C,   # Pinky P2: identical apart from its rcossin table address
         0x8004D044: 0x800482F4,   # Hamm's map; same code, only libgpu-internal data/call addresses differ
         0x800500EC: 0x8004B5CC}   # BIOS A0:2B stub (memset), 12 B identical

# Exe data BAG2 lacks at the shared REMAP addresses (evidence in STAGE.md).
COMMON_SPRITES = 0x80058FF4             # BAG1 kyotu00..view1 records (7 x 48)
BAG2_HUD_SPRITES = 0x80055FCC           # BAG2 g_HudSprites: same +0x16 / +0xA4 reads at 80019878
BEAT_INDEX, BAG2_BEAT_INDEX = 0x80068440, 0x8005F7C0

# (pc, old immediate, new immediate, why). Found by notes/gaso_port/research/fieldflow.py (CFG
# tag flow from every 800979D4 / 80069390 load); every access it lists is here or is an
# offset inside a MATRIX/VECTOR record (kept).
OBJ_MATRICES = (0x801E2454, 0x801E2504, 0x801E251C, 0x801E252C, 0x801E253C, 0x801E254C, 0x801E255C,
                0x801E256C, 0x801E257C, 0x801E30F4, 0x801E33E4, 0x801E3538, 0x801E35A8, 0x801E3654,
                0x801E3794, 0x801E39A8, 0x801E3CBC, 0x801E3D4C, 0x801E3EC0, 0x801E40B4, 0x801E4610,
                0x801E4660, 0x801E46B0, 0x801E4704, 0x801E471C, 0x801E4734)
OBJ_POSITIONS = (0x801E24B0, 0x801E24C8, 0x801E24E0, 0x801E30D0, 0x801E3570, 0x801E396C, 0x801E3D18,
                 0x801E4078, 0x801E4700, 0x801E4718, 0x801E4730)
OBJ_SCALES = (0x801E2B0C, 0x801E2B50, 0x801E2BE4, 0x801E2C28, 0x801E2CF0, 0x801E2D34, 0x801E2E6C,
              0x801E2EB0, 0x801E3454, 0x801E3484, 0x801E34B8, 0x801E3574, 0x801E36AC, 0x801E36D8,
              0x801E370C, 0x801E38C0, 0x801E3908, 0x801E3950, 0x801E3970, 0x801E3A48, 0x801E3A90,
              0x801E3AD8, 0x801E3BFC, 0x801E3C3C, 0x801E3C88, 0x801E3D1C, 0x801E3DFC, 0x801E3E3C,
              0x801E3E84, 0x801E3FE4, 0x801E4014, 0x801E4050, 0x801E407C, 0x801E4148, 0x801E4178,
              0x801E41B4, 0x801E4748, 0x801E475C, 0x801E4770)
OBJ_NODES = (0x801E21CC, 0x801E4874, 0x801E4DF4)
NODE16_MESH = (0x801E21D4, 0x801E487C, 0x801E4DFC)
FIELDS = [
    *[(pc, 0x14, 0x28, 'stage object: per-object matrices') for pc in OBJ_MATRICES],
    *[(pc, 0x18, 0x2C, 'stage object: positions') for pc in OBJ_POSITIONS],
    *[(pc, 0x1C, 0x30, 'stage object: scales') for pc in OBJ_SCALES],
    *[(pc, 0x0C, 0x20, 'stage object: nodes') for pc in OBJ_NODES],
    *[(pc, 0x10DC, 16*0xB0+0x8C, 'node 16 mesh pointer (BAG1 0x100*16+0xDC)') for pc in NODE16_MESH],
    (0x801E25D8, 0x36F4, 0x810, 'character position x (z at +8 in both: Frida 36FC -> 818)'),
    # Character colour matrix: BAG1 char+0x4420 (written by 8002A2B8), BAG2 char+0x157C
    # (SetColorMatrix at 8002C454). Column 0 = light 0 colour.
    *[(pc, old, old-0x4420+0x157C, 'character colour matrix') for pc, old in
      ((0x801E25EC, 0x4420), (0x801E25F0, 0x4426), (0x801E25F8, 0x442C),
       (0x801E25FC, 0x4420), (0x801E2600, 0x4426), (0x801E2604, 0x442C))],
]
NOT_ADDRESSES = set()                   # no lui/lo constant pairs that are not addresses


def source(path=SOURCE):
    return f.kids((f.BAG1/path).read_bytes())


def dbi_body():
    """(body+bss bytes, code/data size, bss size) of his DBI_ child."""
    dbi = source()[0]
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12+size])
    body += bytes(bss+(-size-bss) % 4)           # size is 0x3D4A: bss ends word-aligned at 801E5D50
    return body, size, bss


def jalr_targets(body):
    """Every code address his body forms with lui/addiu (stored into the bss call tables), found by
    iterating the constant propagation from DRAW/INIT to a fixed point."""
    mem = ov.Mem(OLD, bytes(body)+bytes(4))
    entries = {DRAW, INIT}
    while True:
        uses, reached, _ = reloc.analyse(mem, sorted(entries), CODE, END_CODE)
        new = {a for k, pc, d, a, op in uses if k == 'pair' and CODE <= a < END_CODE} - entries
        if not new:
            return sorted(entries-{DRAW, INIT}), reached
        entries |= new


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


def build():
    report = {}
    fk = source()
    assert len(fk) == 7 and [c[:4] for c in fk[2:5]] == [b'\x10\0\0\0']*3 and fk[1][:4] == b'SEDT'
    body, size, bss = dbi_body()
    report['dbi'] = {'size': size, 'bss': bss, 'end': hex(OLD+size+bss)}
    sprite = OLD+len(body)
    for pc in JALR_SITES:
        assert struct.unpack_from('<I', body, pc-OLD)[0] == 0x0040F809, hex(pc)   # jalr v0
    jalrs = [OLD+i for i in range(CODE-OLD, END_CODE-OLD, 4)
             if (lambda w: w >> 26 == 0 and w & 63 in (8, 9) and (w >> 21) & 31 != 31)(struct.unpack_from('<I', body, i)[0])]
    assert tuple(jalrs) == JALR_SITES, [hex(a) for a in jalrs]
    targets, _ = jalr_targets(body)
    assert tuple(targets) == JALR_TARGETS, [hex(a) for a in targets]
    variables = {0x80068714: HYPE,
                 BEAT_INDEX: BAG2_BEAT_INDEX, BEAT_INDEX+1: BAG2_BEAT_INDEX+1,
                 **{TEX_RECORDS+i: TEX+i for i in range(4*48)},
                 **{COMMON_SPRITES+i: BAG2_HUD_SPRITES+i for i in range(7*48)}}
    reached = adjust(body, OLD, CODE, END_CODE, [DRAW, INIT, *JALR_TARGETS], variables, report, 'stage')
    report['stage_words_reached'] = len(reached)
    report['stage_code_words'] = (END_CODE-CODE)//4
    assert len(reached) == report['stage_code_words'], 'unanalysed code in his stage body'
    report['jalr_sites'] = [hex(a) for a in JALR_SITES]
    report['jalr_targets'] = [hex(a) for a in JALR_TARGETS]
    report['stage_call_map'] = retarget(body, OLD, CODE, END_CODE, lambda t: t, {SPRITE1: sprite})
    e = (f.BAG1/'SCUS_942.63').read_bytes()[0x800:]
    spr = bytearray(e[SPRITE1-0x80010000:SPRITE1-0x80010000+SPRITE1_SIZE])
    adjust(spr, SPRITE1, SPRITE1, SPRITE1+SPRITE1_SIZE, [SPRITE1], {}, report, 'sprite')
    report['sprite_call_map'] = retarget(spr, SPRITE1, SPRITE1, SPRITE1+SPRITE1_SIZE, lambda t: sprite+t-SPRITE1)
    for pc, old, new, why in FIELDS:
        w = struct.unpack_from('<I', body, pc-OLD)[0]
        assert w & 0xFFFF == old, (hex(pc), hex(w), why)
        struct.pack_into('<I', body, pc-OLD, (w & 0xFFFF0000) | new)
    report['fields'] = len(FIELDS)
    import frida_camera
    camera_base = sprite+len(spr)
    cb, timing = chart(); camera, frame, creport = frida_camera.build(camera_base, timing)
    # Shared camera policy (Frida/Hamm/Pinky): score-lead cap in the director, the C wrapper
    # (framing, Ready/Go, BAG1 intro and attack camera) after the block, and the director's pose
    # helper ('angle') jumping to the C one (solo floor).
    from bag1_camera_policy import score_limit_patches
    camera = bytearray(camera)
    for at, old, new in score_limit_patches('Gas-O - Stage', camera_base):
        assert camera[at-camera_base:at-camera_base+4] == old, hex(at)
        camera[at-camera_base:at-camera_base+4] = new
    c_base = CAMERA_C
    ccode, csym = camera_c(c_base, camera_base, creport)
    angle = int(creport['angle'], 16)
    struct.pack_into('<II', camera, angle-camera_base, 0x08000000 | (csym['FridaCamera_Angle'] >> 2) & 0x3FFFFFF, 0)
    frame = csym['FridaCamera_Update']
    camera = bytes(camera)
    report['camera_c'] = {'base': hex(c_base), 'bytes': len(ccode),
                          **{k: hex(v) for k, v in csym.items() if k.startswith(('FridaCamera', 'Bag1Stage'))}}
    prefix = bytearray(OLD-BASE)
    update = stage_bonus_bridge.install(prefix, BASE)
    _, tl = ov.heat_chart_timeline(); prefix[:28] = tl; prefix[0x40:0x80] = cb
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
    prefix[0x100:0x100+len(a.finish())] = a.finish()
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
    prefix[0x500:0x500+len(d.finish())] = d.finish()
    assert BASE+0x500+len(d.finish()) <= HYPE
    # Three TIM records (his ST_GAS children 2, 3, 4) and BAG2's terminator.
    record = struct.pack('<I2B4h', 0x80010D54, 0, 0, -1, -1, -1, -1)+bytes(34)
    prefix[0x800:0x800+4*48] = record*3+struct.pack('<I', 0x80010D50)+bytes(44)
    at = c_base-BASE
    if not 0x800+4*48 <= at or c_base+len(ccode) > stage_bonus_bridge.ADDRESS or any(prefix[at:at+len(ccode)]):
        raise ValueError(f'camera.c ({len(ccode)} bytes at {c_base:08X}) does not fit the free prefix gap')
    prefix[at:at+len(ccode)] = ccode
    full = prefix+body+spr+camera
    import stage_overlay_limit
    if BASE+len(full) > min(PACKAGE_LIMIT, stage_overlay_limit.LIMIT):
        raise ValueError(f'Gas-O stage package ends {BASE+len(full):08X}, past {PACKAGE_LIMIT:08X}')
    slots = {0x80052F10: update, 0x80052F44: d.labels['draw'], 0x80052F78: a.labels['stub'],
             0x80055F98: a.labels['init'], 0x8004F280: BASE+0x40,
             0x80052E50: BASE, 0x80052E80: BASE+4, 0x80052EB0: BASE+0xC, 0x80052EE0: BASE+0x14,
             0x8005674C: SCALE, 0x80056750: SCALE, 0x80056754: SCALE,
             0x80013E18: 0x0C000000 | (frame >> 2) & 0x3FFFFFF, 0x80055F64: TEX}
    model = f.conv.convert(fk[5])
    assert f.conv.M.parse_model(model)[2] == len(model)
    import build_frida_stage as bfs
    common = source('DFS1/G_COMM_E.DFS')
    heat = f.kids(f.kids(f.BAG2_BIN.read_bytes())[234])
    paths = bfs.clip_list(fk[6])
    cams = bfs.ported_camera_paths(paths[0], bfs.clip_list(common[0]), bfs.clip_list(heat[-1]))
    assert len(cams) == 28
    camblock = b''.join(struct.pack('<I', len(c))+c for c in cams)+bytes(4)
    sounds = bfs.stage_sound_bank(fk[1], heat[1])
    package = f.dfs([b'DBI_'+struct.pack('<II', len(full), 0)+full, sounds, fk[2], fk[3], fk[4], model, camblock])
    report.update(camera=creport, slots={hex(k): hex(v) for k, v in slots.items()}, bytes=len(full),
                  end=hex(BASE+len(full)), sprite=hex(sprite), camera_base=hex(camera_base), chart=timing,
                  intro_frames=struct.unpack_from('<H', paths[0])[0], stage_paths=len(paths),
                  package_bytes=len(package))
    return package, slots, report


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    package, slots, report = build()
    (OUT/'stage.dfs').write_bytes(package)
    (OUT/'stage_report.json').write_text(json.dumps(report, indent=1)+'\n')
    print(json.dumps({k: v for k, v in report.items() if k not in ('camera', 'stage_mapped', 'sprite_mapped')}, indent=1))
