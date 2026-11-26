"""Coverage ledger of the retail USA Game Flow overlay (NEW CE tool, 2026-11-25).

    python tools/game_flow_ledger.py            # rewrite decomp/game_flow/RETAIL_LEDGER.md + retail_ledger.csv

Inputs: the split and build of `python tools/bag2_decomp.py build game_flow_retail` (BAG2_build/decomp/
game_flow_retail: baserom.bin, the ELF), src/game_flow_retail/*.c (which routines are C), the retail USA
executable (interfaces) and decomp/game_flow/retail_evidence.json (verification per routine, hand-maintained).
Every byte of the body 8008F6C0..8009EDFB and the overlay's own BSS 8009EDFC..8009F3BC is assigned to one
ledger row; the run fails if a byte is unaccounted for or two rows overlap.
"""
import csv
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import bag2_decomp as D  # noqa: E402

PROGRAM = 'game_flow_retail'
BASE, BODY, BSS_END = 0x8008F6C0, 0xF73B, 0x8009F3BC
DBI_BSS_END = 0x801CC509                     # Dbi_Install clears to here (DBI header word 2)
TEXT = (0x8008F864, 0x8009E920)
EXE_LO, EXE_HI = 0x80010000, 0x8008F6C0
STATE_TABLE, STATES = 0x8004F778, 34
WINDOWS = {'P1 character overlay': (0x801CC510, 0x801D3B64), 'P2 character overlay': (0x801D3B64, 0x801DB1B8),
           'stage overlay': (0x801DB1B8, 0x801EA0A0)}
EVIDENCE = ROOT / 'decomp/game_flow/retail_evidence.json'
OUT_MD, OUT_CSV = ROOT / 'decomp/game_flow/RETAIL_LEDGER.md', ROOT / 'decomp/game_flow/retail_ledger.csv'


def elf_symbols(elf):
    out = subprocess.run([str(D.toolchain()['objdump']), '-t', str(elf)], capture_output=True, text=True,
                         check=True).stdout
    syms = []
    for line in out.splitlines():
        p = [x for x in line.split() if x != '.hidden']
        if len(p) >= 6 and re.match(r'^[0-9a-f]{8}$', p[0]) and re.match(r'^[0-9a-f]{8}$', p[-2]):
            addr, size, name, flags = int(p[0], 16), int(p[-2], 16), p[-1], p[2:-3]
            if BASE <= addr < BSS_END + 0x10 and not name.startswith('.') and p[-3] != '*ABS*':
                syms.append((addr, size, name, 'F' in flags, p[-3]))
    return syms


def exe_names():
    names = {}
    for path in (ROOT / 'decomp/main_executable/psyq_symbols_USA.csv',):
        for row in csv.DictReader(open(path, encoding='utf-8')):
            names[int(row['address'] if 'address' in row else list(row.values())[0], 16)] = \
                row.get('name') or list(row.values())[1]
    ann = json.loads((ROOT / 'decomp/main_executable/annotations.json').read_text(encoding='utf-8'))
    for e in ann.get('externals', []) + ann.get('globals', []):
        names.setdefault(int(e['address'], 16), e['name'])
    for row in csv.DictReader(open(ROOT / 'decomp/game_flow/symbols.csv', encoding='utf-8')):
        if row['component'] != 'Game Flow':
            names.setdefault(int(row['address'], 16), row['name'])
    return names


def main():
    out = D.work(PROGRAM)
    body = (out / 'baserom.bin').read_bytes()[:BODY]
    elf = out / f'{PROGRAM}.elf'
    if not elf.exists():
        raise SystemExit('build first: python tools/bag2_decomp.py build game_flow_retail')
    built = (out / 'game_flow.bin').read_bytes()
    identical = built[:BODY] == body
    syms = elf_symbols(elf)
    src_text = '\n'.join(p.read_text(encoding='utf-8') for p in sorted((ROOT / 'src' / PROGRAM).glob('*.c')))
    asm_blocks = set(re.findall(r'^INCLUDE_ASM\([^,]+,\s*"[^"]+",\s*(\w+)\)', src_text, re.M))
    c_funcs = set(D.source_order(src_text)) - asm_blocks
    evidence = json.loads(EVIDENCE.read_text(encoding='utf-8')) if EVIDENCE.exists() else {}
    retail_syms = {}
    for row in csv.DictReader(open(ROOT / 'decomp/game_flow/symbols.csv', encoding='utf-8')):
        if row['component'] == 'Game Flow':
            retail_syms[row['name']] = row
    # ---- rows: functions from the ELF (identical layout while the build is byte-identical), data labels
    funcs = sorted({(a, s, n) for a, s, n, f, sec in syms if f and s})
    rows = []
    for a, s, n in funcs:
        status = 'C' if n in c_funcs else 'asm'
        ev = dict(evidence.get(n, {}))
        d = ev.get('differential')
        rc = ev.get('relocation_check')
        if status == 'asm' and rc and 'verification' not in ev:
            ev['verification'] = f"asm relocated, checked {rc['cases']}" if rc['result'] == 'pass' else 'relocation FAIL'
        elif d and 'verification' not in ev:
            if d['result'] == 'pass':
                ev['verification'] = (f"differential {d['cases']} {d.get('states', 'captured')}" if status == 'C'
                                      else f"asm relocated, differential {d['cases']}")
            elif ev.get('known_divergence'):         # documented in retail_evidence.json (cause traced)
                ev['verification'] = (f"differential {d['cases']} {d.get('states', 'captured')}, "
                                      f"{len(d['failures'])} known divergence")
            else:
                ev['verification'] = 'differential FAIL'
        rows.append(dict(start=a, end=a + s, kind='function', name=n, source=f'src/{PROGRAM}/game_flow.c',
                         build=status, verification=ev.get('verification', 'none'),
                         readable=ev.get('readable', retail_syms.get(n, {}).get('evidence', '')[:0] or ''),
                         questions=ev.get('questions', ''), confidence=retail_syms.get(n, {}).get('confidence', '')))
    covered = sorted((r['start'], r['end']) for r in rows)
    # rodata/data/bss objects: every non-function symbol with a size, else up to the next symbol
    others = sorted({(a, s, n, sec) for a, s, n, f, sec in syms if not f and not n.endswith(('_START', '_END', '_VRAM',
                     '_SIZE', '_ROM_START', '_ROM_END')) and not n.startswith(('game_flow_', '.L'))})
    starts = sorted({a for a, _s, _n, _sec in others} | {a for a, _s, _n in funcs} | {BASE + BODY, BSS_END, TEXT[0], TEXT[1]})
    # data, rodata and BSS written in C (2026-11-26: game_flow_data.c holds the data tables and the overlay's BSS)
    c_defs = {}
    for path in sorted((ROOT / 'src' / PROGRAM).glob('*.c')):
        for name in re.findall(r'^(?!extern\b|typedef\b|return\b)(?:const\s+)?[A-Za-z_][\w \t]*?[\s\*(]+(\w+)\s*(?:\[[^\]]*\]\s*)*'
                               r'(?:\([^)]*\)\s*)?(?:__attribute__\(\(.*?\)\)\s*)?(?:ALIGNED|RECORD)?\s*[=;]',
                               path.read_text(encoding='utf-8'), re.M):
            c_defs.setdefault(name, f'src/{PROGRAM}/{path.name}')
        for name in re.findall(r'^(?!extern\b|typedef\b)[A-Za-z_][\w \t]*\(\*(\w+)\[[^\]]*\]\)\s*\([^)]*\)[^;]*=',
                               path.read_text(encoding='utf-8'), re.M):       # function-pointer tables
            c_defs.setdefault(name, f'src/{PROGRAM}/{path.name}')
    data_c = f'src/{PROGRAM}/game_flow_data.c'
    built_image = (D.work(PROGRAM) / 'game_flow.bin').read_bytes() if (D.work(PROGRAM) / 'game_flow.bin').exists() else b''

    def data_status(a, end, n, region):
        if region == 'rodata':
            if n in c_defs:
                return c_defs[n], 'C', 'differential (users)'
            return f'src/{PROGRAM}/game_flow.c', 'C (compiler-generated)', 'differential (users)'
        source = c_defs.get(n, data_c)
        build = 'C' if n in c_defs else 'C (padding / interior label)'
        if region == 'bss':
            return source, build, 'zero-initialized (NOLOAD)'
        same = built_image[a - BASE:end - BASE] == body[a - BASE:end - BASE]
        return source, build, 'byte-identical to retail' if same else 'differs from retail'

    for a, s, n, sec in others:
        if any(lo <= a < hi for lo, hi in covered):
            continue                                   # a label inside a routine (jump-table case, jlabel)
        nxt = min(x for x in starts if x > a)
        end = a + s if s else nxt
        region = 'rodata' if a < TEXT[0] else 'bss' if a >= BASE + BODY else 'data'
        source, build, verification = data_status(a, min(end, nxt), n, region)
        rows.append(dict(start=a, end=min(end, nxt), kind=region, name=n, source=source,
                         build=build, verification=evidence.get(n, {}).get('verification', verification),
                         readable='', questions=evidence.get(n, {}).get('questions', ''),
                         confidence=retail_syms.get(n, {}).get('confidence', '')))
    rows.sort(key=lambda r: (r['start'], r['end']))
    # dedupe identical starts (aliases): keep the first
    merged, seen = [], set()
    for r in rows:
        if r['start'] in seen:
            continue
        seen.add(r['start'])
        merged.append(r)
    rows = merged
    # fill gaps explicitly (padding / unlabelled bytes) and check overlaps
    full, cur = [], BASE
    for r in rows:
        if r['start'] > cur:
            gap = body[cur - BASE:r['start'] - BASE] if r['start'] <= BASE + BODY else b''
            full.append(dict(start=cur, end=r['start'], kind='gap', name=f'gap_{cur:08X}', source='',
                             build='C (padding)', verification='zero padding' if gap and not any(gap) else 'none', readable='',
                             questions='zero padding' if gap and not any(gap) else 'unlabelled bytes', confidence=''))
        if r['start'] < cur:
            raise SystemExit(f'overlap at {r["name"]} {r["start"]:08X} < {cur:08X}')
        full.append(r)
        cur = r['end']
    if cur < BSS_END:
        full.append(dict(start=cur, end=BSS_END, kind='bss', name=f'bss_{cur:08X}', source='', build='C (padding)',
                         verification='none', readable='', questions='', confidence=''))
    # ---- interfaces
    exe = (ROOT / 'extracted/USA/SLUS_011.59') if (ROOT / 'extracted/USA/SLUS_011.59').exists() else \
        D.project_file('extracted/USA/SLUS_011.59')
    exe = exe.read_bytes()
    load = struct.unpack_from('<I', exe, 0x18)[0]
    word = lambda a: struct.unpack_from('<I', exe, 0x800 + a - load)[0]
    names = exe_names()
    import game_flow_diff as G           # interfaces are read from the RETAIL body at retail addresses
    rfuncs = sorted((a, s, n) for n, (a, s, f) in G.retail_symbols().items() if f and s and TEXT[0] <= a < TEXT[1])
    by_addr = {a: n for a, s, n in rfuncs}
    pins = D.PROGRAMS[PROGRAM].get('pin_functions', ())
    states = [(i, word(STATE_TABLE + 4 * i)) for i in range(STATES)]
    entries = [(i, t, by_addr.get(t, '?')) for i, t in states if TEXT[0] <= t < TEXT[1] and t in by_addr]
    calls_out, overlay_calls, jalr_sites, code_ptrs = {}, {}, [], []
    for a, s, n in rfuncs:
        for off in range(a - BASE, a - BASE + s, 4):
            w = int.from_bytes(body[off:off + 4], 'little')
            pc = BASE + off
            if w >> 26 == 3:
                t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if EXE_LO <= t < EXE_HI:
                    calls_out.setdefault(t, set()).add(n)
                for wn, (lo, hi) in WINDOWS.items():
                    if lo <= t < hi:
                        overlay_calls.setdefault(wn, set()).add((n, t))
            elif w >> 26 == 0 and w & 0x3F == 9:
                jalr_sites.append((pc, n))
    for off in range(0, BODY - 3, 4):
        pc = BASE + off
        if TEXT[0] <= pc < TEXT[1]:
            continue
        w = int.from_bytes(body[off:off + 4], 'little')
        if w in by_addr:
            code_ptrs.append((pc, w, by_addr[w]))
    # ---- write
    counts = {}
    for r in full:
        if r['kind'] == 'function':
            counts.setdefault(r['build'], 0)
            counts[r['build']] += 1
    ver = {}
    for r in full:
        if r['kind'] == 'function':
            ver[r['verification']] = ver.get(r['verification'], 0) + 1
    with open(OUT_CSV, 'w', newline='', encoding='utf-8') as fh:
        w = csv.writer(fh)
        w.writerow(['start', 'end', 'bytes', 'kind', 'name', 'source', 'build', 'verification', 'confidence',
                    'questions'])
        for r in full:
            w.writerow([f'{r["start"]:08X}', f'{r["end"]:08X}', r['end'] - r['start'], r['kind'], r['name'],
                        r['source'], r['build'], r['verification'], r['confidence'], r['questions']])
    fn_bytes = sum(r['end'] - r['start'] for r in full if r['kind'] == 'function')
    c_bytes = sum(r['end'] - r['start'] for r in full if r['kind'] == 'function' and r['build'] == 'C')
    md = [
        '<!-- GENERATED by tools/game_flow_ledger.py; edit decomp/game_flow/retail_evidence.json instead. -->',
        '# Retail USA Game Flow: coverage ledger',
        '',
        'Target: USA retail `BUST2.BIN` entry 4 (mode 0 in the exe mode table 80052CBC {4,6,5,3,2,0}), DBI_ body '
        f'0x{BODY:X} bytes at `{BASE:08X}..{BASE + BODY:08X}`, overlay BSS to `{BSS_END:08X}`, Dbi_Install clears to '
        f'`{DBI_BSS_END:08X}`. Hashes: `decomp/splat/game_flow_retail.yaml`. Build: '
        '`python tools/bag2_decomp.py build game_flow_retail` (`--match` for byte identity).',
        '',
        '## Counts',
        '',
        f'- Rows: {len(full)} covering every byte of `{BASE:08X}..{BSS_END:08X}` (no overlaps, gaps listed).',
        f'- Functions: {sum(counts.values())} ({", ".join(f"{k}: {v}" for k, v in sorted(counts.items()))}); '
        f'code bytes {fn_bytes}, of which C {c_bytes}.',
        f'- Verification of functions: {", ".join(f"{k}: {v}" for k, v in sorted(ver.items()))}.',
        f'- Current build is {"byte-identical" if identical else "NOT byte-identical"} to retail.',
        '',
        '## Entry points from the resident executable (state table 8004F778)',
        '',
        '| State | Target | Routine |', '| --- | --- | --- |',
        *[f'| {i} | `{t:08X}` | {n} |' for i, t, n in entries],
        '',
        'Other executable words and `jal`s into 8008F6C0.. belong to the overlay installed at the time (Title, '
        'Select, Stage Play, Dance View share the address); coverage.md lists the seven rejected by mode.',
        '',
        '## Entries kept at their retail addresses (the build pins them)',
        '',
        'Scan of the USA executable and every retail DBI_ (2026-11-25): the state-table entries above; executable '
        '`jal`s to Chart_Load, Hud_ResetMatchState, LoopSfx_StartPair, LoopSfx_UpdateFade, Match_ResetState and '
        'Match_UpdateFrame; and 72 character-overlay copies calling Dancer_StartVibration. Hits inside Title (/2), '
        'Stage Play (/3) and Dance View (/6) are their own code at the shared address. Pinned: '
        + ', '.join(f'`{n}`' for n in pins) + '. Every other routine links where it fits (tools/bag2_decomp.py '
        'pinned_layout).',
        '',
        '## Code pointers held in overlay data (callbacks and handler tables)',
        '',
        '| Word at | Target | Routine |', '| --- | --- | --- |',
        *[f'| `{pc:08X}` | `{t:08X}` | {n} |' for pc, t, n in code_ptrs],
        '',
        f'## Indirect calls (`jalr`) in Game Flow: {len(jalr_sites)}',
        '',
        ', '.join(f'`{pc:08X}` ({n})' for pc, n in jalr_sites),
        '',
        '## Calls into character / stage overlay windows',
        '',
        *([f'- {wn}: ' + ', '.join(f'{n} -> `{t:08X}`' for n, t in sorted(v)) for wn, v in overlay_calls.items()]
          or ['- none by direct `jal`; through executable tables (CharOverlay_Init/Setup 80054964/800549FC) and '
              'jalr only']),
        '',
        f'## Calls into the resident executable: {len(calls_out)} targets',
        '',
        '| Target | Name | Callers |', '| --- | --- | --- |',
        *[f'| `{t:08X}` | {names.get(t, "?")} | {len(c)} |' for t, c in sorted(calls_out.items())],
        '',
        '## Ranges',
        '',
        '| Start | End | Bytes | Kind | Name | Build | Verification | Confidence | Questions |',
        '| --- | --- | ---: | --- | --- | --- | --- | --- | --- |',
        *[f'| `{r["start"]:08X}` | `{r["end"]:08X}` | {r["end"] - r["start"]} | {r["kind"]} | {r["name"]} | '
          f'{r["build"]} | {r["verification"]} | {r["confidence"]} | {r["questions"]} |' for r in full],
        '',
    ]
    OUT_MD.write_text('\n'.join(md), encoding='utf-8', newline='\n')
    print(f'{len(full)} rows; functions {counts}; verification {ver}; identical={identical}; '
          f'{len(entries)} state entries, {len(code_ptrs)} code pointers in data, {len(jalr_sites)} jalr, '
          f'{len(calls_out)} exe targets')


if __name__ == '__main__':
    main()
