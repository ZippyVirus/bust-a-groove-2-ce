"""Hamm's dance commands from BAG1 (tools/bag1_commands.py), applied as Studio (Ghidra) edits.

Hamm's four character programs still held Heat's 73 command lists in every mode (found by
tools/test_port_identity.py, 2026-10-28). His lists are data in those programs, so they are
rewritten as mapped edits: Heat's list region is refilled and the per-mode tables repointed
(bag1_commands.repack). MIX final buttons and EASY fallbacks come from retail Heat's lists.
Frida's NORMAL tree has its own tool (frida_tree_commands.py); Pinky's lists are a C asset.

    python tools/bag1_command_edits.py            # plan
    python tools/bag1_command_edits.py --apply    # patch and save the Studio programs (Studio open)
"""
import argparse, json, time
import bag1_commands as b
import build_frida_model as f
from hamm_burger import current

PORTS = {'Hamm': dict(bag1_id=3, char_id=0, template_row=(93, 94),
                      programs=('Hamm - P1', 'Hamm - P2', 'Hamm - Alt - P1', 'Hamm - Alt - P2'))}
SIDE_BASE = (0x801CC510, 0x801D3B64)


def template_lists(row, side):
    """{cfg: {id: masks}} of the retail template overlay (Heat: TOC rows 93 P1 / 94 P2)."""
    k = f.kids(f.kids(f.BAG2_BIN.read_bytes())[row])
    dbi = next(c for c in k if c[:4] == b'DBI_')
    return b.read_lists(dbi[12:], SIDE_BASE[side], 0, side)


def plan(port, name):
    spec = PORTS[port]
    component, base, data = current(name)
    side = SIDE_BASE.index(base)
    cmds = b.modes(spec['bag1_id'], template_lists(spec['template_row'][side], side))
    new, allowed = b.repack(data, base, spec['char_id'], side, cmds)
    changes, i = [], 0
    while i < len(new):
        if new[i] == data[i]:
            i += 1
            continue
        j = i
        while j < len(new) and new[j] != data[j]:
            j += 1
        assert any(a <= i and j <= e for a, e in allowed), f'{name}: change {i:#x}..{j:#x} outside the command data'
        changes.append(dict(address=f'{base + i:08X}', old=bytes(data[i:j]).hex(), new=bytes(new[i:j]).hex(),
                            disassemble=False))
        i = j
    return component, changes


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--apply', action='store_true')
    args = ap.parse_args()
    plans = {name: plan(port, name) for port, spec in PORTS.items() for name in spec['programs']}
    for name, (_, changes) in plans.items():
        print(f'{name}: {len(changes)} change(s), {sum(len(c["new"]) // 2 for c in changes)} bytes')
    if not args.apply:
        return
    from hamm_studio import request
    for name, (component, changes) in plans.items():
        for k in range(0, len(changes), 256):       # the plugin takes 1-256 edits per transaction
            print(name, request('patch_bytes', project='BAG2CE_Studio', path=component['project_path'],
                                changes=json.dumps(changes[k:k + 256])))
        for attempt in range(20):
            try:
                print(request('save_program', project='BAG2CE_Studio', path=component['project_path']))
                break
            except RuntimeError as error:
                if 'PROGRAM_BUSY' not in str(error) or attempt == 19:
                    raise
                time.sleep(1)


if __name__ == '__main__':
    main()
