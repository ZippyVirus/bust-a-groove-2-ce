"""Apply the established GPU-packet checks to this integration's saved rows."""
import json
from pathlib import Path

OUT = Path(__file__).resolve().parent/'guidance'
ROOT = Path(__file__).resolve().parents[2]
source = ROOT/'notes/four_beat_guidance_20261030/candidate/verify_results.py'
namespace = {'__file__': str(OUT/'verify_results.py')}
exec(compile(source.read_text().split('required=')[0], str(source), 'exec'), namespace)
summary = namespace['summary']
for name in ('normal', 'easy', 'mix', 'two_mixed', 'practice', 'gaso_vs'):
    assert name+'_rows' in summary, name
    groups = summary[name+'_rows']
    assert all(group['samples']>=20 for group in groups.values()), (name,groups)
    if name in ('two_mixed', 'gaso_vs'):
        assert set(groups)=={'0','1'} and all(group['human']==1 for group in groups.values())
    for group in groups.values():
        if group['mode']==1:
            assert group['max_fill']==0 and group['bounce_samples']==0
        else:
            assert group['max_fill']>group['min_fill'] and group['bounce_samples']>0, (name,group)
inputs=json.loads((OUT/'inputs_results.json').read_text())
assert inputs[0]['label']=='just' and inputs[0]['after']['score']>inputs[0]['before']['score']
assert inputs[0]['after']['perfect']==1 and inputs[0]['after']['award_kind']==3
assert inputs[1]['label']=='miss' and inputs[1]['after']['score']==inputs[1]['before']['score']
(OUT/'packet_verification.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary,indent=2))
