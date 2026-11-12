"""Compile BAG1 Heat's overlay routines (decomp/heat1/overlay/*.c) into BAG2 Heat's overlay.

The C is the source; this only compiles it with the PSn00bSDK MIPS GCC used by
tools/ce_c_functions.py, links each routine at BAG2 Heat's routine address for one side, checks it
fits the room BAG2 Heat's routine had, and returns the bytes.

    python tools/heat1_overlay.py      # audit, compile both sides and print the sizes

BAG1 Heat is native id 23 with template BAG2 Heat (id 0): the executable's per-[side][id] overlay
tables copy Heat's rows, so his routines live at BAG2 Heat's entry points inside his own archive
rows. BAG2 Heat's two sides (rows 93 / 94; costume-2 rows 165 / 166 hold byte-identical DBI_
children) are builds of one layout: 20032-byte body, bss 5630, every routine at the same offset.

Placement (offsets in BAG2 Heat's DBI_ body; bases 801CC510 / 801D3B64):
  ROUTINES  six routines at BAG2 Heat's entry points (the exe calls them per [side][id]);
  EFFECT    all of heat1_attack.c (code and constant data) and the node-map tables over BAG2
            Heat's effect code +0x4..+0x2DE0;
  DEAD      everything BAG2 Heat's code was, +0x4..+0x40EC, plus the eight data bytes only it
            reads (+0x40EC..+0x40FC): nothing reaches it once the six entries are replaced.
            audit_dead_range() re-proves that on the overlay being patched (sha256-guarded), and
            install() refuses otherwise, then clears DEAD before placing the blocks;
  STATE     the effect's state (BAG1 kept it in bss too) in the overlay bss, from the end of the
            body; it fits BAG2 Heat's own bss (5630 bytes), so the DBI_ header is unchanged unless
            the state grows past it. Body + bss stay inside the 30292-byte window every
            character overlay has.
  Heat's data from +0x40FC on (command lists: CommandTableShort/Long rows for id 0 point at
  +0x4AC8..+0x4DC4) is left as it is.
Evidence: notes/heat1_port/OVERLAY.md.

Resident addresses: as tools/gaso_overlay.py. The rows are appended code rows outside the Studio
manifest (native_tables.CODE_ROWS); the relink leaves the ranges compile_side() returns as built
(native_tables.linked_ranges), so this code links at the relinked executable's addresses:
relayout.linked() for globals, the native_tables.layout() home for CharTexSlots.
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import gaso_overlay
import pinky_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/heat1/overlay'
SOURCES = ('heat1_overlay', 'heat1_attack')
WORK = ROOT/'BAG2_build/generated/heat1/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (93, 94)                       # BAG2 Heat costume 1 (165/166 identical DBI_)
ALT_TEX_ROWS = (165, 166)
BODY_SIZE = 20032                         # both sides
RETAIL_BSS = 5630
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (offset in BAG2 Heat's overlay body, room up to the next routine, data sections)
ROUTINES = {
    'heat1_node_map': (0x2DE0, 0x1FC, ()),
    'heat1_hand': (0x2FDC, 0x8F8, ()),
    'heat1_attack': (0x38D4, 0x28, ()),
    'heat1_handler_a': (0x3B80, 0x8, ()),
    'heat1_frame': (0x3B88, 0xF8, ()),
    'heat1_init': (0x3C80, 0x46C, ('init',)),
}
# BAG1 Heat's effect (every section of heat1_attack.c) over BAG2 Heat's effect code.
EFFECT = (0x4, 0x2DE0)
EFFECT_ROOM = EFFECT[1] - EFFECT[0]
# BAG2 Heat's code (+0x4..+0x40EC, the last `jr ra` of his Setup at +0x40E4) and the eight data
# bytes only that code reads (+0x40EC, +0x40F4: lui pairs at +0x163C and +0x29D0).
CODE = (0x4, 0x40EC)
DEAD = (0x4, 0x40FC)
# sha256 of BAG2 Heat's retail bytes in DEAD (rows 93 / 94): the audited code is the code replaced.
DEAD_SHA256 = {P1: '8c8a6450dd6e672f', P2: '262b96735328d6ae'}
# BAG2 Heat's routines whose entry points are now BAG1 Heat's: full original extents (inside DEAD).
REPLACED = {
    'node map': (0x2DE0, 0x2FDC), 'hand handler': (0x2FDC, 0x38D4), 'attack wrapper': (0x38D4, 0x38FC),
    'blink (only the replaced routines call it)': (0x38FC, 0x3B80), 'HandlerA (jr ra)': (0x3B80, 0x3B88),
    'per-frame hook': (0x3B88, 0x3C80), 'init': (0x3C80, 0x40EC),
}
# Entry points the exe calls for id 23 (template Heat; tools/test_heat1_overlay.py reads them from
# the retail tables at id 0).
LIVE_ENTRIES = {'Init': 0x2DE0, 'Event': 0x2FDC, 'HandlerC': 0x38D4, 'HandlerA': 0x3B80,
                'HandlerB': 0x3B88, 'Setup': 0x3C80}
ROLES = {'Init': 'heat1_node_map', 'Event': 'heat1_hand', 'HandlerC': 'heat1_attack',
         'HandlerA': 'heat1_handler_a', 'HandlerB': 'heat1_frame', 'Setup': 'heat1_init'}

# Resident executable functions: name -> (BAG2 address, BAG1 twin, evidence).
_PINKY = ('CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'RotTransPers4', 'SetPolyFT4', 'SetSemiTrans',
          'Rand', 'Sfx_Play')
FUNCTIONS = {
    **{name: pinky_overlay.FUNCTIONS[name] for name in _PINKY},
    **{name: gaso_overlay.FUNCTIONS[name] for name in ('rsin', 'rcos')},
    'RotTransPers': (0x800460AC, 0x8004B47C, 'byte-identical (checked)'),
    'MoveImage': (0x800482F4, 0x8004D044, 'identical apart from its internal call and string address '
                  '(checked); BAG2 Heat\'s own blink calls it the same way'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {**{name: pinky_overlay.GLOBALS[name] for name in
             ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot', 'g_prim_next')},
           **pinky_overlay.REFLECT_GLOBALS}
TABLES = dict(pinky_overlay.TABLES)                # g_tex_slots -> CharTexSlots[2][32]
FLAGS = pinky_overlay.FLAGS
SFX = {0x1005: 0x2505}                             # BAG1 id -> his renumbered bank (played by the C)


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


def state_offset(base):
    return (BODY_SIZE + 7) & ~7


def hazards(code, address):
    """MIPS-I load-delay and HI/LO hazards in code (tools/test_pinky_overlay.py checks)."""
    import test_pinky_overlay as tp
    return tp.load_delay_hazards(code, address) + tp.hilo_hazards(code, address)


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    symbols['__state_start'] / ['__state_end'] bound the bss state. Raises on any block that does not
    fit, overlaps another, or has an R3000 load-delay / HI-LO hazard in its code."""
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
    elf = WORK/f'heat1_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    sections += (f' .effect 0x{base + lo:08X} : {{ *heat1_attack.o(.text*) __effect_text_end = .; '
                 '*heat1_attack.o(.rodata*) *heat1_attack.o(.data*) *heat1_overlay.o(.rodata*) }\n')
    sections += (f' .state 0x{base + state_offset(base):08X} (NOLOAD) : {{ __state_start = .; '
                 '*heat1_attack.o(.bss*) __state_end = .; }\n')
    script = WORK/'heat1_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'heat1_init', '--no-check-sections',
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
    if spans[0][0] < DEAD[0] or spans[-1][1] > DEAD[1]:
        raise ValueError('a block lies outside the dead range it replaces')
    start, end = names['__state_start'], names['__state_end']
    if start != base + state_offset(base) or end <= start:
        raise ValueError('state section misplaced')
    if end - base > WINDOW:
        raise ValueError(f'state ends at +{end - base:#x}, beyond the overlay window')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base."""
    return {off: code for off, room, code, text in link_side(base)[0].values()}


def bss_size(base, names=None):
    """The DBI_ header bss size that covers BAG2 Heat's own bss and the effect state."""
    names = names or link_side(base)[1]
    return max(RETAIL_BSS, names['__state_end'] - base - BODY_SIZE)


def references(body, base, end=None):
    """[(referrer offset, target offset)]: every j/jal target, pointer word and lui-pair address in
    the body that lands in [base, end) (default: the whole window). As gaso_overlay.references."""
    return gaso_overlay.references(body, base, end if end is not None else base + WINDOW)


def audit_dead_range(body, base):
    """Prove DEAD and the bss dead in BAG2 Heat's overlay body once the six entries are replaced:
    the bytes are BAG2 Heat's audited ones, every live entry lies in DEAD (it is replaced), and
    every j/jal, pointer word and lui pair into DEAD or into the bss comes from inside DEAD (no
    header word, no data word: Heat's code has no switch tables). Returns the reference counts;
    raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, BAG2 Heat\'s is {BODY_SIZE}')
    lo, hi = DEAD
    digest = hashlib.sha256(body[lo:hi]).hexdigest()[:16]
    if digest != DEAD_SHA256[base]:
        raise ValueError(f'+{lo:#x}..+{hi:#x} is not BAG2 Heat\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in LIVE_ENTRIES.items():
        if not inside(off, CODE):
            raise ValueError(f'live entry {name} +{off:#x} is not in the code being replaced')
    bss = (len(body), WINDOW)
    counts = {'inside': 0, 'bss': 0}
    for at, target in references(body, base):
        if not (inside(target, DEAD) or inside(target, bss)):
            continue
        if not inside(at, DEAD):
            raise ValueError(f'+{at:#x} references +{target:#x} (dead code or bss) from live bytes')
        counts['bss' if inside(target, bss) else 'inside'] += 1
    return counts


def dead_ranges(body, base):
    """[(start, end)] cleared by install()."""
    return [DEAD]


def install(dbi, base):
    """BAG2 Heat's DBI_ (12-byte header + body) with BAG1 Heat's routines in place (and the bss
    grown if the effect state ever outgrows BAG2 Heat's)."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Heat\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    blocks, names = link_side(base)
    # No BAG2 Heat remnants: the audited dead code is cleared (nothing reads it), so neither the
    # game nor the relink's analysis can follow it into the code placed there.
    for a, b in dead_ranges(bytes(body), base):
        body[a:b] = bytes(b - a)
    for off, room, code, text in blocks.values():
        body[off:off + len(code)] = code
    new_bss = bss_size(base, names)
    if size + new_bss > WINDOW:
        raise ValueError('overlay larger than its window')
    return dbi[:4] + struct.pack('<II', size, new_bss) + bytes(body) + dbi[12 + size:]


def retail_dbi(row):
    import build_frida_model as f
    retail = f.kids(f.BAG2_BIN.read_bytes())
    return next(c for c in f.kids(retail[row]) if c[:4] == b'DBI_')


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()},
              f'state +{names["__state_start"] - base:#x}..+{names["__state_end"] - base:#x}',
              f'bss {bss_size(base, names)}')
