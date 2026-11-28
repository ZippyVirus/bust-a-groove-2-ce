"""LZB: in-place backward LZSS for BUST2.BIN rows (NEW CE, 2026-11-27; format in decomp/main_executable/c_build/lzb.h).

The PS1 decodes a row in its own read buffer (archive_dir.c, Archive_PollRead), so a compressed row needs no extra
RAM and the read keeps the retail sector count. This module builds the host encoder (tools/lzb/lzb_host.c, MSYS2
MinGW gcc), encodes many rows in one batch, verifies each result exactly as the PS1 decodes it (in a buffer of the
read's size with junk after the stored bytes), caches results by content, and decodes in Python for tools and tests.

    python tools/lzb.py BUST2.BIN       # report what compressing every row would save
"""
import hashlib, os, struct, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'tools/lzb/lzb_host.c'
HDR = ROOT / 'decomp/main_executable/c_build/lzb.h'
GENERATED = Path(os.environ.get('BAG2_XA_GENERATED') or ROOT / 'BAG2_build/generated')
WORK = GENERATED / 'lzb'
CACHE = WORK / 'cache'
MAGIC = 0x31425A4C
HEADER = 12
GCC_DIRS = (r'C:\msys64\mingw64\bin', r'C:\msys64\ucrt64\bin')


def host():
    """Path of the host tool, rebuilt when its source or the shared header changed."""
    WORK.mkdir(parents=True, exist_ok=True)
    tag = hashlib.sha256(SRC.read_bytes() + HDR.read_bytes()).hexdigest()[:16]
    exe = WORK / f'lzb_host_{tag}.exe'
    if not exe.exists():
        gcc = next((Path(d) / 'gcc.exe' for d in GCC_DIRS if (Path(d) / 'gcc.exe').exists()), None)
        if gcc is None:
            raise RuntimeError('lzb: MSYS2 MinGW gcc not found (C:\\msys64\\mingw64\\bin)')
        env = dict(os.environ, PATH=str(gcc.parent) + os.pathsep + os.environ.get('PATH', ''))
        subprocess.run([str(gcc), '-O2', '-Wall', '-Werror', '-o', str(exe), str(SRC)], check=True, env=env)
    return exe


def decode(stored, size):
    """Python reference decoder (same algorithm as lzb.h): the `size` bytes a stored LZB row decodes to."""
    magic, raw, stream = struct.unpack_from('<3I', stored, 0)
    if magic != MAGIC:
        raise ValueError('not an LZB row')
    buf = bytearray(max(size, len(stored)))
    buf[:len(stored)] = stored
    buf[:raw] = stored[HEADER:HEADER + raw]
    end = HEADER + raw
    i, out = end + stream, size
    while i > end:
        i -= 1
        ctl = buf[i]
        for _ in range(8):
            if i <= end:
                break
            if not ctl & 1:
                i -= 1; out -= 1; buf[out] = buf[i]
            else:
                a, b = buf[i - 1], buf[i - 2]; i -= 2
                ln, dist = (a & 15) + 3, ((a & 0xF0) << 4 | b) + 1
                if a & 15 == 15:
                    i -= 1; ln = 18 + buf[i]
                for _ in range(ln):
                    out -= 1; buf[out] = buf[out + dist]
            ctl >>= 1
    if out != raw:
        raise ValueError('LZB stream ended at the wrong place')
    return bytes(buf[:size])


def is_lzb(body):
    return len(body) >= HEADER and struct.unpack_from('<I', body, 0)[0] == MAGIC


def encode_many(bodies):
    """[bytes] -> [stored bytes or None (no whole sector saved)]; every stored result verified in place."""
    CACHE.mkdir(parents=True, exist_ok=True)
    tool = host()
    keys = [hashlib.sha256(b).hexdigest() for b in bodies]
    todo = {}
    for k, b in zip(keys, bodies):
        if not (CACHE / (k + '.lzb')).exists() and not (CACHE / (k + '.raw')).exists():
            todo[k] = b
    if todo:
        with tempfile.TemporaryDirectory(dir=WORK) as tmp:
            lines = []
            for k, b in todo.items():
                (Path(tmp) / (k + '.in')).write_bytes(b)
                lines.append(f'{k}.in {k}.out')      # bare names, run in tmp: the batch list splits on spaces
            (Path(tmp) / 'list.txt').write_text('\n'.join(lines) + '\n')
            res = subprocess.run([str(tool), 'batch', 'list.txt'], check=True, cwd=tmp,
                                 capture_output=True, text=True).stdout.split('\n')
            for k, line in zip(todo, res):
                rc = int(line.split()[0])
                out = Path(tmp) / (k + '.out')
                if rc == 0:
                    v = subprocess.run([str(tool), 'verify', str(out), str(Path(tmp) / (k + '.in'))],
                                       capture_output=True, text=True)
                    if v.returncode:
                        raise RuntimeError(f'lzb: in-place verify failed for {k}')
                    (CACHE / (k + '.lzb')).write_bytes(out.read_bytes())
                else:
                    (CACHE / (k + '.raw')).write_bytes(b'')
    out = []
    for k in keys:
        p = CACHE / (k + '.lzb')
        out.append(p.read_bytes() if p.exists() else None)
    return out


def decode_many(items):
    """[(stored bytes, size)] -> [decoded bytes], with the host tool (fast) and a content cache."""
    tool = host()
    (WORK / 'decoded').mkdir(parents=True, exist_ok=True)
    keys = [hashlib.sha256(st + size.to_bytes(4, 'little')).hexdigest() for st, size in items]
    todo = [(k, st, size) for k, (st, size) in zip(keys, items) if not (WORK / 'decoded' / (k + '.bin')).exists()]
    if todo:
        with tempfile.TemporaryDirectory(dir=WORK) as tmp:
            lines = []
            for k, st, size in todo:
                (Path(tmp) / (k + '.lzb')).write_bytes(st)
                lines.append(f'{Path(tmp) / (k + ".lzb")} {size} {WORK / "decoded" / (k + ".bin")}')
            (Path(tmp) / 'list.txt').write_text('\n'.join(lines) + '\n')
            subprocess.run([str(tool), 'decodebatch', str(Path(tmp) / 'list.txt')], check=True)
    return [(WORK / 'decoded' / (k + '.bin')).read_bytes() for k in keys]


def main():
    data = Path(sys.argv[1]).read_bytes()
    n = struct.unpack_from('<I', data, 4)[0]
    rows = sorted({struct.unpack_from('<II', data, 8 + 8 * i) for i in range(n)} - {(0, 0)})
    bodies = [data[o:o + s] for o, s in rows if s]
    stored = encode_many(bodies)
    before = sum((len(b) + 2047) // 2048 for b in bodies)
    after = sum(((len(s) if s else len(b)) + 2047) // 2048 for b, s in zip(bodies, stored))
    print(f'{len(bodies)} rows: {before:,} -> {after:,} sectors ({before - after:,} saved)')


if __name__ == '__main__':
    main()
