"""Leave the authorized primary runtime on the tested candidate, both human sides."""
import os,json,hashlib
os.environ['BAG2CE_CANDIDATE']='C:/Bust a Groove 2 CE/BAG2_build/candidate'
from vs_setup import *
folder=Path(__file__).parent
prepare(p1=7,p2=20,mode2=0,start_clock=680,stage=16,p1_cpu=255,p2_cpu=255)
assert raw(0x8008A318,2)==bytes((7,21))
assert Path(call('get_disc_info')['media_path'])==drv.CUE
assert raw(0x800527FC,2)==bytes((255,255))
assert call('get_memory_card_info',slot=0)['valid']
shot('final_candidate_ready',folder)
report=dict(cue=str(drv.CUE),endpoint=drv.URL,status=call('get_status'),
    packed=raw(0x8008A318,2).hex(),debug_cpu_overrides=raw(0x800527FC,2).hex(),
    disc_sha256=json.loads((drv.CUE.parent/'BUILD.json').read_text())['BAG2CE_USA.bin'],
    card_sha256=hashlib.sha256(Path('C:/Bust a Groove 2 CE/BAG2_build/memorycards/BAG2CE.mcd').read_bytes()).hexdigest())
(folder/'FINAL_EMULATOR.json').write_text(json.dumps(report,indent=2)+'\n')
print('Verified candidate ready, both human controllers, paused',flush=True)
