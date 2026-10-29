"""Frida's NORMAL-mode commands 1-42 as BAG1's branching tree, applied as Studio (Ghidra) edits.

User request 2026-10-28: BAG1's two successors of every both-dance move go to BAG2's Just branch,
the easier (same column) to the no-Just path and the harder (next column) to the Just path
(build_frida_model.bag1_tree_commands, checked against Cmd_BothTurnPairTable 8009EC98).

Her command lists are data in the four Frida character programs (Green/Blue x P1/P2), so this is a
mapped data edit, not a generator change: the generator baseline keeps the earlier proposal and the
lists are rewritten in each program's command pool and per-mode pointer tables. MIX/EASY and ids
50-80 are re-encoded unchanged (the pool is rebuilt in order). Only bytes inside the pool and the
pointer tables may change; anything else stops the plan.

    python tools/frida_tree_commands.py            # plan, print the change counts
    python tools/frida_tree_commands.py --apply    # patch and save the Studio programs (Studio open)
"""
import argparse, json, struct, time
import build_frida_model as f
from hamm_burger import current

PROGRAMS = ('Frida - Green - P1', 'Frida - Green - P2', 'Frida - Blue - P1', 'Frida - Blue - P2')


def table_ranges(base, slot):
    """Component offsets of this copy's per-mode pointer tables (ids 1-42 and 50-80, cfg 0-2)."""
    exe = f.BAG2_EXE.read_bytes()
    out = []
    for cfg in range(3):
        for tbl, n in zip(f.CMD_TABLES, (43, 31)):
            t = struct.unpack_from('<I', exe, tbl - 0x80010000 + 0x800 + cfg * 8 + slot * 4)[0]
            out.append((t - base, t - base + 4 * n))
    return out


def plan(name):
    component, base, data = current(name)
    slot = 0 if base == 0x801CC510 else 1
    new = bytearray(data)
    f.install_commands(new, base, slot, tree=True)
    allowed = [f.CMD_POOL] + table_ranges(base, slot)
    changes, i = [], 0
    while i < len(new):
        if new[i] == data[i]:
            i += 1
            continue
        j = i
        while j < len(new) and new[j] != data[j]:
            j += 1
        assert any(a <= i and j <= b for a, b in allowed), f'{name}: change {i:#x}..{j:#x} outside the command data'
        changes.append(dict(address=f'{base + i:08X}', old=bytes(data[i:j]).hex(), new=bytes(new[i:j]).hex(),
                            disassemble=False))
        i = j
    return component, changes


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--apply', action='store_true')
    args = ap.parse_args()
    plans = {name: plan(name) for name in PROGRAMS}
    for name, (_, changes) in plans.items():
        print(f'{name}: {len(changes)} change(s), {sum(len(c["new"]) // 2 for c in changes)} bytes')
    if not args.apply:
        return
    from hamm_studio import request
    for name, (component, changes) in plans.items():
        if not changes:
            continue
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
