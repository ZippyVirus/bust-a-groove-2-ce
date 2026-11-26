"""Stage overlay speed-ups (2026-11-15, second session): hand-scheduled replacements of retail stage-effect routines.

    python tools/stage_speed.py compile     # assemble tools/stage_speed/*.S, write decomp/stage_overlays/stage_speed.json
    python tools/stage_speed.py             # list the routines and check them against the retail overlays

Each routine replaces one retail function in place, inside that function's own byte range (the rest is cleared to
nop), in a stage overlay that loads at 801DB1B8. They are NEW CE CODE with the retail routine's exact memory effects;
the retail logic is decompiled in decomp/stage_overlays/readable/. tools/test_stage_speed.py runs retail and new code
side by side (unicorn, stubs for the GTE helpers they call) and checks every byte of memory afterwards.
The assembled bytes are committed in the receipt with the source hash, so a build needs no assembler.
Evidence and measurements: notes/widescreen_perf_20261115/HANDOFF.md.
"""
import hashlib
import json
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
SRC = ROOT / 'tools/stage_speed'
WORK = ROOT / 'BAG2_build/generated/stage_speed'
RECEIPT = ROOT / 'decomp/stage_overlays/stage_speed.json'
BASE = 0x801DB1B8           # every stage overlay's load address (after the 12-byte DBI_ header)
EXE_BASE = 0x80010000       # the main executable's load address (archive entry None in ROUTINES)
MAIN = 'Main Executable'

# name: (component, archive entry (None: the main executable), source, symbol, retail start, retail end (exclusive),
#        what it is)
ROUTINES = {
    'comet_floor_grid': ('Comet', 233, 'comet_floor_grid.S', 'CE_FloorGrid_Draw', 0x801E3508, 0x801E3834,
                         "Comet's floor grid: 21 x 21 points, 400 textured quads (FloorGrid_Draw)"),
    'shorty_strip': ('Shorty', 242, 'shorty_strip.S', 'CE_ShortyStrip_Draw', 0x801E33F8, 0x801E3AFC,
                     "Shorty's stage: strip of 31 x 2 Gouraud-textured quads (ShortyStrip_Draw)"),
    'comet_sky_items': ('Comet', 233, 'comet_sky_items.S', 'CE_CometSky_Items', 0x801E246C, 0x801E2828,
                        "Comet's background sprites: the item loop of CometSky_Draw 801E2360 (jumps to its tail)"),
    'shorty_stepper': ('Shorty', 242, 'stepper.S', 'CE_Stepper', 0x801DEB10, 0x801DEC68,
                       "Shorty's stage: the integer line stepper (Stepper), closed form for distances below 0x4000"),
    'comet_stepper': ('Comet', 233, 'stepper.S', 'CE_Stepper', 0x801E220C, 0x801E2360,
                      "Comet's stage: the same line stepper with Comet's return test (Stepper)"),
    'shorty_sprite': ('Shorty', 242, 'shorty_sprite.S', 'CE_ShortySprite_Draw', 0x801E2E64, 0x801E33F8,
                      "Shorty's stage: one of 32 linked semi-transparent sprites (ShortySprite_Draw)"),
    'shorty_panel': ('Shorty', 242, 'shorty_panel.S', 'CE_ShortyPanel_Draw', 0x801DF8D4, 0x801DFC7C,
                     "Shorty's stage: a panel of two textured quads, 14 a frame (ShortyPanel_Draw)"),
    'shorty_backdrop_once': ('Shorty', 242, 'shorty_backdrop_once.S', 'CE_ShortySky_BackdropOnce', 0x801E1760,
                             0x801E1788, "Shorty's sky: the backdrop TILE once a frame instead of twice (ShortySky_Draw "
                             "801E1394; the second copy was always covered by the first, same picture)"),
    'shorty_sky_window': ('Shorty', 242, 'shorty_sky_window.S', 'CE_ShortySky_WindowCall', 0x801E1494, 0x801E14A8,
                          "Shorty's sky: the panorama window from CE_ShortySky_Window, +-342 with WIDESCREEN on "
                          "(ShortySky_Draw 801E1394; retail +-256 otherwise)"),
    'shorty_sky_sprite': ('Shorty', 242, 'shorty_sky_sprite.S', 'CE_ShortySky_AddSprite', 0x801E17D8, 0x801E1964,
                          "Shorty's sky: one panorama sprite, x squeezed 3/4 about the centre with WIDESCREEN on so "
                          "the mountains and trees turn with the wide view (ShortySky_AddSprite; + CE_ShortySky_Window)"),
}
# Written, tested exact and measured, but not built in: the gain did not pay for replacing shared code
# (notes/widescreen_perf_20261115/HANDOFF.md, "joint blend"). `python tools/stage_speed.py compile` leaves them out;
# tools/test_stage_speed.py still assembles and checks them when the assembler is present.
SHELVED = {
    'joint_blend': ('Main Executable', None, 'joint_blend.S', 'CE_JointBlend_Lerp', 0x800120CC, 0x800123E8,
                    "the dancers' joint rotation blend 80012140 with its lerp and normalise helpers, in line "
                    "(-~100 ticks a frame measured: the removed waits only overlapped GTE latency)"),
}
# Routines that replace part of a function (no prologue/return of their own; they end by jumping to `end` or by
# running into it)
PARTIAL = {'comet_sky_items', 'shorty_backdrop_once', 'shorty_sky_window'}
# Leaf routines (no stack frame; the retail range ends with jr ra and any delay slot)
LEAF = {'shorty_stepper', 'comet_stepper'}
# Assembler symbols per routine (one source, two overlays)
DEFSYM = {'comet_stepper': ('COMET=1',)}
# Freed tails reused by later CE code (2026-11-26): edits() pads a routine with zeros only up to its tail, whose bytes
# belong to the named tool (it requires this routine's code installed before it writes there).
TAILS = {'shorty_strip': (0x801E37E0, 'tools/shorty_tunnel_clip.py'),
         'shorty_sprite': (0x801E3158, 'tools/shorty_tunnel_clip.py'),
         'shorty_panel': (0x801DFBBC, 'tools/shorty_tunnel_clip.py')}


def source_digest():
    h = hashlib.sha256()
    for name in sorted(ROUTINES):
        h.update((SRC / ROUTINES[name][2]).read_bytes().replace(bytes((13, 10)), bytes((10,))))
        h.update(repr(DEFSYM.get(name, ())).encode())
    return h.hexdigest()


def base(entry):
    return EXE_BASE if entry is None else BASE


def covers(component, address):
    """True when a routine here replaces the byte at `address` (other generators' edits there are superseded)."""
    return any(r[0] == component and r[4] <= address < r[5] for r in ROUTINES.values())


def overlay(entry):
    """Retail code of a BUST2.BIN entry's item 0 (the DBI_ block) as loaded at BASE, or of the main executable
    (entry None) as loaded at EXE_BASE."""
    from gte_waits import EXTRACTED
    if entry is None:
        return (EXTRACTED / 'SLUS_011.59').read_bytes()[0x800:]
    import importlib.util
    spec = importlib.util.spec_from_file_location('bag2gltf', ROOT / 'tools/bag2gltf.py')
    G = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(G)
    rows = []
    G.inv.walk((EXTRACTED / 'BUST2.BIN').read_bytes(), '', rows)
    return next(b for p, k, s, b in rows if p == f'/{entry}/0')[12:]


def assemble(name, spec):
    """Assemble one routine (ROUTINES or SHELVED entry) at its retail address; checks size and load delay."""
    from ce_c_functions import toolchain
    gcc = toolchain()['gcc']
    tc = {n: gcc.with_name(f'mipsel-none-elf-{n}.exe') for n in ('as', 'ld', 'objcopy', 'objdump')}
    comp, entry, src, sym, lo, hi, why = spec
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, bin_ = WORK / f'{name}.o', WORK / f'{name}.elf', WORK / f'{name}.bin'
    defs = [a for d in DEFSYM.get(name, ()) for a in ('--defsym', d)]
    subprocess.run([str(tc['as']), '-march=r3000', '-EL', '-no-pad-sections', *defs, '-o', str(obj),
                    str(SRC / src)], check=True)
    subprocess.run([str(tc['ld']), '-Ttext', f'0x{lo:X}', '-e', sym, '-o', str(elf), str(obj)], check=True)
    subprocess.run([str(tc['objcopy']), '-O', 'binary', '-j', '.text', str(elf), str(bin_)], check=True)
    code = bin_.read_bytes()
    if len(code) > hi - lo:
        raise ValueError(f'{name}: {len(code)} bytes, the retail routine has {hi - lo}')
    (WORK / f'{name}.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-d', str(elf)], text=True))
    hazards = load_delay_hazards(code, lo)
    if hazards:
        raise ValueError(f'{name}: a register is read right after the load that writes it at ' +
                         ', '.join(f'{a:08X}' for a in hazards))
    return code


def compile_all():
    out = {name: assemble(name, spec) for name, spec in ROUTINES.items()}
    RECEIPT.parent.mkdir(parents=True, exist_ok=True)
    RECEIPT.write_text(json.dumps(dict(
        schema=1, source_sha256=source_digest(),
        routines={n: dict(component=ROUTINES[n][0], entry=ROUTINES[n][1], source=f'tools/stage_speed/{ROUTINES[n][2]}',
                          address=f'{ROUTINES[n][4]:08X}', end=f'{ROUTINES[n][5]:08X}', size=len(c),
                          code=c.hex().upper()) for n, c in out.items()}), indent=2) + '\n')
    return out


def load_delay_hazards(code, base):
    """Addresses of instructions that read a GPR loaded by the instruction just before them (the R3000 would see the
    old value; unicorn, which the differential test uses, the new one). Branch targets are checked conservatively:
    the instruction after a load in a delay slot is the branch target, which is checked against that load too."""
    words = struct.unpack(f'<{len(code) // 4}I', code)
    loads = {0x20, 0x21, 0x23, 0x24, 0x25}

    def reads(w):
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if w == 0:
            return set()
        if op == 0:
            return {rs, rt}
        if op == 0x12:                              # cop2 moves: mtc2/ctc2 read rt
            return {rt} if rs in (4, 6) else set()
        if op in (1, 6, 7, 9, 10, 11, 12, 13, 14, 15) or op in loads or op in (0x32,):
            return {rs}
        if op in (4, 5) or op in (0x28, 0x29, 0x2B, 0x3A):
            return {rs, rt}
        return set()

    def target(i):
        w = words[i]
        op = w >> 26
        if op in (1, 4, 5, 6, 7):
            off = w & 0xFFFF
            return i + 1 + (off - 0x10000 if off & 0x8000 else off)
        return None

    bad = []
    for i, w in enumerate(words[:-1]):
        if (w >> 26) in loads or ((w >> 26) == 0x12 and ((w >> 21) & 31) in (0, 2)):
            rt = (w >> 16) & 31
            if not rt:
                continue
            nxt = [i + 1]
            if i and target(i - 1) is not None:       # this load sits in a branch delay slot
                nxt.append(target(i - 1))
            if any(0 <= j < len(words) and rt in reads(words[j]) - {0} for j in nxt):
                bad.append(base + 4 * i)
    return bad


def receipt():
    data = json.loads(RECEIPT.read_text())
    if data['source_sha256'] != source_digest():
        raise ValueError('tools/stage_speed sources changed since their receipt; run '
                         '`python tools/stage_speed.py compile` and commit decomp/stage_overlays/stage_speed.json')
    return data


def edits():
    """[(component, address, retail bytes, new bytes, why)] for every routine, padded with nops to the retail size."""
    data = receipt()
    out = []
    for name, (comp, entry, src, sym, lo, hi, why) in ROUTINES.items():
        code = bytes.fromhex(data['routines'][name]['code'])
        end = TAILS.get(name, (hi,))[0]
        if lo + len(code) > end:
            raise ValueError(f'{name}: {len(code)} bytes run into the tail at {end:08X} ({TAILS[name][1]})')
        out.append((comp, lo, None, code + bytes(end - lo - len(code)), why))
    return out


def previous_edits():
    """{(component, address): {padded bytes}} of every committed receipt version (git history of RECEIPT): the
    replacements an earlier build may have installed, which a guarded rewrite may replace (2026-11-26: the Shorty sky's
    WIDESCREEN read moved to the final g_Save address, so Studio holds the earlier sky code)."""
    out = {}
    try:
        revs = subprocess.check_output(['git', 'log', '--format=%H', '--', str(RECEIPT.relative_to(ROOT))],
                                       cwd=ROOT, text=True).split()
    except (OSError, subprocess.CalledProcessError):
        return out
    for rev in revs:
        try:
            data = json.loads(subprocess.check_output(['git', 'show', f'{rev}:{RECEIPT.relative_to(ROOT).as_posix()}'],
                                                      cwd=ROOT))
        except (subprocess.CalledProcessError, ValueError):
            continue
        for name, r in data.get('routines', {}).items():
            if name not in ROUTINES:
                continue
            comp, lo, hi = ROUTINES[name][0], ROUTINES[name][4], ROUTINES[name][5]
            end = TAILS.get(name, (hi,))[0]
            code = bytes.fromhex(r['code'])
            if lo + len(code) <= end:
                out.setdefault((comp, lo), set()).add(code + bytes(end - lo - len(code)))
    return out


def edits_checked():
    """edits() with the retail bytes filled in from the extracted disc (slow: walks BUST2.BIN)."""
    cache = {}
    out = []
    for comp, lo, _, new, why in edits():
        entry = next(r[1] for r in ROUTINES.values() if r[0] == comp and r[4] == lo)
        if entry not in cache:
            cache[entry] = overlay(entry)
        out.append((comp, lo, cache[entry][lo - base(entry):lo - base(entry) + len(new)], new, why))
    return out


if __name__ == '__main__':
    if 'compile' in sys.argv:
        for n, c in compile_all().items():
            lo, hi = ROUTINES[n][4:6]
            print(f'{n}: {len(c)} of {hi - lo} bytes ({len(c) // 4} words, retail {(hi - lo) // 4})')
    else:
        for comp, lo, old, new, why in edits_checked():
            print(f'{comp} {lo:08X} {len(new):#x} bytes  {why}')


def relocate(code, base, linked):
    """`code` with every lui + (addiu | load | store) pair that names an executable global moved by linked(address)
    (the CE relinker's BSS shift), for RAM patches of a built image. The build itself relocates through relayout."""
    words = list(struct.unpack(f'<{len(code) // 4}I', code))
    for i in range(len(words) - 1):
        w, n = words[i], words[i + 1]
        if w >> 26 != 0x0F:
            continue
        rt = (w >> 16) & 31
        op = n >> 26
        if (n >> 21) & 31 != rt or op not in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B):
            continue
        lo = n & 0xFFFF
        g = ((w & 0xFFFF) << 16) + (lo - 0x10000 if lo & 0x8000 else lo)
        if not 0x80010000 <= g < 0x800A0000:
            continue
        h = linked(g)
        hi, lo2 = (h + 0x8000) >> 16, h & 0xFFFF
        words[i] = (w & 0xFFFF0000) | hi
        words[i + 1] = (n & 0xFFFF0000) | lo2
    return struct.pack(f'<{len(words)}I', *words)
