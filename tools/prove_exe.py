"""Two-reference proof of resident executable routines (NEW CE 2026-11-26; notes/ce_census_20261126/HANDOFF.md).

Each unit names a routine of the main executable, the readable C that reconstructs it, a randomized state and the
callees to stub. The C is compiled on its own (psn00bsdk gcc, no runtime) and placed at BLOB, a free RAM range; its
externs resolve to the address written in the comment of their declaration (the readable sources' convention:
`extern int g_X; /* 8006EE98 */`, `void F(...); /* 8003BD5C */`). It then runs in unicorn beside:

  retail  the USA executable (extracted/USA/SLUS_011.59), the C with -DBAG2CE=0;
  ce      the shipped CE executable (a build's prelink/SLUS_011.59, Studio layout), the C with -DBAG2CE=1;
  final   the disc's executable (files/SLUS_011.59, after tools/relayout.py), the C with -DBAG2CE=1 -DBAG2CE_LINKED=1:
          externs, the state's addresses and values, and stub addresses go through the relink's own map (moved BSS
          +SHIFT, save-block instances, character tables to their new homes with re-strided rows); the C selects the
          relinked layout (32-row tables) and the final-link code rewrites with BAG2CE_LINKED (NEW CE, 2026-11-26).

Both sides start from the same RAM (executable, Game Flow overlay, the state) and are compared on: every RAM byte
outside the stack, BLOB and the stub return slots; v0 (masked to the routine's return width); the callee-saved
registers; the ordered calls to stubbed routines with their arguments (masked to each argument's width). A stub
returns the next value of a per-state scripted sequence (identical on both sides). A routine whose CE bytes equal
retail needs no separate CE run to be the same code; it is still run, which also checks the CE callees it reaches.

    python tools/prove_exe.py [--units Sfx_Play,...] [--states N] [--modes retail,ce] [--out ...]
"""
import argparse
import json
import random
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from unicorn import Uc, UcError, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ce_census import resolve, dbi_code, exe_code  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
TC = ROOT / 'tools/toolchains/psn00bsdk-0.24/bin'
GCC, NM, OBJCOPY, LD = (TC / f'mipsel-none-elf-{n}.exe' for n in ('gcc', 'nm', 'objcopy', 'ld'))
DEFAULT_IMAGE = ROOT / 'BAG2_build/tests/candidate-20261126'   # candidate image C9F79E33 (5d9497bc), pinned 2026-11-27
OUT = ROOT / 'notes/ce_census_20261126/proof_exe.json'
BLOB = 0x801A0000
BLOB_END = 0x801B0000
SLOTS = 0x80171000              # stub return words
# The stack lives below the character overlay windows (P1 801CC510.., P2 801D3B64..801DB1B8): until 2026-11-27 it was
# at 801F0000 with 801D0000..801F0400 excluded from the comparison, which hid an overlay routine's writes into its
# own copy (found by a Setup proof's mutation check). 801B0000..801CC400 holds frames up to 0x1C000 bytes
# (TimTable_DecompressUpload takes 0x15058) and touches no code or data of either image.
SP = 0x801CC000
STACK = (0x801B0000, SP + 0x400)
RET = 0x80000300               # return sentinel (never executed)
GF_BASE = 0x8008F6C0
SAVED = [R.UC_MIPS_REG_S0, R.UC_MIPS_REG_S1, R.UC_MIPS_REG_S2, R.UC_MIPS_REG_S3, R.UC_MIPS_REG_S4,
         R.UC_MIPS_REG_S5, R.UC_MIPS_REG_S6, R.UC_MIPS_REG_S7, R.UC_MIPS_REG_S8]
ARGS = [R.UC_MIPS_REG_A0, R.UC_MIPS_REG_A1, R.UC_MIPS_REG_A2, R.UC_MIPS_REG_A3]
SCRATCH = [R.UC_MIPS_REG_V1, R.UC_MIPS_REG_T0, R.UC_MIPS_REG_T1, R.UC_MIPS_REG_T2, R.UC_MIPS_REG_T3,
           R.UC_MIPS_REG_T4, R.UC_MIPS_REG_T5, R.UC_MIPS_REG_T6, R.UC_MIPS_REG_T7, R.UC_MIPS_REG_T8,
           R.UC_MIPS_REG_T9, R.UC_MIPS_REG_AT]


# ---- compile ---------------------------------------------------------------------------------------------------
def addresses(src_text, ovl_base=None):
    """{name: address} from declarations with an address comment in the source; `/* ovl+0x11F0 */` is relative to
    the overlay copy's base (character overlays: one C for the P1 and P2 copies)."""
    out = {}
    for line in src_text.splitlines():
        mo = re.search(r'/\*[^*]*?\bovl\+0x([0-9A-Fa-f]+)', line)
        if mo and ovl_base is not None:
            decl = line.split('/*')[0]
            names = [n for n in re.findall(r'\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:\(|;|,|\[)', decl)
                     if n not in ('extern', 'const', 'void', 'int', 'static', 'struct')]
            if names:
                out.setdefault(names[0], ovl_base + int(mo[1], 16))
            continue
        m = re.search(r'/\*[^*]*?\b(?:0x)?(80[0-9A-Fa-f]{6})\b', line)
        if not m or '(' not in line.split('/*')[0] and 'extern' not in line:
            continue
        decl = line.split('/*')[0]
        names = re.findall(r'\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:\(|;|,|\[)', decl)
        for n in names:
            if n not in ('extern', 'const', 'void', 'int', 'u8', 'u16', 'u32', 's8', 's16', 's32', 'char', 'short',
                         'unsigned', 'signed', 'static', 'volatile', 'struct'):
                out.setdefault(n, int(m[1], 16))
                break
    return out


_TABLES = None


def linked(a):
    """Final (relinked) address of a Studio-layout address: character tables to their new homes (rows re-strided),
    save-block instances, moved BSS (+SHIFT); anything else unchanged."""
    global _TABLES
    if _TABLES is None:
        import native_tables
        native_tables.layout()
        _TABLES = [t for t in native_tables.TABLES if t.new is not None]   # executable and Game Flow homes
    for t in _TABLES:
        if t.old <= a < t.old + t.size:
            return t.new + t.remap_offset(a - t.old)
    import relayout
    return relayout.linked(a)


def compile_unit(src, defines, work, extra_symbols=None, translate=None, ovl_base=None):
    """(blob bytes, {symbol: address}) for `src` linked at BLOB."""
    work.mkdir(parents=True, exist_ok=True)
    obj, elf, ld = work / 'u.o', work / 'u.elf', work / 'u.ld'
    subprocess.run([str(GCC), '-O2', '-G0', '-march=r3000', '-mabi=32', '-EL', '-msoft-float', '-mno-abicalls',
                    '-fno-pic', '-ffreestanding', '-fno-builtin', '-nostdlib', '-std=gnu99', '-w',
                    '-fno-zero-initialized-in-bss', '-mno-check-zero-division', *defines, '-c', str(src),
                    '-o', str(obj)], check=True)
    undef = [l.split()[-1] for l in subprocess.run([str(NM), '-u', str(obj)], capture_output=True, text=True,
                                                    check=True).stdout.splitlines() if l.strip()]
    # the source's own address comments win over extra symbols (the CE pool names only fill what the source leaves)
    table = {**(extra_symbols or {}), **addresses(Path(src).read_text(encoding='utf-8'), ovl_base)}
    missing = [u for u in undef if u not in table]
    if missing:
        raise SystemExit(f'{src}: no address for {missing} (add an address comment to the declaration)')
    tr = translate or (lambda a: a)
    if ovl_base is not None:                     # the copy's own code and data never move in the relink
        tr0 = tr
        tr = lambda a: a if ovl_base <= a < ovl_base + 0x7654 else tr0(a)
    ld.write_text('OUTPUT_ARCH(mips)\n' + ''.join(f'{u} = 0x{tr(table[u]):08X};\n' for u in undef) +
                  f'SECTIONS {{ . = 0x{BLOB:08X}; .text : {{ *(.text*) }} .rodata : {{ *(.rodata*) }} '
                  '.data : { *(.data*) *(.sdata*) } .bss : { *(.bss*) *(.sbss*) *(COMMON) } '
                  '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug*) } }\n')
    subprocess.run([str(LD), '-T', str(ld), '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(OBJCOPY), '-O', 'binary', str(elf), str(work / 'u.bin')], check=True)
    syms = {}
    for line in subprocess.run([str(NM), str(elf)], capture_output=True, text=True, check=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16) & 0xFFFFFFFF
    blob = (work / 'u.bin').read_bytes()
    assert BLOB + len(blob) <= BLOB_END, 'unit too large for BLOB'
    return blob, syms


# ---- machine ---------------------------------------------------------------------------------------------------
class Machine:
    """One side: RAM image, an entry, stubs {address: (name, widths)}; widths = bit width of each argument."""

    def __init__(self, image, entry, stubs):
        self.entry, self.stubs = entry, stubs
        self.uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.uc.mem_map(0, 0x200000)
        ram = bytearray(image)
        self.slot = {}
        for i, a in enumerate(sorted(stubs)):
            s = SLOTS + 4 * i
            self.slot[a] = s
            struct.pack_into('<III', ram, a & 0x1FFFFF, 0x3C020000 | (s >> 16), 0x03E00008, 0x8C420000 | (s & 0xFFFF))
        self.image = bytes(ram)
        for a in stubs:
            self.uc.hook_add(UC_HOOK_CODE, self.on_stub, begin=a, end=a)
        self.uc.hook_add(UC_HOOK_CODE, self.on_ret, begin=RET, end=RET)

    def on_ret(self, uc, a, size, _):
        self.done = True
        uc.emu_stop()

    def on_stub(self, uc, a, size, _):
        name, widths, *model = self.stubs[a | 0x80000000] if (a | 0x80000000) in self.stubs else self.stubs[a]
        regs = [uc.reg_read(r) for r in ARGS]
        sp = uc.reg_read(R.UC_MIPS_REG_SP)
        args = []
        for i, w in enumerate(widths):
            v = regs[i] if i < 4 else int.from_bytes(uc.mem_read((sp + 4 * i) & 0x1FFFFFFF, 4), 'little')
            if isinstance(w, tuple):              # ('mem', n): the n bytes the pointer argument points at
                args.append(bytes(uc.mem_read(v & 0x1FFFFFFF, w[1])))
            elif w == 32 and STACK[0] <= v < STACK[1]:
                args.append('stack')              # frame layouts differ between implementations
            else:
                args.append(v & ((1 << w) - 1))
        if model:                                 # a BIOS / library call with a modelled result (e.g. strlen)
            value = model[0](uc, regs)
        else:
            seq = self.rets.get(name) or [0]
            n = self.ret_i.get(name, 0)
            self.ret_i[name] = n + 1
            value = seq[n % len(seq)]
        uc.mem_write(self.slot[a | 0x80000000 if (a | 0x80000000) in self.slot else a] & 0x1FFFFFFF,
                     struct.pack('<I', value & 0xFFFFFFFF))
        for r, v in zip(SCRATCH, self.clobber):    # a real callee leaves caller-saved registers undefined
            uc.reg_write(r, v)
        self.calls.append((name, *args))

    def run(self, state):
        uc = self.uc
        uc.mem_write(0, self.image)
        for a, v, n in state['mem']:
            uc.mem_write(a & 0x1FFFFFFF, (v & ((1 << 8 * n) - 1)).to_bytes(n, 'little'))
        for a, data in state.get('bytes', ()):
            uc.mem_write(a & 0x1FFFFFFF, bytes(data))
        self.calls, self.rets, self.ret_i = [], state.get('rets', {}), {}
        self.clobber = state.get('clobber', [0x0BADF00D] * len(SCRATCH))
        for r in SCRATCH + [R.UC_MIPS_REG_V0]:
            uc.reg_write(r, 0x0BADF00D)
        for i, r in enumerate(SAVED):
            uc.reg_write(r, 0x5A5A0000 + i)
        for name, v in state.get('regs', {}).items():  # e.g. a caller-left register a retail routine reads
            uc.reg_write(getattr(R, f'UC_MIPS_REG_{name.upper()}'), v & 0xFFFFFFFF)
        args = state.get('args', [])
        for i, v in enumerate(args[:4]):
            uc.reg_write(ARGS[i], v & 0xFFFFFFFF)
        for i, v in enumerate(args[4:]):
            uc.mem_write((SP + 16 + 4 * (i + 4) - 16) & 0x1FFFFFFF, struct.pack('<I', v & 0xFFFFFFFF))
        uc.reg_write(R.UC_MIPS_REG_SP, SP)
        uc.reg_write(R.UC_MIPS_REG_RA, RET)
        self.done = False
        try:
            uc.emu_start(self.entry, RET, count=2_000_000)
        except UcError as e:
            if not self.done:
                raise RuntimeError(f'{e} at pc {uc.reg_read(R.UC_MIPS_REG_PC):08X} ra {uc.reg_read(R.UC_MIPS_REG_RA):08X}')
        if not self.done and uc.reg_read(R.UC_MIPS_REG_PC) != RET:
            raise RuntimeError(f'did not return: pc {uc.reg_read(R.UC_MIPS_REG_PC):08X}')
        ram = np.frombuffer(bytes(uc.mem_read(0, 0x200000)), dtype=np.uint8)
        return dict(ram=ram, calls=self.calls, v0=uc.reg_read(R.UC_MIPS_REG_V0),
                    saved=tuple(uc.reg_read(r) for r in SAVED), sp=uc.reg_read(R.UC_MIPS_REG_SP))


def compare(a, b, unit, states, seed):
    mask = np.ones(0x200000, dtype=bool)
    for lo, hi in (STACK, (BLOB, BLOB_END), (SLOTS, SLOTS + 0x400)):
        mask[lo & 0x1FFFFF:hi & 0x1FFFFF] = False
    rng = random.Random(seed)
    rmask = (1 << unit.get('ret', 32)) - 1
    for i in range(states):
        st = unit['state'](rng)
        x, y = a.run(st), b.run(st)
        if x['calls'] != y['calls']:
            return f'state {i}: calls differ\n reference {x["calls"][:12]}\n C         {y["calls"][:12]}'
        if (x['v0'] & rmask) != (y['v0'] & rmask):
            return f'state {i}: v0 {x["v0"] & rmask:X} / {y["v0"] & rmask:X}'
        if x['saved'] != y['saved'] or x['sp'] != y['sp']:
            return f'state {i}: callee-saved registers or sp differ'
        diff = np.nonzero((x['ram'] != y['ram']) & mask)[0]
        if len(diff):
            return f'state {i}: {len(diff)} bytes differ, first at ' + ', '.join(
                f'{0x80000000 | int(k):08X} ({x["ram"][k]:02X}/{y["ram"][k]:02X})' for k in diff[:6])
    return None


# ---- images ----------------------------------------------------------------------------------------------------
def base_image(mode, image_dir):
    ram = bytearray(0x200000)
    if mode == 'retail':
        exe = exe_code((ROOT / 'extracted/USA/SLUS_011.59').read_bytes())
        gf = dbi_code(resolve((ROOT / 'extracted/USA/BUST2.BIN').read_bytes(), [4]))
    elif mode == 'final':
        exe = exe_code((image_dir / 'files/SLUS_011.59').read_bytes())
        body = dbi_code(resolve((image_dir / 'files/BUST2.BIN').read_bytes(), [4]))
        gf = body[:0xF73B]
        ram[0x1FA000:0x1FE000] = body[0x8009F3E0 - GF_BASE:0x8009F3E0 - GF_BASE + 0x4000]
    else:
        exe = exe_code((image_dir / 'prelink/SLUS_011.59').read_bytes())
        body = dbi_code(resolve((image_dir / 'prelink/BUST2.BIN').read_bytes(), [4]))
        gf = body[:0xF73B]
        ram[0x1FA000:0x1FE000] = body[0x8009F3E0 - GF_BASE:0x8009F3E0 - GF_BASE + 0x4000]   # GF Extension
    ram[0x10000:0x10000 + len(exe)] = exe
    ram[GF_BASE & 0x1FFFFF:(GF_BASE & 0x1FFFFF) + len(gf)] = gf
    return ram


def translated_state(fn):
    """The unit's state with every address, and every word value inside RAM, mapped by linked(): the same state goes
    to both sides, so a value that only looks like an address loses realism, never correctness."""
    def tv(v, n):
        return linked(v) if n == 4 and 0x80000000 <= v < 0x80200000 else v

    def inner(rng):
        st = dict(fn(rng))
        st['mem'] = [(linked(a), tv(v, n), n) for a, v, n in st['mem']]
        st['bytes'] = [(linked(a), d) for a, d in st.get('bytes', ())]
        st['args'] = [tv(v & 0xFFFFFFFF, 4) for v in st.get('args', [])]
        return st
    return inner


_COPIES = {}


def overlay_copy(mode, image_dir, name):
    """The bytes of one overlay copy (a code module name, e.g. 'Heat - Costume 1 - P1') in a reference."""
    key = (mode, str(image_dir))
    if key not in _COPIES:
        if mode == 'retail':
            inv = json.loads((ROOT / 'notes/vanilla_inventory_20261102/inventory.json').read_text(encoding='utf-8-sig'))
            bust = (ROOT / 'extracted/USA/BUST2.BIN').read_bytes()
            _COPIES[key] = {al['name']: dbi_code(resolve(bust, al['path']))
                            for m in inv['module_inventory'] for al in (m.get('aliases') or []) if al.get('path')
                            and m['base'] in ('801CC510', '801D3B64')}
        else:
            import relayout
            src = image_dir if mode == 'final' else {'SLUS_011.59': image_dir / 'prelink/SLUS_011.59',
                                                    'BUST2.BIN': image_dir / 'prelink/BUST2.BIN'}
            _COPIES[key] = {n: d for n, b, d in relayout.load(src)[2] if b in (0x801CC510, 0x801D3B64)}
    return _COPIES[key][name]


def fx_defines(body, base):
    """-DFX_SIDE / -DFX_HEADER of a copy's effect-module stub (tools/prove_fx_setup.py), if it has one."""
    import prove_fx_setup as F
    found = F.stubs_in('', base, body)
    side = F.BASES[base]
    return [f'-DFX_SIDE={side}', f'-DFX_HEADER=0x{found[0][1]:08X}u'] if found else []


def run_unit(unit, mode, image_dir, states, work):
    defines = {'retail': ['-DBAG2CE=0'], 'ce': ['-DBAG2CE=1'], 'final': ['-DBAG2CE=1', '-DBAG2CE_LINKED=1']}[mode]
    body = None
    if unit.get('overlay'):
        base = unit['ovl_base']
        body = overlay_copy(mode, image_dir, unit['overlay'])
        defines = defines + [f'-DOVL_BASE=0x{base:08X}u'] + ([] if mode == 'retail' else fx_defines(body, base))
    pool = {}
    if mode != 'retail':                         # the pool symbols the CE C may name (CE_FxMod, CE_FxModTag, ...)
        pool = {k: v for k, v in json.loads((image_dir / 'imported_symbols.json').read_text())['symbols'].items()
                if isinstance(v, int) and not k.startswith('.')}
    blob, syms = compile_unit(unit['source'], defines, work / f'{unit["name"]}_{mode}', extra_symbols=pool,
                              translate=linked if mode == 'final' else None, ovl_base=unit.get('ovl_base'))
    if mode == 'final':
        st = translated_state(unit['state'])
        extra = unit.get('final_extra')          # CE-only state (roster ids, link-time tables), final addresses
        unit = dict(unit, state=(lambda rng: extra(rng, st(rng))) if extra else st)
    ram = base_image(mode, image_dir)
    if body is not None:
        ram[unit['ovl_base'] & 0x1FFFFF:(unit['ovl_base'] & 0x1FFFFF) + len(body)] = body
    ref_img = bytes(ram)
    ram[BLOB & 0x1FFFFF:(BLOB & 0x1FFFFF) + len(blob)] = blob
    c_img = bytes(ram)
    stubs = unit.get('stubs', {})                         # name: (retail address, widths)
    sa = {v[0]: (n, *v[1:]) for n, v in stubs.items()}
    sb = {syms.get(n, v[0]): (n, *v[1:]) for n, v in stubs.items()}
    a = Machine(ref_img, unit['entry'], sa)
    b = Machine(c_img, syms[unit.get('symbol', unit['name'])], sb)
    return compare(a, b, unit, states, 20261126 ^ unit['entry'])


# ---- units -----------------------------------------------------------------------------------------------------
READABLE = ROOT / 'decomp/main_executable/readable'
SFX_TABLE, SFX_COUNT, SFX_SLOTS = 0x80080678, 0x8006EE98, 0x8006EEE8
SFX_IDS = [0x0F, 0x17, 0x18, 0x10B, 0x1000, 0x1003, 0x1007, 0x1008, 0x2E00, 0x2E07, 0x3100, 0x3101]


def sfx_state(rng, slot_arg=False):
    mem, add = [], None
    add = lambda a, v, n: mem.append((a, v, n))
    count = rng.choice([0, 1, 5, 40, 109, rng.randrange(0, 111)])
    add(SFX_COUNT, count, 4)
    for i in range(110):
        e = SFX_TABLE + 12 * i
        add(e, rng.randrange(0x10000), 2)                                  # vab
        add(e + 2, rng.randrange(0x80), 2)                                 # program
        add(e + 4, rng.choice(SFX_IDS + [0x2E00 + rng.randrange(8), rng.randrange(0x10000)]), 2)      # id
        add(e + 6, rng.randrange(0x10000), 2)                              # attr
        add(e + 8, rng.randrange(0x10000), 2)                              # pitch
        add(e + 10, rng.randrange(0x10000), 2)
    for s in range(24):
        add(SFX_SLOTS + 8 * s, rng.choice([0xFFFF, 0xFFFF, 0x8001, rng.randrange(0x10000)]), 2)
        add(SFX_SLOTS + 8 * s + 2, rng.randrange(1 << 48), 6)
    add(0x8006EFA8, rng.choice([0, 64, 127, rng.randrange(0x10000)]), 2)   # master volume
    add(0x80080BA0, rng.choice([0, 64, 127, rng.randrange(0x10000)]), 2)   # option volume
    add(0x80080676, rng.choice([0, 0, 1, 2, 0xFFFF, rng.randrange(0x10000)]), 2)   # g_SfxSide
    for k in range(2):                                                     # g_PackedPlayer (the CE remap reads it)
        add(0x8008A318 + k, rng.choice([0x40, 0x60, 0x40, 19, 19 | 0x20, 19, 3, 0x23, rng.randrange(256)]), 1)
    vol = lambda: rng.choice([0xFFFFFFFF, 0, 64, 127, rng.randrange(-200, 200) & 0xFFFFFFFF])
    args = [rng.choice(SFX_IDS + [0x1000 + rng.randrange(9), rng.randrange(0x10000)]), vol(), vol(),
            rng.choice([0xFFFFFFFF, 0x3C00, rng.randrange(0x10000)])]
    if slot_arg:                                                           # Sfx_PlayInSlot(slot, id, l, r, pitch)
        args = [rng.randrange(24)] + args
    return dict(mem=mem, args=args, rets={'SsUtKeyOnV': [rng.randrange(1 << 32) for _ in range(4)]},
                clobber=[rng.randrange(1 << 32) for _ in SCRATCH])


FONT_TABLES, TEXT, PRIMS, OT = 0x80176000, 0x80177000, 0x80178000, 0x8017F000


def font_state(rng, width_only=False):
    """Three fabricated glyph tables ("SF", height, 96 {u, v, width}, some missing), the text (printable, spaces,
    the accent characters, bytes >= 0x80, up to 70 long), the primitive buffer and a 4-entry ordering table."""
    mem = []
    add = lambda a, v, n: mem.append((a, v, n))
    for t in range(3):
        base = FONT_TABLES + 0x130 * t
        glyphs = bytearray(b'SF' + bytes([rng.choice([8, 10, rng.randrange(256)]), 0]))
        for _ in range(96):
            glyphs += bytes([rng.choice([0xFF, rng.randrange(255), rng.randrange(255)]), rng.randrange(256),
                             rng.choice([0, 5, 8, 9, rng.randrange(256)])])
        add(base, int.from_bytes(glyphs, 'little'), len(glyphs))
        add(0x8005F7A8 + 4 * t, base, 4)
    n = rng.choice([0, 1, 5, 20, 60, 61, 70])
    text = bytes(rng.choice([0x20, 0x41, 0x5E, 0x7E, 0x60, 0x7B, 0x7C, 0x7D, 0x2F, 0x80, 0xFF, rng.randrange(1, 256)])
                 for _ in range(n)) + bytes(1)
    add(TEXT, int.from_bytes(text, 'little'), len(text))
    add(0x80052E10, PRIMS, 4)                                          # g_PrimNext
    add(0x8006EE74, OT, 4)                                             # g_OrderingTableTop
    add(OT, rng.randrange(1 << 128), 16)
    font = rng.choice([0, 1, 2])
    if width_only:
        return dict(mem=mem, args=[TEXT, font | rng.choice([0, 0x100, 0xFF00])])
    args = [rng.randrange(256), rng.randrange(256), rng.randrange(256), rng.randrange(-300, 300) & 0xFFFFFFFF,
            rng.randrange(-300, 300) & 0xFFFFFFFF, rng.choice([0, 3, 15, 16, 19, rng.randrange(0x10000)]),
            rng.choice([0, 1, 2, 3, 4]), font, TEXT]
    return dict(mem=mem, args=args)


SSUTKEYONV = ('SsUtKeyOnV', (0x8003BD5C, (16,) * 8))


def c_strlen(uc, regs):
    data = bytes(uc.mem_read(regs[0] & 0x1FFFFFFF, 256))
    return data.index(0) if 0 in data else 256


STRLEN = ('strlen', (0x8004B59C, (32,), c_strlen))   # PsyQ strlen is the BIOS A(1Bh) call
UNITS = [
    dict(name='Sfx_PlayInSlot', entry=0x8002D050, source=READABLE / 'sfx_lookup.c', ret=32,
         state=lambda rng: sfx_state(rng, True), stubs=dict([SSUTKEYONV])),
    dict(name='Sfx_Play', entry=0x8002D230, source=READABLE / 'sfx_lookup.c', ret=32,
         state=sfx_state, stubs=dict([SSUTKEYONV])),
    # PsyQ SetSprt / SetSemiTrans / SetDrawTPage / strlen run for real in both (library code, same bytes)
    dict(name='Font_DrawText', entry=0x8001F970, source=READABLE / 'font_text.c', ret=32, state=font_state,
         stubs=dict([STRLEN])),
    dict(name='Font_TextWidth', entry=0x8001FD40, source=READABLE / 'font_text.c', ret=32,
         state=lambda rng: font_state(rng, True)),
]


def plugin_units():
    """Units from tools/proof_units/*.py (each defines UNITS, same keys as above): one file per routine family, so
    separate pieces of work never edit this file at the same time."""
    import importlib.util
    out = []
    for f in sorted((ROOT / 'tools/proof_units').glob('*.py')):
        spec = importlib.util.spec_from_file_location(f'proof_units_{f.stem}', f)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        out += getattr(mod, 'UNITS', [])
        # code that exists only on the disc (no retail / prelink routine at that entry): final mode only
        out += [dict(u, modes=('final',)) for u in getattr(mod, 'FINAL_ONLY', [])]
    return out


def main():
    UNITS.extend(u for u in plugin_units() if u['name'] not in {x['name'] for x in UNITS})
    ap = argparse.ArgumentParser()
    ap.add_argument('--image', type=Path, default=DEFAULT_IMAGE)
    ap.add_argument('--states', type=int, default=2000)
    ap.add_argument('--units', default='')
    ap.add_argument('--modes', default='retail,ce')
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    only = set(filter(None, a.units.split(',')))
    out = dict(module_id='main', module='Main Executable', image=str(a.image), states=a.states)
    if a.out and a.out.exists():
        out = json.loads(a.out.read_text(encoding='utf-8'))
    work = Path(tempfile.mkdtemp(prefix='prove_exe_'))
    for mode in a.modes.split(','):
        rows = out.setdefault(mode, {})
        for u in UNITS:
            if only and u['name'] not in only:
                continue
            if mode not in u.get('modes', (mode,)):
                continue
            if mode in u.get('not_in', {}):      # no routine at this entry in that reference: recorded, not run
                rows[f'{u["entry"]:08X}'] = dict(unit=u['name'], result='n/a', states=0,
                                                 source=str(Path(u['source']).relative_to(ROOT)).replace('\\', '/'),
                                                 detail=u['not_in'][mode])
                print(f'{mode:6} {u["name"]:24} {u["entry"]:08X} n/a ({u["not_in"][mode][:120]})', flush=True)
                continue
            try:
                problem = run_unit(u, mode, a.image, a.states, work)
            except (RuntimeError, SystemExit, subprocess.CalledProcessError) as ex:
                problem = f'error: {ex}'
            if u.get('overlay'):                 # per overlay copy: notes/.../proof_exe.json overlay_routines
                orow = out.setdefault('overlay_routines', {}).setdefault(
                    f'{u["overlay"]}|{u["entry"]:08X}', dict(module=u['overlay'], entry=f'{u["entry"]:08X}',
                                                             unit=u['name'], source=Path(u['source']).relative_to(ROOT).as_posix()))
                orow[mode] = 'pass' if problem is None else 'fail'
                orow[f'{mode}_states'] = a.states
                if problem:
                    orow[f'{mode}_detail'] = problem[:1000]
                print(f'{mode:6} {u["name"]:24} {u["entry"]:08X} {"pass" if problem is None else "FAIL " + problem[:300]}',
                      flush=True)
                continue
            rows[f'{u["entry"]:08X}'] = dict(unit=u['name'], result='pass' if problem is None else 'fail',
                                             states=a.states, source=str(Path(u['source']).relative_to(ROOT)).replace('\\', '/'),
                                             detail=None if problem is None else problem[:2000])
            print(f'{mode:6} {u["name"]:24} {u["entry"]:08X} {"pass" if problem is None else "FAIL " + problem[:300]}',
                  flush=True)
    if a.out:
        a.out.write_bytes((json.dumps(out, indent=1) + '\n').encode())


if __name__ == '__main__':
    main()
