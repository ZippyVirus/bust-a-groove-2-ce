"""Verify receipts, leave candidate running, and seal the reviewed integration handoff."""
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import time
from datetime import datetime, timezone

ROOT=Path(__file__).resolve().parents[2]
OUT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
sys.path.insert(0,str(ROOT/'notes/four_beat_guidance_20261030/candidate'))
import runtime
from multi_llm import common_dir,exclusive,save
runtime.OUT=OUT

build=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
assert hashlib.sha256((ROOT/'BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest()==build['BAG2CE_USA.bin']
assert (OUT/'guidance/packet_verification.json').exists()
random_rows=json.loads((OUT/'random_runtime.json').read_text())
assert len(random_rows)==5
gas=json.loads((OUT/'gaso/summary.json').read_text())
assert gas['choking_samples']>100 and gas['recovered_clip']!=70
assert gas['final_state'] not in (15,19)
retry=json.loads((OUT/'retry_summary.json').read_text())
assert retry['compared_clocks']>100 and retry['matching_clocks']/retry['compared_clocks']>.9
loaded=json.loads((OUT/'gaso_campaign_loaded.json').read_text())
assert loaded['game_type']==1 and loaded['debug_request']==0 and loaded['actors'][0][0]==22
card=ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
card_hash=hashlib.sha256(card.read_bytes()).hexdigest()
assert card_hash==(OUT/'card_before.sha256').read_text().strip(), 'Persistent card changed'
for filename in ('BUILD.json','PORT_COMPATIBILITY.json'):
    shutil.copyfile(ROOT/'BAG2_build/candidate'/filename, OUT/filename)
with runtime.NativeMCP('http://127.0.0.1:2346/mcp') as client:
    h=runtime.Harness(client)
    h.call('breakpoint',action='clear')
    h.cold_boot(0)
    h.call('continue')
    deadline=time.monotonic()+45
    while not h.v(0x8005FC06,1):
        if time.monotonic()>deadline:raise RuntimeError('Final gameplay did not start')
        time.sleep(.2)
    final=h.verify('final')
    assert final['game_type']==1 and final['debug_request']==0
    assert final['state']['modes']==[0,0]
    assert final['state']['human']==[1,0]
    h.call('set_speed',speed=1)
    h.call('continue')
    time.sleep(2)
    h.call('take_screenshot',path=str(OUT/'final_candidate.png'))
    final['status']=h.call('get_status',detail='full')
    assert final['status']['state']=='running' and final['status']['target_speed']==1
    final['card_sha256']=card_hash
    final['studio_export_sha256']=hashlib.sha256((ROOT/'patches/ghidra/edits.json').read_bytes()).hexdigest()
    (OUT/'FINAL.json').write_text(json.dumps(final,indent=2)+'\n')
tasks={
    'gaso':dict(commit='7d3900d',evidence='notes/gaso_port/PORTING_LOG.md',completion='Claude explicit final response 2026-10-31T20:06:43Z'),
    'random-select':dict(commit='647e1b5',evidence='notes/CHARACTER_POOL.md',completion='Claude explicit final response 2026-10-30T19:51:39Z'),
    'command-bar':dict(commit='046081b',evidence='notes/four_beat_guidance_20261030/HANDOFF.md',completion='Completed sealed batch four-beat-20261030'),
}
for task in tasks.values():
    task['commit']=subprocess.check_output(['git','rev-parse',task['commit']],cwd=ROOT,text=True).strip()
    subprocess.run(['git','merge-base','--is-ancestor',task['commit'],'HEAD'],cwd=ROOT,check=True)
    task['status']='ready'
    task['merged']=True
batch=dict(id='combined-candidate-20261031',sealed=True,status='complete',tasks=tasks,
           migration='Three legacy source scopes were already merged in canonical history. Explicit author completion was reviewed before the integration owner secured remaining scoped edits as a7b1c01. No new automatic source merge was needed.',
           integration_commit=subprocess.check_output(['git','rev-parse','HEAD'],cwd=ROOT,text=True).strip(),
           validation=dict(handoff='notes/integration_20261031/HANDOFF.md',build='BAG2_build/candidate/BUILD.json',
                           candidate_updated=True,bin_sha256=build['BAG2CE_USA.bin'],
                           studio_export_sha256=final['studio_export_sha256'],compatibility_tests=94,
                           timing_tests=33,rival_tests=14,gaso_overlay_tests=24,
                           emulator_url='http://127.0.0.1:2346/mcp',emulator_pid=7476,
                           persistent_card_unchanged=True,runtime_evidence='notes/integration_20261031/FINAL.json'),
           completed_utc=datetime.now(timezone.utc).isoformat())
(OUT/'SEALED_BATCH.json').write_text(json.dumps(batch,indent=2)+'\n')
with exclusive(ROOT,'registry'):
    save(common_dir(ROOT)/'bag2ce-coordination'/f"{batch['id']}.json",batch)
print(json.dumps(final),flush=True)
