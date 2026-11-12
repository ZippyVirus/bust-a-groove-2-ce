"""Compile Gas-O's overlay routines (decomp/gaso/overlay/*.c) into Bi-O's overlay.

The C is the source; this only compiles it with the PSn00bSDK MIPS GCC used by
tools/ce_c_functions.py, links each routine at Bi-O's routine address for one side, checks it
fits the room Bi-O's routine had, and returns the bytes.

    python tools/gaso_overlay.py      # audit, compile both sides and print the sizes

Bi-O's two sides are different builds (rows 87/88; costume-2 rows 159/160 hold byte-identical
DBI_ children): P1's body is 23988 bytes, P2's 13480. P1 = P2 with an unreachable prefix
(+0x80..+0xBEC) and more data, so every P1 offset below is the P2 offset + SHIFT[P1].

Placement (offsets in Bi-O's DBI_ body, P2; P1 adds 0xB88; bases 801CC510 / 801D3B64):
  ROUTINES  six routines at Bi-O's entry points (the exe calls them per [side][id]; HandlerA,
            Bi-O's head/hair update, becomes an empty return);
  EFFECT    all of gaso_attack.c (code and constant data) and the node-map tables over Bi-O's effect code
            +0x64..+0x2150, which nothing reaches once those six are replaced.
            audit_dead_range() re-proves that on the overlay being patched, and install()
            refuses otherwise;
  STATE     the effect's state (BAG1 kept it in bss too) in the overlay bss, from the end of
            the body; install() raises the DBI_ header's bss size to cover it (the DBI loader
            8001F7E0 zeroes header.bss bytes after the body). Body + bss stay inside the
            30292-byte window every character overlay has (native overlays use up to 30290).
Evidence: notes/gaso_port/OVERLAY.md.

Resident addresses: as tools/pinky_overlay.py. Gas-O's rows are appended code rows outside the
Studio manifest (native_tables.CODE_ROWS); the relink leaves the ranges compile_side() returns
as built (native_tables.linked_ranges), so this code links at the relinked executable's
addresses: relayout.linked() for globals, the native_tables.layout() home for CharTexSlots.
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain
import pinky_overlay

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/gaso/overlay'
SOURCES = ('gaso_overlay', 'gaso_attack')
WORK = ROOT/'BAG2_build/generated/gaso/overlay'
P1, P2 = BASES = (0x801CC510, 0x801D3B64)  # overlay body, P1 / P2
TEX_ROWS = (87, 88)                       # Bi-O costume 1 (159/160 identical DBI_)
ALT_TEX_ROWS = (159, 160)
SHIFT = {P1: 0xB88, P2: 0}                # P1 offset - P2 offset of the same routine
BODY_SIZE = {P1: 23988, P2: 13480}        # Bi-O's DBI_ bodies
RETAIL_BSS = 1040
WINDOW = 0x7654                           # 801CC510..801D3B64..801DB1B8 (stage at 801DB1B8)
# routine -> (P2 offset in Bi-O's overlay body, room up to the next routine, data sections)
ROUTINES = {
    'gaso_node_map': (0x2150, 0x108, ()),
    'gaso_hand': (0x2258, 0x26C, ()),
    'gaso_attack': (0x24C4, 0x28, ()),
    'gaso_handler_a': (0x24EC, 0x20, ()),
    'gaso_frame': (0x250C, 0x20, ()),
    'gaso_init': (0x252C, 0x1F4, ('init',)),
}
# Effect functions linked after a routine, in its spare room (the effect block is full; NEW CE
# parry reflect 2026-11-12). The routine's own entry stays first in its room.
EXTRA_TEXT = {'gaso_init': ('pose_watch',), 'gaso_hand': ('gas_reflect',)}
# Gas-O's effect (every section of gaso_attack.c) over Bi-O's effect code (P2 offsets).
EFFECT = (0x64, 0x2150)
EFFECT_ROOM = EFFECT[1] - EFFECT[0]
# sha256 of Bi-O's retail bytes in EFFECT (P1 +0xBEC.., P2 +0x64..): the audited code is the code replaced.
EFFECT_SHA256 = {P1: '3f72557eebc5e70c', P2: '9c11ca2f5e890e1d'}
# Bi-O's routines whose entry points are now Gas-O's: full original extents (P2 offsets).
REPLACED = {
    'node map': (0x2150, 0x2258), 'hand handler': (0x2258, 0x24C4), 'attack wrapper': (0x24C4, 0x24EC),
    'head update (HandlerA)': (0x24EC, 0x250C), 'per-frame hook': (0x250C, 0x252C), 'init': (0x252C, 0x2720),
}
# Entry points the exe calls for id 22 (template Bi-O; tools/test_gaso_overlay.py reads them from
# the retail tables). P2 offsets.
LIVE_ENTRIES = {'Init': 0x2150, 'Event': 0x2258, 'HandlerC': 0x24C4, 'HandlerA': 0x24EC,
                'HandlerB': 0x250C, 'Setup': 0x252C}
ROLES = {'Init': 'gaso_node_map', 'Event': 'gaso_hand', 'HandlerC': 'gaso_attack',
         'HandlerA': 'gaso_handler_a', 'HandlerB': 'gaso_frame', 'Setup': 'gaso_init'}

# Resident executable functions: name -> (BAG2 address, BAG1 twin, evidence).
_SHARED = ('ApplyMatrixLV', 'RotMatrix', 'CompMatrix', 'SetRotMatrix', 'SetTransMatrix', 'RotTransPers4',
           'SetPolyFT4', 'SetSemiTrans', 'Rand', 'Sfx_Play')
FUNCTIONS = {
    **{name: pinky_overlay.FUNCTIONS[name] for name in _SHARED},
    'rsin': (0x80044FCC, 0x80049E1C, 'identical apart from its helper call (checked)'),
    'rcos': (0x8004509C, 0x80049EEC, 'identical apart from the sin table address (checked)'),
    'Sprite_Billboard': (0x8002DDE4, 0x80035F10, 'Likely: same arguments; BAG2 sizes by projection '
                         'distance; native stage 233 draws the same smoke via its twin 8002DB48'),
    'PropMatrices': (0x80013430, 0x80016988, 'Hamm burger, runtime-tested; Bi-O calls it for his prop'),
    'PropDraw': (0x80029D84, 0x8002DC18, 'BAG1 8002DC18 = 80029D4C plus a depth check; Hamm, Bi-O'),
    'SetColorMat': (0x80045FAC, None, 'Hamm burger prop draw (runtime-tested)'),
    'SetBackColor': (0x8004603C, None, 'Hamm burger prop draw (runtime-tested)'),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {
    **{name: pinky_overlay.GLOBALS[name] for name in
       ('g_frame_step', 'g_paused', 'g_actor', 'g_screen_mat', 'g_ot', 'g_prim_next')},
    'g_prop': (0x80060E20, 16, 0x80069380),
    'g_match_side': (0x8005FC18, 2 * 0x32, 0x80068758),
    'g_judge_tick': (0x8005FBC8, 1, None),      # g_JudgeTick: the reflect check (decomp/ports/port_reflect.h)
    'g_light': (0x80060CB8, 4, None),
    'g_hud_tex': (0x80055FCC, 0xC0, 0x80058FF4),
}
TABLES = dict(pinky_overlay.TABLES)                # g_tex_slots -> CharTexSlots[2][32]
FLAGS = pinky_overlay.FLAGS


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


def offset(base, p2_offset):
    """A P2 offset at this side."""
    return p2_offset + SHIFT[base]


def effect(base):
    return offset(base, EFFECT[0]), offset(base, EFFECT[1])


def state_offset(base):
    return (BODY_SIZE[base] + 7) & ~7


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    symbols['__state_start'] / ['__state_end'] bound the bss state."""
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
    elf = WORK/f'gaso_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + offset(base, off):08X} : {{ *(.text.{name}) '
        + ''.join(f'*(.text.{x}) ' for x in EXTRA_TEXT.get(name, ())) + f'__{name}_text_end = .; '
        f'*(.rodata.{name}) ' + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    lo, hi = effect(base)
    sections += (f' .effect 0x{base + lo:08X} : {{ *gaso_attack.o(.text*) __effect_text_end = .; '
                 '*gaso_attack.o(.rodata*) *gaso_attack.o(.data*) *gaso_overlay.o(.rodata*) }\n')
    sections += (f' .state 0x{base + state_offset(base):08X} (NOLOAD) : {{ __state_start = .; '
                 '*gaso_attack.o(.bss*) __state_end = .; }\n')
    script = WORK/'gaso_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'gaso_init', '--no-check-sections',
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
    for name, (off, room) in [*((n, (offset(base, o), r)) for n, (o, r, _) in ROUTINES.items()),
                              ('effect', (lo, hi - lo))]:
        blob = WORK/f'{name}_{base:08X}.bin'
        subprocess.run([tool('objcopy'), '-O', 'binary', '-j', '.' + name, str(elf), str(blob)], check=True)
        code = blob.read_bytes()
        if not code or len(code) > room:
            raise ValueError(f'{name}: {len(code)} bytes for {room} bytes of room')
        text = names[f'__{name}_text_end'] - (base + off)
        if not 0 < text <= len(code):
            raise ValueError(f'{name}: text end outside its block')
        blocks[name] = (off, room, code, text)
    spans = sorted((off, off + len(code), name) for name, (off, room, code, text) in blocks.items())
    for (a0, a1, an), (b0, b1, bn) in zip(spans, spans[1:]):
        if a1 > b0:
            raise ValueError(f'{an} overlaps {bn}')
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
    """The DBI_ header bss size that covers Bi-O's own bss and the effect state."""
    names = names or link_side(base)[1]
    return max(RETAIL_BSS, names['__state_end'] - base - BODY_SIZE[base])


def _s16(x):
    return x - 0x10000 if x & 0x8000 else x


def references(body, base, end=None):
    """[(referrer offset, target offset)] for every j/jal target, pointer word and lui-pair
    address in the overlay body that lands in [base, end) (default: the whole window)."""
    end = base + WINDOW if end is None else end
    n = len(body) // 4
    words = struct.unpack('<%dI' % n, body[:n * 4])
    out = []

    def add(at, target):
        if base <= target < end:
            out.append((at, target - base))
    for i, w in enumerate(words):
        op = w >> 26
        if op in (2, 3):
            add(4 * i, 0x80000000 | (w & 0x3FFFFFF) << 2)
        add(4 * i, w)
        if op == 0x0F and not (w >> 21) & 31:
            reg, hi = (w >> 16) & 31, (w & 0xFFFF) << 16
            for j in range(i + 1, min(n, i + 48)):
                v = words[j]
                o, rs, rt = v >> 26, (v >> 21) & 31, (v >> 16) & 31
                if rs == reg and (o in (9, 13) or 0x20 <= o <= 0x2E or o in (0x32, 0x3A)):
                    add(4 * j, (hi | (v & 0xFFFF)) if o == 13 else (hi + _s16(v & 0xFFFF)) & 0xFFFFFFFF)
                writes = rt if (o == 0x0F or 8 <= o <= 14 or 0x20 <= o <= 0x26) else \
                    ((v >> 11) & 31 if o == 0 else None)
                if writes == reg:
                    break
    return out


def audit_dead_range(body, base):
    """Prove EFFECT and the bss dead in Bi-O's overlay body once the six routines are replaced:
    every reference into them comes from inside EFFECT, from a replaced routine's old body, or
    from Bi-O's header jump-table words, which only code inside EFFECT reads. Returns the
    reference counts; raises on anything else."""
    side_of(base)
    if len(body) != BODY_SIZE[base]:
        raise ValueError(f'overlay body is {len(body)} bytes, Bi-O\'s is {BODY_SIZE[base]}')
    lo, hi = effect(base)
    digest = hashlib.sha256(body[lo:hi]).hexdigest()[:16]
    if digest != EFFECT_SHA256[base]:
        raise ValueError(f'+{lo:#x}..+{hi:#x} is not Bi-O\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    replaced = [(offset(base, a), offset(base, b)) for a, b in REPLACED.values()]
    for name, off in LIVE_ENTRIES.items():
        if inside(offset(base, off), (lo, hi)):
            raise ValueError(f'live entry {name} in the effect range')
    # header words (before EFFECT) that point into EFFECT: Bi-O's switch tables
    tables = {o for o in range(0, lo, 4) if base + lo <= struct.unpack_from('<I', body, o)[0] < base + hi}
    bss = (len(body), WINDOW)
    counts = {'inside': 0, 'replaced': 0, 'tables': 0, 'bss': 0}
    for at, target in references(body, base):
        dead_source = inside(at, (lo, hi)) or any(inside(at, r) for r in replaced)
        if target - target % 4 in tables and not dead_source:
            raise ValueError(f'+{at:#x} reads Bi-O\'s jump table at +{target:#x}')
        if inside(target, bss):
            if not dead_source:
                raise ValueError(f'+{at:#x} references the overlay bss at +{target:#x}')
            counts['bss'] += 1
            continue
        if not inside(target, (lo, hi)):
            continue
        if inside(at, (lo, hi)):
            counts['inside'] += 1
        elif any(inside(at, r) for r in replaced):
            counts['replaced'] += 1
        elif at in tables:
            counts['tables'] += 1
        else:
            raise ValueError(f'+{at:#x} references +{target:#x} inside the effect range')
    return counts


def dead_ranges(body, base):
    """[(start, end)] cleared by install(): EFFECT, the replaced routines' old bodies and the
    header words that point into EFFECT (Bi-O's switch tables)."""
    lo, hi = effect(base)
    out = [(lo, hi)] + [(offset(base, a), offset(base, b)) for a, b in REPLACED.values()]
    out += [(o, o + 4) for o in range(0, lo, 4) if base + lo <= struct.unpack_from('<I', body, o)[0] < base + hi]
    return sorted(out)


def install(dbi, base):
    """Bi-O's DBI_ (12-byte header + body) with Gas-O's routines in place and the bss grown to
    hold the effect state."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    if dbi[:4] != b'DBI_' or size != BODY_SIZE[base] or bss != RETAIL_BSS:
        raise ValueError('not Bi-O\'s retail DBI_ for this side')
    body = bytearray(dbi[12:12 + size])
    audit_dead_range(bytes(body), base)
    blocks, names = link_side(base)
    # No Bi-O remnants: the audited dead code and the header table words that point into it
    # are cleared (nothing reads them), so neither the game nor the relink's analysis can
    # follow them into the code placed there.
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
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:12 + BODY_SIZE[base]], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()},
              f'state +{names["__state_start"] - base:#x}..+{names["__state_end"] - base:#x}',
              f'bss {bss_size(base, names)}')
