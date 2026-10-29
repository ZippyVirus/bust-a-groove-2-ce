"""Cold-boot validation; no save states, cheats or RAM/code writes."""
import argparse
import hashlib
import json
from pathlib import Path
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from native_retry import RetryingNativeMCP as NativeMCP

parser = argparse.ArgumentParser()
parser.add_argument('label')
parser.add_argument('--y', type=int, default=44)
parser.add_argument('--profile-age', type=str, default='20')
args = parser.parse_args()
evidence = {'label': args.label, 'save_state_loaded': False, 'ram_or_code_injected': False}
out = ROOT / 'notes/c_source' / (args.label + '.json')

with NativeMCP() as client:
    def call(name, **kwargs):
        result = client.call(name, kwargs)
        if result.get('isError'):
            raise RuntimeError(result)
        return json.loads(result['content'][0]['text'])

    def read(address, size):
        return bytes.fromhex(call('read_memory', address=hex(address), size=size)['data'])

    def integer(address):
        return int.from_bytes(read(address, 4), 'little')

    def tap(button, slot=0):
        call('press_button', slot=slot, button=button, duration_frames=6)
        time.sleep(.35)

    try:
        status = call('get_status')
        if status['state'] != 'shutdown':
            call('shutdown_system', save_resume_state=False)
        cue = ROOT / 'BAG2_build/candidate/BAG2CE_USA.cue'
        evidence['boot'] = call('boot_game', path=str(cue), fast_boot=True, start_paused=True)
        # Intercept the actual C entry reached through the on-disc replacement.
        call('breakpoint', action='add', address='0x800A2600', type='execute')
        call('continue')
        time.sleep(4)
        states = []
        for _ in range(70):
            pause = call('wait_for_pause')
            if pause['status'] == 'paused':
                break
            state = integer(0x8005E7B4)
            states.append(state)
            tap('Cross' if state in (5, 7) else 'Start')
            time.sleep(.3)
        else:
            raise RuntimeError('Did not reach compiled function')
        evidence['menu_states'] = states
        regs = call('read_registers', group='gpr')
        evidence['entry_registers'] = regs
        evidence['entry_pause'] = pause
        if int(pause['pc'], 16) != 0x800A2600:
            raise RuntimeError('Unexpected pause PC')
        receipt = json.loads((ROOT / 'BAG2_build/candidate/BUILD.json').read_text())
        evidence['build'] = receipt
        regions = receipt['c_source']['functions']['regions']
        for name, region in regions.items():
            if region['component'] == 'Title and Options':
                continue  # Unloaded overlay. Verified separately by options_runtime.py.
            expected = bytes.fromhex(region['bytes'])
            actual = read(int(region['address'], 16), len(expected))
            if actual != expected:
                raise RuntimeError('Mounted disc code differs: ' + name)
        evidence['all_loaded_select_code_regions_match_disc_receipt'] = True
        call('breakpoint', action='remove', address='0x800A2600', type='execute')
        call('step_out')
        for _ in range(40):
            pause = call('wait_for_pause')
            if pause['status'] == 'paused':
                break
            time.sleep(.05)
        else:
            raise RuntimeError('Compiled function did not return')
        evidence['return_instruction_registers'] = call('read_registers', group='gpr')
        # Native step_out stops ON jr ra. Execute it and its delay slot before
        # asserting the C result and preserved o32 registers at the caller.
        call('step_into')
        call('step_into')
        returned = call('read_registers', group='gpr')
        evidence['return_registers'] = returned
        if int(returned['pc'], 16) != int(regs['ra'], 16) or int(returned['v0'],16) != 1:
            raise RuntimeError('Compiled C did not return 1 to its original caller')
        for register in ['sp', 'gp', 'fp', *['s' + str(i) for i in range(8)]]:
            if returned[register] != regs[register]:
                raise RuntimeError('Callee-saved register changed: ' + register)
        evidence['o32_return_and_callee_saved_registers_verified'] = True
        origin = read(0x80097000, 4)
        evidence['origin_at_return'] = dict(x=int.from_bytes(origin[:2], 'little', signed=True),
                                           y=int.from_bytes(origin[2:], 'little', signed=True))
        if evidence['origin_at_return']['y'] != args.y:
            raise RuntimeError('C body effect did not match expected Y')
        call('continue')
        time.sleep(2)
        call('pause')
        evidence['roster'] = dict(state=integer(0x8005E7B4), game_type=int.from_bytes(read(0x8005E6A4,2),'little'),
                                  cursor=read(0x80096EFC, 64).hex(), group=read(0x80097000, 684).hex())
        evidence['profile_age_text'] = read(0x80096F94,8).split(b'\0')[0].decode('ascii')
        evidence['profile_table_age'] = int.from_bytes(read(0x800A3001,1),'little',signed=True)
        if evidence['profile_age_text'] != args.profile_age:
            raise RuntimeError('Compiled profile function did not produce expected age text')
        evidence['card'] = call('get_memory_card_info', slot=0)
        evidence['disc'] = call('get_disc_info')
        screenshot = ROOT / 'notes/c_source' / (args.label + '.png')
        evidence['screenshot'] = call('take_screenshot', path=str(screenshot))
        evidence['pass'] = evidence['roster']['state'] == 13 and evidence['card']['valid']
        print(json.dumps({k: evidence[k] for k in ('pass', 'origin_at_return', 'roster')}, indent=2))
    finally:
        out.write_text(json.dumps(evidence, indent=2) + '\n')
        print('Evidence:', out)
