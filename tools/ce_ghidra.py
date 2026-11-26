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
import struct

from ce_profiles import normalize_experiments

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
    path = locator.get('path', [locator.get('entry')])
    if not path:
        raise ValueError('Empty archive path')
    off, size = 0, len(data)
    for depth, entry in enumerate(path):
        if size < 8 or data[off:off+4] != (b'DF2_' if depth == 0 else b'DFS_'):
            raise ValueError('Expected an uncompressed archive at each path level')
        count = int.from_bytes(data[off+4:off+8], 'little')
        if not isinstance(entry, int) or not 0 <= entry < count or 8+count*8 > size:
            raise ValueError(f'Archive has no valid entry {entry}')
        child, length = struct.unpack_from('<II', data, off+8+8*entry)
        if child < 8+count*8 or child+length > size:
            raise ValueError('Archive entry outside its container')
        off, size = off+child, length
    if locator['kind'] in ('overlay', 'overlay_region'):
        if data[off:off+4] != b'DBI_':
            raise ValueError('Expected DBI_ overlay')
        body = int.from_bytes(data[off+4:off+8], 'little')
        if 12+body > size:
            raise ValueError('Overlay body outside its archive entry')
        if locator['kind'] == 'overlay_region':
            start, length = locator['offset'], locator['size']
            if not (isinstance(start, int) and isinstance(length, int)
                    and 0 <= start < body and 0 < length <= body-start):
                raise ValueError('Overlay region outside initialized body')
            return off+12+start, length
        length = locator.get('mapped_size', body)
        if not isinstance(length, int) or not 0 < length <= body:
            raise ValueError('Mapped overlay prefix outside initialized body')
        return off+12, length
    if locator['kind'] != 'entry':
        raise ValueError('Unknown Ghidra component locator')
    return off, size


# Compressed code that a loader unpacks into RAM. The program holds the unpacked
# bytes; the disc holds an LZ stream inside its container component.
PACKED_CODEC = 'bag2ce-lz-11-5'
# Register and instruction index of each `la` constant in the loader prologue
# (tools/build_debug_menu.py make_loader): a3 ready flag, a0 stream, a1/a2 output range.
PACKED_LOADER = ((0, 7, 'flag'), (6, 4, 'stream'), (8, 5, 'load'), (10, 6, 'end'))


def lz_decode(data, size):
    """Decode a BAG2CE LZ stream exactly as the MIPS loader does; return (bytes, consumed).

    Eight-token groups: a flag byte (LSB first) selects a literal byte or a
    little-endian halfword holding an 11-bit distance and a 5-bit length - 3.
    """
    out, pos = bytearray(), 0
    try:
        while len(out) < size:
            flags = data[pos]; pos += 1
            for bit in range(8):
                if len(out) == size:
                    break
                if flags >> bit & 1:
                    token = data[pos] | data[pos+1] << 8; pos += 2
                    distance = token & 2047
                    if not 0 < distance <= len(out):
                        raise ValueError('Packed stream references bytes before its start')
                    for _ in range((token >> 11) + 3):
                        if len(out) == size:
                            raise ValueError('Packed stream overruns its unpacked size')
                        out.append(out[-distance])
                else:
                    out.append(data[pos]); pos += 1
    except IndexError:
        raise ValueError('Packed stream is truncated') from None
    return bytes(out), pos


def lz_encode(payload):
    from build_debug_menu import pack
    packed = pack(payload)
    if lz_decode(packed, len(payload)) != (payload, len(packed)):
        raise ValueError('Packed stream failed its round trip')
    return packed


def packed_layout(data, locator):
    """Validate a packed component's container and loader; return (stream offset, capacity)."""
    if locator.get('kind') != 'packed' or locator.get('codec') != PACKED_CODEC:
        raise ValueError('Unsupported packed component')
    off, size = span(data, locator['container'])
    base = int(locator['container_base'], 16)
    loader = int(locator['loader'], 16) - base
    load, length = int(locator['load'], 16), locator['size']
    if not 0 <= loader <= size - 48 or length <= 0:
        raise ValueError('Packed loader outside its container')
    expected = dict(flag=load-4, stream=int(locator['stream'], 16), load=load, end=load+length)
    for index, register, name in PACKED_LOADER:
        hi, lo = struct.unpack_from('<II', data, off+loader+4*index)
        value = ((hi & 0xffff) << 16) + ((lo & 0xffff) ^ 0x8000) - 0x8000 & 0xffffffff
        if (hi >> 26, hi >> 21 & 31, hi >> 16 & 31, lo >> 26, lo >> 21 & 31, lo >> 16 & 31) != \
                (15, 0, register, 9, register, register) or value != expected[name]:
            raise ValueError(f'Packed loader {name} differs from its mapping; reconcile the loader first')
    stream = expected['stream'] - base
    if not loader < stream < size or size - stream != locator['capacity']:
        raise ValueError('Packed stream capacity differs from its mapping')
    return off+stream, locator['capacity']


def read_packed(data, locator):
    """Return the unpacked bytes. The capacity after the stream must be zero padding."""
    stream, capacity = packed_layout(data, locator)
    payload, used = lz_decode(data[stream:stream+capacity], locator['size'])
    if any(data[stream+used:stream+capacity]):
        raise ValueError('Packed stream tail is not zero padding')
    return payload


def write_packed(data, locator, payload):
    stream, capacity = packed_layout(data, locator)
    if len(payload) != locator['size']:
        raise ValueError('Unpacked size cannot change without changing the loader')
    packed = lz_encode(payload)
    if len(packed) > capacity:
        raise ValueError(f'Packed stream {len(packed)} bytes exceeds its {capacity}-byte capacity')
    data[stream:stream+capacity] = packed + bytes(capacity-len(packed))
    if read_packed(data, locator) != payload:
        raise ValueError('Packed stream failed its round trip')
    return stream, capacity, len(packed)


NAMES = ['Heat', 'Strike', 'Comet', 'Tsutomu', 'Kelly', 'Shorty', 'Pander',
         'Kitty-N', 'Hiro', 'Bi-O', 'Capoeira', 'Robo-Z Gold', 'Columbo',
         'Sushi Boy', 'Chichi and Sally', 'Michael Doi', 'McLoad', 'Hustle Kong']


def code_paths(data, path=()):
    """Find every DBI, including nested archives. Never silently omit compressed code."""
    if data[:4] == b'DBI_':
        yield list(path)
    elif data[:4] in (b'DF2_', b'DFS_'):
        if len(data) < 8:
            raise ValueError('Truncated archive')
        count = int.from_bytes(data[4:8], 'little')
        if not count or count > 4096 or 8+8*count > len(data):
            raise ValueError('Invalid archive table')
        for i in range(count):
            off, size = struct.unpack_from('<II', data, 8+8*i)
            if off < 8+8*count or off+size > len(data):
                raise ValueError('Invalid nested archive bounds')
            yield from code_paths(data[off:off+size], (*path, i))
    elif data[:4] == b'BPE_':
        import bpe
        if list(code_paths(bpe.decompress(data))):
            raise ValueError(f'Compressed code at {path} needs a compression mapping')


def overlay_identity(path, exe, profile):
    """Names from documented loader tables, not guesses from function bytes."""
    entry = path[0]
    def table(address, count):
        return struct.unpack_from('<'+str(count)+'H', exe, 0x800+address-0x80010000)
    # Use the original, retained two-costume table to include even CE-replaced code.
    original = table(0x80056778, 36)
    for costume in range(2):
        for side in range(2):
            for cid, name in enumerate(NAMES):
                if entry == original[18*side+cid] + costume*72:
                    return (f'{name} - Costume {costume+1} - P{side+1}',
                            f'Characters/{name}', (0x801CC510, 0x801D3B64)[side],
                            'Character overlay; original loader table. CE may redirect a costume to another package.')
    stages = table(0x80056958, 13)
    if entry in stages or entry in (239, 240):
        stage = stages.index(entry) if entry in stages else 6
        name = NAMES[stage] if stage < 12 else 'Ending TV Studio'
        variant = f' - Variant {entry-237}' if entry in (238, 239, 240) else ''
        return (name+variant, 'Stages', 0x801DB1B8,
                'Stage-specific code; stage lookup table and scene loader. Appearance is separate asset data in this package.')
    hosts = table(0x80056808, 18)
    if entry in hosts:
        return (NAMES[hosts.index(entry)]+' Ending Host', 'Endings', 0x801D3B64,
                'Ending host code; winner-to-host table, loaded into the P2 overlay slot.')
    if 'community' in normalize_experiments(profile.get('experiments', [])):
        hamm = {46: ('P1', 0x801CC510), 47: ('P2', 0x801D3B64),
                134: ('Alt - P1', 0x801CC510), 136: ('Alt - P2', 0x801D3B64),
                49: ('Stage', 0x801DB1B8)}
        if entry in hamm:
            suffix, base = hamm[entry]
            return ('Hamm - '+suffix, 'CE Additions/Hamm', base,
                    'BAG1 Hamm port; tools/hamm_assets.py and tools/hamm_stage.py, '
                    'with guarded resident loader hooks edited in Studio.')
        frida = {34: ('Green - P1', 0x801CC510), 36: ('Green - P2', 0x801D3B64),
                 44: ('Blue - P1', 0x801CC510), 45: ('Blue - P2', 0x801D3B64),
                 41: ('Stage', 0x801DB1B8)}
        if entry in frida:
            suffix, base = frida[entry]
            return ('Frida - '+suffix, 'CE Additions/Frida', base,
                    'CE Frida package; mapping from build_frida_model.FRIDA_ENTRIES and the corresponding loader hooks.')
    raise ValueError(f'Unmapped code overlay {path}; add an explicit loader mapping before importing')


def disc_trims():
    """{component: bytes on the disc} for components whose dead tail the build cuts from the disc copy."""
    import stage_overlay_limit as limit
    return {limit.HAMM_COMPONENT: limit.HAMM_CUT - limit.STAGE_BASE}


def verified_candidate(m):
    """Return the candidate's files after checking that it contains every preserved Studio edit."""
    candidate = ROOT/'BAG2_build/candidate'
    receipt = json.loads((candidate/'BUILD.json').read_text())
    if receipt.get('costumes') or normalize_experiments(receipt.get('experiments', [])) != normalize_experiments(m['profile']['experiments']):
        raise ValueError('Candidate profile differs from Studio')
    for name in ('BAG2CE_USA.bin', 'MANIFEST.txt'):
        if sha((candidate/name).read_bytes()) != receipt[name]:
            raise ValueError('Candidate does not match its receipt')
    files = {name: (candidate/'files'/name).read_bytes() for name in ('SLUS_011.59', 'BUST2.BIN')}
    edits = read_edits()
    if edits and edits['profile'] != m['profile']:
        raise ValueError('Exported edits have a different profile')
    changes = {c['name']: c for c in (edits or {}).get('components', [])}
    owned = []
    for c in m['components']:
        if c['locator']['kind'] == 'packed':
            stream, capacity = packed_layout(files[c['file']], c['locator'])
            owned.append((c['file'], stream, stream+capacity))
    import game_flow_extension as gfx
    for c in gfx.components(m['components'], files['BUST2.BIN']):     # no extension bytes: nothing to verify
        baseline = Path(c['baseline']).read_bytes()
        if sha(baseline) != c['baseline_sha256']:
            raise ValueError(f"Baseline changed: {c['name']}")
        expected = bytearray(baseline)
        exported = changes.get(c['name'])
        if exported:
            if (exported['baseline_sha256'] != c['baseline_sha256'] or
                    exported['locator'] != c['locator'] or exported['size'] != c['size']):
                raise ValueError(f"Exported mapping differs: {c['name']}")
            for change in exported['changes']:
                off = change['offset']; old = bytes.fromhex(change['old']); new = bytes.fromhex(change['new'])
                if off < 0 or not old or len(old) != len(new) or expected[off:off+len(old)] != old:
                    raise ValueError('Invalid exported bytes')
                expected[off:off+len(old)] = new
        if c['locator']['kind'] == 'packed':
            actual = read_packed(files[c['file']], c['locator'])
        else:
            off, size = span(files[c['file']], c['locator'])
            actual = bytearray(files[c['file']][off:off+size])
            # A packed component's stream is checked through its unpacked bytes instead.
            for name, start, end in owned:
                if name == c['file'] and off < end and start < off+size:
                    lo, hi = max(start, off)-off, min(end, off+size)-off
                    actual[lo:hi] = expected[lo:hi]
        disc = disc_trims().get(c['name'])
        if disc is not None and len(actual) == disc < len(expected):
            # The disc copy is the component's first `disc` bytes (tools/stage_overlay_limit.py); the rest is
            # dead and stays in Studio only.
            expected = expected[:disc]
        if len(actual) == len(expected) and actual != expected and c['name'] == 'Select Extension':
            # Expansion uses the same narrowly guarded generated-texture rule
            # as builds. First verify and remove every preserved byte edit;
            # only then may the known pixel payloads differ from the baseline.
            unedited = bytearray(actual)
            edits_match = True
            for change in (exported or {}).get('changes', []):
                start = change['offset']; new = bytes.fromhex(change['new'])
                if unedited[start:start+len(new)] != new:
                    edits_match = False; break
                unedited[start:start+len(new)] = bytes.fromhex(change['old'])
            if edits_match and generated_label_matches_baseline(
                    {**c, 'changes': (exported or {}).get('changes', [])}, unedited):
                actual = expected
        if len(actual) != len(expected) or actual != expected:
            raise ValueError(f"Candidate differs from preserved Studio edits: {c['name']}. Export and rebuild first.")
    return files


def expand():
    """Add missing code without replacing any established baseline or exported edit."""
    m = json.loads(MANIFEST.read_text())
    files = verified_candidate(m)
    candidate = ROOT/'BAG2_build/candidate'
    covered = {tuple(c['locator'].get('path', [c['locator'].get('entry')]))
               for c in m['components'] if c['locator']['kind'] == 'overlay'}
    # Native ids' code rows live outside Studio and are relinked by relayout (native_tables.CODE_ROWS);
    # their row numbers may still name another character in the retail tables overlay_identity reads.
    import native_tables
    covered |= {(native_tables.row_of(key), child) for _, _, key, child in native_tables.CODE_ROWS}
    additions = []
    for path in code_paths(files['BUST2.BIN']):
        if tuple(path) in covered:
            continue
        name, folder, base, evidence = overlay_identity(path, files['SLUS_011.59'], m['profile'])
        locator = dict(kind='overlay', path=path)
        off, size = span(files['BUST2.BIN'], locator)
        body = files['BUST2.BIN'][off:off+size]
        target = WORK/'baseline'/('overlay_'+'_'.join(map(str, path))+'.bin')
        if target.exists() and target.read_bytes() != body:
            raise ValueError(f'Refusing to replace established baseline {target}')
        additions.append((dict(name=name, file='BUST2.BIN', locator=locator, base=f'{base:08X}',
                              size=size, baseline_sha256=sha(body), baseline=str(target),
                              project_path=f'{PROJECT_FOLDER}/{folder}/{name}',
                              mapping_evidence=evidence, address_status='Static loader mapping; not runtime-verified in this expansion'), body))
    # Validate everything before adding any baselines; never alter old component definitions.
    paths = [c['project_path'] for c in m['components']] + [c['project_path'] for c, _ in additions]
    if len(paths) != len(set(paths)):
        raise ValueError('Duplicate workspace program path')
    for c, body in additions:
        Path(c['baseline']).write_bytes(body)
        m['components'].append(c)
    m['coverage'] = dict(dbi_blocks=len(list(code_paths(files['BUST2.BIN']))),
                         components=len(m['components']), source_receipt=sha((candidate/'BUILD.json').read_bytes()))
    temporary = MANIFEST.with_suffix('.json.tmp')
    temporary.write_text(json.dumps(m, indent=2)+'\n')
    temporary.replace(MANIFEST)
    print(f"Added {len(additions)} code components; preserved all existing baselines and edits. Total: {len(m['components'])}.")
    print('Run BAG2CE_Setup in the open Studio project to import missing programs, then BAG2CE_Workspace.')


# Compressed code with a reviewed loader. Each entry names its container component
# and loader address; the stream, load range and capacity are read from the loader.
PACKED_COMPONENTS = [
    dict(name='CE Options Pages', folder='CE Additions/Options', container='Title and Options', loader=0x8009D7AC,
         evidence='CE DEBUG/TWEAKS Options controller (tools/build_debug_menu.py). State 21 calls the loader '
                  'at 8009D7AC (patches/debug_menu_dispatch.patch). On first call it unpacks this LZ stream from '
                  'Title and Options archive padding into reserved BSS, sets the word at load-4 to 1, flushes '
                  'the cache (8004B60C) and jumps to the entry; later calls jump directly.'),
]


def map_packed():
    """Add reviewed packed-code components. Existing baselines and edits are preserved."""
    m = json.loads(MANIFEST.read_text())
    files = verified_candidate(m)
    names = {c['name']: c for c in m['components']}
    additions = []
    for spec in PACKED_COMPONENTS:
        if spec['name'] in names:
            print(f"Preserved existing component: {spec['name']}")
            continue
        container = names[spec['container']]
        data = files[container['file']]
        off, size = span(data, container['locator'])
        base = int(container['base'], 16)
        loader = spec['loader'] - base
        constants = {}
        for index, register, name in PACKED_LOADER:
            hi, lo = struct.unpack_from('<II', data, off+loader+4*index)
            constants[name] = ((hi & 0xffff) << 16) + ((lo & 0xffff) ^ 0x8000) - 0x8000 & 0xffffffff
        locator = dict(kind='packed', codec=PACKED_CODEC, container=container['locator'],
                       container_base=container['base'], loader=f"{spec['loader']:08X}",
                       stream=f"{constants['stream']:08X}", load=f"{constants['load']:08X}",
                       size=constants['end']-constants['load'], capacity=base+size-constants['stream'])
        payload = read_packed(data, locator)    # also validates every loader constant
        stream = off+constants['stream']-base
        if not data[stream:].startswith(lz_encode(payload)):
            raise ValueError(f"{spec['name']}: the encoder does not reproduce the disc stream")
        target = WORK/'baseline'/(spec['name'].replace(' ', '_')+'.bin')
        if target.exists() and target.read_bytes() != payload:
            raise ValueError(f'Refusing to replace established baseline {target}')
        additions.append((dict(name=spec['name'], file=container['file'], locator=locator,
                               base=locator['load'], size=len(payload), baseline_sha256=sha(payload),
                               baseline=str(target), project_path=f"{PROJECT_FOLDER}/{spec['folder']}/{spec['name']}",
                               mapping_evidence=spec['evidence'],
                               address_status=f"Unpacked to {locator['load']}..{constants['end']-1:08X} at runtime; "
                                              f"stored packed at {locator['stream']} in {spec['container']} "
                                              f"({locator['capacity']} bytes reserved)."), payload))
    for c, payload in additions:
        Path(c['baseline']).write_bytes(payload)
        m['components'].append(c)
    temporary = MANIFEST.with_suffix('.json.tmp')
    temporary.write_text(json.dumps(m, indent=2)+'\n')
    temporary.replace(MANIFEST)
    print(f"Added {len(additions)} packed components. Total: {len(m['components'])}.")
    if additions:
        print('Run BAG2CE_Setup in the open Studio project to import them.')


def read_edits():
    if not EDITS.exists():
        return None
    doc = json.loads(EDITS.read_text(encoding='utf-8'))
    if doc.get('schema') != 1:
        raise ValueError('Unsupported Ghidra edit schema')
    return doc if doc.get('components') else None


def validate_profile(experiments, costumes):
    doc = read_edits()
    if doc and (normalize_experiments(doc['profile']['experiments']) != normalize_experiments(experiments) or costumes):
        raise ValueError('Exported Ghidra edits belong to a different build profile. '
                         'Use Build Candidate in Ghidra, or export the intended workspace first.')


def generated_label_matches_baseline(component, body):
    """Reconcile Frida's generated select textures without rebasing Studio code.

    Entry 40 also contains the select extension code. Only reviewed texture
    payloads are generator-owned; headers and every other byte stay guarded.
    """
    if (component['name'] != 'Select Extension' or component['file'] != 'BUST2.BIN'
            or component['locator'] != {'kind': 'entry', 'entry': 40}
            or len(body) != component['size'] or not MANIFEST.exists()):
        return False
    manifest = json.loads(MANIFEST.read_text())
    matches = [c for c in manifest['components']
               if c['name'] == component['name'] and c['file'] == component['file']
               and c['locator'] == component['locator']
               and c['baseline_sha256'] == component['baseline_sha256']]
    if len(matches) != 1:
        return False
    baseline = Path(matches[0]['baseline']).read_bytes()
    if len(baseline) != len(body) or sha(baseline) != component['baseline_sha256']:
        return False
    header_start, pixels_start, pixels_end = 0x20, 0x34, 0x20 + 20 + 144 * 27 // 2
    header = struct.pack('<III4H', 16, 0, 12 + 144 * 27 // 2, 832, 482, 36, 27)
    if (baseline[header_start:pixels_start] != header
            or body[header_start:pixels_start] != header):
        return False
    payloads = [(pixels_start, pixels_end, 'name-label pixels')]
    art_start, clut_start, clut_end, art_pixels, art_end = 0x800, 0x814, 0xA14, 0xA20, 0x98A0
    clut_header = struct.pack('<III4H', 16, 9, 524, 512, 240, 256, 1)
    image_header = struct.pack('<I4H', 36492, 512, 0, 76, 240)
    if (len(baseline) >= art_end and baseline[art_start:clut_start] == clut_header
            and baseline[clut_end:art_pixels] == image_header
            and body[art_start:clut_start] == clut_header
            and body[clut_end:art_pixels] == image_header):
        payloads += [(clut_start, clut_end, 'sprite palette'),
                     (art_pixels, art_end, 'sprite pixels')]
    changed_payloads = [(a, b, name) for a, b, name in payloads if body[a:b] != baseline[a:b]]
    for change in component['changes']:
        start = change['offset']
        for a, b, name in changed_payloads:
            if start < b and start + len(bytes.fromhex(change['old'])) > a:
                # Keep the existing label diagnostic for callers and tests.
                target = 'name label' if a == pixels_start else name
                raise ValueError(f'Ghidra edits overlap the generated Frida {target}. '
                                 'Reconcile the texture edit before building; no edits were applied.')
    normalized = bytearray(body)
    for a, b, _ in payloads:
        normalized[a:b] = baseline[a:b]
    if normalized != baseline:
        return False
    print('  reconciled generated Frida '+', '.join(name for _, _, name in changed_payloads)+
          '; Ghidra code baseline preserved')
    return True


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
    def claim(filename, start, end):
        for a,b in used.setdefault(filename, []):
            if start < b and a < end:
                raise ValueError('Overlapping Ghidra edits')
        used[filename].append((start, end))
    packed = []
    for component in doc['components']:
        filename = component['file']
        if filename not in ('SLUS_011.59', 'BUST2.BIN'):
            raise ValueError('Unsupported Ghidra target file')
        if component['name'] == 'Game Flow Extension':
            # Source-owned (tools/game_flow_extension.py, 2026-11-25): Studio holds it for reading and names.
            raise ValueError('Ghidra byte edits to the Game Flow Extension are not applied: it is compiled from '
                             'meter_hud.c and decomp/game_flow/extension. Edit the C, then run '
                             '`python tools/game_flow_extension.py map-workspace`; no exported edits were applied.')
        if filename not in planned:
            path = Path(copies.get(filename, ROOT/'extracted/USA'/filename))
            planned[filename] = bytearray(path.read_bytes())
        data = planned[filename]
        if component['locator']['kind'] == 'packed':
            # Unpacked after its container's own edits, so loader edits are validated too.
            packed.append(component)
            continue
        offset, size = span(data, component['locator'])
        body = data[offset:offset+size]
        if (size != component['size'] or
                (sha(body) != component['baseline_sha256']
                 and not generated_label_matches_baseline(component, body))):
            raise ValueError(f"Ghidra baseline changed for {component['name']}. "
                             'Stop and reconcile the workspace with the new generator output; '
                             'no exported edits were applied.')
        for change in component['changes']:
            start = change['offset']
            old, new = bytes.fromhex(change['old']), bytes.fromhex(change['new'])
            if start < 0 or not old or len(old) != len(new) or start+len(old) > size:
                raise ValueError('Invalid Ghidra byte edit')
            absolute = offset+start
            claim(filename, absolute, absolute+len(old))
            if data[absolute:absolute+len(old)] != old:
                raise ValueError('Ghidra expected-byte mismatch')
            data[absolute:absolute+len(new)] = new
    for component in packed:
        data = planned[component['file']]
        # The whole stream and its padding belong to this component; container edits there conflict.
        stream, capacity = packed_layout(data, component['locator'])
        try:
            claim(component['file'], stream, stream+capacity)
        except ValueError:
            raise ValueError(f"Overlapping Ghidra edits: the packed stream of {component['name']} at "
                             f"{component['locator']['stream']} ({capacity} bytes) is owned by that program. "
                             'Edit the unpacked program instead and restore the container bytes.') from None
        payload = bytearray(read_packed(data, component['locator']))
        if len(payload) != component['size'] or sha(payload) != component['baseline_sha256']:
            raise ValueError(f"Ghidra baseline changed for {component['name']}. "
                             'Stop and reconcile the workspace with the new generator output; '
                             'no exported edits were applied.')
        for change in component['changes']:
            start = change['offset']
            old, new = bytes.fromhex(change['old']), bytes.fromhex(change['new'])
            if start < 0 or not old or len(old) != len(new) or start+len(old) > len(payload):
                raise ValueError('Invalid Ghidra byte edit')
            claim(('unpacked', component['name']), start, start+len(old))
            if payload[start:start+len(old)] != old:
                raise ValueError('Ghidra expected-byte mismatch')
            payload[start:start+len(new)] = new
        # Exported even when unchanged, to claim the stream; only an edited payload is repacked.
        if component['changes']:
            write_packed(data, component['locator'], bytes(payload))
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
    if 'community' in normalize_experiments(receipt.get('experiments',[])):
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
    parser.add_argument('command',choices=('prepare','expand','map-packed','install','import'))
    args=parser.parse_args()
    if args.command=='prepare':prepare()
    elif args.command=='expand':expand()
    elif args.command=='map-packed':map_packed()
    elif args.command=='install':install()
    else:
        prepare();install()
        launcher=ROOT/'ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat'
        subprocess.run([str(launcher),str(ROOT/'BAG2_ghidra'),'BAG2CE_Studio','-scriptPath',
                        str(ROOT/'ghidra/scripts'),'-preScript','BAG2CE_Setup.java',str(ROOT),
                        '-noanalysis','-max-cpu','2'],check=True)


if __name__=='__main__':main()
