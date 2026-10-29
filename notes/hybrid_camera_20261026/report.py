"""Audit final camera evidence and mounted candidate without mutations."""
import sys,json,hashlib
from pathlib import Path
sys.path.insert(0,'tools')
from duckstation_http import NativeMCP
p=Path(__file__).resolve().parent
read=lambda f:json.loads((p/f).read_text())
digest=hashlib.sha256(Path('BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()
assert digest=='8679c0b6bc5691c9ff08d967c7c68cbf37f434a82bb7b1fccbf7f282fb424bb5'
report=dict(disc_sha256=digest,stages={},loading={})
for stage,name in ((13,'frida'),(14,'hamm')):
    before=read(f'before_{stage}.json');after=read(f'after_{stage}.json')
    assert all(x['section']==3 for x in after)
    for row in after:
        if row['case'] in ('p1_lead','p2_lead'):
            assert abs(row['target'][0])<=128
            e=row['eye'];t=row['target'];assert (e[0]-t[0])**2+(e[2]-t[2])**2>3500**2
    returns=read(name+'_return.json');assert returns['result_seen'] and returns['automatic_return']
    attacks=read(f'attack_{stage}_attacks.json');owners=sorted({r['owner'] for r in attacks})
    assert owners==[0,1,2] and attacks[-1]['owner']==0
    assert all(a['anchor']==a['spawn'] for r in attacks for a in r['actors'] if a['costume']>=2)
    report['stages'][str(stage)]=dict(before=before,after=after,attack_owners=owners,result_return=True)
for label in ('heat_campaign','frida_campaign','hamm_campaign','frida_conditional_vs','hamm_conditional_vs'):
    row=read(label+'.json')['sample'];assert row['state']==15 and row['phase']==1
    report['loading'][label]=row
with NativeMCP() as c:
    status=json.loads(c.call('get_status',{'detail':'full'})['content'][0]['text'])
    bp=json.loads(c.call('breakpoint',{'action':'list'})['content'][0]['text'])
assert status['target_speed']==1 and status['state']=='running'
assert status['game_path'].replace('\\','/').endswith('BAG2_build/candidate/BAG2CE_USA.cue')
report['emulator']=status;report['breakpoints']=bp
report['compatibility']=json.loads(Path('BAG2_build/candidate/PORT_COMPATIBILITY.json').read_text())
(p/'final_validation.json').write_text(json.dumps(report,indent=2)+'\n')
print('Score framing, both attack owners, full-match returns and loading passed on candidate')
