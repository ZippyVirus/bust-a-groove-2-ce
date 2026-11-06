"""Run the completed Gas-O handoff's native portrait checks on the combined candidate."""
import os,runpy,hashlib,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
OUT=HERE/'final_gaso_art';OUT.mkdir(exist_ok=True)
os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2346/mcp'
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
os.environ['GASO_ART_OUTPUT']=str(OUT)
import runtime_http;runtime_http.install()
CARD=Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd')
before=hashlib.sha256(CARD.read_bytes()).hexdigest()
runpy.run_path(str(HERE.parent/'gaso_art_20261103/runtime_check.py'),run_name='__main__')
import drv
drv.call('pause')
r=json.loads((OUT/'runtime_results.json').read_text())
assert len(r['checks'])==12 and Path(r['image'])==drv.CUE
r.update(disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
 memory_card_unchanged=hashlib.sha256(CARD.read_bytes()).hexdigest()==before)
assert r['memory_card_unchanged']
(OUT/'results.json').write_text(json.dumps(r,indent=2)+'\n')
print('PASS12 combined-candidate Gas-O portrait/native VRAM checks',flush=True)
