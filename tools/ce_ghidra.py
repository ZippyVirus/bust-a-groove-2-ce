"""Bridge the editable Ghidra CE workspace and the reproducible disc builder.

Ghidra exports byte edits. This backend validates their baseline and puts those
bytes into build copies after the existing asset/patch generators have run.
Original discs, extracted files, and memory cards are never written here.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / 'BAG2_build/generated/ghidra'
MANIFEST = WORK / 'workspace.json'
EDITS = ROOT / 'patches/ghidra/edits.json'
PROJECT_FOLDER = '/CE Workspace'


def sha(data):
    return hashlib.sha256(data).hexdigest()


def span(data, locator):
    """Return the current file offset/length of an editable component."""
    if locator['kind'] == 'exe':
        if data[:8] != b'PS-X EXE':
            raise ValueError('Expected PS-X executable')
        return 0x800, len(data) - 0x800
    if data[:4] != b'DF2_':
        raise ValueError('Expected BUST2.BIN DF2_ archive')
    entry = locator['entry']
    count = int.from_bytes(data[4:8], 'little')
    if not 0 <= entry < count:
        raise ValueError(f'Archive has no entry {entry}')
    off = int.from_bytes(data[8+8*entry:12+8*entry], 'little')
    size = int.from_bytes(data[12+8*entry:16+8*entry], 'little')
    if off < 8+count*8 or off+size > len(data):
        raise ValueError('Archive entry outside its file')
    if locator['kind'] == 'overlay':
        if data[off:off+4] != b'DBI_':
            raise ValueError('Expected DBI_ overlay')
        body = int.from_bytes(data[off+4:off+8], 'little')
        if 12+body > size:
            raise ValueError('Overlay body outside its archive entry')
        return off+12, body
    if locator['kind'] != 'entry':
        raise ValueError('Unknown Ghidra component locator')
    return off, size


def read_edits():
    if not EDITS.exists():
        return None
    doc = json.loads(EDITS.read_text(encoding='utf-8'))
    if doc.get('schema') != 1:
        raise ValueError('Unsupported Ghidra edit schema')
    return doc if doc.get('components') else None


def validate_profile(experiments, costumes):
    doc = read_edits()
    if doc and (doc['profile']['experiments'] != experiments or costumes):
        raise ValueError('Exported Ghidra edits belong to a different build profile. '
                         'Use Build Candidate in Ghidra, or export the intended workspace first.')


def apply_edits(region, copies, output):
    """Apply a complete, prevalidated edit plan to build copies only."""
    doc = read_edits()
    if not doc:
        return None
    if region != 'USA':
        raise ValueError('Ghidra CE edits target the USA build')
    output = Path(output).resolve()
    if not output.is_relative_to((ROOT/'BAG2_build').resolve()):
        raise ValueError('Ghidra edits may only write inside BAG2_build')
    planned = {}
    used = {}
    for component in doc['components']:
        filename = component['file']
        if filename not in ('SLUS_011.59', 'BUST2.BIN'):
            raise ValueError('Unsupported Ghidra target file')
        if filename not in planned:
            path = Path(copies.get(filename, ROOT/'extracted/USA'/filename))
            planned[filename] = bytearray(path.read_bytes())
        data = planned[filename]
        offset, size = span(data, component['locator'])
        if size != component['size'] or sha(data[offset:offset+size]) != component['baseline_sha256']:
            raise ValueError(f"Ghidra baseline changed for {component['name']}. "
                             'Stop and reconcile the workspace with the new generator output; '
                             'no exported edits were applied.')
        for change in component['changes']:
            start = change['offset']
            old, new = bytes.fromhex(change['old']), bytes.fromhex(change['new'])
            if start < 0 or not old or len(old) != len(new) or start+len(old) > size:
                raise ValueError('Invalid Ghidra byte edit')
            absolute = offset+start
            for a,b in used.setdefault(filename, []):
                if absolute < b and a < absolute+len(old):
                    raise ValueError('Overlapping Ghidra edits')
            used[filename].append((absolute,absolute+len(old)))
            if data[absolute:absolute+len(old)] != old:
                raise ValueError('Ghidra expected-byte mismatch')
            data[absolute:absolute+len(new)] = new
    # No file is changed until every component and byte range has passed.
    for filename, data in planned.items():
        destination = output/'files'/filename
        destination.parent.mkdir(parents=True,exist_ok=True)
        destination.write_bytes(data)
        copies[filename] = str(destination)
    return sha(EDITS.read_bytes())


def prepare():
    if MANIFEST.exists():
        print(f'Existing Ghidra baseline preserved: {MANIFEST}')
        return
    candidate = ROOT/'BAG2_build/candidate'
    receipt = json.loads((candidate/'BUILD.json').read_text())
    if receipt.get('costumes') or read_edits():
        raise ValueError('Prepare the initial workspace from a tested candidate without Ghidra edits or costume overrides')
    for name in ('BAG2CE_USA.bin','MANIFEST.txt'):
        if sha((candidate/name).read_bytes()) != receipt[name]:
            raise ValueError('Candidate does not match its build receipt')
    components = []
    definitions = [('Main Executable','SLUS_011.59',dict(kind='exe'),0x80010000)]
    for entry,name in ((2,'Title and Options'),(3,'Stage Play'),(4,'Game Flow'),
                       (5,'Character Select'),(6,'Mode 1')):
        definitions.append((name,'BUST2.BIN',dict(kind='overlay',entry=entry),0x8008F6C0))
    if 'frida' in receipt.get('experiments',[]):
        definitions.append(('Select Extension','BUST2.BIN',dict(kind='entry',entry=40),0x80098000))
    for name,filename,locator,base in definitions:
        data = (candidate/'files'/filename).read_bytes()
        off,size = span(data,locator)
        body = data[off:off+size]
        target = WORK/'baseline'/f'{name}.bin'
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_bytes(body)
        components.append(dict(name=name,file=filename,locator=locator,base=f'{base:08X}',
                               size=size,baseline_sha256=sha(body),baseline=str(target),
                               project_path=f'{PROJECT_FOLDER}/{name}'))
    manifest = dict(schema=1,root=str(ROOT),python=sys.executable,
                    project_folder=PROJECT_FOLDER,profile=dict(experiments=receipt.get('experiments',[])),
                    candidate_receipt=receipt,components=components)
    MANIFEST.write_text(json.dumps(manifest,indent=2)+'\n')
    print(f'Prepared {len(components)} components from the current candidate: {MANIFEST}')


def install():
    folder = Path.home()/'ghidra_scripts'
    folder.mkdir(exist_ok=True)
    for source in (ROOT/'ghidra/scripts').glob('*.java'):
        dest = folder/source.name
        if dest.exists() and dest.read_bytes() != source.read_bytes():
            backup = WORK/'script_backups'/source.name
            backup.parent.mkdir(parents=True,exist_ok=True)
            if not backup.exists():
                shutil.copy2(dest,backup)
        shutil.copy2(source,dest)
    (folder/'BAG2CE_project.txt').write_text(str(ROOT),encoding='utf-8')
    print(f'Installed BAG2 CE scripts in {folder}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command',choices=('prepare','install','import'))
    args=parser.parse_args()
    if args.command=='prepare':prepare()
    elif args.command=='install':install()
    else:
        prepare();install()
        launcher=ROOT/'ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat'
        subprocess.run([str(launcher),str(ROOT/'BAG2_ghidra'),'BAG2CE_Studio','-scriptPath',
                        str(ROOT/'ghidra/scripts'),'-preScript','BAG2CE_Setup.java',str(ROOT),
                        '-noanalysis','-max-cpu','2'],check=True)


if __name__=='__main__':main()
