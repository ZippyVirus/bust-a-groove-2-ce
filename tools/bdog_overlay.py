"""Compile BAG1 Burger Dog's overlay routines (decomp/bdog/overlay/*.c) into BAG2 Heat's overlay.

NEW CE port tool (2026-11-05). Heat (BAG1)'s recipe (tools/heat1_overlay.py), whose placement, dead-range
audit and hazard checks this reuses unchanged, because both start from the same retail overlay: BAG2 Heat's
DBI_ (rows 93 / 94, bases 801CC510 / 801D3B64). Burger Dog is roster id 32, template BAG2 Heat (id 0): his
slot's per-[side][id] overlay table rows copy Heat's, so his routines live at BAG2 Heat's entry points
inside his own archive rows.

Placement (offsets in BAG2 Heat's DBI_ body):
  ROUTINES  six routines at BAG2 Heat's entry points (the exe calls them per [side][id]);
  EFFECT    all of bdog_burger.c (code and constant data) and the node-map tables over BAG2 Heat's
            effect code +0x4..+0x2DE0;
  DEAD      BAG2 Heat's code +0x4..+0x40FC, proved unreachable by heat1_overlay.audit_dead_range() on the
            bytes being patched (sha256-guarded) and cleared before the blocks are placed;
  STATE     the burger's state in the overlay bss, from the end of the body.
  Heat's data from +0x40FC on (the command lists) is repacked with his BAG1 lists by bdog_assets.

The rows are code rows outside the Studio manifest (native_tables.CODE_ROWS, from the registry's roster);
the relink leaves the ranges compile_side() returns as built (native_tables.linked_ranges), so this code
links at the relinked executable's addresses: relayout.linked() for globals, the native_tables.layout()
home for CharTexSlots. Evidence and the BAG1 analysis: notes/bdog_port/.
"""
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import heat1_overlay as H
import pinky_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/bdog/overlay'
SOURCES = ('bdog_overlay', 'bdog_burger')
EFFECT_OBJECT = 'bdog_burger'
WORK = ROOT/'BAG2_build/generated/bdog/overlay'
P1, P2 = BASES = H.BASES
TEX_ROWS = H.TEX_ROWS
BODY_SIZE, RETAIL_BSS, WINDOW = H.BODY_SIZE, H.RETAIL_BSS, H.WINDOW
EFFECT, DEAD = H.EFFECT, H.DEAD
# routine -> (offset in BAG2 Heat's overlay body, room up to the next routine, data sections): Heat's entries
ROUTINES = {
    'bdog_node_map': (0x2DE0, 0x1FC, ()),
    'bdog_hand': (0x2FDC, 0x8F8, ()),
    'bdog_attack': (0x38D4, 0x28, ()),
    'bdog_handler_a': (0x3B80, 0x8, ()),
    'bdog_frame': (0x3B88, 0xF8, ()),
    'bdog_init': (0x3C80, 0x46C, ('init',)),
}
LIVE_ENTRIES = H.LIVE_ENTRIES
ROLES = {'Init': 'bdog_node_map', 'Event': 'bdog_hand', 'HandlerC': 'bdog_attack', 'HandlerA': 'bdog_handler_a',
         'HandlerB': 'bdog_frame', 'Setup': 'bdog_init'}

# Resident executable functions the C calls: name -> (BAG2 address, BAG1 twin, evidence). The burger's are
# Hamm's (decomp/hamm/hamm_burger.c, checked there); code addresses do not move in the relink.
FUNCTIONS = {
    **H.FUNCTIONS,
    'ApplyMatrixSV': (0x80045D7C, 0x8004AE2C, 'hamm_burger.c'),
    'RotMatrix': (0x800465CC, 0x8004BCEC, 'hamm_burger.c (checked by instruction similarity, PORTING_BAG1.md s4)'),
    'MulMatrix0': (0x8004572C, None, 'hamm_burger.c'),
    'Copy32Bytes': (0x8001F0C8, None, 'hamm_burger.c'),
    'SetColorMat': (0x80045FAC, None, 'hamm_burger.c'),
    'SetBackColor': (0x8004603C, None, 'hamm_burger.c'),
    'PropMatrices': (0x80013430, 0x80016988, 'hamm_burger.c: prop matrices'),
    'PropDraw': (0x80029D84, 0x8002DC18, 'hamm_burger.c: prop draw'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {
    **H.GLOBALS,
    'g_sin': (0x8004F800, 0x2000, 0x80051B74),
    'g_prop': (0x80060E20, 16, 0x80069380),
    'g_match_side': (0x8005FC18, 0x64, 0x80068758),
    'g_judge_tick': (0x8005FBC8, 1, None),      # g_JudgeTick: the reflect check (decomp/ports/port_reflect.h)
    'g_light': (0x80060CB8, 4, None),
    'g_stage': (0x8008A2C8, 4, None),           # decomp/ports/port_rider.h: the stage object (rider view +3)
    'g_stage11_side': (0x801EA08C, 1, None),    # port_rider.h: g_Stage11Side (stage-overlay byte, not relinked)
    'g_sfx_side': (0x80080676, 2, None),
    'g_identity': (0x80052000, 32, None),     # identity MATRIX native prop draws copy (hamm_burger.c)
}
TABLES = H.TABLES
FLAGS = H.FLAGS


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


side_of = H.side_of
state_offset = H.state_offset
hazards = H.hazards
audit_dead_range = H.audit_dead_range
dead_ranges = H.dead_ranges
retail_dbi = H.retail_dbi


def link_side(base):
    """Compile and link for the overlay loaded at base (heat1_overlay.link_side with his sources).

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}."""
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
    elf = WORK/f'bdog_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = EFFECT
    e = EFFECT_OBJECT
    sections += (f' .effect 0x{base + lo:08X} : {{ *{e}.o(.text*) __effect_text_end = .; '
                 f'*{e}.o(.rodata*) *{e}.o(.data*) *bdog_overlay.o(.rodata*) }}\n')
    sections += (f' .state 0x{base + state_offset(base):08X} (NOLOAD) : {{ __state_start = .; '
                 f'*{e}.o(.bss*) *bdog_overlay.o(.bss*) __state_end = .; }}\n')
    script = WORK/'bdog_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'bdog_init', '--no-check-sections',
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
    if start != base + state_offset(base) or end < start:
        raise ValueError('state section misplaced')
    if end - base > WINDOW:
        raise ValueError(f'state ends at +{end - base:#x}, beyond the overlay window')
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base."""
    return {off: code for off, room, code, text in link_side(base)[0].values()}


def bss_size(base, names=None):
    """The DBI_ header bss size that covers BAG2 Heat's own bss and the burger's state."""
    names = names or link_side(base)[1]
    return max(RETAIL_BSS, names['__state_end'] - base - BODY_SIZE)


def install(dbi, base):
    """BAG2 Heat's DBI_ (12-byte header + body) with Burger Dog's routines in place."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE or bss != RETAIL_BSS:
        raise ValueError('not BAG2 Heat\'s retail DBI_')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    blocks, names = link_side(base)
    for a, b in dead_ranges(bytes(body), base):
        body[a:b] = bytes(b - a)
    for off, room, code, text in blocks.values():
        body[off:off + len(code)] = code
    new_bss = bss_size(base, names)
    if size + new_bss > WINDOW:
        raise ValueError('overlay larger than its window')
    return dbi[:4] + struct.pack('<II', size, new_bss) + bytes(body) + dbi[12 + size:]


if __name__ == '__main__':
    for row, base in zip(TEX_ROWS, BASES):
        dbi = retail_dbi(row)
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()},
              f'state +{names["__state_start"] - base:#x}..+{names["__state_end"] - base:#x}',
              f'bss {bss_size(base, names)}')
