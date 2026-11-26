"""Mid-song hang hunt (NEW CE 2026-11-25: disc ac froze at beat 160 of 280 in Mesh_TransformVertices with a corrupt
mesh, VERSUS Heat (idle player) v Kitty-N (CPU 100)). Cold boot, the same match, then once per second: DuckStation's
internal frame counter, beat, both sides' CombatSide kd_bars / status, MatchSide recover / sitout / attack state /
power / last attacker and the reaction clip. Stops at the song end or when the internal frame counter stalls for 3 s
(a hang): then COP0 and the last 15 samples are written to hang_probe.json.
    python hang_probe.py [P1 P2]      (select objects; default 0 7)"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import trap_probe as T
drv = T.drv
MS = 0x8005FC18
args = [a for a in sys.argv[1:] if not a.startswith('--')][:2]
p1, p2 = (int(args[0]), int(args[1])) if len(args) > 1 else (0, 7)


def say(*a):
    print(time.strftime('%H:%M:%S'), *a, flush=True)


def sample():
    st = drv.call('get_status')
    side = lambda s: dict(kd=drv.read(T.COMBAT + 16 * s + 9, 1), status=drv.read(T.COMBAT + 16 * s + 10, 1),
                          recover=drv.read(MS + s * 0x32 + 0x26, 2, True), sitout=drv.read(MS + s * 0x32 + 0x28, 2, True),
                          att_state=drv.read(MS + s * 0x32 + 0x2C, 1), att_power=drv.read(MS + s * 0x32 + 0x26, 1),
                          last_attacker=drv.read(MS + s * 0x32 + 0x2F, 1), cmd=drv.read(MS + s * 0x32 + 0x02, 2),
                          streak=drv.read(MS + s * 0x32 + 0x16, 2, True), last=drv.read(MS + s * 0x32 + 0x18, 2, True),
                          level=drv.read(MS + s * 0x32 + 0x1C, 2))
    return dict(t=time.strftime('%H:%M:%S'), internal=st.get('internal_frame_number'), step=drv.read(0x8005E7BC, 4),
                draw=(drv.read(0x8005FBC5, 1), drv.read(0x8005FBF4, 1), list(drv.rt(0x8005FBDC, 2))),
                beat=drv.read(0x8005F7C0, 2), p1=side(0), p2=side(1))


say(f'VS objects {p1} (idle player) v {p2} (CPU 100)')
T.harness_match(p1, p2, [100 if '--cpu1' in sys.argv else None, 100]); T.wait_dancing()
if '--force-draw' in sys.argv:                          # the draw opens on 1 lit lamp (CE_GrooveOpenLamps, a data byte)
    drv.call('write_memory', address=hex(T.SYM['CE_GrooveOpenLamps']), data='01'); say('draw forced open on 1 lamp')
if '--winner' in sys.argv:          # 2026-11-25: Groove_OddsP1 patched in RAM: jr ra; addiu v0, zero, 256 (P1) / 0 (P2)
    won = int(sys.argv[sys.argv.index('--winner') + 1])
    word = 0x24020100 if won == 1 else 0x24020000
    drv.call('write_memory', address=hex(T.SYM['Groove_OddsP1']),
             data=(0x03E00008).to_bytes(4, 'little').hex() + word.to_bytes(4, 'little').hex())
    say('draw winner forced: P%d' % won)
WATCH = {'ext_code': (0x801FA000, 0x1C00), 'ext_tail': (0x801FC000, 0x2000), 'guard': (0x801F9000, 0x1000),
         'arena_rec': (0x8009F800, 0x100)}       # extension code (code_and_rodata 7276 B), its zero tail, guard band
base = {k: drv.rt(a, n) for k, (a, n) in WATCH.items()} if '--watch' in sys.argv else {}
changed = {}


def watch(s):
    """--watch (2026-11-25): the first sample at which each region differs from its snapshot taken once dancing."""
    for k, (a, n) in WATCH.items():
        if k in changed:
            continue
        now = drv.rt(a, n)
        if now != base[k]:
            offs = [i for i in range(0, n, 4) if now[i:i + 4] != base[k][i:i + 4]]
            changed[k] = dict(beat=s['beat'], t=s['t'], draw=s['draw'], words=len(offs),
                              first=[(hex(a + i), base[k][i:i + 4].hex(), now[i:i + 4].hex()) for i in offs[:12]],
                              last=hex(a + offs[-1]))
            say('CHANGED', k, changed[k]['beat'], changed[k]['words'], 'words, first', changed[k]['first'][:3])


if '--bp' in sys.argv:              # 2026-11-25: CPU write breakpoint on the arena word the hangs overwrote
    BP = int(sys.argv[sys.argv.index('--bp') + 1], 16)
    drv.call('breakpoint', action='clear')
    drv.call('breakpoint', action='add', type='write', address=hex(BP))
    say('write breakpoint at', hex(BP))
log, last_int, stalled_since, verdict = [], None, None, None
end = time.monotonic() + 420
while time.monotonic() < end:
    s = sample(); log.append(s)
    if base:
        watch(s)
    if s['internal'] == last_int:
        stalled_since = stalled_since or time.monotonic()
        if time.monotonic() - stalled_since > 3:
            c = drv.call('get_cop0_state')
            verdict = dict(hang=True, beat=s['beat'], cause=c['cause']['Excode_name'], epc=c['EPC'])
            try:                                        # 2026-11-25: who called it (registers, stack, caller code)
                regs = drv.call('read_registers', group='gpr')
                verdict['regs'] = regs
                g = {k: int(v, 16) for k, v in regs.items() if isinstance(v, str) and v.startswith('0x')}
                sp, ra = g.get('sp', 0), g.get('ra', 0)
                verdict['stack'] = drv.rt(sp, 0x200).hex() if 0x80000000 <= sp < 0x80200000 else None
                verdict['ra_code'] = drv.call('disassemble', address=hex(ra - 0x40), count=24) if ra else None
                pc = g.get('pc', 0)
                verdict['pc_code'] = drv.call('disassemble', address=hex(pc - 0x30), count=20) if pc else None
                if '--bp' in sys.argv:
                    verdict['breakpoints'] = drv.call('breakpoint', action='list')
            except Exception as exc:                    # keep the verdict even when a read fails
                verdict['capture_error'] = repr(exc)
            break
    else:
        stalled_since = None
    last_int = s['internal']
    if s['step'] >= 4:
        verdict = dict(hang=False, song_end=True, beat=s['beat'])
        break
    if len(log) % 5 == 0:
        say('beat', s['beat'], 'p1', s['p1'], 'p2', s['p2'])
    time.sleep(1)
out = dict(verdict=verdict or dict(hang=False, timeout=True), last=log[-15:], p1=p1, p2=p2, changed=changed)
(HERE / 'hang_probe.json').write_text(json.dumps(out, indent=1))
say('verdict', out['verdict'])
