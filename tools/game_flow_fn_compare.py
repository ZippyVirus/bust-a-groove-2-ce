"""Per-routine code identity for the retail Game Flow C (NEW CE tool, 2026-11-26).

    python tools/game_flow_fn_compare.py snapshot BEFORE.json     # after `bag2_decomp.py build game_flow_retail`
    python tools/game_flow_fn_compare.py compare BEFORE.json      # lists routines whose code changed

Reads the compiled C object (one .text.<routine> section per routine, -ffunction-sections) and records, for each
routine, its section bytes and its relocations (offset, type, symbol). Two builds whose routine has the same bytes
and the same relocations run the same code wherever the linker places it, so a source change that leaves a routine
"same" needs no new differential run (a typing/naming change, for example). A "changed" routine must pass
tools/game_flow_diff.py again. Static data the object owns (.rodata/.data/.bss sections) is compared the same way.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_decomp as D  # noqa: E402

OBJ_NAME = 'game_flow.c.o'


def object_file():
    found = sorted(D.work('game_flow_retail').rglob(OBJ_NAME), key=lambda p: p.stat().st_mtime)
    if not found:
        raise SystemExit('no compiled object: run python tools/bag2_decomp.py build game_flow_retail')
    obj = found[-1]
    # A failed build leaves the previous object (and ELF) behind: comparing it would report an old state.
    inputs = [*(ROOT / 'src/game_flow_retail').glob('*.[ch]'), ROOT / 'decomp/game_flow/retail_symbols.csv']
    newest = max(p.stat().st_mtime for p in inputs if p.exists())
    elf = D.work('game_flow_retail') / 'game_flow_retail.elf'
    if obj.stat().st_mtime < newest or not elf.exists() or elf.stat().st_mtime < obj.stat().st_mtime:
        raise SystemExit('stale build: the object or ELF is older than the sources (did the last split/build fail?)')
    return obj


CODE_LO, CODE_HI = 0x8008F6C0, 0x8009E920      # overlay code: routines here may move between builds
LINKED = {}


def linked_symbols():
    """name -> address in the linked image (data, BSS and resident symbols keep their address across builds)."""
    if not LINKED:
        nm = str(D.toolchain()['nm'])
        elf = D.work('game_flow_retail') / 'game_flow_retail.elf'
        for line in subprocess.run([nm, str(elf)], capture_output=True, text=True, check=True).stdout.splitlines():
            f = line.split()
            if len(f) == 3:
                LINKED[f[2]] = int(f[0], 16) & 0xFFFFFFFF
    return LINKED


def data_address(value):
    """A relocation target named by a data or resident symbol is compared by address (a rename is not a change)."""
    m = re.match(r'^([A-Za-z_.$][\w.$]*)([+-]0x[0-9a-f]+)?$', value)
    if not m:
        return value
    address = linked_symbols().get(m.group(1))
    if address is None or CODE_LO <= address < CODE_HI:
        return value
    return f"@{(address + int(m.group(2) or '0', 16)) & 0xFFFFFFFF:08X}"


def sections(obj):
    objdump = str(D.toolchain()['objdump'])
    out = {}
    listing = subprocess.run([objdump, '-s', '-r', str(obj)], capture_output=True, text=True, check=True).stdout
    current, kind = None, None
    for line in listing.splitlines():
        m = re.match(r'^RELOCATION RECORDS FOR \[(.+)\]:', line)
        if m:
            current, kind = m.group(1), 'reloc'
            out.setdefault(current, {'bytes': '', 'relocs': []})
            continue
        m = re.match(r'^Contents of section (.+):', line)
        if m:
            current, kind = m.group(1), 'bytes'
            out.setdefault(current, {'bytes': '', 'relocs': []})
            continue
        if current is None or not line.strip():
            continue
        if kind == 'reloc':
            f = line.split()
            if len(f) >= 3 and re.match(r'^[0-9a-f]{8}$', f[0]):
                out[current]['relocs'].append(' '.join(f[:2] + [data_address(f[2])]))
        elif kind == 'bytes':
            m = re.match(r'^ [0-9a-f]+ ((?:[0-9a-f]{2,8} ){1,4})', line + ' ')
            if m:
                out[current]['bytes'] += m.group(1).replace(' ', '')
    return out


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ('snapshot', 'compare'):
        raise SystemExit(__doc__)
    now = sections(object_file())
    path = Path(sys.argv[2])
    if sys.argv[1] == 'snapshot':
        path.write_text(json.dumps(now, indent=0, sort_keys=True), encoding='utf-8')
        print(f'{len(now)} sections recorded in {path}')
        return
    before = json.loads(path.read_text(encoding='utf-8'))
    changed = []
    for name in sorted(set(before) | set(now)):
        if name.startswith('.rel') or name in ('.comment', '.pdr', '.mdebug.abi32', '.gnu.attributes', '.reginfo'):
            continue
        a, b = before.get(name), now.get(name)
        if a != b:
            what = 'added' if a is None else 'removed' if b is None else \
                'bytes' if a['bytes'] != b['bytes'] else 'relocations'
            changed.append((name, what))
    same = len([n for n in now if n not in dict(changed)])
    for name, what in changed:
        print(f'changed {name} ({what})')
    print(f'{len(changed)} changed, {same} same')
    sys.exit(1 if changed else 0)


if __name__ == '__main__':
    main()
