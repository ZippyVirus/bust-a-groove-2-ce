"""Private Ghidra program of the retail USA Game Flow overlay with the decompilation's names (NEW CE tool, 2026-11-26).

    python tools/game_flow_ghidra.py        # after `python tools/bag2_decomp.py split game_flow_retail`

Never opens or edits the shared Studio project. Writes a task-owned Ghidra project under
BAG2_build/decomp/game_flow_retail/ghidra/project (GameFlowRetail, ignored by git: it holds game bytes): the untouched
entry-4 body at 8008F6C0 and the untouched executable text at 80010000, every routine created at its retail entry
with the split's name (symbol_addrs.txt: decomp/game_flow/retail_symbols.csv first, then symbols.csv), resident names
from the split's undefined_*_auto lists, and plate comments from decomp/game_flow/annotations.json. The headless run
decompiles every routine and writes report.json (routines named, labels, decompile failures).
"""
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_decomp as D  # noqa: E402

ENTRY, BODY, BASE = 4, 0xF73B, 0x8008F6C0
OV_END = 0x8009F3BC                 # end of the overlay's own BSS


def clean(text):
    return re.sub(r'\s+', ' ', text or '').strip()


def names(work):
    """kind, address, name rows (retail addresses) from the split's symbol lists."""
    rows, seen = [], set()
    import game_flow_diff                               # every routine of the split at its retail entry
    for name, (address, _size, is_func) in sorted(game_flow_diff.retail_symbols().items(), key=lambda x: x[1][0]):
        if is_func and address not in seen and not (BASE <= address < BASE + 0x1A4):   # rodata (strings, jump tables)
            seen.add(address)
            rows.append(('func', address, name))
    pattern = re.compile(r'^(\w+)\s*=\s*0x([0-9A-Fa-f]{8});(.*)$')
    for file, default in (('undefined_funcs_auto.txt', 'func'), ('symbol_addrs.txt', None),
                          ('undefined_syms_auto.txt', 'data'), ('undefined_extra.txt', None)):
        path = work / file
        if not path.exists():
            continue
        for line in path.read_text(encoding='utf-8').splitlines():
            m = pattern.match(line.strip())
            if not m:
                continue
            name, address, rest = m.group(1), int(m.group(2), 16), m.group(3)
            if name.startswith(('L_', '.L')) or address in seen or 'type:label' in rest:
                continue
            kind = 'func' if 'type:func' in rest or default == 'func' or name.startswith('func_') else 'data'
            if kind == 'func' and BASE <= address < OV_END and 'type:jtbl_label' in rest:
                kind = 'data'
            seen.add(address)
            rows.append((kind, address, name))
    return rows


def comments():
    a = json.loads((ROOT / 'decomp/game_flow/annotations.json').read_text(encoding='utf-8'))
    out = {}
    for section in a.get('sections', []):
        for f in section.get('functions', []):
            text = [f.get('prototype', ''), f"Confidence: {f.get('confidence', '')}", clean(f.get('comment')),
                    clean(f.get('evidence'))]
            out[int(f['entry'], 16)] = '\\n'.join(t for t in text if t)
    for g in a.get('globals', []):
        text = [f"{g.get('type', '')} {g.get('name', '')}", f"Confidence: {g.get('confidence', '')}",
                clean(g.get('comment')), clean(g.get('evidence'))]
        out.setdefault(int(g['address'], 16), '\\n'.join(t for t in text if t.strip()))
    return out


def main():
    work = D.work('game_flow_retail')
    if not (work / 'symbol_addrs.txt').exists():
        raise SystemExit('run python tools/bag2_decomp.py split game_flow_retail first')
    out = work / 'ghidra'
    if out.exists():
        shutil.rmtree(out)
    (out / 'project').mkdir(parents=True)
    runtime = out / 'runtime'
    runtime.mkdir()

    from bust2inv import table
    archive = D.project_file('extracted/USA/BUST2.BIN').read_bytes()
    offset, size = table(archive)[ENTRY]
    payload = archive[offset:offset + size]
    if payload[:4] != b'DBI_' or struct.unpack_from('<I', payload, 4)[0] != BODY:
        raise SystemExit('entry 4 is not the retail Game Flow DBI_')
    (out / 'game_flow_body.bin').write_bytes(payload[12:12 + BODY])
    exe = D.project_file('extracted/USA/SLUS_011.59').read_bytes()
    t_addr, t_size = struct.unpack_from('<II', exe, 0x18)
    (out / 'exe_text.bin').write_bytes(exe[0x800:0x800 + t_size])

    notes = comments()
    rows = names(work)
    with (out / 'names.tsv').open('w', encoding='utf-8', newline='\n') as f:
        for kind, address, name in rows:
            text = notes.get(address, '').replace('\t', ' ')
            f.write(f'{kind}\t{address:08X}\t{name}\t{text}\n')

    env = os.environ.copy()
    env['APPDATA'] = env['LOCALAPPDATA'] = str(runtime)
    env['JAVA_TOOL_OPTIONS'] = f'-Duser.home="{runtime}"'
    report = out / 'report.json'
    cmd = [str(D.project_file('ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat')), str(out / 'project'),
           'GameFlowRetail', '-import', str(out / 'game_flow_body.bin'), '-loader', 'BinaryLoader',
           '-loader-baseAddr', f'0x{BASE:08X}', '-processor', 'MIPS:LE:32:default', '-cspec', 'default',
           '-noanalysis', '-scriptPath', str(ROOT / 'tools/game_flow_ghidra'),
           '-postScript', 'GameFlowRetailProgram.java', str(out / 'names.tsv'), str(out / 'exe_text.bin'),
           f'{t_addr:08X}', str(report)]
    with (out / 'headless.log').open('w', encoding='utf-8') as log:
        r = subprocess.run(cmd, stdout=log, stderr=subprocess.STDOUT, env=env, stdin=subprocess.DEVNULL)
    if r.returncode or not report.exists():
        raise SystemExit(f'headless exit {r.returncode}; log {out / "headless.log"}')
    print(report.read_text(encoding='utf-8'))
    print('project:', out / 'project' / 'GameFlowRetail.gpr')


if __name__ == '__main__':
    main()
