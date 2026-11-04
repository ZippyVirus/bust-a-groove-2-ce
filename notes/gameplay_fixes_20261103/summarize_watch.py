"""Bind native full-song observations to their local capture hashes."""
import json,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parent
for name in ('pinky','hamm'):
 folder=ROOT/(name+'_full_watch');rows=json.loads((folder/'trace.json').read_text())
 report=json.loads((folder/'results.json').read_text())
 report['capture_sha256']=hashlib.sha256((folder/'full_match.mp4').read_bytes()).hexdigest()
 report['trace_sha256']=hashlib.sha256((folder/'trace.json').read_bytes()).hexdigest()
 # These observed phase4 rows precede the explicit result-shot event.
 tail=[r for r in rows if r['state']==19 and r['phase']==4]
 report['phase4_camera_poses']=[list(x) for x in sorted({tuple(r['eye']+r['target']) for r in tail})]
 report['phase4_samples']=len(tail)
 report['both_spawn_y_values']=sorted({r['actors'][s]['spawn'][1] for r in rows if r['state']==19 for s in (0,1)})
 report['normal_dance_permanent_y_values']=sorted({r['actors'][s]['permanent'][1] for r in rows for s in (0,1) if r['state']==19 and r['phase']==3 and r['actors'][s]['clip']<90})
 report['visual_review']='Eight full-frame movie samples in review_sheet.jpg; no claim of exhaustive frame inspection.'
 report['unreproduced_report']='Pinky left-edge black particles' if name=='pinky' else 'Hamm camera instability beyond the reproduced end reset'
 (folder/'results.json').write_text(json.dumps(report,indent=2)+'\n')
 print(name,report['phase4_samples'],report['phase4_camera_poses'],report['both_spawn_y_values'])
