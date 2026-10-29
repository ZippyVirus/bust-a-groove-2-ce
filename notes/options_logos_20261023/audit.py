"""Compare candidate code/data with all preserved Studio baselines and edits.
Only the three already documented generated Frida texture payloads are excluded.
"""
import json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
import ce_ghidra as G
m=json.loads(G.MANIFEST.read_text())
changes={x['name']:x for x in G.read_edits()['components']}
files={n:(ROOT/'BAG2_build/candidate/files'/n).read_bytes() for n in ['SLUS_011.59','BUST2.BIN']}
checked=[]
for c in m['components']:
    expected=bytearray(Path(c['baseline']).read_bytes())
    assert G.sha(expected)==c['baseline_sha256']
    for e in changes.get(c['name'],{}).get('changes',[]):
        a=e['offset'];old=bytes.fromhex(e['old']);new=bytes.fromhex(e['new'])
        assert expected[a:a+len(old)]==old
        expected[a:a+len(old)]=new
    if c['locator']['kind']=='packed':
        actual=bytearray(G.read_packed(files[c['file']],c['locator']))
    else:
        off,size=G.span(files[c['file']],c['locator'])
        actual=bytearray(files[c['file']][off:off+size])
        if c['name']=='Title and Options':
            p=next(x for x in m['components'] if x['name']=='CE Options Pages')
            start,capacity=G.packed_layout(files['BUST2.BIN'],p['locator']);start-=off
            actual[start:start+capacity]=expected[start:start+capacity]
        if c['name']=='Select Extension':
            for a,b in [(0x34,0x7CC),(0x814,0xA14),(0xA20,0x98A0)]:
                actual[a:b]=expected[a:b]
    assert actual==expected,c['name']
    checked.append(c['name'])
p=next(x for x in m['components'] if x['name']=='CE Options Pages')
payload=G.read_packed(files['BUST2.BIN'],p['locator'])
record=dict(checked_components=len(checked),components=checked,
    packed_bytes=len(G.lz_encode(payload)),packed_capacity=p['locator']['capacity'],
    generated_payload_exceptions={'Select Extension':['0x34..0x7CB','0x814..0xA13','0xA20..0x989F']},
    receipt=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text()))
Path(__file__).with_name('audit.json').write_text(json.dumps(record,indent=2)+'\n')
print(f'All {len(checked)} Studio components match; packed controller {record["packed_bytes"]}/{record["packed_capacity"]} bytes.')
