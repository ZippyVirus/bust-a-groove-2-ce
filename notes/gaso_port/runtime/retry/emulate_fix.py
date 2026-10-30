"""Run the FIXED camera.c on the current candidate by replacing Gas-O's camera C in RAM (a probe).

    python emulate_fix.py [--early TICKS] [--stock] [--tag NAME]

camera_sizes.py compiles camera.c for Gas-O's stage at its candidate address (out/build/gaso_*);
the same for the ff36e10 camera.c into OLD_BUILD. Both blobs are relinked here exactly as the build
relinks overlay code (tools/relayout.py flows/relink against the candidate's pre-link executable).
At the first FridaCamera_Update call of a cold-booted Debug match on ring slot 15, the RAM bytes
must equal the relinked OLD blob (proves the relink reproduces the shipped code); then the relinked
NEW blob is written over it and the director's angle jump retargeted to the new FridaCamera_Angle.
The match is then logged like retry_log.py: first opening, pause (mid-song, or --early once the
camera's intro ticks reach TICKS), RETRY, Retry opening. Writes runs/<tag>.json.
"""
import json, os, struct, sys, time
from pathlib import Path
SELF = Path(__file__).resolve().parent
WT = SELF.parents[3]
sys.path.insert(0, str(SELF))
from retry_log import *          # noqa: F401,F403
sys.path.insert(1, str(WT/'tools'))
import relayout as RL

SCRATCH = Path(os.environ.get('OLD_BUILD', SELF/'out'/'old_build'))
NEW = SELF/'out'/'build'
CANDIDATE = MAIN/'BAG2_build/candidate'
UPDATE, ANGLE_JUMP = 0x801E94F0, 0x801E92AC        # camera_c base, creport['angle'] (stage report)


def relinked(blob, base):
    exe = (CANDIDATE/'prelink/SLUS_011.59').read_bytes()[0x800:]
    prog = RL.Program([('Main Executable', 0x80010000, exe), ('Gas-O camera C', base, blob)], fixes=False)
    flows = [f for f in RL.all_flows(prog) if f.m == 1]       # only the camera C's own references
    bodies, _ = RL.relink(prog, flows, tables=False)
    return bodies['Gas-O camera C'][:len(blob)]


def main():
    args = sys.argv[1:]
    early = int(args[args.index('--early') + 1]) if '--early' in args else None
    stock = '--stock' in args       # control: same steps, shipped camera C left in place
    tag = args[args.index('--tag') + 1] if '--tag' in args else \
        ('stock_gaso' if stock else 'fix_gaso') + (f'_early{early}' if early else '')
    old = relinked((SCRATCH/'gaso_camera.bin').read_bytes(), UPDATE)
    new = relinked((NEW/'gaso_camera.bin').read_bytes(), UPDATE)
    old_angle = int(json.loads((SCRATCH/'gaso_symbols.json').read_text())['FridaCamera_Angle'], 16)
    new_angle = int(json.loads((NEW/'gaso_symbols.json').read_text())['FridaCamera_Angle'], 16)
    extra = STAGES[15][3]
    out = dict(stage='gaso', mode='debug' + ('' if stock else '+ram-fix'), early=early,
               old_bytes=len(old), new_bytes=len(new))
    boot(); debug_stage(15, 21, p1_cpu=80)
    call('breakpoint', action='add', type='execute', address=hex(UPDATE))
    for _ in range(20):
        wait_paused(120)
        if state() == 15:
            break
        call('continue')
    call('breakpoint', action='clear')
    live = rt(UPDATE, len(old))
    out['shipped_equals_relinked_old'] = live == old
    # The build also moves native character tables (relink tables=True, whole program): the shipped
    # code differs from this relink only there (Bag1Stage_ApplyActorScale's 80052C7C -> 8005F200).
    # Carry each such lui/addiu pair over to the new blob, where the same unchanged pair occurs.
    words = lambda b: list(struct.unpack('<%dI' % (len(b) // 4), b))
    o, lv, nw = words(old), words(live), words(new)
    pairs = {(o[i], o[i + 1]): (lv[i], lv[i + 1]) for i in range(len(o) - 1)
             if (o[i], o[i + 1]) != (lv[i], lv[i + 1]) and o[i] >> 26 == 0x0F}
    out['table_pairs'] = {f'{a:08X} {b:08X}': f'{c:08X} {d:08X}' for (a, b), (c, d) in pairs.items()}
    for i in range(len(nw) - 1):
        if (nw[i], nw[i + 1]) in pairs:
            nw[i], nw[i + 1] = pairs[(nw[i], nw[i + 1])]
            out['table_pairs_carried'] = out.get('table_pairs_carried', 0) + 1
    for i in range(len(o) - 1):
        if (o[i], o[i + 1]) in pairs:
            o[i], o[i + 1] = pairs[(o[i], o[i + 1])]
    old, new = struct.pack('<%dI' % len(o), *o), struct.pack('<%dI' % len(nw), *nw)
    out['shipped_equals_relinked_old_with_tables'] = live == old
    jump = struct.unpack('<I', rt(ANGLE_JUMP, 4))[0]
    out['angle_jump_was'] = hex(jump)
    assert live == old, 'relinked old camera C differs from the shipped bytes'
    assert jump == 0x08000000 | (old_angle >> 2) & 0x3FFFFFF, hex(jump)
    if not stock:
        call('write_memory', address=hex(UPDATE), data=new.hex())
        call('write_memory', address=hex(ANGLE_JUMP),
             data=struct.pack('<I', 0x08000000 | (new_angle >> 2) & 0x3FFFFFF).hex())
        assert rt(UPDATE, len(new)) == new
    if early is None:
        out['first_rows'] = log(extra)
        call('continue')
        time.sleep(4)
    else:                           # pause before the first beat, once the intro reached TICKS
        out['first_rows'] = []
        call('continue')
        while pose(extra)['ticks'] < early:
            time.sleep(.02)
    tap('Start', 1.2); shot(f'{tag}_pause', OUT)
    out['paused_rows'] = [pose(extra)]
    call('press_button', button='Cross', slot=0, duration_frames=3)
    call('pause')
    rows = log(extra, limit=60)        # 60 frames after the RETRY press: ~50 into the opening
    shot(f'{tag}_retry60', OUT)
    out['retry_rows'] = rows + log(extra)
    call('continue'); time.sleep(.5)
    (OUT/f'{tag}.json').write_text(json.dumps(out, indent=0))
    print({k: v for k, v in out.items() if not k.endswith('_rows')})


if __name__ == '__main__':
    main()
