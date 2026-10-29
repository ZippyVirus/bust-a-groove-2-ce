"""Read-only export of the existing Studio Title and Options program.

No project import, byte edits, auto-analysis, or disc build. The generated raw
files deliberately retain Ghidra's original names and uncertainty warnings.
"""
import json
from pathlib import Path
import requests

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'decomp/options/raw/studio'

def main():
    session = requests.Session()
    session.trust_env = False
    def call(endpoint, **params):
        response = session.get('http://127.0.0.1:8080/' + endpoint,
                               params=params, timeout=180)
        response.raise_for_status()
        value = response.json()
        if not value['success']:
            raise RuntimeError(value)
        return value['data']
    info = call('program_info')
    if info['project_path'] != '/CE Workspace/Title and Options':
        raise RuntimeError('Select Title and Options in BAG2CE_Studio first')
    OUT.mkdir(parents=True, exist_ok=True)
    listing, offset = [], 0
    while True:
        page = call('functions', offset=offset, limit=200)
        for function in page['items']:
            address = function['address']
            meta = call('function', address=address)
            code = call('decompile_function', address=address)
            stem = address.upper()
            (OUT / (stem + '.c')).write_text(
                '/* GENERATED raw Ghidra output. Not editable build input. */\n' + code['code'],
                encoding='utf-8')
            instructions, start = [], 0
            while True:
                dis = call('disassemble_function', address=address, offset=start, limit=500)
                instructions.extend(dis['items'])
                if not dis.get('has_more'):
                    break
                start += 500
            (OUT / (stem + '.json')).write_text(
                json.dumps(dict(function=meta, instructions=instructions), indent=2) + '\n',
                encoding='utf-8')
            listing.append(meta)
        if not page.get('has_more'):
            break
        offset += 200
    (OUT / '_index.json').write_text(json.dumps(dict(program=info, functions=listing),
                                               indent=2) + '\n', encoding='utf-8')
    print('Exported', len(listing), 'functions with instruction evidence to', OUT)

if __name__ == '__main__':
    main()
