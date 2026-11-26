"""Shorty's tunnel with WIDESCREEN: near and guard-band clipping for the stage's GT3/GT4 renderers (NEW CE CODE,
2026-11-26).

Source: decomp/stage_overlays/ce/shorty_tunnel_clip.S (installed; hand-scheduled MIPS-I), with its readable reference
decomp/stage_overlays/ce/shorty_tunnel_clip.c (tools/test_shorty_tunnel_clip.py runs both side by side). Design and
evidence: the C file's header and notes/ws_tunnel_20261126/HANDOFF.md; retail baseline of everything it touches:
decomp/main_executable/readable/stage_render_retail.c (commit 3c5e69f3).

Pieces, in zero tails that earlier CE rewrites freed (each owner records the claim and stops its padding there):
    Shorty           801E37E0..801E3AFB  .text.a  tools/stage_speed.py shorty_strip's tail (TAILS)
    Shorty           801E3158..801E33F7  .text.b  tools/stage_speed.py shorty_sprite's tail (TAILS)
    Shorty           801DFBBC..801DFC7B  .text.c  tools/stage_speed.py shorty_panel's tail (TAILS)
    Main Executable  80029B18..80029C3F  .text.d  tools/mesh_draw_skip.py FREE_TAIL..END (after CE_MeshBoxCull)
Each was zero in every one of 48 CE RAM dumps of the tunnel (notes/ws_tunnel_20261126/static/gaps.py) and nothing
refers into it. Hooks (Shorty, retail bytes, byte-identical in CE):
    801E2DDC  pre-draw wrapper 801E2DCC:  jal 80022D48 -> jal CE_ShortyClipBegin (which jumps on to 80022D48)
    801E2DFC  post-draw wrapper 801E2DF4: jal 801DB8EC (an empty routine) -> jal CE_ShortyClipEnd

    python tools/shorty_tunnel_clip.py             assemble, check, write the receipt (shorty_tunnel_clip.json)
    python tools/shorty_tunnel_clip.py --offline   ... and write the guarded edits into this checkout's
                                                   patches/ghidra/edits.json (Shorty and Main Executable)
    python tools/shorty_tunnel_clip.py --apply     ... or patch and save canonical Studio (hold the Studio lock)
"""
import hashlib
import json
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'decomp/stage_overlays/ce/shorty_tunnel_clip.S'
REFERENCE = ROOT / 'decomp/stage_overlays/ce/shorty_tunnel_clip.c'
RECEIPT = ROOT / 'decomp/stage_overlays/ce/shorty_tunnel_clip.json'
WORK = ROOT / 'BAG2_build/generated/shorty_tunnel_clip'
MAIN, STAGE = 'Main Executable', 'Shorty'
STUDIO_OT = -0x1178         # Studio holds the pre-relink executable (as tools/draw_speed_studio.py)
# section: (component, start, end (exclusive), owner of the freed tail)
PIECES = {
    '.text.a': (STAGE, 0x801E37E0, 0x801E3AFC, 'shorty_strip'),
    '.text.b': (STAGE, 0x801E3158, 0x801E33F8, 'shorty_sprite'),
    '.text.c': (STAGE, 0x801DFBBC, 0x801DFC7C, 'shorty_panel'),
    '.text.d': (MAIN, 0x80029B18, 0x80029C40, 'mesh_draw_skip'),
}
JAL = lambda target: struct.pack('<I', 0x0C000000 | (target >> 2) & 0x3FFFFFF)
# address: (retail bytes, symbol, why)
SITES = {
    0x801E2DDC: (JAL(0x80022D48), 'CE_ShortyClipBegin', "Shorty pre-draw wrapper 801E2DCC: swap in the clip renderers"),
    0x801E2DFC: (JAL(0x801DB8EC), 'CE_ShortyClipEnd', "Shorty post-draw wrapper 801E2DF4: retail renderers back"),
}


def source_digest():
    return hashlib.sha256(SOURCE.read_bytes().replace(b'\r\n', b'\n')).hexdigest()


def tools():
    from ce_c_functions import toolchain
    gcc = toolchain()['gcc']
    return {n: gcc.with_name(f'mipsel-none-elf-{n}.exe') for n in ('as', 'ld', 'objcopy', 'objdump', 'gcc')}


def hilo_hazards(code, base):
    """mult/div in the two slots after mflo/mfhi (R3000), and a GTE command within two slots of mtc2/ctc2."""
    words = struct.unpack(f'<{len(code) // 4}I', code)
    bad = []
    for i, w in enumerate(words):
        if w >> 26 == 0 and w & 0x3F in (0x10, 0x12):                       # mfhi / mflo
            if any(words[j] >> 26 == 0 and words[j] & 0x3F in (0x18, 0x19, 0x1A, 0x1B)
                   for j in range(i + 1, min(i + 3, len(words)))):
                bad.append(base + 4 * i)
        if w >> 26 == 0x12 and (w >> 21) & 0x10:                             # GTE command
            if any(words[j] >> 26 == 0x12 and (words[j] >> 21) & 31 in (4, 6) for j in range(max(0, i - 2), i)):
                bad.append(base + 4 * i)
    return bad


def assemble():
    """{section: bytes}, {symbol: address}; checks sizes and R3000 hazards."""
    import stage_speed as SS
    tc = tools()
    WORK.mkdir(parents=True, exist_ok=True)
    obj, elf, ld, out = (WORK / n for n in ('clip.o', 'clip.elf', 'clip.ld', 'piece.bin'))
    subprocess.run([str(tc['as']), '-march=r3000', '-EL', '-no-pad-sections', '-o', str(obj), str(SOURCE)], check=True)
    ld.write_text('OUTPUT_ARCH(mips)\nSECTIONS {\n' +
                  ''.join(f'  {s} 0x{lo:X} : {{ *({s}) }}\n' for s, (_, lo, _, _) in PIECES.items()) +
                  '  /DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .note* .gnu.attributes .text .data .bss) }\n}\n')
    heads = subprocess.check_output([str(tc['objdump']), '-h', str(obj)], text=True)
    for line in heads.splitlines():
        f = line.split()
        if len(f) >= 3 and f[1] in ('.text', '.data', '.bss') and int(f[2], 16):
            raise ValueError(f'{f[1]} is not empty: every byte must be in a piece')
    subprocess.run([str(tc['ld']), '--no-undefined', '--orphan-handling=error', '-T', str(ld), '-o', str(elf),
                    str(obj)], check=True)
    (WORK / 'clip.dis.txt').write_text(subprocess.check_output([str(tc['objdump']), '-d', str(elf)], text=True))
    listing = subprocess.check_output([str(tc['objdump']), '-t', str(elf)], text=True)
    symbols = {f[-1]: int(f[0], 16) for line in listing.splitlines()
               if len(f := line.split()) >= 5 and len(f[0]) == 8 and f[-1].startswith('CE_')}
    pieces = {}
    for sec, (comp, lo, hi, owner) in PIECES.items():
        subprocess.run([str(tc['objcopy']), '-O', 'binary', '-j', sec, str(elf), str(out)], check=True)
        code = out.read_bytes()
        if lo + len(code) > hi:
            raise ValueError(f'{sec}: {len(code)} bytes do not fit {lo:08X}..{hi:08X}')
        for kind, found in (('a register read right after the load that writes it', SS.load_delay_hazards(code, lo)),
                            ('a HI/LO or GTE spacing hazard', hilo_hazards(code, lo))):
            if found:
                raise ValueError(f'{sec}: {kind} at ' + ', '.join(f'{a:08X}' for a in found))
        pieces[sec] = code
    return pieces, symbols


def receipt():
    data = json.loads(RECEIPT.read_text())
    if data['source_sha256'] != source_digest():
        raise ValueError('decomp/stage_overlays/ce/shorty_tunnel_clip.S changed since its receipt; run '
                         '`python tools/shorty_tunnel_clip.py`')
    return data


def edits(data=None):
    """[(component, address, expect, new bytes, why)]: expect is the retail bytes of a hook site, or 'tail' for a piece
    (the freed tail must be zero or hold an earlier build of this piece; plan() checks the owner)."""
    data = data or receipt()
    sym = {k: int(v, 16) for k, v in data['symbols'].items()}
    out = []
    for sec, (comp, lo, hi, owner) in PIECES.items():
        piece = data['pieces'][sec]
        out.append((comp, lo, 'tail', bytes.fromhex(piece['code']), f'shorty_tunnel_clip {sec} (NEW CE CODE)'))
    for address, (retail, name, why) in SITES.items():
        out.append((STAGE, address, retail, JAL(sym[name]), why))
    return out


def owner_installed(p, comp, lo, owner):
    """The rewrite whose tail a piece uses is installed (else the retail routine there is live code)."""
    import stage_speed as SS
    if owner == 'mesh_draw_skip':
        import mesh_draw_skip as M
        if M.FREE_TAIL != lo:
            raise ValueError(f'mesh_draw_skip.FREE_TAIL is {M.FREE_TAIL:08X}, the piece starts at {lo:08X}')
        built = M.build(M.EXE.read_bytes(), STUDIO_OT)
        return p.get(comp, M.BOX_CULL, M.FREE_TAIL - M.BOX_CULL) == built[M.BOX_CULL - M.COPY_START:M.FREE_TAIL - M.COPY_START]
    spec = SS.ROUTINES[owner]
    if SS.TAILS.get(owner, (None,))[0] != lo:
        raise ValueError(f'stage_speed.TAILS[{owner!r}] does not start at {lo:08X}')
    code = bytes.fromhex(SS.receipt()['routines'][owner]['code'])
    return p.get(comp, spec[4], len(code)) == code


def plan(previous=None):
    """The guarded edits as a tools/hamm_studio.py Plan over this checkout's Studio export."""
    from hamm_studio import Plan
    p = Plan()
    before = {(c, a): n for c, a, _, n, _ in edits(previous)} if previous else {}
    for comp, address, expect, new, why in edits():
        if expect == 'tail':
            sec = next(s for s, v in PIECES.items() if v[1] == address)
            _, lo, hi, owner = PIECES[sec]
            if not owner_installed(p, comp, lo, owner):
                raise ValueError(f'{comp} {lo:08X}: {owner} is not installed; its tail is not free')
            cur = p.get(comp, lo, hi - lo)
            old = before.get((comp, address), b'')
            if cur not in (bytes(hi - lo), (new + bytes(hi - lo))[:hi - lo], (old + bytes(hi - lo))[:hi - lo]):
                raise ValueError(f'{comp} {lo:08X}..{hi:08X}: the tail holds other bytes; reconcile it first')
            p.put(comp, lo, (new + bytes(hi - lo))[:hi - lo], why, True)
        else:
            cur = p.get(comp, address, len(new))
            if cur not in (expect, new, before.get((comp, address))):     # retail, this build, the previous one
                raise ValueError(f'{comp} {address:08X}: {cur.hex()}, neither the retail call nor this hook')
            p.put(comp, address, new, why, True)
    return p


if __name__ == '__main__':
    previous = json.loads(RECEIPT.read_text()) if RECEIPT.exists() else None
    pieces, symbols = assemble()
    data = dict(schema=1, source=SOURCE.relative_to(ROOT).as_posix(), reference=REFERENCE.relative_to(ROOT).as_posix(),
                source_sha256=source_digest(),
                pieces={s: dict(component=PIECES[s][0], address=f'{PIECES[s][1]:08X}', end=f'{PIECES[s][2]:08X}',
                                size=len(c), code=c.hex().upper()) for s, c in pieces.items()},
                symbols={k: f'{v:08X}' for k, v in sorted(symbols.items())})
    RECEIPT.write_bytes((json.dumps(data, indent=2) + '\n').encode())
    for s, c in pieces.items():
        comp, lo, hi, _ = PIECES[s]
        print(f'{s}: {len(c)} of {hi - lo} bytes at {lo:08X} ({comp})')
    print({k: f'{v:08X}' for k, v in symbols.items()})
    if '--offline' in sys.argv or '--apply' in sys.argv:
        import draw_speed_studio as D
        p = plan(previous)
        print('guarded edits:', {k: len(v) for k, v in p.changes.items()} or 'none (already installed)')
        if '--offline' in sys.argv:
            D.write_offline(p)
            print('written into patches/ghidra/edits.json (this checkout only)')
        else:
            D.apply(p)
