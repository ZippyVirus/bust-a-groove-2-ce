"""Compile BAG1 Robo-Z's overlay routines (decomp/robo1/overlay/*.c) into BAG2 Robo-Z Gold's overlay.

NEW CE port tool (2026-11-14) for Robo-Z (1G), a roster character on BAG2 Robo-Z Gold (template id 11). Kitty-N
(1G)'s recipe (tools/kittyn1_overlay.py: everything BAG2 Robo-Z Gold's code was is dead once his entries are
replaced, proved on the bytes and cleared; state as zero-initialised data inside the image; tail-call wrappers).
The source is the USA overlay (notes/robo1_port/PLAN.md: the character comes from the USA disc). His slot's
per-[side][id] overlay table rows copy BAG2 Robo-Z Gold's, so his routines live at BAG2 Robo-Z Gold's entry points
inside his own archive rows. No exe-direct call reaches id 11's overlay in either game: no template branch.

BAG2 Robo-Z Gold's overlay (rows 103 / 104; costume-2 rows 175 / 176 hold byte-identical DBI_ children) has ONE
layout on both sides (23152 bytes, bss 7138; P1 base 801CC510, P2 801D3B64; the bodies differ only in relocated
words):
  +0x0000             a word (P1 0x14, P2 0x27), kept (nothing reads it)
  +0x0004..CODE_END   code and the data only that code reads (jump/pointer tables +0x14..+0xC0, ...)
  CODE_END..body end  his command lists (+0x4D0C..) and their pointer tables (+0x56F8.., CommandTableShort/Long
                      rows of id 11): kept, bag1_commands.repack refills them
Placement (offsets in that body):
  ROUTINES  his six exe-table entries (HandlerA becomes a `jr ra`: BAG1 has none);
  EFFECT    robo1_attack.c (code, constant data and its state as zero-initialised data that reloads with the
            overlay) and robo1_overlay.c's helpers over +0x4..Init entry;
  DEAD      +0x4..CODE_END: audit_dead_range() proves nothing outside it reaches it (sha256-guarded) and
            compile_side() returns it whole (the rest zeros), so no BAG2 Robo-Z Gold remnant is left for the
            global-data relink to analyse.
The DBI_ header is unchanged (his state lives in the image; the retail bss stays reserved).

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster); the
relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code links at
the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout() home for
CharTexSlots. Evidence and the BAG1 analysis: notes/robo1_port/OVERLAY.md.

    python tools/robo1_overlay.py      # audit, compile both sides and print the sizes
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import gaso_overlay
import kittyn1_overlay
import pinky_overlay as P

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/robo1/overlay'
SOURCES = ('robo1_overlay', 'robo1_attack')
EFFECT_OBJECTS = ('robo1_attack',)
WORK = ROOT/'BAG2_build/generated/robo1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (103, 104)                     # BAG2 Robo-Z Gold costume 1
ALT_TEX_ROWS = (175, 176)                 # costume 2: byte-identical DBI_
BODY_SIZE = 23152
BODY_SIZES = {P1: BODY_SIZE, P2: BODY_SIZE}
RETAIL_BSS = 7138
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# Entry points the exe calls for his slot (template Robo-Z Gold; tools/test_robo1_overlay.py reads them from the
# retail tables at id 11), the same offsets on both sides.
ENTRY_OFFSETS = {'Init': 0x4698, 'Event': 0x47B0, 'HandlerC': 0x4A48, 'HandlerA': 0x4A70, 'HandlerB': 0x4A90,
                 'Setup': 0x4ABC}
CODE_END = {P1: 0x4D0C, P2: 0x4D0C}       # his command lists start here (bag1_commands.repack's lowest range)
ROLES = {'Init': 'robo1_node_map', 'Event': 'robo1_hand', 'HandlerC': 'robo1_attack',
         'HandlerA': 'robo1_handler_a', 'HandlerB': 'robo1_frame', 'Setup': 'robo1_init'}
TABLE_ROLES = tuple(ROLES)
DIRECT_SITES = {}                         # no exe-direct call for id 11 (tp.EXE_DIRECT_CALLS)
DATA_SECTIONS = {'robo1_node_map': ('map',)}
BLOCK_EXTRA = {}
BLOCK_EXTRA_DATA = {}
# sha256 of BAG2 Robo-Z Gold's retail bytes in DEAD (rows 103 / 104): the audited code is the code replaced.
DEAD_SHA256 = {P1: 'da349804e79a6705', P2: '81fb41e6a3b11fd1'}


def entries(base):
    """{role: offset} of the overlay loaded at base."""
    side_of(base)
    return dict(ENTRY_OFFSETS)


def dead(base):
    return ((0x4, CODE_END[base]),)


def routines(base):
    """{routine: (offset, room up to the next entry / the command lists, data sections)} of the overlay at base."""
    e = sorted((off, role) for role, off in entries(base).items())
    out = {}
    for k, (off, role) in enumerate(e):
        end = e[k + 1][0] if k + 1 < len(e) else CODE_END[base]
        name = ROLES[role]
        out[name] = (off, end - off, DATA_SECTIONS.get(name, ()))
    return out


def effect(base):
    """The effect block: +0x4 up to the first entry (Init)."""
    return (0x4, min(entries(base).values()))


# BAG1 overlay (USA, the source) and its per-id tables (SCUS_942.63, [side * 14 + id], Robo-Z = id 11)
BAG1_ID = 11
USA_BASES = (0x801DA778, 0x801DDF94)
USA_BODY, USA_BSS = 8646, 0x68D
BAG1_TABLES = {'node_map': 0x80057EC4, 'hand': 0x800593B4, 'attack': 0x80059424, 'frame': 0x80055924,
               'init': 0x80057F34}
BAG1_ROUTINES = {
    'quad_verts': 0x801DA77C, 'spark_uv': 0x801DA79C, 'spark_table': 0x801DA7AC,
    'node_map': 0x801DA7C0, 'hand': 0x801DA8B8, 'attack': 0x801DA9A4, 'frame': 0x801DACB8, 'init': 0x801DAD24,
    'result': 0x801DAE9C, 'ring_spawn': 0x801DB0D8, 'update_draw': 0x801DB2E4, 'rings': 0x801DB564,
    'ring_draw': 0x801DB924, 'cyl_update': 0x801DBBF0, 'cyl_draw': 0x801DBD04, 'cyl_points': 0x801DBD88,
    'quad_draw': 0x801DC104, 'sparks': 0x801DC358, 'head_offset': 0x801DC934,
}
BAG1_STATE = (0x801DC944, 0x801DCFCC)     # his bss records (robo1_attack.c RoboState mirrors it)
# The sparks' five-way jump table (801DA7AC, indexed by the step; steps >= 5 take entry 0's code).
BAG1_STATIC_TABLES = {0x801DA7AC: (0x801DC7A4, 0x801DC514, 0x801DC5B8, 0x801DC65C, 0x801DC700)}
BAG1_DIRECT = {}                          # BAG1 80031040's direct pose calls are ids 7 and others, never 11

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 USA twin, evidence).
_PINKY = ('ApplyMatrixLV', 'TransMatrix', 'ScaleMatrix', 'CompMatrix', 'SetRotMatrix', 'SetTransMatrix',
          'RotTransPers4', 'SetPolyFT4', 'SetSemiTrans', 'Sfx_Play')
_KITTY = ('ratan2', 'SquareRoot0', 'rcos', 'rsin', 'RotMatrix', 'RotTransPers')
FUNCTIONS = {
    **{name: P.FUNCTIONS[name] for name in _PINKY},
    **{name: kittyn1_overlay.FUNCTIONS[name] for name in _KITTY},
    'SetPolyGT4': (0x8004AEAC, 0x8004FB4C, 'byte-identical, 5 words (hiro1_overlay)'),
    'Sfx_StopSlot': (0x8002D2DC, 0x80035198, 'Likely: same slot table (8006EEE8 / 80077540), stops the voice and '
                     'frees the slot when the stop succeeds; BAG2 calls 8003C0C8 for BAG1 80040A94'),
    'Sfx_SetSlotVolume': (0x8002D3C0, 0x80035290, 'Likely: (slot, left, right) scaled by the master volume, the '
                          'mono test; decomp/game_flow names it (LoopSfx_UpdateFade uses it)'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 USA twin).
GLOBALS = {
    **{name: P.GLOBALS[name] for name in ('g_frame_step', 'g_paused', 'g_screen_mat', 'g_ot', 'g_prim_next',
                                         'g_actor', 'g_voices')},
    'g_sin': kittyn1_overlay.GLOBALS['g_sin'],
    'g_camera_shake': (0x8005E4C8, 4, 0x800613AC),       # BAG2 Robo-Z Gold 801D0ED0 / BAG2 8001510C
    'g_stage_id': (0x8005FB56, 2, None),                  # g_StageId; BAG1 reads *(800979D4) byte 0
    **P.REFLECT_GLOBALS,
}
TABLES = dict(P.TABLES)                   # g_tex_slots -> CharTexSlots[2][32]
FLAGS = P.FLAGS
# His overlay plays three sounds itself (Sfx_Play immediates, renumbered in the C): BAG1 -> port bank.
SFX = {0x1B02: 0x2D02, 0x1B03: 0x2D03, 0x1B0A: 0x2D0A}
# Hand codes his overlay handles (BAG1 801DA8B8); his clips send CLIP_HAND_CODES; 0 comes from init.
HAND_CODES = {0, 1, 2, 3, 4, 5, 6, 0x834}
CLIP_HAND_CODES = {1, 3, 4, 6, 0x834}
SHAKE_CLIP_FRAME = (84, 44)               # hand code 2100: clip 0x54 (the giant's rise, BAG1 80030244)
ATTACK_EVENTS = {0}                       # clip 63, frame 43, type 0x10 (value 0 starts the effect)
ATTACK_CLIP_FRAME = (63, 43)
FEVER_CLIPS = (82, 83)                    # his two 32-beat routines
BAG1_SCALE = 128                          # 800558FC[11]
VICTIM = (200, 255)                       # 80054E78[11]: state 200, effect 255 (none)
WINNER_VOICE = 0x1B01                     # 80054E3C[11]
STAGE = 25                                # his stage id (robo1_bag1_stage11)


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


def in_dead(off, base):
    return any(a <= off < b for a, b in dead(base))


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    Raises on any block that does not fit, overlaps another, lies outside DEAD, or has an R3000 load-delay /
    HI-LO hazard in its code."""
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
    elf = WORK/f'robo1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    blocks_spec = routines(base)
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) ' + ''.join(f'{p} ' for p in BLOCK_EXTRA.get(name, ()))
        + f'__{name}_text_end = .; *(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data)
        + ''.join(f'{p} ' for p in BLOCK_EXTRA_DATA.get(name, ())) + '}\n'
        for name, (off, room, data) in blocks_spec.items())
    lo, hi = effect(base)
    eff = lambda kind: ' '.join(f'*{o}.o({kind})' for o in EFFECT_OBJECTS)
    sections += (f' .effect 0x{base + lo:08X} : {{ {eff(".text*")} *robo1_overlay.o(.text*) '
                 '__effect_text_end = .; '
                 f'{eff(".rodata*")} {eff(".data*")} *robo1_overlay.o(.rodata*) *robo1_overlay.o(.data*) }}\n')
    script = WORK/'robo1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'robo1_init', '--no-check-sections',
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
    for name, (off, room) in [*((n, (o, r)) for n, (o, r, _) in blocks_spec.items()), ('effect', (lo, hi - lo))]:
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
    for a0, a1, an in spans:
        if not any(a <= a0 and a1 <= b for a, b in dead(base)):
            raise ValueError(f'{an} lies outside the dead range it replaces')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base: the DEAD range, the blocks placed and
    the rest zeros (no BAG2 Robo-Z Gold code is left for the global-data relink to analyse)."""
    out = {}
    for a, b in dead(base):
        out[a] = bytearray(b - a)
    for off, room, code, text in link_side(base)[0].values():
        a = next(a for a, b in dead(base) if a <= off < b)
        out[a][off - a:off - a + len(code)] = code
    return {a: bytes(b) for a, b in sorted(out.items())}


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in the body
    that lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def dead_bytes(body, base):
    return b''.join(body[a:b] for a, b in dead(base))


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Robo-Z Gold's overlay body once his entries are replaced: the bytes are
    BAG2 Robo-Z Gold's audited ones, every live entry (the exe tables) lies in his code (it is replaced), and every
    j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD. Returns the reference counts;
    raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZES[base]:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Robo-Z Gold\'s is {BODY_SIZES[base]}')
    digest = hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'{dead(base)} is not BAG2 Robo-Z Gold\'s audited code ({digest})')
    for name, off in entries(base).items():
        if not in_dead(off, base):
            raise ValueError(f'entry {name} +{off:#x} is not in the code being replaced')
    bss = (len(body), WINDOW)
    inside = lambda off, r: r[0] <= off < r[1]
    counts = {'inside': 0, 'bss': 0}
    for at, target in references(body, base):
        if not (in_dead(target, base) or inside(target, bss)):
            continue
        if not in_dead(at, base):
            raise ValueError(f'+{at:#x} references +{target:#x} (dead code or bss) from live bytes')
        counts['bss' if inside(target, bss) else 'inside'] += 1
    return counts


def install(dbi, base):
    """BAG2 Robo-Z Gold's DBI_ (12-byte header + body) of the side at base with BAG1 Robo-Z's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZES[base] or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Robo-Z Gold\'s retail DBI_ of this side')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    """BAG2 Robo-Z Gold's retail DBI_ (12-byte header + body) from archive row 103 / 104 (175 / 176)."""
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        body = dbi[12:12 + BODY_SIZES[base]]
        print(f'{base:08X} dead sha256', hashlib.sha256(dead_bytes(body, base)).hexdigest()[:16])
        print(f'{base:08X} dead-range audit', audit_dead_range(body, base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
