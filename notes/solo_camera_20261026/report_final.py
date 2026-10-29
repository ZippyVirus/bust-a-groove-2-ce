"""Audit the final evidence and mounted disc without changing emulation."""
import sys,json,hashlib
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
p=Path(__file__).resolve().parent
read=lambda name:json.loads((p/name).read_text())
disc=hashlib.sha256(Path('BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()
assert disc=='558985b8d36d5bc236574235bc9d4c4d0707e30d94127b8fd12fb6b9458a642e'
report=dict(disc_sha256=disc,stages={})
for stage,name in ((13,'frida'),(14,'hamm')):
    rows=read(f'final_after_{stage}.json');attacks=read(f'final_attack_{stage}_attacks.json')
    owners=sorted({x['owner'] for x in attacks})
    assert owners==[0,1,2] and attacks[-1]['owner']==0
    assert min(x['eye'][1] for x in rows)>=128
    assert all(x['code_intact'] for x in rows if x['section'] in (1,2))
    returns=read(name+'_final_return.json')
    assert returns['result_seen'] and returns['automatic_return']
    mismatches=sum(a['anchor']!=a['spawn'] for x in attacks for a in x['actors'] if a['costume']>=2)
    assert mismatches==0
    report['stages'][str(stage)]=dict(samples=len(rows),minimum_eye_y=min(x['eye'][1] for x in rows),
        solo_code_checks=sum(x.get('code_intact',False) for x in rows),attack_owners=owners,
        imported_anchor_mismatches=mismatches,result_and_return=True)
report['loading']={}
for label in ('heat_campaign','frida_campaign','hamm_campaign','frida_conditional_vs','hamm_conditional_vs'):
    row=read(label+'.json')['sample'];assert row['state']==15 and row['phase']==1
    report['loading'][label]=row
with NativeMCP() as c:
    status=json.loads(c.call('get_status',{'detail':'full'})['content'][0]['text'])
    bp=json.loads(c.call('breakpoint',{'action':'list'})['content'][0]['text'])
assert status['game_path'].replace('\\','/').endswith('BAG2_build/candidate/BAG2CE_USA.cue')
assert status['target_speed']==1 and status['state']=='running'
report['emulator']=status;report['breakpoints']=bp
report['compatibility']=json.loads(Path('BAG2_build/candidate/PORT_COMPATIBILITY.json').read_text())
(p/'final_validation.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report['stages'],indent=2));print('Candidate running at normal speed; final evidence audited')
