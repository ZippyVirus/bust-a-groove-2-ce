"""Give this worktree's tracked files the main checkout's exact line endings.

The worktree was created with core.autocrlf=true, so text files were checked out with CRLF.
The main checkout has mixed endings (most LF, some CRLF), and import receipts hash those
exact bytes. For every tracked path (from `git ls-files -z` on stdin) whose content equals
the main checkout's once CRs are ignored, copy the main checkout's bytes. Files that really
differ (this worktree's own edits) are reported and left alone.
Usage: git ls-files -z | python notes/widescreen_20261101/lf_normalize.py
"""
import sys
from pathlib import Path

MAIN = Path(r'C:\Bust a Groove 2 CE')
same = differ = 0
for rec in sys.stdin.buffer.read().split(b'\0'):
    if not rec:
        continue
    p = rec.decode('utf-8')
    src = MAIN / p
    if not src.is_file():
        continue
    mine, theirs = Path(p).read_bytes(), src.read_bytes()
    if mine == theirs:
        continue
    if mine.replace(b'\r\n', b'\n') == theirs.replace(b'\r\n', b'\n'):
        try:
            Path(p).write_bytes(theirs)
            same += 1
        except OSError as e:
            print('could not write:', p, e)
    else:
        differ += 1
        print('differs:', p)
print('matched endings', same, 'content differs', differ)
