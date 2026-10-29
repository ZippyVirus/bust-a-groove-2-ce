"""Cold-boot check that the mounted candidate unpacks the CE Options Pages component as built.

Compares RAM at the payload's load address with the candidate disc's decoded stream and
records the loader flag and a screenshot of the Options main list. No RAM writes or states.
Usage: packed_payload_runtime.py <label>  (writes packed_payload_<label>.json/.png)
"""
import hashlib
import json
from pathlib import Path
import sys
import time
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from native_retry import RetryingNativeMCP
import ce_ghidra

label = sys.argv[1]
manifest = json.loads(ce_ghidra.MANIFEST.read_text())
component = next(c for c in manifest['components'] if c['name'] == 'CE Options Pages')
disc = (ROOT/'BAG2_build/candidate/files/BUST2.BIN').read_bytes()
expected = ce_ghidra.read_packed(disc, component['locator'])
load = int(component['locator']['load'], 16)
card = ROOT/'BAG2_build/memorycards/BAG2CE.mcd'
evidence = dict(label=label, save_states_loaded=False, ram_writes=False,
                candidate_bin=hashlib.sha256((ROOT/'BAG2_build/candidate/BAG2CE_USA.bin').read_bytes()).hexdigest(),
                expected_payload_sha256=hashlib.sha256(expected).hexdigest(),
                baseline_sha256=component['baseline_sha256'],
                card_before=hashlib.sha256(card.read_bytes()).hexdigest())
with RetryingNativeMCP() as client:
    def call(name, **args):
        response = client.call(name, args)
        if response.get('isError'): raise RuntimeError(response)
        return json.loads(response['content'][0]['text'])
    def read(address, size):
        out = b''
        while size:
            n = min(size, 1024)
            out += bytes.fromhex(call('read_memory', address=hex(address), size=n)['data'])
            address += n; size -= n
        return out
    def num(address, size=4): return int.from_bytes(read(address, size), 'little')
    def tap(button, wait=.3):
        call('press_button', button=button, slot=0, duration_frames=6); time.sleep(wait)
    if call('get_status')['state'] != 'shutdown': call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(ROOT/'BAG2_build/candidate/BAG2CE_USA.cue'), fast_boot=True)
    for _ in range(30):
        if num(0x8005E7B4) == 7: break
        tap('Start', .7)
    assert num(0x8005E7B4) == 7
    time.sleep(1); tap('Up'); tap('Cross', 1.5)
    for _ in range(70):
        if num(0x8005E7B4) == 21: break
        time.sleep(.1)
    assert num(0x8005E7B4) == 21
    time.sleep(.8); call('pause')
    actual = read(load, len(expected))
    evidence['game_state'] = 21
    evidence['loader_flag'] = num(load-4)
    evidence['ram_payload_sha256'] = hashlib.sha256(actual).hexdigest()
    evidence['ram_matches_disc_stream'] = actual == expected
    evidence['ram_differs_from_baseline_at'] = [i for i, (a, b) in enumerate(zip(actual, Path(component['baseline']).read_bytes())) if a != b]
    shot = ROOT/f'notes/c_source/packed_payload_{label}.png'
    call('take_screenshot', path=str(shot))
    evidence['screenshot'] = shot.name
    call('shutdown_system', save_resume_state=False)
evidence['card_after'] = hashlib.sha256(card.read_bytes()).hexdigest()
(ROOT/f'notes/c_source/packed_payload_{label}.json').write_text(json.dumps(evidence, indent=1)+'\n')
print(json.dumps(evidence, indent=1))
assert evidence['ram_matches_disc_stream'] and evidence['loader_flag'] == 1
assert evidence['card_before'] == evidence['card_after']
