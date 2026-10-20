"""Play the displayed commands through native DuckStation controller inputs.

Requires a cold-booted match paused at the beat-store breakpoint. Never writes
scores, gamepad RAM, command results, or dance state. Breakpoints only control
when genuine controller presses are sent.
"""
import json
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, 'tools')
from duckstation_http import NativeMCP
import frida_fx
from frida_extasm import ExtAssembler
_fx = ExtAssembler(0x801CC510 + frida_fx.OFF_FX)
_fx.add(frida_fx.source())
WOLF_PROJECT = _fx.base + 4 * _fx.lines.index("addu s3, v0, zero")
WOLF_RETURN = _fx.labels["dr_ret"]
WOLF_BREAKS = tuple(hex(pc) for pc in (WOLF_PROJECT, WOLF_RETURN))

OUT = Path('notes/frida_port_research')
BUTTONS = {0x10:'Triangle',0x20:'Circle',0x40:'Cross',0x80:'Square',
           0x1000:'Up',0x2000:'Right',0x4000:'Down',0x8000:'Left',
           8:'R1',4:'L1',2:'R2',1:'L2'}
BP = '0x8009a38c'


def save_trace(path, data):
    # Windows indexers occasionally hold an open trace during a rapid update.
    for attempt in range(5):
        try:
            path.write_text(json.dumps(data, indent=1))
            return
        except OSError:
            if attempt == 4:
                raise
            time.sleep(.05)


def play(limit=264, name='input_run', attack=0):
    log = []
    sounds = []
    wolf_trace = []
    fx = frida_fx.build(0x801CC510)[1]['st']
    with NativeMCP() as client:
        def call(n, **args):
            r = client.call(n, args)
            if r.get('isError'):
                raise RuntimeError(r)
            return json.loads(r['content'][0]['text'])
        def raw(addr, n):
            return bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data'])
        def value(addr, n=4):
            return int.from_bytes(raw(addr, n), 'little')
        frida_p1 = value(0x8008A318,1) in (0x40, 0x60)
        wolf_breaks = WOLF_BREAKS if frida_p1 else ()
        def frames(n):
            call('breakpoint',action='disable',type='execute',address='0x8002d050')
            for pc in wolf_breaks:
                call('breakpoint',action='disable',type='execute',address=pc)
            for _ in range(n):
                call('frame_step')
            call('breakpoint',action='enable',type='execute',address='0x8002d050')
            if len(wolf_trace)<24:
                for pc in wolf_breaks:
                    call('breakpoint',action='enable',type='execute',address=pc)
        def press(mask, n=2):
            buttons = [b for bit,b in BUTTONS.items() if mask & bit]
            for b in buttons:
                call('press_button', button=b)
            frames(n)
            for b in buttons:
                call('release_button', button=b)
            frames(2)
        def command():
            cid = value(0x8005FC1A, 2)
            char = value(0x8008A318, 1) & 31
            cfg = value(0x8005E6A6, 1)
            table = value((0x8004EDCC if cid < 50 else 0x8004F00C)+char*32+cfg*8)
            if not 0x801CC510 <= table < 0x801D3B64:
                raise RuntimeError(('command table', hex(table), cid, cfg))
            ptr = value(table+(cid if cid < 50 else cid-50)*4)
            masks = []
            for i in range(16):
                m = value(ptr+i*2, 2)
                if not m:
                    return cid, masks[::-1]
                masks.append(m)
            raise RuntimeError('unterminated command')
        call('set_speed', speed=2)
        call('breakpoint',action='add',type='execute',address='0x8002d050')
        for pc in wolf_breaks:
            call('breakpoint',action='add',type='execute',address=pc)
        for b in BUTTONS.values():
            call('release_button', button=b)
        if int(call('read_registers')['pc'],16) != int(BP,16):
            call('continue')
        deadline = time.monotonic()+30
        last = -1
        while time.monotonic() < deadline:
            if call('get_status')['state'] != 'paused':
                time.sleep(.02)
                continue
            regs = call('read_registers')
            if int(regs['pc'],16) in (WOLF_PROJECT,WOLF_RETURN):
                wolf_trace.append({'registers':regs,'clock':value(0x8008A354),
                                   'wolf':raw(fx,0x58).hex(),
                                   'texture':raw(value(0x800548CC),0x90).hex(),
                                   'packet':raw(int(regs['s0'],16),0x34).hex()})
                save_trace(OUT/(name+'_wolf_trace.json'), wolf_trace)
                call('step_into')
                if len(wolf_trace)>=24:
                    for pc in wolf_breaks:
                        call('breakpoint',action='disable',type='execute',address=pc)
                call('continue')
                continue
            if int(regs['pc'],16) == 0x8002D050:
                sounds.append({'id':regs['a1'],'pan':int.from_bytes(raw(0x80080676,2),'little',signed=True),
                               'clock':value(0x8008A354),'characters':raw(0x8008A318,2).hex()})
                save_trace(OUT/(name+'_sounds.json'), sounds)
                call('step_into')
                call('continue')
                continue
            if int(regs['pc'],16) != int(BP,16):
                # A previous frame-step can stop at a frame boundary after
                # an intervening breakpoint. Resume to the next beat.
                call('continue')
                time.sleep(.01)
                continue
            beat = int(regs['v0'],16) & 0xFFFF
            call('step_into')
            frames(1)
            cid, masks = command()
            # The store advances the counter to the next index. Its v0=1
            # event is chart beat zero; v0=4 is the first final-button beat.
            if beat % 4 == 1 and masks:
                for m in masks[:-1]:
                    press(m)
            if beat % 4 == 0 and masks:
                press(attack if attack and beat%16==0 else masks[-1], 7)
            chars = [value(0x80060E30+i*8) for i in range(2)]
            row = {'beat':beat,'clock':value(0x8008A354),'cid':cid,'masks':masks,
                   'chart_type':value(0x8005FB4A,1),
                   'scores':struct.unpack('<2I',raw(0x8005FBE8,8)),
                   'positions':[struct.unpack('<3i',raw(p+0x810,12)) for p in chars],
                   'anchors':[struct.unpack('<3i',raw(p+0x14B8,12)) for p in chars],
                   'clips':[value(p+0x154C) for p in chars]}
            row['wolf_mode'] = value(fx+0x4D,1) if frida_p1 else None
            row['wolf_active'] = value(fx+0x4C,1) if frida_p1 else None
            row['attack_stock'] = value(0x8005FC33,1)
            log.append(row)
            save_trace(OUT/(name+'.json'), log)
            if beat%16==3 or beat<5:
                print(row,flush=True)
                call('take_screenshot',path=str((OUT/f'{name}_{beat:03}.png').resolve()))
            elif row['wolf_active']:
                call('take_screenshot',path=str((OUT/f'{name}_wolf_{beat:03}.png').resolve()))
            if beat >= limit:
                break
            if beat == last:
                raise RuntimeError('beat did not advance')
            last = beat
            call('continue')
            deadline = time.monotonic()+10
        return log


if __name__ == '__main__':
    play(int(sys.argv[1]) if len(sys.argv)>1 else 64,
         sys.argv[2] if len(sys.argv)>2 else 'input_run',
         int(sys.argv[3],0) if len(sys.argv)>3 else 0)
