"""Start at DEBUG > STAGE SELECT. Verify native sound/fade with execute breakpoints.

Reads actual registers and fade state; no RAM writes or save-state loads.
Removes only breakpoints installed by this script.
"""
import json
from pathlib import Path
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP


def main():
    out = Path(__file__).resolve().parent
    symbols = json.loads((ROOT / 'notes/debug_menu_research/debug_symbols.json').read_text())
    owned = set()
    report = {}
    with NativeMCP() as client:
        def call(name, **args):
            r = client.call(name, args)
            if r.get('isError'):
                raise RuntimeError(r)
            return json.loads(r['content'][0]['text'])

        def read(address, size=4):
            return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(address), size=size)['data']), 'little')

        existing = call('breakpoint', action='list')
        report['existing_breakpoints'] = existing

        def add(pc):
            assert not existing, 'Run without pre-existing breakpoints so results are unambiguous'
            call('breakpoint', action='add', type='execute', address=hex(pc)); owned.add(pc)

        def remove(pc):
            call('breakpoint', action='remove', type='execute', address=hex(pc)); owned.remove(pc)

        def paused():
            deadline = time.monotonic() + 6
            while call('get_status')['state'] != 'paused':
                if time.monotonic() > deadline:
                    raise RuntimeError('Expected execute breakpoint was not reached')
                time.sleep(.025)
            return call('read_registers', group='gpr')

        def register(regs, name):
            return int(regs[name], 16)

        try:
            add(0x8009636C)
            call('press_button', button='Cross', duration_frames=8)
            regs = paused()
            assert register(regs, 'ra') == symbols['launch_stage'] + 16, regs
            report['native_fade_start'] = {'registers': regs, 'frame': call('get_status')['frame_number']}
            remove(0x8009636C)
            add(0x8002D230)
            call('continue')
            regs = paused()
            assert register(regs, 'a0') == 0x201, regs
            assert register(regs, 'ra') == symbols['launch_stage'] + 24, regs
            report['confirmation_sound'] = {'id': '0x201', 'registers': regs}
            remove(0x8002D230)
            add(0x8009630C)
            call('continue')
            fades = []
            for _ in range(25):
                paused()
                fades.append({'alpha': read(0x80191BEC), 'frame': call('get_status')['frame_number']})
                if fades[-1]['alpha'] >= 220:
                    call('take_screenshot', path=str(out / 'transition_midfade.png'))
                    break
                call('continue')
            else:
                raise AssertionError(fades)
            report['fade_samples'] = fades
            remove(0x8009630C)
            complete = symbols['launch_stage_wait'] + 16
            add(complete)
            call('continue'); paused()
            report['fade_complete'] = {'alpha': read(0x80191BEC),
                                       'native_option_page': read(0x80191AB8, 1),
                                       'pending': read(symbols['state'] + 3, 1),
                                       'frame': call('get_status')['frame_number']}
            assert report['fade_complete']['alpha'] >= 252
            assert report['fade_complete']['native_option_page'] == 0
            assert report['fade_complete']['pending'] == 2
            remove(complete)
            call('continue'); time.sleep(4)
            assert read(0x8002ED48, 1) == 2, 'Character select was not armed'
            call('take_screenshot', path=str(out / 'transition_character_select.png'))
            report['character_select_mode'] = 2
            report['status'] = call('get_status', detail='full')
            (out / 'stage_transition_validation.json').write_text(json.dumps(report, indent=2) + '\n')
            print('Verified native confirmation sound 0x201, progressing native fade, and character select after fade completion.')
        finally:
            for pc in list(owned):
                remove(pc)
            if call('get_status')['state'] == 'paused':
                call('continue')


if __name__ == '__main__':
    main()
