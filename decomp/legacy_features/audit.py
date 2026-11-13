"""Read-only legacy patch audit; writes evidence only beneath this task's notes.

Usage: python decomp/legacy_features/audit.py --reference 'C:/Bust a Groove 2 CE'
No generation, Studio import, disc packing or emulator control occurs.
"""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/ollama'))
from build import parse_patch
from mips_tools import Exe

OWNERS = {
    'options_debug': ('tools/build_debug_menu.py; decomp/options/readable/ce_pages.c; tools/options_menus/; decomp/controller_remapping/', 'Packed loader/controller, menus and later Studio/C wrappers; not wholly retail-reconstructed.'),
    'ending_viewer': ('patches/ending_*.patch; decomp/endings/readable/; decomp/legacy_features/readable/ending_legacy_fragments.c; decomp/legacy_features/readable/legacy_ce_dispatch.c', 'Original Stage Play ending init/update/bank internals and character-specific handlers remain partly binary.'),
    'random_rivals': ('tools/build_random_rivals.py; decomp/character_select/readable/character_select/select_pool.c; decomp/legacy_features/readable/rivals_fragments.c', 'Restore remains; legacy random fill is superseded. Current pool, roster and Frida remaps must be traced separately.'),
    'boot_skips': ('patches/skip_startup_logos.patch; patches/skip_intro_movie.patch; decomp/legacy_features/readable/boot_campaign.c', 'Four whole retail bodies reviewed here; logo drawing and movie decoder remain binary bindings.'),
    'soundtrack': ('patches/soundtrack_select.patch; decomp/legacy_features/readable/legacy_ce_dispatch.c', 'Readable track remap; native Xa_Play refusal/streaming and later ending remap are separate dependencies.'),
    'frida': ('tools/build_frida_slot.py; docs/PORTING_BAG1.md', 'Mixed tables, costume/loader instructions, hooks and port assets. No whole BAG1 executable decompilation claim.'),
    'frida_select': ('patches/experimental/frida_select/; tools/select_icons.py; ghidra/assembly/select_icons.s; decomp/character_select/readable/', 'Legacy extension is subsequently adapted by C and Studio; artwork earns no retail code coverage. The row patch names an old build_plan.py producer whose current location is unresolved.'),
    'frida_cpu': ('tools/build_frida_cpu.py; decomp/legacy_features/readable/rivals_fragments.c', 'Helpers have documented assembly producer, later roster/Studio remaps; original containing dead routine remains unreconstructed.'),
    'frida_stage': ('tools/build_frida_stage.py; tools/build_frida_xa.py; decomp/frida_stage/', 'Scene/stage dispatch and XA table adaptations; BAG1 decoder/director remain binary.'),
    'stage_picker': ('tools/build_debug_stage_select.py; decomp/character_select/readable/character_select/debug_select.c; decomp/game_flow/c_build/debug_match.c; decomp/legacy_features/readable/legacy_ce_dispatch.c', 'Historical dispatcher reconstructed; current combined picker is C/Studio adapted, not proven by patch alone.'),
}

def sha(data):
    return hashlib.sha256(data).hexdigest()

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--reference', type=Path, required=True)
    ap.add_argument('--candidate', type=Path, help='Pinned candidate/test image root')
    args = ap.parse_args()
    ref = args.reference
    candidate = args.candidate or ref / 'BAG2_build/candidate'
    out = ROOT / 'notes/decomp_audit_20261113'
    out.mkdir(parents=True, exist_ok=True)
    index = json.loads((candidate / 'patches/index.json').read_text())
    expected_bin = '17bbea9889e84d9c7731bc50f6d0f66b4584203328915322dd119052a8915ee6'
    actual_bin = hashlib.file_digest((candidate / 'BAG2CE_USA.bin').open('rb'), 'sha256').hexdigest()
    assert actual_bin == expected_bin, actual_bin
    originals = {n: (ref / 'extracted/USA' / n).read_bytes() for n in ['SLUS_011.59', 'BUST2.BIN']}
    staged = {k: bytearray(v) for k, v in originals.items()}
    prelink = {n: (candidate / 'prelink' / n).read_bytes() for n in originals}
    # Parse candidate consolidated files, retaining the feature/source headings.
    grouped = {s['source']: [] for s in index['sources']}
    for target in originals:
        path = candidate / 'patches' / ('USA_' + target + '.patch')
        _, ops = parse_patch(path)
        headings = []
        for lineno, line in enumerate(path.read_text().splitlines(), 1):
            m = re.match(r'# Feature (\S+) \| source (\S+) \|', line)
            if m:
                headings.append((lineno, m.group(2)))
        for lineno, raw, address, old, new in ops:
            source = [s for l, s in headings if l < lineno][-1]
            off = address if raw else address - 0x80010000 + 0x800
            current = bytes(staged[target][off:off + len(old)])
            operation = dict(line=lineno, target=target, offset=f'0x{off:X}',
                address=None if raw else f'{address:08X}', length=len(old),
                old_hex=old.hex(), new_hex=new.hex(),
                expected_matches_retail=originals[target][off:off + len(old)] == old,
                expected_matches_ordered_replay=current == old,
                candidate_prelink_equals_new=prelink[target][off:off + len(new)] == new,
                candidate_prelink_hex=prelink[target][off:off + len(new)].hex())
            grouped[source].append(operation)
            if current != old:
                raise AssertionError(f'Guard failure {source}:{lineno} {target}+{off:X}')
            staged[target][off:off + len(new)] = new
    catalog = []
    for item in index['sources']:
        ops = grouped[item['source']]
        assert len(ops) == item['changes'], item['source']
        owners, gap = OWNERS[item['feature']]
        local = ROOT / 'patches' / item['source']
        catalog.append(dict(**item, source_owner=owners, gap=gap,
            local_source_sha256=sha(local.read_bytes()) if local.exists() else None,
            local_source_matches_candidate_index=local.exists() and sha(local.read_bytes()) == item['sha256'],
            local_source_matches_index_with_crlf=local.exists() and sha(local.read_bytes().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')) == item['sha256'],
            retail_guard_operations=sum(o['expected_matches_retail'] for o in ops),
            ordered_guard_operations=sum(o['expected_matches_ordered_replay'] for o in ops),
            unchanged_in_candidate_prelink_operations=sum(o['candidate_prelink_equals_new'] for o in ops),
            operations=ops))
    report = dict(schema=1, date='2026-11-13', candidate_bin_sha256='17bbea9889e84d9c7731bc50f6d0f66b4584203328915322dd119052a8915ee6',
        scope='24 guarded candidate patch sources; prelink comparison is not final disc reachability or runtime validation',
        inputs={str((ref / 'extracted/USA' / k)): sha(v) for k, v in originals.items()},
        prelink_inputs={str(candidate / 'prelink' / k): sha(v) for k, v in prelink.items()},
        sources=catalog,
        totals=dict(sources=len(catalog), operations=sum(len(s['operations']) for s in catalog),
            ordered_guards_passed=sum(s['ordered_guard_operations'] for s in catalog),
            retail_guards_passed=sum(s['retail_guard_operations'] for s in catalog),
            prelink_equal_operations=sum(s['unchanged_in_candidate_prelink_operations'] for s in catalog)))
    (out / 'legacy_patch_catalog.json').write_text(json.dumps(report, indent=2) + '\n', newline='\n')
    rows = ['# Legacy guarded patch catalog, 2026-11-13', '',
        'Reference: candidate BIN receipt `17bbea9889e84d9c7731bc50f6d0f66b4584203328915322dd119052a8915ee6`. '+
        'Operation evidence is in `legacy_patch_catalog.json`. Replayed in recorded order against untouched USA inputs. '+
        'A prelink mismatch means a later producer changed at least one byte; it does not identify that producer or prove dead code.', '',
        '| Feature / source | Ops | Retail old | Ordered old | Prelink=new | Owner and remaining gap |',
        '|---|---:|---:|---:|---:|---|']
    for s in catalog:
        rows.append(f"| {s['feature']} / `{s['source']}` | {s['changes']} | {s['retail_guard_operations']} | {s['ordered_guard_operations']} | {s['unchanged_in_candidate_prelink_operations']} | {s['source_owner']}. {s['gap']} |")
    rows += ['', 'Patch `tested` headers are historical author reports, not new validation. Some are explicitly stale/untested. '+
        'All 24 entries are mapped; this is a catalog, not a claim that all legacy executable ranges have readable C.', '']
    (out / 'legacy_patch_catalog.md').write_text('\n'.join(rows), newline='\n')
    # Byte-sourced disassembly for new reconstructions. Decoder reused from the
    # generic MIPS helper; no Qwen draft or model output is consulted.
    ranges = [('SLUS_011.59', 0, 0x80010000, 0x8001FE24, 0x8001FEF4, 'Campaign_InitNewRun'),
        ('BUST2.BIN', 0x5580C, 0x8008F6C0, 0x8008F92C, 0x8008F9B0, 'Title_UpdateLogos'),
        ('BUST2.BIN', 0x5580C, 0x8008F6C0, 0x8008FEF8, 0x8008FF38, 'Title_FinishLogos'),
        ('BUST2.BIN', 0x5580C, 0x8008F6C0, 0x800924F0, 0x80092564, 'Title_UpdateIntroMovie'),
        ('SLUS_011.59', 0, 0x80010000, 0x8002EDE8, 0x8002EF70, 'CE_Rivals_Code'),
        ('SLUS_011.59', 0, 0x80010000, 0x8002ECF0, 0x8002EDE8, 'CE_Soundtrack_Viewer_Logos'),
        ('SLUS_011.59', 0, 0x80010000, 0x80018920, 0x8001898C, 'CE_DebugFight'),
        ('BUST2.BIN', 0x6400C, 0x8008F6C0, 0x800925F0, 0x800926C4, 'CE_EndingHost_InitialBank')]
    listing = []
    range_records = []
    for target, body_off, base, start, end, name in ranges:
        for label, image in [('retail', originals[target]), ('patch_replay', staged[target]), ('candidate_prelink', prelink[target])]:
            off = start - base + (0x800 if target == 'SLUS_011.59' else body_off)
            data = bytes(image[off:off + end - start])
            range_records.append(dict(name=name, target=target, start=f'{start:08X}', end_exclusive=f'{end:08X}', track=label, sha256=sha(data), length=len(data)))
            decoder = Exe.__new__(Exe)
            decoder.base = start
            decoder.text = data
            listing.append(f'\n{name} {label} {target}+{off:X} {start:08X}..{end-1:08X} sha256={sha(data)}')
            for pc in range(start, end, 4):
                m, operands, _ = decoder.decode(pc)
                listing.append(f'{pc:08X} {decoder.word(pc):08X}  {m} {operands}'.rstrip())
    (out / 'legacy_byte_listings.txt').write_text('\n'.join(listing) + '\n', newline='\n')
    (out / 'legacy_range_hashes.json').write_text(json.dumps(range_records, indent=2) + '\n', newline='\n')
    print(json.dumps(report['totals']))

if __name__ == '__main__':
    main()
