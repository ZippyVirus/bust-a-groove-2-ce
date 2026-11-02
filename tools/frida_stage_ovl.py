"""frida_stage_ovl.py: Frida's BAG1 stage overlay (ST_FRIE.DFS child 0) ported to BAG2 conventions.

The port keeps her BAG1 machine code at its own BAG1 address 0x801E17B0 (inside BAG2's stage-overlay window,
which starts at 0x801DB1B8), so nothing inside it needs relocating. What changes:

  1. exe data references (lui/lo pairs, found by control-flow-aware constant propagation, reloc.py) are moved
     to the BAG2 addresses in REMAP (evidence per row);
  2. exe calls are retargeted (CALLS); two have no BAG2 equivalent and are handled in the hook block:
       BAG1 0x80034F40 (SFX on a fixed voice slot) -> sfx_slot wrapper -> BAG2 0x8002D230 (first free slot)
       BAG1 0x80036AE8 (projected sprite)          -> a relocated copy of BAG1's own function in the hook block
  3. struct differences:
       stage object  BAG1 +0x0C nodes / +0x14 matrices / +0x18 positions  ->  BAG2 +0x20 / +0x28 / +0x2C
       nodes         BAG1 0x100 bytes, type +0xF0                          ->  BAG2 0xB0 bytes, type +0xA0
                     (the three node-index sites go through trampolines that multiply by 0xB0)
       characters    BAG1 +0x36F4 / +0x36FC (x / z)                        ->  BAG2 +0x810 / +0x818
  4. BAG1 state BAG2 lacks: the crowd "hype" level 0/1/2 (BAG1 0x80068714, raised when the leading score
     reaches 15000 / 45000) and its previous-frame copy (BAG1 0x800979D0) become two bytes in the hook block,
     maintained by draw_wrap from BAG2's scores 0x8005FBE8/EC;
  5. sound ids 0x420n -> 0x500n (immediates and her id table), matching the renumbered stage SEDT.

build() -> (dbi_body, bss, tables, report): dbi_body loads at 0x801DB1B8 (hook block, zero pad, ported body).
tables = the 9 stage-0 exe slots the stage hook installs when her stage is chosen.
"""
import struct, csv, os, sys, importlib.util

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace(os.sep, '/') + '/'
sys.path.insert(0, R + 'tools')
import frida_reloc as reloc                      # noqa: E402
from frida_extasm import ExtAssembler           # noqa: E402

ST2_BASE = 0x801DB1B8          # BAG2 stage overlay load address (exe 0x80010E5C)
ST1_BASE = 0x801E17B0          # BAG1 stage overlay load address (SCUS 0x800120A4) = where her body sits
CODE_END = 0x801E4694          # her code ends here (data from 0x801E4694)
F_INIT, F_DRAW = 0x801E4624, 0x801E350C   # BAG1 exe tables 0x80058FC4[2] / 0x80056D7C[2]
SPRITE1, SPRITE1_SIZE = 0x80036AE8, 932   # BAG1 exe projected-sprite function (no BAG2 equivalent)
SFX_IDS = {0x4200 + i: 0x5000 + i for i in range(5)}
SFX_TABLE = 0x801E49B8         # her u16 sfx id table (3 entries, 0x4204/0x4203/0x4202)
# BAG1 raises hype at a leading score >= 15000 (1) and > 44999 (2) (exe 0x8001D51C). BAG2 scores about a third of
# BAG1's (over the first 40 beats: BAG1 demo CPUs 4800, BAG2 CPU Frida 1530; her whole song ends near 16500, so the
# BAG1 values gave hype 1 only at beat ~244 of 264 and never hype 2). Thresholds are BAG1's / 3.
HYPE1, HYPE2 = 5000, 14999
SCORES = 0x8005FBE8            # BAG2 P1 / P2 score words
STAGE_SCALE, BAG2_STAGE_SCALE = 1536, 1024

# BAG1 exe address range -> BAG2 address (start, end, new start). Evidence:
#   C = Confirmed (identical bytes / same code reading it / emulation), L = Likely (aligned matched functions)
REMAP = [
    (0x80051B74, 0x80053B74, 0x8004F800, 'C sin/cos table 4096 x s16, identical bytes'),
    (0x80054374, 0x80054394, 0x80052000, 'C identity MATRIX (identical 32 bytes; BAG2 stage install copies it)'),
    (0x80056D48, 0x80056D4C, 0x80052E10, 'C primitive packet pointer (frida_fx PKT_PTR)'),
    (0x800581B4, 0x800582A4, 0x80054A94, 'C stage-0 texture records; emulated loaders fill identical records'),
    (0x800613B8, 0x800613D8, 0x8005E4D0, 'C world-screen MATRIX (frida_fx WS_MATRIX)'),
    (0x800613E8, 0x80061408, 0x8005E500, 'L camera MATRIX 2 (BAG1 0x8001AA48 / BAG2 0x8001AA7C same loop)'),
    (0x8006141C, 0x80061420, 0x8005E53C, 'L camera counter (BAG1 0x800314BC / BAG2 0x8002C60C same blez test)'),
    (0x80061570, 0x80061574, 0x8005E6B4, 'L stage-lit flag (set to 1 by stage init in both: 0x80039E9C / 0x800329C4)'),
    (0x800674A4, 0x800674A8, 0x8005E7C4, 'C pause byte (frida_fx PAUSE)'),
    (0x80069148, 0x80069360, 0x800606F0, 'C light-fade block, uniform -0x8A58 (BAG1 0x8002A2B8/0x8002ACA0 vs '
                                         'BAG2 0x80022D48/0x80023504 reference every field at the same offset)'),
    (0x80069368, 0x8006936C, 0x80060CB8, 'C current light block pointer (stage draw sets it in both games)'),
    (0x80069390, 0x800693A0, 0x80060E30, 'C character table [side] stride 8 (frida_fx CHARS)'),
    (0x800774DC, 0x800774E0, 0x8006EE78, 'L frame counter (aligned votes)'),
    (0x800774E4, 0x800774E8, 0x8006EE88, 'C ordering-table pointer (frida_fx OT_PTR)'),
    (0x800774E8, 0x800774EC, 0x8006EE8C, 'C frame delta (frida_fx DT)'),
    (0x800774EC, 0x800774F0, 0x8006EE90, 'L double-buffer index (node packet slot +0xF8/+0xA8 indexed by it)'),
    (0x800979D4, 0x800979D8, 0x8008A2C8, 'C stage object pointer'),
]
# exe calls: BAG1 -> BAG2 (all byte- or opcode-identical unless noted)
CALLS = {
    0x8001DED8: 0x8001EEF8,   # RotMatrix (opcode-identical)
    0x8002A2B8: 0x80022D48,   # light-fade update (same light block fields; BAG2 adds character lighting)
    0x8002ACA0: 0x80023504,   # light set-up (same args and stores; BAG2 copies matrices with a memcpy)
    0x800350E4: 0x8002D230,   # SFX play, first free slot (same signature)
    0x8004A48C: 0x800452DC, 0x8004A5BC: 0x8004540C, 0x8004A9DC: 0x80047A2C,
    0x8004AFFC: 0x80045F4C, 0x8004B02C: 0x80045F7C, 0x8004B08C: 0x80045FDC,
    0x8004B47C: 0x800460AC,
    0x8004B4AC: 0x800460DC,   # RotTransPers3 (identical bytes; funcmap's 0x8004619C is RotTransPers4)
    0x8004BA5C: 0x8004633C, 0x8004C45C: 0x8004765C,
    0x8004FA0C: 0x8004AD9C, 0x8004FB0C: 0x8004AE6C, 0x8004FBEC: 0x8004AF6C,
    0x800500FC: 0x8004B5DC,   # rand (BIOS A0:2F)
}
IMM_PATCHES = {   # pc: (old imm, new imm, why)
    0x801E1CFC: (0x14, 0x28, 'obj matrices'), 0x801E1D64: (0x14, 0x28, 'obj matrices'),
    0x801E1D88: (0x14, 0x28, 'obj matrices'), 0x801E1DAC: (0x14, 0x28, 'obj matrices'),
    0x801E1DC0: (0x14, 0x28, 'obj matrices'), 0x801E1DE0: (0x14, 0x28, 'obj matrices'),
    0x801E1E00: (0x14, 0x28, 'obj matrices'),
    0x801E1D54: (0x18, 0x2C, 'obj positions'), 0x801E1D78: (0x18, 0x2C, 'obj positions'),
    0x801E1D9C: (0x18, 0x2C, 'obj positions'),
    0x801E2A1C: (0x36F4, 0x810, 'char x'), 0x801E2A20: (0x36FC, 0x818, 'char z'),
}
TRAMPS = {   # site: (expected words at site.., return address)
    'tr_node_hide': (0x801E2CA0, ['8c43000c', '00131200', '00431021', '08078b72', 'ac4000f0']),
    'tr_node_show': (0x801E2D68, ['8c83000c', '00131200', '00431021', '24030001', 'ac4300f0', '8c830014']),
    'tr_node_mat': (0x801E3194, ['8c50000c', '00121200', '02028021']),
}


def _load(name, path):
    s = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(s)
    s.loader.exec_module(m); return m


class Mem:
    def __init__(s, base, data): s.base, s.data = base, data
    def u32(s, a): return struct.unpack_from('<I', s.data, a - s.base)[0]


def remap(a):
    for lo, hi, new, why in REMAP:
        if lo <= a < hi: return new + (a - lo)
    return None


def kids(b):
    n = struct.unpack_from('<I', b, 4)[0]; return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def frie_body():
    f = open(R + 'extracted/BAG1_USA/STAGEE/ST_FRIE.DFS', 'rb').read()
    d = kids(f)[0]; size, bss = struct.unpack_from('<II', d, 4)
    return bytearray(d[12:12 + size]), bss


def bag1_exe():
    e = open(R + 'extracted/BAG1_USA/SCUS_942.63', 'rb').read(); return e[0x800:]


def relocate(buf, base, start, end, entries, var_map, report, name):
    """Patch lui/lo pairs in buf (loaded at base) for code [start, end) reached from entries."""
    mem = Mem(base, bytes(buf) + b'\0' * 4)
    uses, reached, states = reloc.analyse(mem, entries, start, end)
    want = {}       # lui pc -> list of (use pc, kind, old addr, new addr)
    unknown = []
    for kind, pc, defs, addr, op in uses:
        if kind == 'memoff': continue          # base formed by a pair: the pair carries the remap
        if not (0x80010000 <= addr < 0x80100000): continue
        new = var_map.get(addr, remap(addr))
        if new is None:
            if kind == 'mem' or 0x80040000 <= addr < 0x800A0000:
                unknown.append((pc, addr))
            continue
        for lui in defs: want.setdefault(lui, []).append((pc, kind, addr, new))
    fixes = 0
    for lui, us in sorted(want.items()):
        his = {((n + 0x8000) >> 16) & 0xFFFF for _, _, _, n in us}
        assert len(his) == 1, f'{name}: lui {lui:08X} feeds addresses needing different HI: {us}'
        hi = his.pop()
        w = struct.unpack_from('<I', buf, lui - base)[0]
        struct.pack_into('<I', buf, lui - base, (w & 0xFFFF0000) | hi)
        for pc, kind, old, new in us:
            w = struct.unpack_from('<I', buf, pc - base)[0]
            struct.pack_into('<I', buf, pc - base, (w & 0xFFFF0000) | (new & 0xFFFF)); fixes += 1
    report[name + '_data_refs'] = fixes
    report[name + '_lui_sites'] = len(want)
    report[name + '_unmapped'] = [f'{pc:08X}->{a:08X}' for pc, a in unknown]
    assert not unknown, f'{name}: unmapped exe data refs {report[name + "_unmapped"]}'
    return reached


def retarget_calls(buf, base, start, end, extra, report, name):
    n = 0; seen = {}
    for off in range(start - base, end - base, 4):
        w = struct.unpack_from('<I', buf, off)[0]
        if w >> 26 != 3: continue
        t = ((base + off + 4) & 0xF0000000) | (w & 0x3FFFFFF) << 2
        if base <= t < base + len(buf): continue
        new = extra.get(t, CALLS.get(t))
        assert new is not None, f'{name}: no BAG2 target for call {t:08X} at {base + off:08X}'
        struct.pack_into('<I', buf, off, 0x0C000000 | (new >> 2) & 0x3FFFFFF); n += 1
        seen[f'{t:08X}'] = f'{new:08X}'
    report[name + '_calls'] = n; report[name + '_call_map'] = seen


def hook_block(chart, timeline):
    """Assemble the BAG2-side block at ST2_BASE. Returns (bytes, labels)."""
    data = bytearray()
    lab = {}
    def put(name, b, align=4):
        while len(data) % align: data.append(0)
        lab[name] = ST2_BASE + len(data); data.extend(b)
    put('chart', chart)
    put('timeline', timeline)          # E50 counts at +0, E80 +4, EB0 +0xC, EE0 +0x14 (Heat's layout)
    put('vars', bytes(8))              # +0 hype, +1 previous hype
    lab['hype'] = lab['vars']; lab['hype_prev'] = lab['vars'] + 1
    while len(data) % 8: data.append(0)
    code_base = ST2_BASE + len(data)
    a = ExtAssembler(code_base)
    for k, v in lab.items(): a.labels[k] = v
    a.add(f'''
stub:                           # update (0x80052F10) and post-draw (0x80052F78): nothing (BAG1 had no such hooks)
    jr ra
    nop
init_wrap:                      # 0x80055F98: a0 = free memory, returns the new end (her init does the same)
    la t0, hype
    sb zero, 0(t0)
    j {F_INIT:#x}
    sb zero, 1(t0)
draw_wrap:                      # 0x80052F44 pre-draw (BAG1 called her draw at the same point of the stage draw)
    addiu sp, sp, -24
    sw ra, 16(sp)
    la t0, {SCORES:#x}
    lw t1, 0(t0)
    lw t2, 4(t0)
    nop                         # load delay: slt must see the new t2
    slt t3, t1, t2
    beq t3, zero, dw_max
    nop
    move t1, t2
dw_max:
    la t0, hype
    lbu t4, 0(t0)
    bne t1, zero, dw_lv1
    nop
    move t4, zero               # scores 0 = new song: BAG1 resets the level at song start
dw_lv1:
    slti t3, t1, {HYPE1}
    bne t3, zero, dw_lv2
    nop
    bne t4, zero, dw_lv2        # level only rises (BAG1 sets 1 or 2, never back)
    nop
    li t4, 1
dw_lv2:
    li t3, {HYPE2}
    slt t3, t3, t1
    beq t3, zero, dw_set
    nop
    li t4, 2
dw_set:
    jal {F_DRAW:#x}
    sb t4, 0(t0)
    la t0, hype
    lbu t1, 0(t0)
    lw ra, 16(sp)
    sb t1, 1(t0)                # previous = current, after her draw (BAG1 0x80037A5C)
    jr ra
    addiu sp, sp, 24
sfx_slot:                       # BAG1 0x80034F40(slot, id, a2, a3, [sp+16]) -> BAG2 0x8002D230(id, a2, a3, [sp+16])
    move a0, a1
    move a1, a2
    move a2, a3
    lw a3, 16(sp)
    j 0x8002D230
    nop
tr_node_hide:                   # from 0x801E2CA0: v0 = obj ; node[s3].type = 0 (hidden)
    lw v1, 0x20(v0)
    sll v0, s3, 1
    addu v0, v0, s3
    sll v0, v0, 2
    subu v0, v0, s3
    sll v0, v0, 4
    addu v0, v0, v1
    j 0x801E2DC8
    sw zero, 0xA0(v0)
tr_node_show:                   # from 0x801E2D68: a0 = obj ; node[s3].type = 1 ; v0 = node ; v1 = obj matrices
    lw v1, 0x20(a0)
    sll v0, s3, 1
    addu v0, v0, s3
    sll v0, v0, 2
    subu v0, v0, s3
    sll v0, v0, 4
    addu v0, v0, v1
    li v1, 1
    sw v1, 0xA0(v0)
    lw v1, 0x28(a0)
    j 0x801E2D80
    nop
tr_node_mat:                    # from 0x801E3194: v0 = obj ; s0 = &node[s2]
    lw s0, 0x20(v0)
    sll v0, s2, 1
    addu v0, v0, s2
    sll v0, v0, 2
    subu v0, v0, s2
    sll v0, v0, 4
    j 0x801E31A0
    addu s0, s0, v0
sprite:
''')
    code = a.finish()
    return bytes(data) + code, dict(a.labels)


def port_sprite(at, report):
    """Copy BAG1's projected-sprite function to `at` and port it (data refs + calls)."""
    exe = bag1_exe()
    buf = bytearray(exe[SPRITE1 - 0x80010000:SPRITE1 - 0x80010000 + SPRITE1_SIZE])
    relocate(buf, SPRITE1, SPRITE1, SPRITE1 + SPRITE1_SIZE, [SPRITE1], {}, report, 'sprite')
    retarget_calls(buf, SPRITE1, SPRITE1, SPRITE1 + SPRITE1_SIZE, {}, report, 'sprite')
    for off in range(0, len(buf), 4):           # absolute jumps inside the function would need moving
        w = struct.unpack_from('<I', buf, off)[0]
        assert w >> 26 != 2, f'sprite: absolute j at +{off:#x}'
    return bytes(buf)


def heat_chart_timeline():
    sys.path.insert(0, R + 'tools')
    fs = _load('build_frida_song', R + 'tools/build_frida_song.py')
    chart = fs.bag2_chart_both()
    b = open(R + 'extracted/USA/BUST2.BIN', 'rb').read()
    o, s = struct.unpack_from('<II', b, 8 + 8 * 234)
    d = kids(b[o:o + s])[0]
    tl = d[12 + 0x801E538C - ST2_BASE:12 + 0x801E538C - ST2_BASE + 28]
    return chart, tl


def build():
    report = {}
    chart, tl = heat_chart_timeline()
    block, lab = hook_block(chart, tl)
    sprite = port_sprite(lab['sprite'], report)
    block += sprite
    import frida_camera
    camera, camera_frame, camera_report = frida_camera.build(ST2_BASE + len(block), frozen=True)
    block += camera
    report['camera'] = camera_report
    assert ST2_BASE + len(block) <= ST1_BASE, 'hook block overlaps her body'
    body, bss = frie_body()
    # 1. data references (her two hook entries + every function they reach)
    var_map = {0x80068714: lab['hype'], 0x800979D0: lab['hype_prev']}
    reached = relocate(body, ST1_BASE, ST1_BASE + 4, CODE_END, [F_INIT, F_DRAW], var_map, report, 'body')
    report['body_code_words_reached'] = len(reached)
    report['body_code_words'] = (CODE_END - ST1_BASE - 4) // 4
    # 2. calls
    retarget_calls(body, ST1_BASE, ST1_BASE + 4, CODE_END,
                   {0x80034F40: lab['sfx_slot'], SPRITE1: lab['sprite']}, report, 'body')
    # 3. immediates
    for pc, (old, new, why) in IMM_PATCHES.items():
        w = struct.unpack_from('<I', body, pc - ST1_BASE)[0]
        assert w & 0xFFFF == old, f'{pc:08X}: {w:08x} has no imm {old:#x}'
        struct.pack_into('<I', body, pc - ST1_BASE, (w & 0xFFFF0000) | new)
    # 4. trampolines
    for name, (site, words) in TRAMPS.items():
        got = [body[site - ST1_BASE + 4 * i:site - ST1_BASE + 4 * i + 4][::-1].hex() for i in range(len(words))]
        assert got == words, f'{name}: {got} != {words}'
        struct.pack_into('<II', body, site - ST1_BASE, 0x08000000 | (lab[name] >> 2) & 0x3FFFFFF, 0)
    # 5. sound ids
    n = 0
    for off in range(4, CODE_END - ST1_BASE, 4):
        w = struct.unpack_from('<I', body, off)[0]
        if w >> 26 in (9, 13) and (w & 0xFFFF) in SFX_IDS:
            struct.pack_into('<I', body, off, (w & 0xFFFF0000) | SFX_IDS[w & 0xFFFF]); n += 1
    for k in range(3):
        o = SFX_TABLE - ST1_BASE + 2 * k; v = struct.unpack_from('<H', body, o)[0]
        assert v in SFX_IDS; struct.pack_into('<H', body, o, SFX_IDS[v]); n += 1
    report['sfx_ids'] = n
    full = block + bytes(ST1_BASE - ST2_BASE - len(block)) + bytes(body)
    tables = {
        0x80013E18: 0x0C000000 | ((camera_frame >> 2) & 0x3FFFFFF),
        0x80052F10: lab['stub'],        # update
        0x80052F44: lab['draw_wrap'],   # pre-draw
        0x80052F78: lab['stub'],        # post-draw
        0x80055F98: lab['init_wrap'],   # init
        0x8004F280: lab['chart'],       # chart
        0x80052E50: lab['timeline'], 0x80052E80: lab['timeline'] + 4,
        0x80052EB0: lab['timeline'] + 0xC, 0x80052EE0: lab['timeline'] + 0x14,
        # stage model scale (x, y, z), read only by the stage install 0x800319AC/B4: BAG2 1024 for every stage,
        # BAG1 1536 (0x80059494). Her model, her intro camera and her overlay's world constants are in BAG1 units
        # (dancers are the same size in both games), so her stage needs 1536; restore 1024 for every other stage.
        0x8005674C: STAGE_SCALE, 0x80056750: STAGE_SCALE, 0x80056754: STAGE_SCALE,
    }
    report['hook_block_bytes'] = len(block)
    report['labels'] = {k: f'{v:08X}' for k, v in lab.items() if not k.startswith('dw_')}
    report['end'] = f'{ST2_BASE + len(full) + bss:08X}'
    return full, bss, tables, report


def dbi():
    full, bss, tables, report = build()
    return b'DBI_' + struct.pack('<II', len(full), bss) + full


if __name__ == '__main__':
    full, bss, tables, rep = build()
    import json
    print(json.dumps(rep, indent=1))
    print('tables:', {f'{k:08X}': f'{v:08X}' for k, v in tables.items()})
    print(f'DBI body {len(full)} B + bss {bss:#x}')
