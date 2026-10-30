"""Cold-boot the combined candidate on the explicitly authorized shared client."""
import json,sys,time
from pathlib import Path
sys.path.insert(0,'tools')
from runtime import Harness,NativeMCP,OUT
from trace_play import run

with NativeMCP('http://127.0.0.1:2346/mcp') as c:
    h=Harness(c)
    h.cold_boot(0)
    h.capture('candidate_normal',cycles=3)
    print('NORMAL',h.verify('candidate_normal'),flush=True)
    run('candidate_inputs',0,[('just',2),('miss',None)],client=c)
    print('INPUTS',h.verify('candidate_inputs'),flush=True)
    h.cold_boot(2)
    h.capture('candidate_easy',cycles=2)
    print('EASY',h.verify('candidate_easy'),flush=True)
    h.cold_boot(1)
    h.capture('candidate_mix',cycles=2)
    print('MIX',h.verify('candidate_mix'),flush=True)
    h.cold_boot((0,1),two=True,stage_moves=('Right',))
    h.capture('candidate_two_mixed',cycles=4)
    print('TWO_MIXED',h.verify('candidate_two_mixed'),flush=True)
    h.cold_boot(0,practice=True)
    h.capture('candidate_practice',cycles=2)
    print('PRACTICE',h.verify('candidate_practice'),flush=True)
    # Finish in ordinary Normal gameplay, ready for the user.
    h.cold_boot(0)
    h.capture('candidate_final',cycles=2)
    final=h.verify('candidate_final')
    h.call('set_speed',speed=1);h.call('continue');time.sleep(1)
    final['status']=h.call('get_status',detail='full')
    (OUT/'FINAL.json').write_text(json.dumps(final,indent=2)+'\n')
    print('FINAL',json.dumps(final,ensure_ascii=True),flush=True)
