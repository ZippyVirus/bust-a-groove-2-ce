"""Union checks on the canonical candidate, cold boots only, explicit native2346."""
import os,sys,json,runpy,hashlib
from pathlib import Path
HERE=Path(__file__).resolve().parent
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
import runtime_http;runtime_http.install()
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
initial_card=json.loads((HERE/'final_fixture_preferences_restored/results.json').read_text())['after_sha256']
os.environ['CAMERA_PROBE_NAME']='final_candidate_story_saved_pool'
os.environ['CAMERA_SPEED']='8';os.environ['CAMERA_SECONDS']='480'
if os.environ.get('FINAL_REUSE_COMPLETED_STORY')!='1':
 runpy.run_path(str(HERE/'kitty_full_story_probe.py'),run_name='__main__')
sys.path.insert(0,str(HERE.parents[1]/'notes/gaso_port/runtime'))
import drv,bag1_fever
folder=HERE/'final_candidate_story_saved_pool'
rows=json.loads((folder/'trace.json').read_text())
results=json.loads((folder/'results.json').read_text())
ending=[r for r in rows if r['state']==27 and r['ending_phase']==2]
assert len({r['route_node'] for r in rows if r['state']==15 and r['phase']==3})>=8,'insufficient native match coverage'
assert ending and max(r['ending_timer'] for r in ending)>=18900,'ending did not complete'
assert rows[-1]['state']==30,rows[-1]
assert Path(drv.call('get_disc_info')['media_path'])==drv.CUE
assert results['disc_sha256']==json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin']
if os.environ.get('FINAL_REUSE_COMPLETED_STORY')!='1':assert drv.state()==30
# Ordinary campaign autosave legitimately records new route clears. Preserve
# those flags; only accept reviewed 0->1 changes in the four native clear bytes.
old=bytes.fromhex(json.loads((HERE/'pinky_campaign_map/results.json').read_text())['original_settings'])
card=CARD.read_bytes();save_changes=[]
for start in (0x2200,0x2300):
 live=card[start:start+len(old)]
 delta=[dict(offset=i,before=a,after=b) for i,(a,b) in enumerate(zip(old,live)) if a!=b]
 assert all(0x41<=d['offset']<=0x44 and d['before']==0 and d['after']==1 for d in delta),delta
 assert not __import__('functools').reduce(int.__xor__,__import__('struct').unpack('<64I',card[start:start+256]))
 save_changes.append(dict(record=start,changes=delta))
post_story_card=hashlib.sha256(card).hexdigest()
stub=drv.rt(bag1_fever.STUB,132)
disc=drv.EXE[0x800+bag1_fever.STUB-0x80010000:0x800+bag1_fever.STUB-0x80010000+132]
assert stub==disc,'Fever stub differs after native autosave/ending'
story=dict(results,route_nodes=sorted({r['route_node'] for r in rows}),
 saved_preferences_preserved=True,native_route_clear_changes=save_changes,
 ending_timer_range=[min(r['ending_timer'] for r in ending),max(r['ending_timer'] for r in ending)],
 final_state=rows[-1]['state'],fever_stub_address=hex(bag1_fever.STUB),runtime_stub_matches_disc=True,
 save_backup_signature=drv.rt(0x80052D78,16).hex())
(folder/'completion.json').write_text(json.dumps(story,indent=2)+'\n')
print('PASS full canonical-candidate Kitty campaign, autosave, Fever and ending',flush=True)
os.environ['VS_PROBE_NAME']='final_candidate_vs_mix'
if os.environ.get('FINAL_REUSE_COMPLETED_VS')!='1':
 runpy.run_path(str(HERE/'vs_mix_long_probe.py'),run_name='__main__')
vs=json.loads((HERE/'final_candidate_vs_mix/results.json').read_text())
assert not vs['input_markers_from_arrows'] and vs['attack_samples']>0 and vs['memory_card_unchanged']
assert vs['disc_sha256']==results['disc_sha256']
print('PASS canonical-candidate real VS attacks and P2 Mix direction probe',flush=True)
os.environ['HUD_SECONDS']='85'
sys.argv=[str(HERE/'verify_hud.py'),'debug']
runpy.run_path(str(HERE/'verify_hud.py'),run_name='__main__')
hud=json.loads((HERE/'runtime_candidate_debug/results.json').read_text())
assert all(c['ok'] for c in hud['checks']),hud
assert [0,'finisher'] in hud['observed_states'] and [1,'finisher'] in hud['observed_states'],hud['observed_states']
print('PASS canonical-candidate Debug loading and both finisher bars',flush=True)
os.environ['SOLO_PROBE_NAME']='final_candidate_solo_fade'
runpy.run_path(str(HERE/'solo_fade_probe.py'),run_name='__main__')
solo=json.loads((HERE/'final_candidate_solo_fade/results.json').read_text())
assert solo['memory_card_unchanged']
from vs_setup import prepare,shot
prepare(p1=7,p2=20,mode2=0,start_clock=680,stage=16)
shot('final_candidate_ready',HERE)
receipt=json.loads((drv.CUE.parent/'BUILD.json').read_text())
assert Path(drv.call('get_disc_info')['media_path'])==drv.CUE
assert drv.call('get_memory_card_info',slot=0)['valid']
report=dict(cue=str(drv.CUE),endpoint=drv.URL,disc_sha256=receipt['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==initial_card,
 initial_card_sha256=initial_card,post_story_card_sha256=post_story_card,
 remaining_checks_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==post_story_card,
 card_sha256=hashlib.sha256(CARD.read_bytes()).hexdigest(),
 story=story,vs=vs,hud=hud,solo=solo,status=drv.call('get_status'))
assert report['remaining_checks_card_unchanged']
(HERE/'FINAL_RUNTIME.json').write_text(json.dumps(report,indent=2)+'\n')
print('PASS final candidate union; left paused on Kitty versus Pinky',flush=True)
