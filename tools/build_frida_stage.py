"""EXPERIMENT (frida): Frida's BAG1 stage (ST_FRIE.DFS) as a clone of BAG2 Heat's stage entry 234.

Data (retail-derived, only in the generated BUST2.BIN): `stage_entry()` = a DFS_ with entry 234's child layout
  DBI_   stage overlay (see OVERLAY below), loaded at 0x801DB1B8
  SEDT   her BAG1 effects bank (0x420n -> 0x500n), plus BAG2 Heat's native announcer banks
  TIM x9 her 4 TIMs (slots 0-3; the model uses 0 and 1) + 5 CLUT-only fillers so the 9 texture records of stage 0
         (exe 0x80055F64[0] = 0x80054A94) stay valid without touching other VRAM
  model  ST_FRIE child 6 converted by tools/bag1conv.py
  cams   camera-path list: her intro (path 0), BAG1's 21 shared paths, then six safe fallback slots
build_frida_model.py appends it as TOC row 41 (a byte-identical copy of row 33; build_frida_slot.py points the
extra-animation reference at 33).

Code (this script -> patches/experimental/frida_stage/frida_stage_exe.patch): the stage-entry read at exe
0x800341C0 (scene loader state 4: a0 = 0x80056958[stage byte 0x8008A308]) calls frida_stage. For stage 0 with
player 2 = costume 2 (0x8008A319 & 0xE0 == 0x40, i.e. Frida as the opponent) it loads row 41 and points the
nine stage-0 hook slots (update / pre-draw / post-draw / init / chart / clip groups + 3 timelines) and the
stage scale at the clone's
overlay; otherwise it restores Heat's values. Then it tail-jumps to the loader 0x8001F5E8.

OVERLAY: tools/frida_stage_ovl.py - her BAG1 stage code ported to BAG2 (hook block at 0x801DB1B8 with her chart,
Heat's clip-group/timeline block and wrappers; her BAG1 body unrelocated at 0x801E17B0). The hook also sets the
stage model scale 0x8005674C/50/54 to BAG1's 1536 (BAG2 uses 1024 for every stage; restored otherwise).
"""
from pathlib import Path
import importlib.util
import struct
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
BIN = ROOT / 'extracted/USA/BUST2.BIN'
EXE = ROOT / 'extracted/USA/SLUS_011.59'
FRIE = ROOT / 'extracted/BAG1_USA/STAGEE/ST_FRIE.DFS'
OUT = ROOT / 'patches/experimental/frida_stage/frida_stage_exe.patch'

ROW = 41                      # TOC row for the clone (= build_frida_model.FRIDA_ENTRIES['stage'])
HEAT_ST = 234                 # exe 0x80056958[0]
ST2_BASE = 0x801DB1B8         # BAG2 stage overlay base
TEX_SLOTS = 9                 # stage-0 texture records
SFX_MAP = {0x3000: 0x4000, **{0x4200 + i: 0x5000 + i for i in range(5)}}
SLOTS = [0x80052F10, 0x80052F44, 0x80052F78, 0x80055F98, 0x8004F280,       # update, pre-draw, post-draw, init, chart
         0x80052E50, 0x80052E80, 0x80052EB0, 0x80052EE0,                    # clip groups, timelines (stage 0 entry)
         0x8005674C, 0x80056750, 0x80056754,
         0x80013E18]             # camera/matrix update call, restored for every other stage
HOOK_AT = 0x800341C0
HELPER = 0x80018818           # dead exe function 0x800187B0..0x80018998; 0x800187B0.. is build_frida_cpu's
HELPER_END = 0x80018998
LOADER = 0x8001F5E8


def _load(name, path):
    s = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(s)
    s.loader.exec_module(m)
    return m


def u32(b, o): return struct.unpack_from('<I', b, o)[0]


def kids(b):
    n = u32(b, 4)
    return [b[o:o + s] for o, s in struct.iter_unpack('<II', b[8:8 + 8 * n])]


def dfs(children):
    head = 8 + 8 * len(children)
    table, p = [], head
    for c in children:
        p = (p + 3) & ~3
        table.append((p, len(c)))
        p += len(c)
    out = bytearray(b'DFS_' + struct.pack('<I', len(children)) + b''.join(struct.pack('<II', *t) for t in table))
    for (o, _), c in zip(table, children):
        out += bytes(o - len(out)) + c
    return bytes(out) + bytes((-len(out)) % 4)


def exe_word(exe, a): return u32(exe, a - 0x80010000 + 0x800)


def entry(b, i):
    o, s = struct.unpack_from('<II', b, 8 + 8 * i)
    return b[o:o + s]


def sedt_renumber(b, idmap):
    b = bytearray(b)
    n = u32(b, 4)
    k = n // 3
    for t in struct.unpack_from(f'<{n}I', b, 8)[2 * k:]:
        for j in range(u32(b, t)):
            at = t + 4 + 8 * j
            struct.pack_into('<H', b, at, idmap.get(struct.unpack_from('<H', b, at)[0], struct.unpack_from('<H', b, at)[0]))
    return bytes(b)


def stage_sound_bank(frida_sedt, heat_sedt):
    """Keep Frida effects and BAG2's complete stage-intro announcer banks.

    SEDT stores parallel header/body/id-table offsets, not nested SEDTs.
    Retain complete banks so tone programs, samples and IDs stay paired.
    """
    def banks(blob):
        n = u32(blob, 4)
        assert blob[:4] == b'SEDT' and n % 3 == 0
        k = n // 3
        offsets = struct.unpack_from(f'<{n}I', blob, 8)
        result = []
        for i in range(k):
            h, b, t = offsets[i], offsets[k+i], offsets[2*k+i]
            hend = offsets[i+1] if i+1 < k else offsets[k]
            bend = offsets[k+i+1] if i+1 < k else offsets[2*k]
            tend = t + 4 + 8*u32(blob,t)
            result.append((blob[h:hend], blob[b:bend], blob[t:tend]))
        return result
    frida = banks(sedt_renumber(frida_sedt, SFX_MAP))
    heat = banks(heat_sedt)
    # Some stages (Hamm) have no effects bank: bank zero is already a BAG1
    # announcer. Select by IDs, not position, or it shadows the BAG2 announcer.
    effects = [bank for bank in frida if any(
        0x5000 <= struct.unpack_from('<H',bank[2],4+i*8)[0] < 0x5100
        for i in range(u32(bank[2],0)))]
    # Host stage zero always opens bank 0 as effects, then chooses one of the
    # remaining announcers. Keep that ABI even when BAG1 has no effects bank.
    selected = (effects or [heat[0]]) + heat[1:]
    parts = [bank[column] for column in range(3) for bank in selected]
    cursor = 8 + 12*len(selected)
    offsets = []
    for part in parts:
        offsets.append(cursor)
        cursor += len(part)
    return b'SEDT' + struct.pack('<I',len(parts)) + struct.pack(f'<{len(parts)}I',*offsets) + b''.join(parts)


def clip_list(b):
    """Length-prefixed list ({u32 size, data}..., size 0 ends) -> [data]."""
    out, p = [], 0
    while True:
        n = u32(b, p)
        p += 4
        if n == 0:
            return out
        out.append(b[p:p + n])
        p += n


def ported_camera_paths(intro, common, native):
    """BAG1 dance camera ABI at 0..21, BAG2 end/event ABI at 22..27.

    Match result camera 8001525C selects 24..26 and requests speed -1024
    (one quarter of a path frame per game frame). Repeating BAG1's final
    240-frame dance path there imposed a 16-second result wait. Native Heat
    has purpose-built 60-frame result paths instead.
    """
    assert len(common) == 21 and len(native) == 28
    assert all(struct.unpack_from('<H',c)[0] == 60 for c in native[24:27])
    return [intro] + common + native[22:28]


def stage_entry():
    """The clone DFS for TOC row ROW, plus the stage-0 slot values it needs."""
    conv = _load('bag1conv', ROOT / 'tools/bag1conv.py')
    b, exe, fk = BIN.read_bytes(), EXE.read_bytes(), kids(FRIE.read_bytes())
    hk = kids(entry(b, HEAT_ST))
    model = conv.convert(fk[6])
    assert conv.M.parse_model(model)[2] == len(model)
    common = kids((ROOT / 'extracted/BAG1_USA/DFS1/G_COMM_E.DFS').read_bytes())
    paths = clip_list(common[0])
    assert len(paths) == 21
    cams = ported_camera_paths(clip_list(fk[7])[0], paths, clip_list(hk[-1]))
    camblock = b''.join(struct.pack('<I', len(c)) + c for c in cams) + struct.pack('<I', 0)
    tims = list(fk[2:6])
    flags = u32(tims[0], 4)
    assert flags & 8
    L, cx, cy, cw, ch = struct.unpack_from('<I4H', tims[0], 8)
    row = tims[0][20:20 + 2 * cw]
    filler = struct.pack('<II', 0x10, 8) + struct.pack('<I4H', 12 + len(row), cx, cy, cw, 1) + row + \
        struct.pack('<I4H', 12, 0, 0, 0, 0)
    tims += [filler] * (TEX_SLOTS - len(tims))
    import frida_stage_ovl
    full, bss, tables, _ = frida_stage_ovl.build()
    dbi = b'DBI_' + struct.pack('<II', len(full), bss) + full
    vals = [tables[a] for a in SLOTS]
    clone = dfs([dbi, stage_sound_bank(fk[1], hk[1])] + tims + [model, camblock])
    ck = kids(clone)
    assert ck[0][:4] == b'DBI_' and ck[1][:4] == b'SEDT' and all(u32(t, 0) == 0x10 for t in ck[2:11])
    return clone, vals


CODE_MAX = 0x68                # helper code; the three word tables follow at HELPER + CODE_MAX


def helper(frida_vals, heat_vals):
    from build_debug_menu import Assembler
    n = len(SLOTS)
    slots, fri, hot = (HELPER + CODE_MAX + 4 * n * k for k in range(3))
    a = Assembler(HELPER)
    a.add(f'''
    frida_stage:                  # a0 = Heat's stage entry (0x80056958[stage]), a1 = load buffer; ra -> 0x800341C8
        lui t0, 0x8009
        lbu t1, -0x5cf8(t0)       # 0x8008A308 stage byte
        lbu t2, -0x5ce7(t0)       # 0x8008A319 player 2 packed byte
        la t3, {hot}
        bne t1, zero, fs_copy
        andi t2, t2, 0xe0
        addiu t1, zero, 0x40
        bne t2, t1, fs_copy
        nop
        la t3, {fri}
        addiu a0, zero, {ROW}
    fs_copy:
        la t4, {slots}
        addiu t5, zero, {n}
    fs_loop:
        lw t6, 0(t4)
        lw t7, 0(t3)
        addiu t4, t4, 4
        addiu t3, t3, 4
        addiu t5, t5, -1
        bne t5, zero, fs_loop
        sw t7, 0(t6)
        j {LOADER}
        nop
''')
    code = a.finish()
    assert len(code) <= CODE_MAX, len(code)
    data = b''.join(struct.pack(f'<{n}I', *t) for t in (SLOTS, frida_vals, heat_vals))
    return code + bytes(CODE_MAX - len(code)) + data, a.labels


def main():
    sys.path.insert(0, str(ROOT / 'tools'))
    exe = EXE.read_bytes()
    _, vals = stage_entry()
    heat = [exe_word(exe, s) for s in SLOTS]
    code, labels = helper(vals, heat)
    assert HELPER + len(code) <= HELPER_END, 'helper too large'
    off = lambda a: a - 0x80010000 + 0x800
    jal = lambda t: struct.pack('<I', 0x0C000000 | (t >> 2) & 0x3FFFFFF)
    lines = []
    old = exe[off(HELPER):off(HELPER) + len(code)]
    for k in range(0, len(code), 32):
        lines.append(f'@0x{off(HELPER) + k:X}: {old[k:k + 32].hex(" ")} -> {code[k:k + 32].hex(" ")} ; frida_stage {HELPER + k:08X}')
    o = off(HOOK_AT)
    assert exe[o:o + 12] == bytes.fromhex('00006494' '7a7d000c' '00000000'), exe[o:o + 12].hex()
    new = jal(labels['frida_stage']) + bytes.fromhex('00006494') + bytes(4)
    lines.append(f'@0x{o:X}: {exe[o:o + 12].hex(" ")} -> {new.hex(" ")} ; {HOOK_AT:08X} jal frida_stage; '
                 'delay: lhu a0, 0(v1) (Heat entry); nop (the helper tail-jumps to the loader)')
    head = ['# name: EXPERIMENT Frida stage (exe)', '# region: USA', '# file: SLUS_011.59',
            '# description: Stage 0 with player 2 = costume 2 (Frida) loads her BAG1 stage (TOC row 41) and points the',
            '#  stage-0 hook slots at it; otherwise Heat\'s values are restored. Generated by tools/build_frida_stage.py.',
            '# tested: see notes/FRIDA_PORT_RESEARCH.md section 11']
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text('\n'.join(head + lines) + '\n')
    print(f'Frida stage: helper {len(code)} B at {HELPER:08X}; slots {[hex(v) for v in vals]} -> {OUT}')


if __name__ == '__main__':
    main()
