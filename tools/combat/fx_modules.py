"""Character effect modules in the overlays' load windows (NEW CE, combat rebalance Phase D, 2026-11-21).

Every profile in tools/combat/combat_tuning.json with an effect is hosted by its characters' overlays: for each
character id, side and overlay copy (costume 1 and 2 rows, which are byte-identical), this build step

  - compiles decomp/combat_fx/combat_fx_module.c for that character and side (-DFX_NAME/FX_ID/FX_EFFECT/FX_SIDE),
    linked against the pool's symbols (decomp/timing_display/imported.json) in prelink (Studio) layout: the
    relink then moves its match-global accesses like any overlay code;
  - grows the overlay's DBI_: its bss becomes explicit zeros (the loader wrote zeros there anyway), then a stub
    and the module follow, all inside the side's 0x7654-byte load window;
  - moves the first two instructions of the overlay's Setup routine (exe CharOverlay_Setup [side][id], called on
    every load and retry) into the stub, which stores the module's address in CE_FxMod[side] (only while Game
    Flow is the mode overlay: the CE_FxModTag guard, 2026-11-25) and continues.

Then it proves the registration safe: no DBI_ in the archive holds a tag-like word (CB_FX_TAG | id) at any module
header address of its side except the module's own copies, so Combat_Reset's tag check cannot accept a pointer
that another overlay's load has overwritten (decomp/game_flow/match_judge/combat_fx.h).

Runs in tools/build.py after hiro_jp (Hiro's smoke code is appended first) and before the relink.

    python tools/combat/fx_modules.py            # compile every module, print sizes and room (needs a build's prelink)
"""
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import hiro_jp as H                     # noqa: E402  (archive helpers: table, entry, children, room, with_child, j)
from ce_c_functions import toolchain    # noqa: E402

SOURCE = ROOT / 'decomp/combat_fx/combat_fx_module.c'
TUNING = ROOT / 'tools/combat/combat_tuning.json'
RECEIPT = ROOT / 'decomp/timing_display/imported.json'
WORK = Path(os.environ.get('BAG2CE_FX_WORK', ROOT / 'BAG2_build/generated/combat_fx'))
BASE = (0x801CC510, 0x801D3B64)
WINDOW = 0x7654
SETUP_TABLE, OVERLAY_ROWS = 0x800549FC, 0x800448CC      # [side][19] words; CE's live [costume 4][side][18] halfwords
# (costumes 0/1 equal retail 80056778; 2/3 are Heat's Frida rows and everyone else's costume-1 rows)
TAG, TAG_MASK = 0xCEF10000, 0xFFFFFF00
STUB_WORDS = 13
# 2026-11-25: the stub stores only while the pool word CE_FxModTag holds this (Game Flow loaded; combat.c)
FXMOD_MAGIC = 0x47584D46
POOL_SYMBOLS = ('CE_Combat', 'CE_FxMod', 'CE_FxModTag', 'Combat_AddMeter', 'Combat_Gravity')
EFFECTS = {'siphon': 1, 'curse': 2, 'gravity': 3, 'drain': 4, 'copy': 5, 'trap': 6, 'transform': 7, 'interfere': 8}
# exe routines a module calls (P4 group A, 2026-11-22); globals come from the source's `/* @0x... */` externs
FUNCTIONS = {'rand': 0x8004B5DC,
             'PolyFT4_DrawScaledCentered_Exe': 0x8002D68C,   # 2026-11-23: the score feedback's digits
             'g_SinTable': 0x8004F800}                       # 2026-11-23: Transmutation's circling (exe data)
CALLBACKS = 6                           # CombatFx: hit, points, gain, bar, row, pick (combat_fx.h)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-Oz',
         '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector', '-fno-unwind-tables',
         '-fno-asynchronous-unwind-tables', '-fno-zero-initialized-in-bss', '-Wall', '-Werror']


def hi(a):
    return (a + 0x8000) >> 16 & 0xFFFF


def lo(a):
    return a & 0xFFFF


def modules():
    """(profile name, character id, effect number) for every profile with an effect."""
    t = json.loads(TUNING.read_text(encoding='utf-8'))
    return [(p['name'], cid, EFFECTS[p['effect']]) for p in t['profiles'] if p['effect'] != 'none' for cid in p['ids']]


def pool_symbols():
    """The pool's symbols, from the receipt of its last import; the receipt must match the current sources."""
    import timing_display
    r = json.loads(RECEIPT.read_text())
    if r.get('inputs') != timing_display.inputs():
        raise SystemExit('fx_modules: the pool receipt is stale (run python tools/timing_display.py --offline first)')
    missing = [n for n in POOL_SYMBOLS if n not in r['symbols']]
    if missing:
        raise SystemExit(f'fx_modules: the pool has no {missing}')
    return {n: r['symbols'][n] for n in POOL_SYMBOLS}


class Exe:
    def __init__(self, data):
        self.data, self.load = data, struct.unpack_from('<I', data, 0x18)[0]

    def word(self, a, n=4):
        o = 0x800 + a - self.load
        return int.from_bytes(self.data[o:o + n], 'little')


def copies(exe, cid):
    """[(side, archive row, DBI_ child)] of a character's overlays, and its Setup offset per side."""
    import port_registry
    if cid < 18:
        rows = [(side, exe.word(OVERLAY_ROWS + 2 * (cos * 36 + side * 18 + cid), 2), 1 - side)
                for cos in (0, 1) for side in (0, 1)]
        template = cid
    else:
        p = next(p for p in port_registry.characters() if p['id'] == cid)
        if p.get('studio_rows'):          # Frida (19): her own rows, laid out as a retail character's (P4 group B)
            r = p['rows']
            rows = [(0, r['tex1'], 1), (1, r['tex2'], 0), (0, r['alt_tex1'], 1), (1, r['alt_tex2'], 0)]
            setup = [exe.word(SETUP_TABLE + 4 * (side * 19 + p['template'])) - BASE[side] for side in (0, 1)]
            return rows, setup
        names = {f"{p['name']} - P1": 0, f"{p['name']} - P2": 1, f"{p['name']} - Alt - P1": 0,
                 f"{p['name']} - Alt - P2": 1}
        rows = [(names[n], row, child) for n, _, row, child in port_registry.code_rows() if n in names]
        if len(rows) != 4:
            raise ValueError(f'fx_modules: {p["name"]} has {len(rows)} overlay rows, expected 4')
        template = p['template']
    setup = [exe.word(SETUP_TABLE + 4 * (side * 19 + template)) - BASE[side] for side in (0, 1)]
    return rows, setup


def movable(w0, w1):
    """The two Setup words can run from the stub: no PC-relative branch, no call, no register jump; a j in the
    first word takes the second as its delay slot and leaves the stub (Hamm-style CE trampolines)."""
    def kind(w):
        op, fn = w >> 26, w & 0x3F
        if op in (1, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23) or (op == 0 and fn in (8, 9)):
            return 'bad'
        return 'j' if op == 2 else 'ok'
    return kind(w0) in ('ok', 'j') and kind(w1) == 'ok'


def externs():
    """Address-marked externs of the module source (`extern T name; /* @0x8006EE8C */`), as the pool's own build
    binds them (tools/timing_display.py), plus FUNCTIONS. Prelink addresses: the relink moves them like any
    overlay code's."""
    out = dict(FUNCTIONS)
    for m in re.finditer(r'extern [^;]*?\b(\w+)(?:\[[^\]]*\])*;\s*/\* @0x([0-9A-Fa-f]{8})\b', SOURCE.read_text()):
        out[m[1]] = int(m[2], 16)
    return out


def compile_module(name, cid, effect, side, address, symbols):
    """Linked bytes of one module (its header first) at `address`."""
    tc = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    stem = WORK / f'{name}_{cid}_p{side + 1}'
    o, elf, ld, out = (stem.with_suffix(s) for s in ('.o', '.elf', '.ld', '.bin'))
    defines = [f'-DFX_NAME={name.upper()}', f'-DFX_ID={cid}', f'-DFX_EFFECT={effect}', f'-DFX_SIDE={side}']
    subprocess.run([str(tc['gcc']), *FLAGS, *defines, '-c', str(SOURCE), '-o', str(o)], check=True)
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'PROVIDE({n} = 0x{a:08X});\n' for n, a in
                                                  {**externs(), **symbols}.items()) +
                  'PROVIDE(g_MatchBss = 0x8005E2E8);\n'
                  f'SECTIONS {{\n.fx 0x{address:08X} : {{ *(.fxhead) *(.text*) *(.rodata*) *(.data*) *(.bss*) '
                  '*(COMMON) . = ALIGN(4); }\n'
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug*) }\n}\n')
    subprocess.run([str(tc['ld']), '--no-undefined', '--fatal-warnings', '-T', str(ld), '-o', str(elf), str(o)],
                   check=True)
    syms = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    head = [int(f[0], 16) for f in (l.split() for l in syms.splitlines()) if f and f[-1] == 'FxHeader']
    if head != [address]:
        raise ValueError(f'fx_modules: {name} P{side + 1}: the header is not first ({head})')
    sections = subprocess.check_output([str(tc['objdump']), '-h', str(elf)], text=True)
    if re.search(r'^\s*\d+\s+(?!\.fx\b)\.\S+\s+[0-9a-f]*[1-9a-f]', sections, re.M):
        raise ValueError(f'fx_modules: {name} P{side + 1}: output outside .fx:\n{sections}')
    subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', '.fx', str(elf),
                    str(out)], check=True)
    (stem.with_suffix('.dis.txt')).write_text(subprocess.check_output([str(tc['objdump']), '-d', str(elf)], text=True))
    blob = out.read_bytes()
    tag, = struct.unpack_from('<I', blob, 0)
    fns = struct.unpack_from(f'<{CALLBACKS}I', blob, 16)
    if tag != TAG | cid or not all(address < f < address + len(blob) for f in fns):
        raise ValueError(f'fx_modules: {name} P{side + 1}: bad header {tag:08X} {fns}')
    return blob


def stub(side, header, setup, w0, w1, symbols):
    """2026-11-25: the store is guarded. Character overlays also load while Stage Play is the mode overlay (the
    endings, Dance View), where CE_FxMod's address is Stage Play code: the unguarded store crashed Pander's ending
    (user, 2026-11-25). The stub stores only while the pool word CE_FxModTag reads FXMOD_MAGIC (Game Flow loaded).
    Clobbers v0, v1 and t9, which hold nothing at Setup's entry (the unguarded stub already clobbered v0 and v1;
    some Setups' first words write them, e.g. `lw t1, 0x28(a0); addiu v0, zero, 1` at +0x2bbc)."""
    slot, tag = symbols['CE_FxMod'] + 4 * side, symbols['CE_FxModTag']
    words = (0x3C030000 | hi(tag), 0x8C790000 | lo(tag),            # lui v1 / lw t9: the pool's tag word
             0x3C020000 | FXMOD_MAGIC >> 16, 0x34420000 | FXMOD_MAGIC & 0xFFFF,   # lui v0 / ori v0: the magic
             0x14000000 | 25 << 21 | 2 << 16 | 4,                   # bne t9, v0, (Setup's moved words)
             0x3C030000 | hi(slot),                                 #  lui v1 (delay slot)
             0x3C020000 | hi(header), 0x24420000 | lo(header),     # lui v0 / addiu v0: the header
             0xAC620000 | lo(slot),                                 # sw v0: CE_FxMod[side]
             w0, w1, H.j(setup + 8), 0)                             # Setup's first two words, then the rest of it
    return struct.pack(f'<{STUB_WORDS}I', *words)


def grown(dbi, side, setup_offset, module, header_offset, symbols):
    """The DBI_ with the stub and module appended after its bss, and Setup's first two words jumping to the stub."""
    size, bss = struct.unpack_from('<II', dbi, 4)
    body = bytearray(dbi[12:12 + size]) + bytes(bss)
    body += bytes(-len(body) & 3)
    at = len(body)
    if at + 4 * STUB_WORDS != header_offset:
        raise ValueError('fx_modules: layout moved')
    w0, w1 = struct.unpack_from('<2I', body, setup_offset)
    if not movable(w0, w1):
        raise ValueError(f'fx_modules: Setup +{setup_offset:#x} starts with {w0:08X} {w1:08X}, which cannot move')
    body += stub(side, BASE[side] + header_offset, BASE[side] + setup_offset, w0, w1, symbols) + module
    if len(body) > WINDOW:
        raise ValueError(f'fx_modules: {len(body)} bytes exceed the {WINDOW:#x}-byte window')
    struct.pack_into('<2I', body, setup_offset, H.j(BASE[side] + at), 0)
    return b'DBI_' + struct.pack('<II', len(body), 0) + bytes(body)


def unmodule(mine, want, base):
    """mine with its effect-module install undone, if and only if that install is exactly what grown() writes on
    want's layout: want's body unchanged up to its size, then zeros for its bss and the alignment, the stub (header
    address and a store to a CE_FxMod slot behind the CE_FxModTag guard, two moved words, j Setup + 8, nop: exactly
    stub()'s words), a module header with a tag, and the one
    `j stub; nop` at Setup whose two moved words go back. Anything else returns mine unchanged, so the "BAG2 X is
    untouched" guards (test_heat1_port, test_bdog_port, test_hiro1_port) still fail on any other change. Both are
    DBI_ children loaded at `base`."""
    if mine[:4] != b'DBI_' or want[:4] != b'DBI_' or len(mine) <= len(want):
        return mine
    size, bss = struct.unpack_from('<II', want, 4)
    msize, mbss = struct.unpack_from('<II', mine, 4)
    stub_at = size + bss + 3 & ~3
    header = stub_at + 4 * STUB_WORDS
    body = mine[12:]
    if mbss or msize != len(body) or len(body) < header + 16 + 4 * CALLBACKS or any(body[size:stub_at]):
        return mine
    w = struct.unpack_from(f'<{STUB_WORDS}I', body, stub_at)
    if base not in BASE or w[11] >> 26 != 2 or not movable(w[9], w[10]):
        return mine
    tag, = struct.unpack_from('<I', body, header)
    setup = ((w[11] & 0x3FFFFFF) << 2 | base & 0xF0000000) - 8 - base
    symbols = json.loads(RECEIPT.read_text())['symbols']
    # 2026-11-25: the whole stub must be exactly what stub() writes for this side, header and Setup
    if body[stub_at:header] != stub(BASE.index(base), base + header, base + setup, w[9], w[10], symbols):
        return mine
    jump = struct.pack('<2I', H.j(base + stub_at), 0)
    sites = [o for o in range(0, size - 7, 4) if body[o:o + 8] == jump]
    if tag & TAG_MASK != TAG or sites != [setup]:
        return mine
    out = bytearray(body[:size])
    struct.pack_into('<2I', out, setup, w[9], w[10])
    return b'DBI_' + struct.pack('<II', size, bss) + bytes(out)


def unmodule_inferred(mine, base):
    """mine with its effect-module install undone, for an overlay whose pre-module DBI_ is not at hand (a port's
    own overlay, test_bdog_port): the pre-module body is taken to end at the stub (its bss counted as explicit
    zeros), and unmodule() then checks the stub, the moved words and the single Setup jump exactly. Anything else
    returns mine unchanged."""
    if mine[:4] != b'DBI_':
        return mine
    body = mine[12:]
    for h in range(4 * STUB_WORDS, len(body) - 16 - 4 * CALLBACKS + 1, 4):
        if struct.unpack_from('<I', body, h)[0] & TAG_MASK == TAG:
            at = h - 4 * STUB_WORDS
            out = unmodule(mine, b'DBI_' + struct.pack('<II', at, 0) + body[:at], base)
            if out is not mine:
                return out
    return mine


def plan(data, exe_bytes, symbols=None, log=print):
    """{(row, child): new DBI_} and the module header offsets per side, for an archive and its executable."""
    symbols = symbols or pool_symbols()
    exe, toc = Exe(exe_bytes), H.table(data)
    out, headers = {}, ({}, {})
    for name, cid, effect in modules():
        rows, setup = copies(exe, cid)
        for side in (0, 1):
            kids = [(row, child, H.children(H.entry(data, toc, row))[child]) for s, row, child in rows if s == side]
            if any(k[:4] != b'DBI_' for _, _, k in kids):
                raise ValueError(f'fx_modules: {name} P{side + 1}: a copy is not an overlay')
            # Usually both costume rows hold the same bytes; where CE made them differ (Capoeira's costume 2,
            # 2026-11-22) each distinct overlay gets its own module at its own header (same Setup offset).
            for dbi in dict.fromkeys(k for _, _, k in kids):
                mine = [(row, child) for row, child, k in kids if k == dbi]
                size, bss = struct.unpack_from('<II', dbi, 4)
                header = (size + bss + 3 & ~3) + 4 * STUB_WORDS
                module = compile_module(name, cid, effect, side, BASE[side] + header, symbols)
                new = grown(dbi, side, setup[side], module, header, symbols)
                for row, child in mine:
                    out[(row, child)] = new
                headers[side][header] = cid
                log(f'{name} (id {cid}) P{side + 1}: module {len(module)} bytes at +{header:#06x}, '
                    f'window {WINDOW - len(new) + 12} bytes left, rows {[r for r, _ in mine]}')
    return out, headers


def check_tags(data, headers, installed):
    """No DBI_ leaf holds a tag-like word at a module header offset, except a module's own copies."""
    bad = []
    for offset, leaf in H.walk(data, 0):
        if leaf[:4] != b'DBI_':
            continue
        body = leaf[12:]
        for side in (0, 1):
            for h, cid in headers[side].items():
                if h + 4 <= len(body):
                    w, = struct.unpack_from('<I', body, h)
                    if w & TAG_MASK == TAG and not (leaf in installed and w == TAG | cid):
                        bad.append((offset, side, h, w))
    if bad:
        raise ValueError(f'fx_modules: tag-like words at module addresses: {bad[:8]}')


def install(data, exe_bytes, log=print):
    """Build step: the archive with every effect module installed."""
    new, headers = plan(data, exe_bytes, log=log)
    out = bytearray(data)
    by_row = {}
    for (row, child), dbi in new.items():
        by_row.setdefault(row, []).append((child, dbi))
    for row, items in sorted(by_row.items()):
        current = H.table(bytes(out))
        blob = bytes(H.entry(out, current, row))
        for child, dbi in items:
            blob = H.with_child(blob, child, dbi)
        space = H.room(current, row, len(out))
        if len(blob) <= space:
            where = current[row][0]
            out[where:where + space] = blob.ljust(space, b'\0')
        else:
            out.extend(b'\0' * (-len(out) & 0x7FF))
            where = len(out)
            out.extend(blob)
        struct.pack_into('<II', out, 8 + 8 * row, where, len(blob))
    out.extend(b'\0' * (-len(out) & 0x7FF))
    check_tags(bytes(out), headers, set(new.values()))
    log(f'{len(new)} overlay copies with effect modules, tags checked')
    return bytes(out)


def main():
    """Dry run on a build's prelink files with the symbols of the pool's last compile (not its receipt)."""
    build = Path(os.environ.get('BAG2CE_CANDIDATE', ROOT / 'BAG2_build/tests/combat-rebalance-y')) / 'prelink'
    compiled = json.loads((ROOT / 'BAG2_build/generated/timing_display/symbols.json').read_text())
    plan((build / 'BUST2.BIN').read_bytes(), (build / 'SLUS_011.59').read_bytes(),
         {n: compiled[n] for n in POOL_SYMBOLS})


if __name__ == '__main__':
    main()
