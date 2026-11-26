"""Temporary CRLF mirror for isolated worktree builds.

Several import receipts (BAG2_build/generated/c_source/applied.json, the remapping receipt, ...) were
recorded from the primary checkout, whose working files are CRLF; Git worktrees check them out as LF.
`apply` converts exactly the files whose CRLF form is the only digest a receipt records for them (and
nothing else), listing them in crlf_mirrored.txt; `restore` puts them back with `git checkout`.
Never commit while mirrored.

    python notes/combat_rebalance_20261117/tools/crlf_mirror.py apply|restore
"""
import hashlib, json, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
LIST = Path(__file__).with_name('crlf_mirrored.txt')
CR, LF = b'\r\n', b'\n'


def receipt_inputs():
    """{repo path: {sha256}} from every receipt that hashes source files: any JSON object under
    decomp/, tools/ or BAG2_build/generated/ that maps an existing repository path to a SHA-256."""
    out = {}

    def walk(node):
        if isinstance(node, dict):
            for k, v in node.items():
                if isinstance(v, str) and len(v) == 64 and '/' in k and (ROOT / k).is_file():
                    out.setdefault(k, set()).add(v)
                walk(v)
        elif isinstance(node, list):
            for v in node:
                walk(v)
    for folder in ('decomp', 'tools', 'BAG2_build/generated'):
        for f in (ROOT / folder).rglob('*.json'):
            if f.stat().st_size > 4_000_000:
                continue
            try:
                walk(json.loads(f.read_text(encoding='utf-8')))
            except (ValueError, UnicodeDecodeError):
                pass
    return out


def apply():
    done = []
    for name, digests in sorted(receipt_inputs().items()):
        p = ROOT / name
        data = p.read_bytes()
        if hashlib.sha256(data).hexdigest() in digests:
            continue
        crlf = data.replace(CR, LF).replace(LF, CR)
        if hashlib.sha256(crlf).hexdigest() in digests and len(digests) == 1:
            p.write_bytes(crlf)
            done.append(name)
    LIST.write_text('\n'.join(done) + '\n', encoding='utf-8', newline='\n')
    print('mirrored', len(done))


def restore():
    names = [n for n in LIST.read_text(encoding='utf-8').split('\n') if n] if LIST.exists() else []
    if names:
        subprocess.run(['git', 'checkout', '--', *names], cwd=ROOT, check=True)
    print('restored', len(names))


if __name__ == '__main__':
    {'apply': apply, 'restore': restore}[sys.argv[1]]()
