"""Fresh built-candidate Retry fly-in check on the explicitly owned endpoint."""
import json
from pathlib import Path
import runpy
import sys

ROOT=Path(__file__).resolve().parents[2]
OUT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(ROOT/'notes/gaso_port/runtime'))
sys.path.insert(0,str(ROOT/'notes/four_beat_guidance_20261030/candidate'))
import drv as d
from mcp_client import NativeMCP
tag='combined_20261031_early200'
with NativeMCP('http://127.0.0.1:2346/mcp') as client:
    d._session[:]=[client]
    sys.argv=['retry_log.py','15','debug','--early','200','--tag',tag]
    runpy.run_path(str(ROOT/'notes/gaso_port/runtime/retry/retry_log.py'),run_name='__main__')
    path=ROOT/f'notes/gaso_port/runtime/retry/runs/{tag}.json'
    data=json.loads(path.read_text())
    first={r['clock']:r for r in data['first_rows']}
    seen=set();differences=[]
    for r in data['retry_rows']:
        clock=r['clock']
        if clock in seen or clock not in first or not 0<r['first']>clock:continue
        seen.add(clock)
        a=first[clock]
        differences.append(dict(clock=clock,error=max(abs(x-y) for x,y in zip(a['eye']+a['target'],r['eye']+r['target']))))
    assert len(differences)>100,len(differences)
    matching=sum(r['error']<=2 for r in differences)
    assert matching/len(differences)>.9,(matching,len(differences))
    assert any(r['ticks']<10 and r['started']==0 for r in data['retry_rows'])
    assert max(r['ticks'] for r in data['retry_rows'])>=330
    report=dict(stage='Gas-O',mode='Debug Stage Select, P1 CPU 80',retry_at_ticks=200,
                compared_clocks=len(differences),matching_clocks=matching,
                different_clocks=[r for r in differences if r['error']>2],
                raw_evidence=str(path.relative_to(ROOT)),
                candidate=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())['BAG2CE_USA.bin'])
    (OUT/'retry_summary.json').write_text(json.dumps(report,indent=2)+'\n')
    d.call('breakpoint',action='clear');d.call('set_speed',speed=1);d.call('continue')
    print(json.dumps(report),flush=True)
