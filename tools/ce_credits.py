"""Developer credit on the CE disc (NEW CE, 2026-11-28; not retail logic).

The user (ZippyVirus) asked that anyone holding the image can find out who developed BAG2CE. A PS1 disc has
no cryptographic code signing (the console checks only the license sectors and SYSTEM.CNF), so this is
attribution, placed where disc and executable inspectors look:

  1. ISO 9660 primary volume descriptor (sector 16): publisher, data preparer and volume set identifiers,
     and the copyright file identifier naming CREDITS.TXT. The system and application identifiers stay
     retail's "PLAYSTATION", and the volume identifier stays blank like retail's.
  2. CREDITS.TXT in the root directory: one plain-text sector, physically after the opening movie and before
     the XA files (tools/disc_layout.py arrange(); shared duplicate XA extents must stay the last files).
  3. The PS-X EXE header pad of SLUS_011.59: bytes 0x84..0x7FF follow the region string and are zero in the
     retail and every CE executable. The BIOS loader reads only the header fields and copies the text from file
     offset 0x800, so this pad is never loaded into RAM, never allocated by a CE tool, and changes no code.

tools/build.py calls sign_executable() before the relink (so prelink/, files/ and disc/ all carry it) and
credit_xml() on the mkpsxiso XML; verify_image() reads all three back from the built image for BUILD.json.
"""
import os, struct

DEVELOPER = 'ZippyVirus'
PROJECT = 'Bust a Groove 2 Community Edition (BAG2CE)'

# ISO 9660 identifiers (a-characters: upper case, digits, space and a few punctuation marks).
ISO_IDENTIFIERS = {
    'publisher': 'ZIPPYVIRUS',
    'data_preparer': 'BAG2CE DEVELOPED BY ZIPPYVIRUS',
    'volume_set': 'BUST A GROOVE 2 COMMUNITY EDITION BY ZIPPYVIRUS',
    'copyright': 'CREDITS.TXT;1',
}
PVD_FIELDS = {          # name -> (offset in the PVD, length)
    'system': (8, 32), 'volume': (40, 32), 'volume_set': (190, 128), 'publisher': (318, 128),
    'data_preparer': (446, 128), 'application': (574, 128), 'copyright': (702, 37),
}
CREDIT_FILE = 'CREDITS.TXT'

EXE_PAD = (0x84, 0x800)                # PS-X EXE header pad after "Sony Computer Entertainment Inc. for ..."
EXE_SIGNATURE_AT = 0x100
EXE_SIGNATURE = (
    f'BAG2CE: {PROJECT}. '
    f'Developed by {DEVELOPER}. '
    'Fan-made modification of Bust a Groove 2 (Enix / Metro, 2000); not affiliated with or endorsed by the '
    'original rights holders.'
).encode('ascii') + b'\0'


def credits_text():
    lines = [
        PROJECT,
        '',
        f'Developed by {DEVELOPER}.',
        '',
        'BAG2CE is a fan-made decompilation and modification of Bust a Groove 2',
        '(Enix / Metro, 2000). It is not affiliated with or endorsed by the',
        'original rights holders. Bust a Groove and its characters, music and',
        'artwork belong to their respective owners.',
        '',
        'This credit is also stored in the disc\'s ISO 9660 volume descriptor',
        '(publisher / data preparer) and in the SLUS_011.59 executable header.',
        '',
    ]
    body = '\r\n'.join(lines).encode('ascii')
    assert len(body) <= 2048, len(body)       # one sector: the disc size limit is untouched in practice
    return body


def write_credit_file(out_dir):
    path = os.path.join(out_dir, CREDIT_FILE)
    os.makedirs(out_dir, exist_ok=True)
    with open(path, 'wb') as stream:
        stream.write(credits_text())
    return path


def sign_executable(path):
    """Write EXE_SIGNATURE into the zero header pad of a PS-X EXE, in place (idempotent)."""
    with open(path, 'rb') as stream:
        data = bytearray(stream.read())
    if data[:8] != b'PS-X EXE':
        raise SystemExit(f'ce_credits: {path} is not a PS-X EXE')
    lo, hi = EXE_PAD
    end = EXE_SIGNATURE_AT + len(EXE_SIGNATURE)
    assert lo <= EXE_SIGNATURE_AT and end <= hi, (EXE_SIGNATURE_AT, end)
    current = bytes(data[lo:hi])
    signed = bytes(EXE_SIGNATURE_AT - lo) + EXE_SIGNATURE + bytes(hi - end)
    if current == signed:
        return False
    if any(current):
        raise SystemExit(f'ce_credits: the PS-X EXE header pad 0x{lo:X}..0x{hi:X} of {path} is not empty; '
                         'something else now uses it, so the signature was not written')
    data[lo:hi] = signed
    with open(path, 'wb') as stream:
        stream.write(data)
    return True


def credit_xml(root, credit_source):
    """Set the PVD identifiers and add CREDITS.TXT to one mkpsxiso XML tree (after disc_layout.arrange)."""
    import xml.etree.ElementTree as ET
    for ident in root.iter('identifiers'):
        for key, value in ISO_IDENTIFIERS.items():
            ident.set(key, value)
    for dt in root.iter('directory_tree'):
        if any(c.tag == 'file' and c.get('name') == CREDIT_FILE for c in dt):
            continue
        xa = next(c for c in dt if c.tag == 'dir' and c.get('name') == 'XA')
        date = next(c for c in dt if c.tag == 'file' and c.get('name') == 'SYSTEM.CNF').get('date')
        node = ET.Element('file', {'name': CREDIT_FILE, 'type': 'data', 'source': credit_source})
        if date:
            node.set('date', date)
        dt.insert(list(dt).index(xa), node)


def _read_user(f, lba, count=1):
    from disc_audit import SECTOR
    out = b''
    for i in range(count):
        f.seek((lba + i) * SECTOR + 24)
        out += f.read(2048)
    return out


def verify_image(image, exe_paths=()):
    """Read the credit back from a built image (and executables); raise if any of the three is missing."""
    import disc_layout
    with open(image, 'rb') as f:
        pvd = _read_user(f, 16)
        fields = {k: pvd[o:o + n].decode('ascii').rstrip(' ') for k, (o, n) in PVD_FIELDS.items()}
        for key, value in ISO_IDENTIFIERS.items():
            if fields[key] != value:
                raise SystemExit(f'ce_credits: PVD {key} is {fields[key]!r}, expected {value!r}')
        if fields['system'] != 'PLAYSTATION' or fields['application'] != 'PLAYSTATION':
            raise SystemExit(f'ce_credits: PVD system/application changed: {fields}')
        entry = next((e for e in disc_layout._walk(f) if e[0] == CREDIT_FILE), None)
        if entry is None:
            raise SystemExit(f'ce_credits: {CREDIT_FILE} is not in the image root')
        _, lba, size, _, _ = entry
        body = _read_user(f, lba, (size + 2047) // 2048)[:size]
        if body != credits_text():
            raise SystemExit(f'ce_credits: {CREDIT_FILE} on the disc differs from credits_text()')
        exe_entry = next(e for e in disc_layout._walk(f) if e[0] == 'SLUS_011.59')
        exe_head = _read_user(f, exe_entry[1])
    checked = [('image SLUS_011.59', exe_head)]
    for path in exe_paths:
        with open(path, 'rb') as stream:
            checked.append((path, stream.read(0x800)))
    for name, head in checked:
        at = EXE_SIGNATURE_AT
        if head[at:at + len(EXE_SIGNATURE)] != EXE_SIGNATURE:
            raise SystemExit(f'ce_credits: {name} lacks the executable signature at 0x{at:X}')
    return {'developer': DEVELOPER, 'pvd': {k: fields[k] for k in ('publisher', 'data_preparer', 'volume_set',
                                                                    'copyright', 'system', 'application')},
            'credit_file': {'name': CREDIT_FILE, 'lba': lba, 'bytes': size},
            'exe_signature': {'offset': f'0x{EXE_SIGNATURE_AT:X}', 'text': EXE_SIGNATURE[:-1].decode('ascii')}}


if __name__ == '__main__':
    import argparse, json, sys
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description='Show the developer credit of a built CE image')
    ap.add_argument('image')
    print(json.dumps(verify_image(ap.parse_args().image), indent=2))
