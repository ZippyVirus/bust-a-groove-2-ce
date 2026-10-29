"""Continue the restored cold boot through P1 navigation and match loading."""
import json
from pathlib import Path
import sys
import time
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP

evidence = {'save_state_loaded': False, 'ram_or_code_injected': False, 'navigation': []}
with NativeMCP() as client:
    def call(name, **kwargs):
        r = client.call(name, kwargs)
        if r.get('isError'):
            raise RuntimeError(r)
        return json.loads(r['content'][0]['text'])

    def read(address, size=4):
        return bytes.fromhex(call('read_memory', address=hex(address), size=size)['data'])

    def tap(button):
        call('press_button', button=button, duration_frames=6)
        time.sleep(.5)

    try:
        if int.from_bytes(read(0x8005E7B4), 'little') != 13:
            raise RuntimeError('Run function_runtime.py first and leave the roster paused')
        for button, expected in [('Right', 2), ('Down', 10), ('Left', 3), ('Up', 0)]:
            call('continue')
            tap(button)
            call('pause')
            index = read(0x80096F16, 1)[0]
            group = read(0x80097000, 684)
            marked = [i for i in range(24) if group[12 + i * 28 + 25] & 1]
            sample = dict(button=button, expected=expected, index=index, marked=marked)
            evidence['navigation'].append(sample)
            if index != expected or marked != [expected]:
                raise RuntimeError('Cursor navigation/compiled clear/mark failed: ' + str(sample))
        evidence['navigation_pass'] = True
        evidence['roster_screenshot'] = call('take_screenshot', path=str(ROOT / 'notes/c_source/function_navigation.png'))
        call('continue')
        tap('Cross')
        evidence['command_mode_state'] = read(0x80096F1A, 1)[0]
        if evidence['command_mode_state'] != 2:
            raise RuntimeError('Did not enter command mode')
        tap('Cross')
        states = []
        # A bounded smoke test, not a completed song.
        for _ in range(35):
            state = int.from_bytes(read(0x8005E7B4), 'little')
            states.append(state)
            if state not in (13, 33):
                tap('Start')
            time.sleep(.5)
        call('pause')
        evidence['states_after_commit'] = states
        evidence['final_status'] = call('get_status', detail='full')
        evidence['characters'] = read(0x8005FB90, 8).hex()
        evidence['stage'] = read(0x8005FB56, 2).hex()
        evidence['card'] = call('get_memory_card_info')
        evidence['match_screenshot'] = call('take_screenshot', path=str(ROOT / 'notes/c_source/function_match_smoke.png'))
        evidence['left_character_select'] = any(s not in (13, 33) for s in states)
        print(json.dumps(evidence, indent=2))
    finally:
        (ROOT / 'notes/c_source/function_navigation.json').write_text(json.dumps(evidence, indent=2) + '\n')
