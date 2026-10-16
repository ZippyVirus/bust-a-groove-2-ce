"""Shared CE build workflow: build a candidate, test it, then publish that image.

Disc output is confined to the project's BAG2_build folder and its reusable
candidate directory. Publishing moves the previous published build into
BAG2_build/archive/ so earlier versions are kept. Memory cards are persistent
and are never replaced by either command.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import time
import subprocess
import sys

PROJECT = Path(__file__).resolve().parents[1]
ROOT = PROJECT / 'BAG2_build'
CANDIDATE = ROOT / 'candidate'
ARCHIVE = ROOT / 'archive'
FILES = ('BAG2CE_USA.bin', 'BAG2CE_USA.cue', 'BAG2CE_USA.xml', 'MANIFEST.txt')


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def archive_published(receipt):
    """Move the current published build aside unless it is this exact candidate."""
    old = ROOT / 'BUILD.json'
    if not old.exists() or json.loads(old.read_text())[FILES[0]] == receipt[FILES[0]]:
        return
    stamp = time.strftime('%Y-%m-%d_%H%M', time.localtime(old.stat().st_mtime))
    dest = ARCHIVE / f'{stamp}_BAG2CE_USA'
    dest.mkdir(parents=True)
    for name in (*FILES, 'BUILD.json', 'files'):
        if (ROOT / name).exists():
            shutil.move(str(ROOT / name), str(dest / name))
    print(f'Archived previous build: {dest}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('build', 'publish'))
    args = parser.parse_args()
    if args.command == 'build':
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_debug_menu.py')], check=True)
        subprocess.run([sys.executable, str(PROJECT / 'tools/build.py'), '--out', str(CANDIDATE)], check=True)
        receipt = {name: digest(CANDIDATE / name) for name in FILES}
        (CANDIDATE / 'BUILD.json').write_text(json.dumps(receipt, indent=2) + '\n')
        print('Test the candidate by cold boot over MCP, then run: python tools/ce_build.py publish')
    else:
        receipt = json.loads((CANDIDATE / 'BUILD.json').read_text())
        for name in FILES:
            if digest(CANDIDATE / name) != receipt[name]:
                raise SystemExit(f'Candidate changed since build: {name}. Rebuild and retest.')
        # Stop DuckStation before publishing; replacing a mounted disc is unsafe.
        ROOT.mkdir(parents=True, exist_ok=True)
        archive_published(receipt)
        for name in FILES:
            shutil.copy2(CANDIDATE / name, ROOT / name)
        shutil.copytree(CANDIDATE / 'files', ROOT / 'files', dirs_exist_ok=True)
        xml = ROOT / 'BAG2CE_USA.xml'
        xml.write_text(xml.read_text().replace(str(CANDIDATE), str(ROOT)))
        shutil.copy2(CANDIDATE / 'BUILD.json', ROOT / 'BUILD.json')
        assert digest(ROOT / FILES[0]) == receipt[FILES[0]]
        print(f'Published exact candidate: {ROOT / FILES[1]}')


if __name__ == '__main__':
    main()
