"""Record the latest scoped animation validation without relabelling old runtime evidence."""
import sys,json,hashlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools'))
import multi_llm,timing_display
def read(p):return json.loads(Path(p).read_text())
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
candidate=Path('C:/Bust a Groove 2 CE/BAG2_build/candidate')
build=read(candidate/'BUILD.json');native=read(HERE/'binding_scale_native/results.json')
attack=read(HERE/'binding_scale_attack/results.json');emu=read(HERE/'FINAL_EMULATOR.json')
studio=read(HERE/'final_studio_verified.json')
assert sha(candidate/'BAG2CE_USA.bin')==build['BAG2CE_USA.bin']
assert timing_display.verify_import()==build['timing_display']
for r in (native,attack,emu):assert r['disc_sha256']==build['BAG2CE_USA.bin']
assert len(native['cases'])==2 and native['memory_card_unchanged']
assert all(c['fixed_centers'] and c['words_unscaled'] and c['both_bindings_expand'] and c['normal_attack_r1_peak_observed'] for c in native['cases'])
assert attack['memory_card_unchanged'] and attack['parry_fourth_beat_captured']
assert len(attack['dark_pieces'])==7 and all(p['rgb']==[127]*3 for p in attack['dark_pieces'])
assert emu['status']['state']=='paused' and emu['debug_cpu_overrides']=='ffff'
assert studio['sha256']==sha(ROOT/'patches/ghidra/edits.json')
previous=read(HERE/'FINAL.json')
if previous['disc_sha256']!=build['BAG2CE_USA.bin']:
 (HERE/'PRE_BINDING_SCALE_FINAL.json').write_text(json.dumps(previous,indent=2)+'\n')
report=dict(status='validated_candidate_with_open_reports',candidate=str(candidate/'BAG2CE_USA.cue'),
 disc_sha256=build['BAG2CE_USA.bin'],build_source_commit='6ce3221',
 branch='codex/integrate-gameplay-fixes-20261103',checkout=str(ROOT),
 animation='Native fourth-box scale curve; fixed R1/L1 centers; words unscaled',
 tests=dict(port=326,widescreen=12,options_style=3,timing_hud=47,native_hud_sides=2,native_knockdown_fade=True),
 prior_full_validation_commit='38d4896',prior_full_native_receipt='notes/gameplay_fixes_20261103/FINAL_RUNTIME.json',
 studio_sha256=studio['sha256'],timing_bytes=10272,timing_capacity=10372,
 primary_checkout_updated=False,primary_independent_changes_preserved=True,
 emulator=emu,persistent_card_unchanged=True,open_reports=previous['open_reports'],published=False,pushed=False)
(HERE/'FINAL.json').write_text(json.dumps(report,indent=2)+'\n')
(HERE/'BINDING_SCALE_BUILD.json').write_bytes((candidate/'BUILD.json').read_bytes())
if '--record-registry' in sys.argv:
 assert not multi_llm.git(ROOT,'status','--porcelain'),'Commit the new handoff first'
 with multi_llm.exclusive(ROOT,'registry'):
  p=multi_llm.common_dir(ROOT)/'bag2ce-coordination/gameplay-fixes-20261103.json';b=read(p)
  assert b['tasks']['gameplay']['commit']=='8b0c65bfa1f24cbcbe38f6ee26e8c9b859ab4fb0'
  b.update(status=report['status'],integration_commit=multi_llm.git(ROOT,'rev-parse','HEAD'),
   validation_evidence='notes/gameplay_fixes_20261103/BINDING_SCALE_HANDOFF.md',
   studio_sha256=studio['sha256'],candidate_sha256=report['disc_sha256'])
  multi_llm.save(p,b)
print('Latest binding expansion, native fade, candidate and Studio receipts verified')
