"""Check permanent anchors, without confusing local dance motion with drift."""
import json,sys
from pathlib import Path
folder=Path(__file__).resolve().parent
summary={}
for name in sys.argv[1:]:
    rows=json.loads((folder/(name+'_inputs.json')).read_text())
    sides=[]
    for side in (0,1):
        actors=[r['actors'][side] for r in rows]
        # Anchor Y is not used by the root-motion clamp. Compare X/Z only.
        drift=max(max(abs(a['anchor'][k]-a['spawn'][k]) for k in (0,2)) for a in actors)
        entry=dict(identity=actors[0]['identity'],max_anchor_drift=drift,
            anchors=sorted({tuple(a['anchor']) for a in actors}),
            clips=sorted({a['clip'] for a in actors}),
            finishers=sorted({a['clip'] for a in actors if 38<=a['clip']<=53}))
        sides.append(entry)
        identity=bytes.fromhex(actors[0]['identity'])
        if name!='before' and identity[0]==0 and identity[2]>=2:
            assert drift==0,(name,side,entry)
    summary[name]=dict(first_beat=rows[0]['beat'],last_beat=rows[-1]['beat'],
                       final_scores=rows[-1]['scores'],sides=sides)
(folder/'motion_summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(json.dumps(summary,indent=2))
