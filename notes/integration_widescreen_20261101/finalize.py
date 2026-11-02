"""Verify final integration evidence and leave the exact combined candidate playing."""
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT/'tools'),str(ROOT/'notes/four_beat_guidance_20261030/candidate')]
import mcp_client
import runtime
import ce_c
import timing_display

summary = json.loads((OUT/'guidance/summary.json').read_text())
assert set(summary)=={'normal','easy','mix','two_normal','two_mixed','gaso_vs','practice','inputs'}
assert json.loads((OUT/'guidance/gaso_vs_verified.json').read_text())['characters'][0] == 22
cases=['release1p','release2p','frida1p','practice','danceview','pool','debug','challenger','mirror']
select_checks={}
for case in cases:
    name=f'{case}_results.json' if case.startswith('release') else f'regress_{case}.json'
    result=json.loads((OUT/'select'/name).read_text())
    assert result['checks'] and all(c['ok'] for c in result['checks']),case
    select_checks[case]=len(result['checks'])
build=json.loads((ROOT/'BAG2_build/candidate/BUILD.json').read_text())
assert hashlib.file_digest((ROOT/'BAG2_build/candidate/BAG2CE_USA.bin').open('rb'),'sha256').hexdigest()==build['BAG2CE_USA.bin']
ce_c.require_synced()
assert timing_display.verify_import()
runtime.OUT=OUT
runtime.IMAGE=ROOT/'BAG2_build/candidate'
with mcp_client.NativeMCP('http://127.0.0.1:2346/mcp') as client:
    h=runtime.Harness(client)
    h.cold_boot(0)
    h.call('continue')
    deadline=time.monotonic()+60
    while not h.v(0x8005FC06,1):
        assert time.monotonic()<deadline,'Final campaign did not start commands'
        time.sleep(.2)
    h.call('pause')
    verified=h.verify('final_candidate')
    h.call('set_speed',speed=1)
    h.call('continue')
    time.sleep(.5)
    h.call('take_screenshot',path=str(OUT/'final_candidate.png'))
    status=h.call('get_status',detail='full')
    card=h.call('get_memory_card_info',slot=0)
    assert status['state']=='running' and status['target_speed']==1,status
    assert 'candidate' in status['game_path'].lower() and not status['taints'],status
initial=json.loads((OUT/'initial.json').read_text())
card_sha=hashlib.sha256((ROOT/'BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest()
assert card_sha==initial['card_sha256'],'Persistent card changed'
for name in ['BUILD.json','PORT_COMPATIBILITY.json']:
    shutil.copy2(ROOT/'BAG2_build/candidate'/name,OUT/name)
final=dict(source_commit=subprocess.check_output(['git','rev-parse','HEAD'],cwd=ROOT,text=True).strip(),
           bin_sha256=build['BAG2CE_USA.bin'],studio_export_sha256=hashlib.sha256((ROOT/'patches/ghidra/edits.json').read_bytes()).hexdigest(),
           card_sha256=card_sha,card_unchanged=True,select_checks=select_checks,
           guidance_rows=sum(len(json.loads((OUT/'guidance'/f'{n}_rows.json').read_text())) for n in summary if n!='inputs'),
           status=status,card=card,verified_bytes=verified['verified_bytes'])
(OUT/'FINAL.json').write_text(json.dumps(final,indent=2)+'\n')
print(json.dumps(final,indent=2),flush=True)
