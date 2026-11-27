"""RETIRED 2026-11-27 (user: "Ensure that Frida and Hamm uses this shared behavior rather than their own manual
implementation"): tools/bag1_shared_camera.py restored BAG1's floor routine on Hamm's stage; do not re-apply. The
constants stay as the record of the ranges. Original description:

Hamm's stage floor: near tiles clipped, no floor from below (NEW CE CODE, 2026-11-19).

Sources: decomp/hamm/hamm_floor.c, decomp/hamm/hamm_floor_glue.S (design and evidence in their headers and in
notes/hamm_despawn_20261119/HANDOFF.md). Compiled into two gaps of Hamm - Stage that are zero in the package and stayed zero at run time
(801DBFC9..801DC1B7 before the camera block, 801E10CC..801E177F before the shared bonus callback at 801E1780) and
installed as guarded Hamm - Stage edits:

    801DBCB0..   CE_HammEyeAboveFloor (zero and unreferenced; 801DBCA8 = the shared framing code's delay-slot nop, kept)
    801DBFD0..   the entries (glue), the clip-plane distance and the corner table
    801E10D0..   the clipper (CE_HammFloorNear)
    801E9560..   `outside` (trivial reject), in Hamm's dead camera copy right after the BAG1 event handlers
                 (moved 2026-11-23 from 801EBD58, which the per-frame draw work area overwrites: VS stage 21
                 crash; tools/stage_overlay_limit.py cuts the package at FAR_END)
    801E1A74     `lw v0,150h(t0); nop` -> `j CE_HammFloorDepth; nop` (BAG1's one-corner depth test, tile loop head)
    801E2838     DRAW `jal 801E1920` -> `jal CE_HammFloorEntry`

    python tools/hamm_floor.py              compile, write the receipt decomp/hamm/hamm_floor.json, print the edits
    python tools/hamm_floor.py --offline    ... and write them into this checkout's patches/ghidra/edits.json
"""
import hashlib, json, struct, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCES = (ROOT / 'decomp/hamm/hamm_floor_glue.S', ROOT / 'decomp/hamm/hamm_floor.c')
RECEIPT = ROOT / 'decomp/hamm/hamm_floor.json'
WORK = ROOT / 'BAG2_build/generated/hamm/floor'
COMPONENT = 'Hamm - Stage'
BLOCK, BLOCK_END = 0x801E10D0, 0x801E1780       # zero in the package and at run time from 801E10CC
EYE, EYE_END = 0x801DBCB0, 0x801DBDB8           # zero, unreferenced; 801DBCA8 is the delay-slot nop of the shared framing code before it
PRE, PRE_END = 0x801DB8C0, 0x801DB9B8           # zero, unreferenced (after the hype bytes 801DB8B8/9, before TEX 801DB9B8)
# Dead camera copy, after the event handlers (stage_overlay_limit.HAMM_EVENTS_END) and below the draw work area
# (stage_overlay_limit.LIMIT); unreferenced before this piece (stage_overlay_limit.tail_references, 2026-11-23).
# 2026-11-19..23 it sat at 801EBD58..801EBE58 (zero in the package), which the draw frames overwrite.
FAR, FAR_END = 0x801E9560, 0x801E95F0
OLD_FAR, OLD_FAR_END = 0x801EBD58, 0x801EBE58   # cleared back to the baseline by write_offline
LOW, LOW_END = 0x801DBFD0, 0x801DC1B8           # zero in the package and at run time from 801DBFC9 (the camera at 801DC1B8)
FLAGS = ['-march=r3000', '-mtune=r3000', '-mabi=32', '-msoft-float', '-mno-abicalls', '-fno-pic', '-G0', '-Os',
         '-std=gnu11', '-mno-check-zero-division', '-ffreestanding', '-fno-builtin', '-fno-common', '-fno-stack-protector',
         '-fno-unwind-tables', '-fno-asynchronous-unwind-tables', '-Wall', '-Werror']
# (address, retail BAG1 bytes as ported, why)
SITES = {
    0x801E1A74: (bytes.fromhex('5001028d00000000'), "tile loop head: BAG1's one-corner depth test"),
    0x801E2838: (struct.pack('<I', 0x0C000000 | (0x801E1920 >> 2) & 0x3FFFFFF), 'DRAW: jal 801E1920 (floor)'),
}


def source_digest():
    h = hashlib.sha256()
    for path in SOURCES:
        h.update(path.read_bytes().replace(b'\r\n', b'\n'))
    return h.hexdigest()


def compile_block():
    from ce_c_functions import toolchain
    tc = toolchain()
    WORK.mkdir(parents=True, exist_ok=True)
    objs = [WORK / (p.stem + '.o') for p in SOURCES]
    elf, ld, out = WORK / 'hamm_floor.linked', WORK / 'hamm_floor.ld', WORK / 'hamm_floor.bin'
    ld.write_text('OUTPUT_ARCH(mips)\nSECTIONS {\n'
                  f'  .eye 0x{EYE:X} : {{ *(.text.eye) *(.rodata.eye) }}\n'
                  f'  .pre 0x{PRE:X} : {{ *(.text.pre) }}\n'
                  f'  .far 0x{FAR:X} : {{ *(.text.far) }}\n'
                  f'  .low 0x{LOW:X} : {{ *(.text.low) }}\n'
                  f'  .block 0x{BLOCK:X} : {{ *(.text) *(.rodata) }}\n'
                  '  /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .mdebug* '
                  '.data .bss) }\n}\n')   # .data/.bss: empty (checked below)
    for src, obj in zip(SOURCES, objs):
        subprocess.run([str(tc['gcc']), *FLAGS, '-c', str(src), '-o', str(obj)], check=True)
        heads = subprocess.check_output([str(tc['objdump']), '-h', str(obj)], text=True)
        for line in heads.splitlines():
            f = line.split()
            if len(f) >= 3 and f[1].startswith(('.data', '.sdata', '.bss', '.sbss')) and int(f[2], 16):
                raise ValueError(f'{src.name}: {f[1]} ({int(f[2], 16)} bytes): only .text and .rodata are installed')
    # --orphan-handling=error: a section the script does not place would otherwise land after .block, uninstalled.
    subprocess.run([str(tc['ld']), '--no-undefined', '--orphan-handling=error', '-T', str(ld), '-o', str(elf),
                    *map(str, objs)], check=True)
    (WORK / 'hamm_floor.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-dr', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 5 and len(f[0]) == 8 and f[-1].startswith('CE_')}
    pieces = {}
    for sec, lo, hi in (('.eye', EYE, EYE_END), ('.pre', PRE, PRE_END), ('.far', FAR, FAR_END), ('.low', LOW, LOW_END), ('.block', BLOCK, BLOCK_END)):
        subprocess.run([str(tc['gcc'].with_name('mipsel-none-elf-objcopy.exe')), '-O', 'binary', '-j', sec,
                        str(elf), str(out)], check=True)
        pieces[sec] = out.read_bytes()
        if lo + len(pieces[sec]) > hi:
            raise ValueError(f'hamm_floor {sec}: {len(pieces[sec])} bytes do not fit {lo:08X}..{hi:08X}')
    return pieces, symbols


def receipt():
    data = json.loads(RECEIPT.read_text())
    if data['source_sha256'] != source_digest():
        raise ValueError('decomp/hamm sources changed since their receipt; run `python tools/hamm_floor.py`')
    return data


def edits(data=None):
    data = data or receipt()
    sym = {k: int(v, 16) for k, v in data['symbols'].items()}
    j = lambda op, a: struct.pack('<I', op << 26 | (a >> 2) & 0x3FFFFFF)
    return [(EYE, None, bytes.fromhex(data['eye']), 'CE_HammFloorEntry, CE_HammEyeAboveFloor, corner table'),
            (PRE, None, bytes.fromhex(data['pre']), 'CE_HammFloorOffPicture (quick skip)'),
            (FAR, 'dead', bytes.fromhex(data['far']), 'outside (trivial reject)'),
            (LOW, None, bytes.fromhex(data['low']), 'CE_HammFloor entries, dist, corner table'),
            (BLOCK, None, bytes.fromhex(data['code']), 'CE_HammFloor block (clipper)'),
            (0x801E1A74, SITES[0x801E1A74][0], j(2, sym['CE_HammFloorDepth']) + bytes(4), SITES[0x801E1A74][1]),
            (0x801E2838, SITES[0x801E2838][0], j(3, sym['CE_HammFloorEntry']), SITES[0x801E2838][1])]


def write_offline(data, previous=None):
    """previous: the receipt before this compile; its pieces count as the current occupants of their areas."""
    import ce_ghidra as g
    doc = json.loads(g.EDITS.read_text())
    m = json.loads(g.MANIFEST.read_text())
    c = next(x for x in m['components'] if x['name'] == COMPONENT)
    base, old = int(c['base'], 16), Path(c['baseline']).read_bytes()
    comp = next(x for x in doc['components'] if x['name'] == COMPONENT)
    new = bytearray(old)
    for ch in comp['changes']:
        new[ch['offset']:ch['offset'] + len(ch['new']) // 2] = bytes.fromhex(ch['new'])
    import stage_overlay_limit as limit
    if not (limit.HAMM_EVENTS_END <= FAR and FAR_END <= limit.HAMM_CUT <= limit.LIMIT):
        raise SystemExit(f'.far {FAR:08X}..{FAR_END:08X} is not inside the dead copy kept on the disc')
    o, n = OLD_FAR - base, OLD_FAR_END - OLD_FAR       # the 2026-11-19 home: back to the baseline (zero)
    if bytes(new[o:o + n]) != old[o:o + n]:
        new[o:o + n] = old[o:o + n]
    before = {a: c for a, _, c, _ in edits(previous)} if previous else {}
    for address, expect, code, why in edits(data):
        o = address - base
        cur = bytes(new[o:o + len(code)])
        if address in before and cur == before[address][:len(cur)] and expect in (None, 'dead'):
            cur = bytes(new[o:o + len(before[address])])
            if cur == before[address]:                 # the previous compile's piece: replace it whole
                new[o:o + len(cur)] = (old if expect == 'dead' else bytes(len(new)))[o:o + len(cur)]
                cur = bytes(new[o:o + len(code)])
        if expect == 'dead':                           # untouched baseline bytes of the dead camera copy
            if cur != old[o:o + len(code)] and cur != code:
                raise SystemExit(f'{address:08X} ({why}): the dead-copy area holds edited bytes')
        elif expect is None:
            if cur != bytes(len(code)) and cur != code:
                raise SystemExit(f'{address:08X} ({why}): the block area is not free')
        elif cur != expect and cur != code:
            raise SystemExit(f'{address:08X} ({why}): unexpected {cur.hex()}')
        new[o:o + len(code)] = code
    runs, i = [], 0
    while i < len(old):
        if old[i] == new[i]:
            i += 1
            continue
        k = i
        while k < len(old) and old[k] != new[k]:
            k += 1
        runs.append(dict(offset=i, old=old[i:k].hex(), new=new[i:k].hex()))
        i = k
    comp['changes'] = runs
    raw = json.dumps(doc, indent=2) + '\n'
    crlf = b'\r\n' in g.EDITS.read_bytes()[:200]
    g.EDITS.write_bytes(raw.replace('\n', '\r\n').encode() if crlf else raw.encode())


if __name__ == '__main__':
    previous = json.loads(RECEIPT.read_text()) if RECEIPT.exists() else None
    pieces, symbols = compile_block()
    code = pieces['.block']
    data = dict(schema=1, sources=[p.relative_to(ROOT).as_posix() for p in SOURCES], source_sha256=source_digest(),
                eye_address=f'{EYE:08X}', eye=pieces['.eye'].hex().upper(),
                pre_address=f'{PRE:08X}', pre=pieces['.pre'].hex().upper(),
                far_address=f'{FAR:08X}', far=pieces['.far'].hex().upper(),
                low_address=f'{LOW:08X}', low_end=f'{LOW_END:08X}', low=pieces['.low'].hex().upper(),
                address=f'{BLOCK:08X}', end=f'{BLOCK_END:08X}', size=len(code), code=code.hex().upper(),
                symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())})
    RECEIPT.write_bytes((json.dumps(data, indent=2) + '\n').encode())
    print(f"{len(pieces['.low'])} bytes at {LOW:08X}, {len(code)} at {BLOCK:08X}", {k: f'{v:08X}' for k, v in symbols.items()})
    if '--offline' in sys.argv:
        write_offline(data, previous)
        print('written into patches/ghidra/edits.json (Hamm - Stage)')
