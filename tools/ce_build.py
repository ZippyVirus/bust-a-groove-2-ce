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
# Opt-in experiments: name -> ([generators], [extra patch folders], [(disc file, replacement)]).
EXPERIMENTS = {
    'frida_song': (['tools/build_frida_song.py'], ['patches/experimental/frida_song'],
                   [('XA/BUST2_01.XA', 'BAG2_build/generated/frida_song/BUST2_01.XA')]),
    # Frida (BAG1) as her own select-screen character: Heat's id with costume 2 (notes/FRIDA_PORT_RESEARCH.md 11)
    'frida': (['tools/build_frida_model.py', 'tools/build_frida_slot.py', 'tools/frida_select_plan.py',
               'tools/build_frida_select_art.py', 'tools/build_frida_cpu.py',
               'tools/build_frida_stage.py', 'tools/build_frida_xa.py'],
              ['patches/experimental/frida', 'patches/experimental/frida_select', 'patches/experimental/frida_cpu',
               'patches/experimental/frida_stage'],
              [('BUST2.BIN', 'BAG2_build/generated/frida_model/BUST2.BIN'),
               ('XA/BUST2_04.XA', 'BAG2_build/generated/frida_model/BUST2_04.XA')]),
}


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
    parser.add_argument('--experiment', action='append', default=[], choices=sorted(EXPERIMENTS),
                        help='add an opt-in experiment to the candidate (such a candidate cannot be published)')
    parser.add_argument('--costume', action='append', default=[], metavar='ENTRY=PATH.glb',
                        help='replace a costume model with an edited .glb (tools/bag2_model_edit.py, '
                             'docs/MODEL_EDITING.md); the candidate cannot be published')
    args = parser.parse_args()
    if args.command == 'build':
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_debug_menu.py')], check=True)
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_random_rivals.py')], check=True)
        extra = []
        for name in args.experiment:
            generators, patch_dirs, replace = EXPERIMENTS[name]
            for generator in generators:
                subprocess.run([sys.executable, str(PROJECT / generator)], check=True, stdout=subprocess.DEVNULL)
            extra += [arg for d in patch_dirs for arg in ('--extra-patches', str(PROJECT / d))]
            extra += [arg for disc, path in replace for arg in ('--replace', f'{disc}={PROJECT / path}')]
        # Costume edits go on top of whichever BUST2.BIN the experiments produced (or the retail one).
        for k, spec in enumerate(args.costume):
            ent, glb = spec.split('=', 1)
            pairs = [(extra[i], extra[i + 1]) for i in range(0, len(extra), 2)]
            base = [v.split('=', 1)[1] for f, v in pairs if f == '--replace' and v.startswith('BUST2.BIN=')]
            base = base[-1] if base else str(PROJECT / 'extracted/USA/BUST2.BIN')
            out = PROJECT / f'BAG2_build/generated/costumes/BUST2_{k}.BIN'
            subprocess.run([sys.executable, str(PROJECT / 'tools/bag2_model_edit.py'), 'import', ent, glb,
                            '--bin', base, '--out', str(out)], check=True)
            pairs = [(f, v) for f, v in pairs if not (f == '--replace' and v.startswith('BUST2.BIN='))]
            extra = [x for pair in pairs for x in pair] + ['--replace', f'BUST2.BIN={out}']
        # Apply after Frida's generators/patches: this hook shares the proven
        # dead exe function, after the Frida CPU helpers, and keeps viewer mode.
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_debug_stage_select.py')], check=True)
        extra += ['--extra-patches', str(PROJECT / 'patches/debug_stage_select')]
        subprocess.run([sys.executable, str(PROJECT / 'tools/build.py'), '--out', str(CANDIDATE), *extra], check=True)
        receipt = {name: digest(CANDIDATE / name) for name in FILES}
        if args.experiment:
            receipt['experiments'] = args.experiment
        if args.costume:
            receipt['costumes'] = args.costume
        (CANDIDATE / 'BUILD.json').write_text(json.dumps(receipt, indent=2) + '\n')
        print('Test the candidate by cold boot over MCP, then run: python tools/ce_build.py publish')
    else:
        receipt = json.loads((CANDIDATE / 'BUILD.json').read_text())
        if receipt.get('experiments') or receipt.get('costumes'):
            raise SystemExit(f"Candidate includes experiments {receipt.get('experiments')} / costume edits "
                             f"{receipt.get('costumes')}; rebuild without them to publish.")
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
