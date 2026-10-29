import json,sys,hashlib
from pathlib import Path
sys.path.insert(0,'tools')
import native_client
from duckstation_http import NativeMCP
HERE=Path(__file__).resolve().parent
receipt=json.loads((HERE/'validated_build.json').read_text())
assert receipt==json.loads(Path('BAG2_build/candidate/BUILD.json').read_text())
assert hashlib.sha256(Path('BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()==receipt['BAG2CE_USA.bin']
result={'bin_sha256':receipt['BAG2CE_USA.bin'],'matches':[]}
for label,stage in (('release_hamm',14),('release_alt',13)):
    rows=json.loads((HERE/f'{label}_{stage}_attacks.json').read_text())
    end=json.loads((HERE/(label+'_return.json')).read_text())
    assert rows[-1]['beat']>=190,(label,rows[-1]['beat'])
    assert end['result_seen'] and end['automatic_return']
    anchors=[]
    for index,expected in ((0,[-784,0,0]),(1,[784,0,0])):
        a=[x['effects']['actors'][index] for x in rows]
        assert all(x['anchor']==expected and x['spawn']==expected for x in a),label
        anchors.append(dict(anchor=expected,spawn=expected,clips=sorted({x['clip'] for x in a})))
    # First recovery returns to normal; repeated hits retain native thin depth.
    index=1 if label=='release_hamm' else 0
    target=[(x['beat'],x['effects']['actors'][index]) for x in rows]
    floor=[b for b,a in target if a['squash']==0]
    thin=[b for b,a in target if a['current'][2]<a['base'][2]]
    assert floor and thin,label
    if label=='release_hamm':assert target[-1][1]['current']==target[-1][1]['base']
    seen=[x for x in end['rows'] if x['winner']]
    result['matches'].append(dict(label=label,stage=stage,samples=len(rows),
        anchors=anchors,floor_beats=floor,thin_beats=thin,
        result_winner=seen[0]['winner'],scores=seen[0]['scores'],
        result_to_return_wall_seconds=end['rows'][-1]['elapsed']-seen[0]['elapsed'],
        result_seen=True,automatic_return=True))
result['menus']=json.loads((HERE/'menu_results.json').read_text())
result['repeat_reset']=json.loads((HERE/'repeat_reset.json').read_text())
result['loading']={}
for name in ('heat_campaign','frida_campaign','hamm_campaign','frida_conditional_vs','hamm_conditional_vs'):
    data=json.loads((HERE/(name+'.json')).read_text())
    result['loading'][name]={k:data[k] for k in ('sample','packed','loading_steps')}
with NativeMCP() as c:
    def call(name,**args):return json.loads(c.call(name,args)['content'][0]['text'])
    result['emulator']=call('get_status',detail='full')
    result['card']=call('get_memory_card_info',slot=0)
assert 'candidate' in result['emulator']['game_path'].lower(),result['emulator']
(HERE/'final_report.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps({k:v for k,v in result.items() if k not in ('loading','card','emulator')},indent=2))
