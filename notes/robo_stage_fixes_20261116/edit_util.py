"""Exact-substring source edits that keep each file's line endings (CRLF-mirrored receipts stay CRLF)."""
from pathlib import Path


def sub(path, old, new, count=1):
    p = Path(path)
    t = p.read_bytes().decode('utf-8')
    crlf = '\r\n' in t
    if crlf:
        t = t.replace('\r\n', '\n')
    n = t.count(old)
    if n != count:
        raise SystemExit(f'{path}: expected {count} match(es), found {n}: {old[:80]!r}')
    t = t.replace(old, new)
    if crlf:
        t = t.replace('\n', '\r\n')
    p.write_bytes(t.encode('utf-8'))
