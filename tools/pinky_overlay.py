"""Compile Pinky's overlay routines (decomp/pinky/overlay/*.c) into Kelly's overlay.

The C is the source; this only compiles it with the PSn00bSDK MIPS GCC used by
tools/ce_c_functions.py, links each routine at Kelly's routine address for one
side, checks it fits the room Kelly's routine had, and returns the bytes.

    python tools/pinky_overlay.py      # audit, compile both sides and print the sizes

Placement (offsets in Kelly's DBI_ body; P1 base 801CC510, P2 801D3B64):
  ROUTINES  five routines at Kelly's entry points (the exe calls them per [side][id]);
  TAROT     all of pinky_tarot.c in Kelly's attack/effect code +0x1E4..+0x3DBC,
            which nothing reaches once those five are replaced. audit_dead_range()
            re-proves that on the overlay being patched, and install() refuses
            otherwise. Evidence: notes/pinky_port/PORTING_LOG.md "Tarot-card attack".

Resident addresses. Code compiled into this overlay reaches the executable through
linker symbols (FUNCTIONS, GLOBALS, TABLES). Pinky's overlay is in archive rows
appended by tools/build_pinky.py, outside the Studio manifest. The build's global-data
relink (tools/relayout.py apply) adds those rows itself (native_tables.CODE_ROWS) so the
Kelly code they keep is relinked, but it leaves the ranges this module compiles as built
(native_tables.linked_ranges): this code is linked at the addresses the relinked
executable uses, relayout.linked() for globals and the native_tables.layout() home for
the per-character tables (a Studio address would not do for a table that moved and grew).
Executable code and initialised data below 8005E2E0 do not move.
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_c_functions import toolchain

ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT/'decomp/pinky/overlay'
SOURCES = ('pinky_overlay', 'pinky_tarot')
SOURCE = SOURCE_DIR/'pinky_overlay.c'
WORK = ROOT/'BAG2_build/generated/pinky/overlay'
BASES = (0x801CC510, 0x801D3B64)          # overlay body, P1 / P2
BODY_SIZE = 25068                         # Kelly's DBI_ body (rows 97/98), bss 1729 follows
# routine -> (offset in Kelly's overlay body, room, data sections linked after it)
ROUTINES = {
    'pinky_node_map': (0x3DBC, 0x228, ('map',)),
    'pinky_hand': (0x3FE4, 0xA8C, ('hand',)),
    'pinky_frame': (0x4D24, 0xF4, ()),
    'pinky_init': (0x4E1C, 0xF0, ('init',)),
    'pinky_attack': (0x4A70, 8, ()),
}
# Pinky's tarot effect (every section of pinky_tarot.c) over Kelly's attack and effect code.
TAROT = (0x1E4, 0x3DBC)
TAROT_ROOM = TAROT[1] - TAROT[0]
# sha256 of Kelly's retail bytes in TAROT (rows 97 / 98): the audited code is the code replaced.
TAROT_SHA256 = {0x801CC510: '8d2c855692c4547f', 0x801D3B64: 'e978d0fc1400949e'}
# Kelly's original routines whose entry points are now Pinky's (the exe tables keep pointing
# at the entries; nothing enters their old bodies elsewhere), and her hair update, which only
# they call. Full original extents, beyond the room given to the C above.
REPLACED = {
    'node map': (0x3DBC, 0x3FE4), 'hand handler': (0x3FE4, 0x4A70), 'attack wrapper': (0x4A70, 0x4A98),
    'hair update': (0x4A98, 0x4D1C), 'per-frame hook': (0x4D24, 0x4E1C), 'init': (0x4E1C, 0x54F0),
}
# Kelly's jump tables at +0x14..+0x2C point into TAROT; audit_dead_range() checks that only
# code inside TAROT reads them.
TAROT_TABLES = (0x14, 0x2C)
# Entry points the exe still calls for id 21 (template Kelly; tools/test_pinky_overlay.py
# reads them from the retail tables): HandlerA (Kelly's `jr ra`) and the five routines.
LIVE_ENTRIES = {'HandlerA': 0x4D1C, 'HandlerB': 0x4D24, 'Init': 0x3DBC, 'Setup': 0x4E1C,
                'Event': 0x3FE4, 'HandlerC': 0x4A70}

# Resident executable functions: name -> (BAG2 address, BAG1 twin, evidence).
FUNCTIONS = {
    'ApplyMatrixLV': (0x8004588C, 0x8004ACCC, 'byte-identical'),
    'RotMatrix': (0x8004633C, 0x8004BA5C, 'identical apart from the rcossin table and its internal calls'),
    'TransMatrix': (0x80045DDC, 0x8004AE8C, 'byte-identical'),
    'ScaleMatrix': (0x80045E0C, 0x8004AEBC, 'byte-identical'),
    'CompMatrix': (0x8004572C, 0x8004AB6C, 'byte-identical'),
    'SetRotMatrix': (0x80045F4C, 0x8004AFFC, 'byte-identical'),
    'SetTransMatrix': (0x80045FDC, 0x8004B08C, 'byte-identical'),
    'RotTransPers4': (0x8004619C, 0x8004B56C, 'byte-identical'),
    'NormalClip': (0x8004616C, 0x8004B53C, 'byte-identical'),
    'SetPolyFT4': (0x8004AE6C, 0x8004FB0C, 'byte-identical'),
    'SetSemiTrans': (0x8004AD9C, 0x8004FA0C, 'identical apart from its internal call'),
    'Rand': (0x8004B5DC, 0x800500FC, 'BIOS A(0x2F) stub, byte-identical'),
    'Sfx_Play': (0x8002D230, 0x800350E4, 'Frida/Hamm mapping, runtime-tested'),
    'Sfx_PlayOnVoice': (0x8002D050, 0x80034F40, 'Likely: same slot layout, called the same way by Sfx_Play'),
}
# NEW CE parry reflect (decomp/ports/port_reflect.h, 2026-11-12): MatchSide and g_JudgeTick, read the way
# native BAG2 attack effects read them. BAG1 has no twin (its per-side record 80068758 is another layout).
REFLECT_GLOBALS = {
    'g_match_side': (0x8005FC18, 2 * 0x32, None),
    'g_judge_tick': (0x8005FBC8, 1, None),
}
# Resident globals at their Studio (pre-relink) address: name -> (address, bytes, BAG1 twin).
GLOBALS = {
    'g_frame_step': (0x8006EE8C, 4, 0x800774E8),
    'g_paused': (0x8005E7C4, 1, 0x800674A4),
    'g_actor': (0x80060E30, 16, 0x80069390),
    'g_screen_mat': (0x8005E4D0, 0x20, 0x800613B8),
    'g_ot': (0x8006EE88, 4, 0x800774E4),
    'g_prim_next': (0x80052E10, 4, 0x80056D48),
    'g_voices': (0x8006EEE8, 14 * 8, 0x80077540),
    **REFLECT_GLOBALS,
}
# Per-character executable tables that tools/native_tables.py moves: symbol -> table name.
TABLES = {'g_tex_slots': 'CharTexSlots'}

FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0',
         '-Os', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-zero-initialized-in-bss',
         '-fno-stack-protector', '-fno-unwind-tables', '-fno-asynchronous-unwind-tables',
         '-fno-tree-loop-distribute-patterns', '-ffunction-sections', '-fdata-sections', '-Wall', '-Werror']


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


def link_side(base):
    """Compile and link for the overlay loaded at base.

    Returns (blocks, symbols): blocks {name: (offset, room, bytes, text bytes)}, symbols {name: address}.
    """
    tools = toolchain()
    tool = lambda name: str(tools['gcc']).replace('gcc.exe', name + '.exe')
    WORK.mkdir(parents=True, exist_ok=True)
    objects = []
    for name in SOURCES:
        obj = WORK/f'{name}.o'
        subprocess.run([str(tools['gcc']), *FLAGS, '-I', str(SOURCE_DIR), '-c', str(SOURCE_DIR/f'{name}.c'),
                        '-o', str(obj)], check=True)
        objects.append(str(obj))
    elf = WORK/f'pinky_overlay_{base:08X}.elf'
    symbols = ''.join(f'{name} = 0x{address:08X};\n' for name, (address, _) in resident().items())
    sections = ''.join(
        f' .{name} 0x{base + off:08X} : {{ *(.text.{name}) __{name}_text_end = .; '
        + ''.join(f'*(.rodata.{d}) ' for d in data) + '}\n'
        for name, (off, room, data) in ROUTINES.items())
    sections += (f' .tarot 0x{base + TAROT[0]:08X} : {{ *pinky_tarot.o(.text*) __tarot_text_end = .; '
                 '*pinky_tarot.o(.rodata*) *pinky_tarot.o(.data*) }\n')
    script = WORK/'pinky_overlay.ld'
    script.write_text(symbols + 'SECTIONS {\n' + sections +
                      ' /DISCARD/ : { *(.comment) *(.MIPS.*) *(.reginfo) *(.pdr) *(.gnu.*) *(.note*) }\n}\n')
    subprocess.run([tool('ld'), '-T', str(script), '-e', 'pinky_init', '--no-check-sections',
                    *objects, '-o', str(elf)], check=True)
    leftover = subprocess.run([tool('objdump'), '-h', str(elf)], check=True, capture_output=True,
                              text=True).stdout
    for kind in ('.text', '.data', '.bss', '.sbss', '.rodata', '.scommon'):
        if f' {kind} ' in leftover or f' {kind}.' in leftover:
            raise ValueError(f'unplaced section {kind} in {elf.name}')
    names = {}
    for line in subprocess.run([tool('nm'), str(elf)], check=True, capture_output=True,
                               text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            names[parts[2]] = int(parts[0], 16) & 0xFFFFFFFF
    blocks = {}
    for name, (off, room) in [*((n, (o, r)) for n, (o, r, _) in ROUTINES.items()), ('tarot', (TAROT[0], TAROT_ROOM))]:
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
    return blocks, names


def compile_side(base):
    """{offset in the overlay body: bytes} for the overlay loaded at base."""
    return {off: code for off, room, code, text in link_side(base)[0].values()}


def _s16(x):
    return x - 0x10000 if x & 0x8000 else x


def references(body, base):
    """[(referrer offset, target offset)] for every j/jal target, pointer word and lui-pair
    address in the overlay body that lands in the body or its bss."""
    n = len(body) // 4
    words = struct.unpack('<%dI' % n, body[:n * 4])
    end = base + len(body) + 0x800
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
    """Prove TAROT dead in Kelly's overlay body: every reference into it comes from inside it,
    from a replaced routine's old body, or from her jump tables at TAROT_TABLES, which only code
    inside TAROT reads. Returns the reference counts; raises on anything else."""
    if len(body) != BODY_SIZE:
        raise ValueError(f'overlay body is {len(body)} bytes, Kelly\'s is {BODY_SIZE}')
    digest = hashlib.sha256(body[TAROT[0]:TAROT[1]]).hexdigest()[:16]
    if digest != TAROT_SHA256[base]:
        raise ValueError(f'+{TAROT[0]:#x}..+{TAROT[1]:#x} is not Kelly\'s audited code ({digest})')
    inside = lambda off, r: r[0] <= off < r[1]
    for name, off in LIVE_ENTRIES.items():
        if inside(off, TAROT):
            raise ValueError(f'live entry {name} +{off:#x} in the tarot range')
    counts = {'inside': 0, 'replaced': 0, 'tables': 0}
    refs = references(body, base)
    for at, target in refs:
        if inside(target, TAROT_TABLES) and not inside(at, TAROT) and not inside(at, TAROT_TABLES):
            raise ValueError(f'+{at:#x} reads Kelly\'s jump table at +{target:#x}')
        if not inside(target, TAROT):
            continue
        if inside(at, TAROT):
            counts['inside'] += 1
        elif any(inside(at, r) for r in REPLACED.values()):
            counts['replaced'] += 1
        elif inside(at, TAROT_TABLES):
            counts['tables'] += 1
        else:
            raise ValueError(f'+{at:#x} references +{target:#x} inside the tarot range')
    return counts


def install(dbi, base):
    """Kelly's DBI_ (12-byte header + body) with Pinky's routines in place."""
    body = bytearray(dbi[12:])
    audit_dead_range(bytes(body), base)
    for off, code in compile_side(base).items():
        body[off:off + len(code)] = code
    return dbi[:12] + bytes(body)


if __name__ == '__main__':
    import pinky_assets
    retail = pinky_assets.f.kids(pinky_assets.f.BAG2_BIN.read_bytes())
    for row, base in zip(pinky_assets.TEX_ROWS, BASES):
        dbi = next(c for c in pinky_assets.f.kids(retail[row]) if c[:4] == b'DBI_')
        print(f'{base:08X} dead-range audit', audit_dead_range(dbi[12:], base))
        blocks, names = link_side(base)
        print(f'{base:08X}', {n: f'+{o:#x} {len(c)}/{r}' for n, (o, r, c, t) in blocks.items()})
