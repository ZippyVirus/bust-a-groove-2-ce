"""Compile BAG1 Kelly's overlay routines (decomp/kelly1/overlay/*.c) into BAG2 Kelly's overlay.

NEW CE port tool (2026-11-07) for Kelly (1G), a roster character on BAG2 Kelly (template id 4). Pinky's recipe
(tools/pinky_overlay.py): both start from the same retail overlay, BAG2 Kelly's DBI_ (rows 97 / 98, bases
801CC510 / 801D3B64), so Pinky's placement and dead-range audit apply unchanged; the hazard checks are
Heat (BAG1)'s (tools/heat1_overlay.hazards). Her slot's per-[side][id] overlay table rows copy BAG2 Kelly's, so
her routines live at BAG2 Kelly's entry points inside her own archive rows.

Placement (offsets in BAG2 Kelly's DBI_ body):
  ROUTINES  five routines at BAG2 Kelly's entry points (the exe calls them per [side][id]);
  EFFECT    all of kelly1_attack.c (code, constant data and its state, zero-initialised data that reloads
            with the overlay) over BAG2 Kelly's attack/effect code +0x1E4..+0x3DBC, which nothing reaches
            once the five are replaced: pinky_overlay.audit_dead_range() re-proves it on the bytes being
            patched (sha256-guarded) and install() refuses otherwise.
  BAG2 Kelly's HandlerA (+0x4D1C, `jr ra`) and her command lists stay; kelly1_assets repacks the lists.

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots. Evidence and the BAG1 analysis: notes/kelly1_port/OVERLAY.md.

    python tools/kelly1_overlay.py      # audit, compile both sides and print the sizes
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import pinky_overlay as P

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/kelly1/overlay'
SOURCES = ('kelly1_overlay', 'kelly1_attack', 'kelly1_hair')
EFFECT_OBJECT = 'kelly1_attack'
EFFECT_OBJECTS = ('kelly1_attack', 'kelly1_hair')   # both share the effect room
WORK = ROOT/'BAG2_build/generated/kelly1/overlay'
P1, P2 = BASES = P.BASES                   # overlay body, P1 / P2
TEX_ROWS = (97, 98)                       # BAG2 Kelly costume 1 (pinky_assets.TEX_ROWS)
BODY_SIZE = P.BODY_SIZE                   # 25068, both sides
# BAG2 Kelly's id-4 pose entry (exe 8002C128 calls +0x3AEC, 801CFFFC / 801D7650) is inside the tarot range: since
# 2026-11-10 (template_branches) her slot takes that branch, so kelly1_pose stands there and the effect room ends
# at it. Both are inside P.TAROT, which audit_dead_range still proves dead as a whole.
POSE_ENTRY = 0x3AEC
EFFECT = (P.TAROT[0], POSE_ENTRY)          # (0x1E4, 0x3AEC)
# routine -> (offset in BAG2 Kelly's overlay body, room, data sections linked after it): Pinky's placement
ROUTINES = {
    'kelly1_node_map': (0x3DBC, 0x228, ('map',)),
    'kelly1_hand': (0x3FE4, 0xA8C, ()),
    'kelly1_frame': (0x4D24, 0xF4, ()),
    'kelly1_init': (0x4E1C, 0xF0, ('init',)),
    'kelly1_attack': (0x4A70, 8, ()),
    'kelly1_pose': (POSE_ENTRY, P.TAROT[1] - POSE_ENTRY, ()),   # 0x2D0 up to the node map
}
# Entries the executable calls directly (not through a table): the id-4 pose branch 8002C128.
DIRECT_ENTRIES = {'pose (id 4, 8002C128)': POSE_ENTRY}
DIRECT_ROLES = {'pose (id 4, 8002C128)': 'kelly1_pose'}
LIVE_ENTRIES = P.LIVE_ENTRIES              # HandlerA + the five routines (exe tables at id 4)
ROLES = {'Init': 'kelly1_node_map', 'Event': 'kelly1_hand', 'HandlerB': 'kelly1_frame',
         'Setup': 'kelly1_init', 'HandlerC': 'kelly1_attack'}

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 twin, evidence).
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'SetPolyFT4',
                                            'SetSemiTrans', 'Rand')},
    'RotTransPers': (0x800460AC, 0x8004B47C, 'byte-identical (heat1_overlay, checked)'),
    'MoveImage': (0x800482F4, 0x8004D044, 'identical apart from its internal call and string address '
                  '(heat1_overlay, checked)'),
    'SquareRoot0': (0x800452DC, 0x8004A48C, 'identical apart from its table address (8005C580 -> 80059500)'),
    # kelly1_hair.c (2026-11-10): BAG2's posing helpers and the hair spring's maths
    'Pose_BlendMatrix': (0x80012140, 0x80015718, 'the blend 80012AE0 and BAG1 8001602C / 801DB5A0 call at the same '
                         'place with the same arguments (diff, notes/kelly1_port/OVERLAY.md s9)'),
    'LoadAverage12': (0x800479DC, 0x8004A7CC, 'the same calls in 80012AE0 and BAG1 8001602C (diff)'),
    'VectorNormal': (0x8004540C, 0x8004A5BC, 'masked-identical, 12/12 words (strike1_overlay)'),
    'Dot3': (0x80035C48, 0x80019D0C, 'byte-identical (shorty1_overlay)'),
    'TransposeMatrix': (0x800462FC, 0x8004BA1C, 'byte-identical (shorty1_overlay)'),
    'OuterProduct0': (0x80047B4C, 0x8004B408, 'byte-identical, 22 words'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot',
                                         'g_prim_next')},
    'g_sin': (0x8004F800, 5120 * 2, 0x80051B74),            # byte-identical, 5120 entries (cos at +0x400)
    'g_common_sprites': (0x80055FCC, 6 * 0x30, 0x80058FF4),  # kyotu00.. records (gaso_port/STAGE.md s3)
    'g_pose_actor': (0x80060E1C, 4, 0x8006937C),             # the id-4 pose branch stores the dancer here
    **P.REFLECT_GLOBALS,
}
TABLES = dict(P.TABLES)                    # g_tex_slots -> CharTexSlots[2][32]
FLAGS = P.FLAGS
SFX = {}                                   # her overlay plays no sound (her clips' events do)


def resident():
    """{symbol: (runtime address, size or None)} for every resident symbol the C may use."""
    import relayout
    import native_tables
    out = {name: (address, None) for name, (address, _, _) in FUNCTIONS.items()}
    for name, (address, size, _) in GLOBALS.items():
        out[name] = (relayout.linked(address), size)
    native_tables.layout()
    for name, table in TABLES.items():
        t = next(t for t in native_tables.TABLES if t.name == table)
        if t.module != 'Main Executable' or t.elem != 4 or t.new_dims != (2, native_tables.CAPACITY) \
                or native_tables.CAPACITY != 32:
            raise ValueError(f'{table}: the C declares {name}[2][32] of pointers')
        out[name] = (t.new, t.new_size)
    return out


def side_of(base):
    if base not in BASES:
        raise ValueError(f'{base:08X} is not a character overlay base')
    return BASES.index(base)


def hazards(code, address):
    """MIPS-I load-delay and HI/LO hazards in code (tools/test_pinky_overlay.py checks)."""
    import test_pinky_overlay as tp
    return tp.load_delay_hazards(code, address) + tp.hilo_hazards(code, address)


audit_dead_range = P.audit_dead_range


def retail_dbi(row):
    """BAG2 Kelly's retail DBI_ (12-byte header + body) from archive row 97 or 98."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    Raises on any block that does not fit, overlaps another, lies outside the room it replaces, or has an
    R3000 load-delay / HI-LO hazard in its code."""
    side_of(base)
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    objects = []
    for name in SOURCES:
        obj = WORK/f'{name}.o'
        subprocess.run([str(tools['gcc']), *FLAGS, '-I', str(SOURCE_DIR), '-c', str(SOURCE_DIR/f'{name}.c'),
                        '-o', str(obj)], check=True)
        objects.append(str(obj))
    elf = WORK/f'kelly1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    text = ''.join(f'*{e}.o(.text*) ' for e in EFFECT_OBJECTS)
    data = ''.join(f'*{e}.o(.rodata*) *{e}.o(.data*) ' for e in EFFECT_OBJECTS)
    sections += (f' .effect 0x{base + lo:08X} : {{ {text}__effect_text_end = .; '
                 f'{data}*kelly1_overlay.o(.rodata*) }}\n')
    script = WORK/'kelly1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'kelly1_init', '--no-check-sections',
                    *objects, '-o', str(elf)], check=True)
    leftover = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True,
                              text=True).stdout
    for kind in ('.text', '.data', '.bss', '.sbss', '.rodata', '.scommon', '.sdata'):
        if f' {kind} ' in leftover or f' {kind}.' in leftover:
            raise ValueError(f'unplaced section {kind} in {elf.name}')
    names = {}
    for line in subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True,
                               text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            names[parts[2]] = int(parts[0], 16) & 0xFFFFFFFF
    blocks = {}
    for name, (off, room) in [*((n, (o, r)) for n, (o, r, _) in ROUTINES.items()), ('effect', (lo, hi - lo))]:
        blob = WORK/f'{name}_{base:08X}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.' + name, str(elf), str(blob)], check=True)
        code = blob.read_bytes()
        if not code or len(code) > room:
            raise ValueError(f'{name}: {len(code)} bytes for {room} bytes of room')
        text = names[f'__{name}_text_end'] - (base + off)
        if not 0 < text <= len(code) or text % 4:
            raise ValueError(f'{name}: text end outside its block')
        bad = hazards(code[:text], base + off)
        if bad:
            raise ValueError(f'{name}: R3000 load-delay / HI-LO hazards at {bad}')
        blocks[name] = (off, room, code, text)
    spans = sorted((off, off + len(code), name) for name, (off, room, code, text) in blocks.items())
    for (a0, a1, an), (b0, b1, bn) in zip(spans, spans[1:]):
        if a1 > b0:
            raise ValueError(f'{an} overlaps {bn}')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base. Every block fills its whole room, and the
    rest of each replaced BAG2 Kelly routine (P.REPLACED, full extents; EFFECT, proven dead by audit_dead_range) is
    zeros: no retail Kelly code is left behind the C for the global-data relink to analyse, and
    native_tables.linked_ranges keeps all of it as built. HandlerA (Kelly's `jr ra` at +0x4D1C) is outside every
    extent and stays. (2026-11-07: retail lui pairs left at +0x1490 and +0x4D70, the dead tails of the effect room
    and of the per-frame hook, stopped the relink with an unexplained use.)"""
    blocks = {}
    for name, (off, room, code, text) in link_side(base)[0].items():
        blocks[off] = code + bytes(room - len(code))
    spans = sorted((o, o + len(b)) for o, b in blocks.items())
    for lo, hi in P.REPLACED.values():
        at = lo
        for s, e in spans:
            if e <= at or s >= hi:
                continue
            if s > at:
                blocks[at] = bytes(s - at)
            at = max(at, e)
        if at < hi:
            blocks[at] = bytes(hi - at)
    cover = sorted((o, o + len(b)) for o, b in blocks.items())
    assert all(a[1] <= b[0] for a, b in zip(cover, cover[1:])), 'overlapping overlay blocks'
    assert not any(o <= LIVE_ENTRIES['HandlerA'] < e for o, e in cover), 'HandlerA must stay'
    return dict(sorted(blocks.items()))


def install(dbi, base):
    """BAG2 Kelly's DBI_ (12-byte header + body) with BAG1 Kelly's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE:
        raise ValueError('not BAG2 Kelly\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
