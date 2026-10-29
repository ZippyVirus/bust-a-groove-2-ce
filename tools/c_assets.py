"""Compile editable C asset sources (decomp/<port>/assets/*.c) to their exact bytes.

Each asset file defines const objects whose bytes are the asset (a model block, a clip
block, a TIM, a SEDT). This module compiles one file with the project's data-only clang path
(tools/ce_c.compiler(): i386 ELF32, little-endian, integer data only, the same layout as the
PS1 for the fixed-width types in include/bag2_assets.h), reads each global object's bytes from
the object file and returns them. It writes no disc, archive or project file; the object goes to
a temporary folder.

Code, pointers (relocations) and BSS are refused: an asset file is pure data.

  python tools/c_assets.py [--folder decomp/pinky/assets]   compile + validate, print sizes
"""
import argparse
import hashlib
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
PINKY = ROOT / 'decomp/pinky/assets'
SHARED_INCLUDE = PINKY / 'include'     # bag2_assets.h: the asset format types

FLAGS = ['--target=i386-none-elf', '-std=c11', '-ffreestanding', '-fno-builtin', '-fno-pic', '-fno-pie',
         '-fno-common', '-fdata-sections', '-fno-ident', '-fno-stack-protector', '-fno-addrsig',
         '-Wall', '-Wextra', '-Werror', '-Wno-missing-field-initializers']

# asset name -> (file, symbol, validator kind). One file may hold several objects.
PINKY_ASSETS = {
    'model': ('pinky_model.c', 'pinky_model', 'model'),
    'alt_model': ('pinky_alt_model.c', 'pinky_alt_model', 'model'),
    'clips': ('pinky_clips.c', 'pinky_clips', 'clips'),
    'tim_main0': ('pinky_textures.c', 'pinky_tim_main0', 'tim'),
    'tim_main1': ('pinky_textures.c', 'pinky_tim_main1', 'tim'),
    'tim_costume2': ('pinky_textures.c', 'pinky_tim_costume2', 'tim'),
    'sfx_bank': ('pinky_sounds.c', 'pinky_sfx_bank', 'sedt'),
    'name_calls': ('pinky_sounds.c', 'pinky_name_calls', 'sedt'),
    'fever_a': ('pinky_fever.c', 'pinky_fever_clip_a', 'clip'),     # BAG1 clip 82
    'fever_b': ('pinky_fever.c', 'pinky_fever_clip_b', 'clip'),     # BAG1 clip 83
    'commands': ('pinky_commands.c', 'pinky_commands', 'commands'), # [mode][id] dance commands
}

_cache = {}


def _elf_objects(data):
    """{global object symbol: bytes} of an ELF32 LE relocatable holding only initialised data."""
    if data[:6] != b'\x7fELF\x01\x01' or len(data) < 52:
        raise ValueError('expected an ELF32 little-endian object')
    shoff = struct.unpack_from('<I', data, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 46)
    if shentsize != 40 or shoff + 40 * shnum > len(data):
        raise ValueError('invalid ELF section table')
    secs = [struct.unpack_from('<10I', data, shoff + 40 * i) for i in range(shnum)]

    def body(s):
        return data[s[4]:s[4] + s[5]]

    def name(table, at):
        return table[at:table.index(b'\0', at)].decode('ascii')

    names = body(secs[shstrndx])
    for s in secs:
        label = name(names, s[0])
        if s[1] in (4, 9) and s[5]:
            raise ValueError(f'relocations (pointers) are not allowed in asset data: {label}')
        if s[2] & 4 and s[5]:
            raise ValueError(f'code is not allowed in asset data: {label}')
        if s[1] == 8 and s[2] & 2 and s[5]:
            raise ValueError(f'uninitialised data is not allowed in asset data: {label}')
    out = {}
    for s in secs:
        if s[1] != 2:
            continue
        strings, syms = body(secs[s[6]]), body(s)
        for i in range(0, len(syms), 16):
            at, value, size, info, _, idx = struct.unpack_from('<IIIBBH', syms, i)
            if info >> 4 == 0 or not at:
                continue
            sym = name(strings, at)
            if info & 15 != 1 or not 0 < idx < len(secs):
                raise ValueError(f'unexpected symbol in asset data: {sym}')
            target = secs[idx]
            if target[1] != 1 or not target[2] & 2 or value + size > target[5]:
                raise ValueError(f'{sym} is not initialised allocated data')
            out[sym] = body(target)[value:value + size]
    return out


def compile_source(path):
    """{symbol: bytes} of every global const object in one asset C file."""
    path = Path(path).resolve()
    include = path.parent / 'include'
    if not include.is_dir():
        include = SHARED_INCLUDE           # ports after Pinky share her format header
    key = hashlib.sha256(path.read_bytes() + b''.join(p.read_bytes() for p in sorted(include.glob('*.h')))).hexdigest()
    if key in _cache:
        return dict(_cache[key])
    from ce_c import compiler
    with tempfile.TemporaryDirectory(prefix='bag2_c_assets_') as tmp:
        obj = Path(tmp) / (path.stem + '.o')
        run = subprocess.run([str(compiler()), *FLAGS, '-I', str(include), '-c', str(path), '-o', str(obj)],
                             capture_output=True, text=True)
        if run.returncode:
            raise ValueError(f'{path.name} does not compile:\n{run.stderr.strip()}')
        objects = _elf_objects(obj.read_bytes())
    _cache[key] = objects
    return dict(objects)


def compile_asset(path, symbol=None):
    """Bytes of one object of an asset file (the only one when symbol is None)."""
    objects = compile_source(path)
    if symbol is None:
        if len(objects) != 1:
            raise ValueError(f'{Path(path).name} defines {sorted(objects)}; name the symbol')
        return next(iter(objects.values()))
    if symbol not in objects:
        raise ValueError(f'{Path(path).name} does not define {symbol}')
    return objects[symbol]


# ----------------------------------------------------------------------------- format checks

def validate(kind, data):
    """Raise ValueError if `data` is not a well-formed asset of this kind (catches a count edited
    in a header without its array, or the reverse)."""
    if kind == 'model':
        import bag2model
        try:
            end = bag2model.parse_model(data)[2]
        except (struct.error, ValueError, IndexError) as e:
            raise ValueError(f'model does not parse: {e}') from e
        if end != len(data):
            raise ValueError(f'model parses to {end:#x} of {len(data):#x}')
    elif kind == 'clips':
        import bag2anim
        clips, end = bag2anim.clip_list(data)
        if data[end:] != bytes(4):
            raise ValueError('clip list must end with exactly one zero size word')
        for i, c in enumerate(clips):
            d = bag2anim.decode_clip(c) if len(c) >= 8 and struct.unpack_from('<I', c, 0)[0] else None
            if d is not None and any(d['check']):
                raise ValueError(f'clip {i}: a stream does not end on its declared size')
    elif kind == 'clip':
        import bag2anim
        if len(data) < 8 or not struct.unpack_from('<I', data, 0)[0]:
            raise ValueError('a single clip asset must not be empty')
        try:
            d = bag2anim.decode_clip(data)
            off = struct.unpack_from('<I', data, 0)[0]
            r = off + struct.unpack_from('<I', data, off)[0]
            beats = struct.unpack_from('<H', data, r + 2)[0]
            q = r + 4 + 2 * beats
            while struct.unpack_from('<H', data, q)[0]:
                q += 6
        except (struct.error, IndexError) as e:
            raise ValueError(f'clip does not parse: {e}') from e
        if any(d['check']):
            raise ValueError('a clip stream does not end on its declared size')
    elif kind == 'tim':
        tid, flags = struct.unpack_from('<II', data, 0)
        cs, _, _, cw, ch = struct.unpack_from('<I4H', data, 8)
        ps, _, _, pw, ph = struct.unpack_from('<I4H', data, 8 + cs)
        if tid != 0x10 or not flags & 8 or cs != 12 + 2 * cw * ch or ps != 12 + 2 * pw * ph or 8 + cs + ps != len(data):
            raise ValueError('TIM header sizes do not match its blocks')
    elif kind == 'sedt':
        magic, nb, oh, ob, ot = struct.unpack_from('<4s4I', data, 0)
        hdr = data[oh:ob]
        ps, _, vs = struct.unpack_from('<3H', hdr, 0x12)
        sizes = struct.unpack_from('<256H', hdr, 0x820 + 512 * ps)
        count = struct.unpack_from('<I', data, ot)[0]
        if (magic != b'SEDT' or nb != 3 or hdr[:4] != b'pBAV' or len(hdr) != 0x820 + 512 * ps + 512
                or 8 * sum(sizes[1:vs + 1]) != ot - ob or len(data) != ot + 4 + 8 * count
                or struct.unpack_from('<I', hdr, 12)[0] != ot - oh):
            raise ValueError('SEDT offsets, VAG sizes or SFX table do not agree')
    elif kind == 'commands':
        # [3 modes][81 ids] x 8 inputs; each used entry ends in 0 within its 8 slots
        if len(data) != 3 * 81 * 16:
            raise ValueError('command table must be [3][81] entries of 8 inputs')
        for e in range(3 * 81):
            entry = struct.unpack_from('<8H', data, 16 * e)
            n = entry.index(0) if 0 in entry else 8
            if n == 8 or any(entry[n:]):
                raise ValueError(f'command [{e // 81}][{e % 81}] is not 0-terminated within 7 inputs')
    else:
        raise ValueError(f'unknown asset kind {kind}')


def build_all(folder=PINKY, assets=PINKY_ASSETS):
    """Asset name -> bytes for every asset of a port, compiled and validated."""
    folder = Path(folder)
    out = {}
    for key, (file, symbol, kind) in assets.items():
        data = compile_asset(folder / file, symbol)
        validate(kind, data)
        out[key] = data
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--folder', type=Path, default=PINKY)
    args = ap.parse_args()
    try:
        for key, data in build_all(args.folder).items():
            print(f'{key:12} {len(data):8,} bytes  sha256 {hashlib.sha256(data).hexdigest()[:16]}')
    except (ValueError, OSError) as e:
        raise SystemExit(str(e)) from e


if __name__ == '__main__':
    main()
