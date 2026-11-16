"""What plays at the end of her song and through Fever Time (user question 2026-11-10: "ensure Bi-O's ending is not at the
end of Fever time"). Debug match, P1 Shorty (1G) 03 CPU 100 v CPU Comet on stage 21 (demo control), P1's score raised in
RAM so the match ends in a win with Fever. From beat 200 on, about 10 samples a second until the match is left: state,
g_XaTrack 8008A350, g_XaElapsed 8008A354, g_XaFlags 8008A348, the CD position, the Fever flags. Every CD position is
mapped to its disc file; a position outside the playing track's file while a track plays is a spill.
argv[1] = jp runs the JP song (track 203). Read-only on the card (the JP choice is made in RAM)."""
import sys, time, struct, json, bisect
JP = len(sys.argv) > 1 and sys.argv[1] == 'jp'
sys.argv = [sys.argv[0], 'noop']
import shorty_rt as T
from shorty_rt import *            # noqa

def disc_files():
    out = []
    def walk(path):
        r = call('list_disc_files', path=path)
        for e in r['entries']:
            if e.get('is_directory'):
                if e['name'] not in ('.', '..'):
                    walk(path.rstrip('/') + '/' + e['name'])
            else:
                out.append((e['lba'], e['lba'] + e['sectors'], e['name']))
    walk('/')
    return sorted(out)

if JP:
    _boot = T.boot
    def boot_jp(**k):                 # the JP choice in RAM right after the cold boot (g_Save+0x3B bit 1), no card save
        _boot(**k)
        v = rt(T.SAVE_BITS, 1)[0]
        call('write_memory', address=hex(T.SAVE_BITS), data=bytes([v | T.JP_BIT]).hex())
    T.boot = boot_jp
T.start_debug_match(cpu=100)
write(0x8005E6A4, bytes(2))
FILES = disc_files()
starts = [f[0] for f in FILES]
def where(lba):
    i = bisect.bisect_right(starts, lba) - 1
    if i >= 0 and FILES[i][0] <= lba < FILES[i][1]:
        return FILES[i][2], lba - FILES[i][0]
    return None, lba
print('files', [f for f in FILES if 'BUST2E22' in f[2] or 'BUST2E23' in f[2] or 'BUST2_03' in f[2]], flush=True)
end = time.monotonic() + 90
while time.monotonic() < end and not wait_beat(16, 5):
    pass
print('track at beat 16:', read(0x8008A350, 2), flush=True)
write(0x8005FBE8, struct.pack('<i', 30000))           # P1 far ahead: a win with Fever
def frozen():
    """The game stopped making frames (2026-11-10: a `break` in 8002AA5C left it in the BIOS exception loop)."""
    a = call('get_status')['internal_frame_number']; time.sleep(1.5)
    return call('get_status')['internal_frame_number'] == a

limit = time.monotonic() + 150
while not wait_beat(200, 10):
    if read(STATE) not in (15, 19) or time.monotonic() > limit or frozen():
        break
if frozen():
    cop0 = call('get_cop0_state')
    T.check('fever end: the match runs (no CPU exception)', False, beat=read(0x8005F7C0, 2), epc=cop0.get('EPC'),
            cause=cop0.get('cause', {}).get('Excode_name'), companion=rt(read(0x80060E34, 4), 8).hex())
    raise SystemExit('the game froze')
log = []; t0 = time.time(); last = None; shots = 0
while time.time() - t0 < 260:
    st = read(STATE)
    tr = read(0x8008A350, 2); el = read(0x8008A354, 4); fl = read(0x8008A348, 2)
    lba = call('get_cdrom_state')['current_lba']
    f, off = where(lba)
    row = dict(t=round(time.time() - t0, 2), state=st, track=tr, elapsed=el, flags=fl, lba=lba, file=f, off=off,
               beat=read(0x8005F7C0, 2), fever=read(0x8005FBB0, 1), fstart=read(0x8005FC81, 1))
    log.append(row)
    row['columbo'] = rt(read(0x80060E34, 4), 1)[0] if read(0x80060E34, 4) else None
    key = (st, tr, f, row['fever'], row['columbo'])
    if key != last:
        print(row, flush=True); last = key
        if shots < 14:
            T.save(f'feverend_{"jp" if JP else "us"}_{shots:02d}'); shots += 1
    if st not in (15, 19) and len(log) > 50 and time.time() - t0 > 20:
        if sum(1 for r in log[-30:] if r['state'] not in (15, 19)) >= 30:
            break
    time.sleep(.07)
T.RESULTS['mode'] = 'feverend_jp' if JP else 'feverend'
T.RESULTS['files'] = [f for f in FILES if f[2].startswith('BUST2')]
T.RESULTS['log'] = log
own = {200: 'BUST2E22.XA', 203: 'BUST2E22.XA', 22: 'BUST2_03.XA'}
spill = [r for r in log if r['track'] != 0xFFFF and r['file'] and r['track'] in own and not r['file'].endswith(own[r['track']])]
tracks = sorted({r['track'] for r in log})
maxel = {t: max(r['elapsed'] for r in log if r['track'] == t) for t in tracks}
T.check('fever end: tracks played', True, tracks=tracks, max_elapsed_frames=maxel)
# Whether the CPU chooses her clip 46 is up to the match (columbo_full.py forces it); what must hold is that the game
# kept running whether or not he was released.
T.check('fever end: the game kept making frames (Columbo released by the CPU: see released_rows)', not frozen(),
        released_rows=sum(1 for r in log if r['columbo'] == 1))
T.check('fever end: Fever ran', any(r['fever'] or r['fstart'] for r in log))
T.check('fever end: the CD never plays outside the playing track\'s file', not spill, spill=spill[:12], count=len(spill))
T.check('fever end: Bi-O\'s backstory (track 201) is never requested', 201 not in tracks, tracks=tracks)
(T.HERE1 / f'{T.RESULTS["mode"]}_results.json').write_text(json.dumps(T.RESULTS, indent=1) + '\n')
bad = [c['name'] for c in T.RESULTS['checks'] if not c['ok']]
print('FAILED:' if bad else 'ALL PASS', bad)
