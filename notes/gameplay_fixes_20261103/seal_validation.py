"""Verify final artifacts, then optionally record manual integration validation."""
import sys,json,hashlib,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
import ce_c,timing_display,multi_llm
def read(path):return json.loads(Path(path).read_text(encoding='utf-8-sig'))
def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
candidate=Path('C:/Bust a Groove 2 CE/BAG2_build/candidate')
build=read(candidate/'BUILD.json');compat=read(candidate/'PORT_COMPATIBILITY.json')
assert sha(candidate/'BAG2CE_USA.bin')==build['BAG2CE_USA.bin']
assert compat['tests']==326
assert ce_c.require_synced()['inputs']==build['c_source']['inputs']
assert timing_display.verify_import()==build['timing_display']
runtime=read(HERE/'FINAL_RUNTIME.json');emu=read(HERE/'FINAL_EMULATOR.json')
attack=read(HERE/'final_candidate_attack/results.json')
cont=read(HERE/'final_candidate_continue/results.json')
gaso=read(HERE/'final_gaso_art/results.json')
hype=read(HERE/'final_pinky_high_hype/results.json')
for r in (runtime,emu,attack,cont,gaso,hype):assert r['disc_sha256']==build['BAG2CE_USA.bin']
assert all(c['ok'] for c in runtime['hud']['checks'])
assert runtime['remaining_checks_card_unchanged']
assert runtime['story']['final_state']==30 and runtime['story']['runtime_stub_matches_disc']
assert attack['parry_fourth_beat_captured'] and len(attack['dark_pieces'])==7
assert all(p['rgb']==[127]*3 for p in attack['dark_pieces'])
assert cont['visited_continue'] and cont['final_state'] in (6,7)
assert cont['cop0']['cause']['Excode'] not in (4,5,6,7,10,12,13)
assert len(gaso['checks'])==12 and gaso['memory_card_unchanged']
assert hype['start_hype']==2 and hype['start_score']>=15000 and not hype['uv_hits']
assert emu['status']['state']=='paused' and emu['debug_cpu_overrides']=='ffff'
assert emu['card_sha256']==sha(Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd'))
process=read(HERE/'final_process.json');assert process['pid']==process['listener_pid']==7476 and process['window_handle']
studio=read(HERE/'final_studio_verified.json')
assert studio['unchanged'] and studio['sha256']==sha(ROOT/'patches/ghidra/edits.json')
animations=read(HERE/'final_animation_analysis.json')
assert all(r['last']==r['length']-1 for r in animations['native_win_clips'].values())
assert any(r['origin']==[0,80,-4550] and r['permanent'][2]==-4550 for r in animations['ending_origin_transitions'])
card=read(HERE/'final_card_progress_verified.json')
assert card['current_sha256']==emu['card_sha256']
open_reports=['Pinky left-edge black particles not reproduced',
 'Kitty early win-animation stop not reproduced; camera height references corrected',
 'Intermittent P2 Mix directional red marks not reproduced',
 'Broader Hamm camera jitter not reproduced; end-reset fixed']
report=dict(status='validated_candidate_with_open_reports',candidate=str(candidate/'BAG2CE_USA.cue'),
 disc_sha256=build['BAG2CE_USA.bin'],build_source_commit='35110fc152d178ea59a67a517ac4f50d905c5e7c',
 sealed_task_commit='8b0c65bfa1f24cbcbe38f6ee26e8c9b859ab4fb0',
 branch='codex/integrate-gameplay-fixes-20261103',checkout=str(ROOT),
 primary_head=multi_llm.git(Path('C:/Bust a Groove 2 CE'),'rev-parse','HEAD'),
 primary_checkout_updated=False,primary_independent_changes_preserved=True,
 studio_sha256=studio['sha256'],c_sync_byte_changes=0,
 checks=dict(port=326,widescreen=12,options_style=3,timing_hud=46,controller_remapping=24,
  native_campaign=True,native_vs=True,native_debug=True,native_attack=True,native_solo=True,native_continue=True,gaso_portraits=12),
 native_endpoint='http://127.0.0.1:2346/mcp',emulator_pid=7476,emulator=emu,
 persistent_card=dict(sha256=emu['card_sha256'],preferences_preserved=True,native_progress_added=True,reset_or_replaced=False),
 open_reports=open_reports,published=False,pushed=False,hardware_tested=False)
(HERE/'FINAL.json').write_text(json.dumps(report,indent=2)+'\n')
(HERE/'FINAL_BUILD.json').write_bytes((candidate/'BUILD.json').read_bytes())
(HERE/'FINAL_PORT_COMPATIBILITY.json').write_bytes((candidate/'PORT_COMPATIBILITY.json').read_bytes())
if '--record-registry' in sys.argv:
 assert not multi_llm.git(ROOT,'status','--porcelain'),'Commit the final handoff before recording registry validation'
 with multi_llm.exclusive(ROOT,'registry'):
  path=multi_llm.common_dir(ROOT)/'bag2ce-coordination/gameplay-fixes-20261103.json'
  batch=read(path);assert batch['sealed'] and batch['tasks']['gameplay']['commit']==report['sealed_task_commit']
  batch.update(status=report['status'],checkout=str(ROOT),branch=report['branch'],
   integration_commit=multi_llm.git(ROOT,'rev-parse','HEAD'),
   validation_evidence='notes/gameplay_fixes_20261103/FINAL_HANDOFF.md',
   validation_receipt='notes/gameplay_fixes_20261103/FINAL.json',
   protected_studio_reconciled=True,studio_sha256=report['studio_sha256'],
   candidate=report['candidate'],candidate_sha256=report['disc_sha256'],
   primary_checkout_updated=False,open_reports=open_reports)
  batch['tasks']['gameplay']['merged']=True
  multi_llm.save(path,batch)
print('Verified final canonical candidate, native union, saved preferences and scoped open reports')
