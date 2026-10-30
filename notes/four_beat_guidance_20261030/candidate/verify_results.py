"""Check saved native GPU rows and the final candidate identity, without emulator writes."""
import hashlib,json
from pathlib import Path

OUT=Path(__file__).resolve().parent
ROOT=OUT.parents[2]
summary={}
for file in sorted(OUT.glob('*_rows.json')):
    rows=json.loads(file.read_text());assert rows,file
    sides={}
    for side in {r['side'] for r in rows}:
        group=[r for r in rows if r['side']==side]
        for r in group:
            enabled=r['modes'][side]!=1
            span=r['beats'][3]-r['beats'][0]
            expected=min(168,max(0,(r['clock']-r['beats'][0])*168//span)) if enabled else 0
            assert r['fill']==expected,r
            fill=[p for p in r['frame_packets'] if p['code']==0x66 and p['shade'] in (160,192)]
            if fill:
                beat=r['index']-r['bar']-1
                flash=beat<3 and 0<=r['clock']-r['beats'][beat]<5
                assert {p['shade'] for p in fill}=={192 if flash else 160},r
            quads=[p for p in r['frame_packets'] if p['code']!=0x66]
            age=r['clock']-r['beats'][3]
            assert bool(quads)==(enabled and 0<=age<8 and not r['popup'][side]),r
            for p in quads:
                xs,ys=zip(*p['xy'])
                assert max(xs)-min(xs)<=32 and max(ys)-min(ys)<=20,p
                assert (min(xs)+max(xs))//2==30+side*255+183,p
                assert p['shade']==127,p
        sides[str(side)]=dict(samples=len(group),mode=group[0]['modes'][side],human=group[0]['human'][side],
            min_fill=min(r['fill'] for r in group),max_fill=max(r['fill'] for r in group),
            bounce_samples=sum(any(p['code']!=0x66 for p in r['frame_packets']) for r in group))
    summary[file.stem]=sides

required={'candidate_normal_rows','candidate_easy_rows','candidate_mix_rows',
    'candidate_two_mixed_rows','candidate_practice_rows','candidate_final_rows'}
assert required<=summary.keys(),required-summary.keys()
for route in ('candidate_normal_rows','candidate_easy_rows','candidate_mix_rows','candidate_final_rows'):
    group=summary[route]
    assert set(group)=={'0','1'} and all(group[s]['samples']>=20 for s in group),(route,group)
mixed=summary['candidate_two_mixed_rows']
assert set(mixed)=={'0','1'},('Both human HUDs must be sampled',mixed)
assert all(mixed[s]['samples']>=20 and mixed[s]['human']==1 for s in mixed),mixed
assert mixed['0']['mode']==0 and mixed['0']['bounce_samples']>0,mixed
assert mixed['1']['mode']==1 and mixed['1']['bounce_samples']==0,mixed
final=json.loads((OUT/'FINAL.json').read_text())
assert final['status']['state']=='running' and final['status']['target_speed']==1,final
assert final['game_type']==1 and final['state']['modes']==[0,0],final
assert final['state']['human']==[1,0] and final['debug_request']==0,final
assert final['verified_bytes']==7314 and final['status']['taints']==[],final
receipt=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
assert final['build']==receipt['BAG2CE_USA.bin']
assert hashlib.sha256((ROOT/'BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()==final['build']
assert 'candidate' in final['disc']['media_path']
(OUT/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print('All combined candidate GPU rows, mode restrictions, final runtime and disc identity verified.')
