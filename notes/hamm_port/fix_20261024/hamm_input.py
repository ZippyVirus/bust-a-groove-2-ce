"""Play Hamm's displayed commands with real controller input and log the burger attack.

Derived from notes/frida_port_research/input_validation.py. Requires a
cold-booted match with Hamm as P1 (either costume). Breakpoints only decide
when genuine presses are sent: no RAM writes. R1 replaces the final button on
the first eligible bar of each both-dance section while attack stock remains.

    python notes/hamm_port/fix_20261024/hamm_input.py [last_beat] [name]
"""
import json, struct, sys, time
from pathlib import Path
sys.path.insert(0, 'tools')
from duckstation_http import NativeMCP

OUT = Path('notes/hamm_port/fix_20261024')
BUTTONS = {0x10: 'Triangle', 0x20: 'Circle', 0x40: 'Cross', 0x80: 'Square', 0x1000: 'Up', 0x2000: 'Right',
           0x4000: 'Down', 0x8000: 'Left', 8: 'R1', 4: 'L1', 2: 'R2', 1: 'L2'}
BEAT = 0x8009A38C
ATTACK = 0x801CF800                 # hamm_attack, P1 (tools/hamm_burger.py plan)
BAR_TIMING = '--bar' in sys.argv     # Practice: bars need not start on multiples of 4
if BAR_TIMING: sys.argv.remove('--bar')
STATE = 0x801CF8E4                  # burger state struct B (P1; 'B' in the linked ELF)


def play(limit, name):
    log, events = [], []
    with NativeMCP(timeout=60) as client:
        def call(n, **a):
            r = client.call(n, a)
            if r.get('isError'): raise RuntimeError(r)
            t = r['content'][0]['text']
            try: return json.loads(t)
            except Exception: return t
        import relayout
        exe = (Path(__file__).resolve().parents[3] / 'BAG2_build/candidate/files/SLUS_011.59').read_bytes()
        raw = lambda a, n: bytes.fromhex(call('read_memory', address=hex(relayout.linked(a, exe)), size=n)['data'])
        val = lambda a, n=4: int.from_bytes(raw(a, n), 'little')
        # Runtime pointers (already relinked values): read without translating.
        rraw = lambda a, n: bytes.fromhex(call('read_memory', address=hex(a), size=n)['data'])
        rval = lambda a, n=4: int.from_bytes(rraw(a, n), 'little')
        def frames(n):
            for _ in range(n): call('frame_step')
        def press(mask, n=2):
            bs = [b for bit, b in BUTTONS.items() if mask & bit]
            for b in bs: call('press_button', button=b)
            frames(n)
            for b in bs: call('release_button', button=b)
            frames(2)
        def command():
            cid = val(0x8005FC1A, 2); cfg = val(0x8005E6A6, 1)
            table = val((0x8004EDCC if cid < 50 else 0x8004F00C) + cfg * 8)
            ptr = rval(table + (cid if cid < 50 else cid - 50) * 4)
            masks = []
            for i in range(16):
                m = rval(ptr + i * 2, 2)
                if not m: return cid, masks[::-1]
                masks.append(m)
            raise RuntimeError('unterminated command')
        def burger():
            b = raw(STATE, 64)
            pos = struct.unpack_from('<3i', b, 0); scale = struct.unpack_from('<3i', b, 24)
            hit = struct.unpack_from('<i', b, 52)[0]
            return dict(pos=pos, scale=scale, hit=hit, motion=b[60], active=b[61], hits=b[63])
        def opponent():
            o = val(0x80060E38)
            return dict(y_squash=struct.unpack('<h', rraw(o + 0x1544, 2))[0],
                        z_scale=rval(o + 0x14EC), z_base=rval(o + 0x151C), clip=rval(o + 0x154C),
                        side=raw(0x8005FC18 + 0x32 + 0x20, 0x12).hex())
        call('set_speed', speed=2)
        for b in BUTTONS.values(): call('release_button', button=b)
        call('breakpoint', action='clear')
        call('breakpoint', action='add', type='execute', address=hex(BEAT))
        call('breakpoint', action='add', type='execute', address=hex(ATTACK))
        if call('get_status')['state'] == 'paused': call('continue')
        last, attacked_section, deadline = -1, -1, time.monotonic() + 40
        while time.monotonic() < deadline:
            if call('get_status')['state'] != 'paused':
                time.sleep(.02); continue
            regs = call('read_registers'); pc = int(regs['pc'], 16)
            if pc == ATTACK:
                e = dict(value=int(regs['a1'], 16), duration=int(regs['a2'], 16), clock=val(0x8008A354),
                         clip=rval(val(0x80060E30) + 0x154C))
                events.append(e); print('attack event', e, flush=True)
                (OUT / (name + '_events.json')).write_text(json.dumps(events, indent=1))
                call('step_into'); call('continue'); continue
            if pc != BEAT:
                call('continue'); continue
            beat = int(regs['v0'], 16) & 0xFFFF
            call('step_into'); frames(1)
            cid, masks = command()
            section = val(0x8005FB4A, 1); stock = val(0x8005FC33, 1); left = struct.unpack('<h', raw(0x8005FB48, 2))[0]
            bar = val(0x8005FB74, 2)      # first beat index of the current bar
            phase = (beat - bar) % 4 if BAR_TIMING else beat % 4
            if phase == 1 and masks:
                for m in masks[:-1]: press(m)
            if phase == 0 and masks:
                if section == 3 and stock and left > 4 and attacked_section != val(0x8005FB74, 2) // 64:
                    attacked_section = val(0x8005FB74, 2) // 64
                    print('R1 at beat', beat, flush=True); press(8, 7)
                else:
                    press(masks[-1], 7)
            row = dict(beat=beat, clock=val(0x8008A354), cid=cid, section=section, stock=stock,
                       scores=struct.unpack('<2I', raw(0x8005FBE8, 8)), burger=burger(), opponent=opponent())
            log.append(row)
            (OUT / (name + '.json')).write_text(json.dumps(log, indent=1))
            if row['burger']['active'] or row['opponent']['y_squash'] != 0x1000 \
                    or row['opponent']['z_scale'] != row['opponent']['z_base']:
                print(row, flush=True)
                call('take_screenshot', path=str((OUT / f'{name}_{beat:03}.png').resolve()))
                for k in range(3):          # extra samples between beats while it plays
                    frames(8)
                    row2 = dict(beat=beat, sub=k, burger=burger(), opponent=opponent())
                    log.append(row2)
                    call('take_screenshot', path=str((OUT / f'{name}_{beat:03}_{k}.png').resolve()))
            elif beat % 16 == 3:
                print(row, flush=True)
                call('take_screenshot', path=str((OUT / f'{name}_stage_{beat:03}.png').resolve()))
            if beat >= limit: break
            if beat == last: raise RuntimeError('beat did not advance')
            last = beat
            call('continue'); deadline = time.monotonic() + 15
        call('breakpoint', action='clear')
        call('continue')
    return log


if __name__ == '__main__':
    play(int(sys.argv[1]) if len(sys.argv) > 1 else 120, sys.argv[2] if len(sys.argv) > 2 else 'hamm_input')
