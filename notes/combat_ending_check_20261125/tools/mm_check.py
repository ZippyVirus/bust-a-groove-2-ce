"""Runtime checks of a --mode-modules build (NEW CE tool, 2026-11-25). PRIVATE DuckStation only (emu_guard).

python mm_check.py BUILD OUTDIR SCENARIO [args] [--port 2472]
  vs STAGE P1 P2 [--cpu-vs] [--cycles N] [--retry]   N x (select -> VS -> [pause RETRY] -> quit -> select/title)
  demo                                               the attract demo
  practice                                           Practice, then quit
  campaign [--cpu 80] [--rules classic|revised] [--skip] [--minutes 30]   1P game, P1 played by the CPU
  ... [--inject guard|stack] [--diag full|rotate]    write one word into a guard band during the first match and
                                                     count displayed frames until the GFX1 diagnostics see it

Every sample: who owns the module slot (header id), whether the slot equals that module's built image (code and
read-only data), the GFX1 diagnostics (guard/stack hits, stack low-water, draw high-water, frames, checks), the
displayed-frame rate (internal frames / video frames since the last sample), state, and a crash check (pc parked in
the BIOS). Adapted from notes/code_space_20261123/tools/gfx_check.py (extension builds) for module builds.
"""
import argparse, http.client, json, struct, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from duckstation_http import NativeMCP
from emu_guard import require_own
import relayout as R

ap = argparse.ArgumentParser()
ap.add_argument('build'); ap.add_argument('out'); ap.add_argument('scenario'); ap.add_argument('rest', nargs='*')
ap.add_argument('--port', type=int, default=2472)
ap.add_argument('--emu-dir', default=r'C:\workspace\ds_module_slot_b_20261125')
ap.add_argument('--speed', type=float, default=3)
ap.add_argument('--cpu', type=int, default=80); ap.add_argument('--cpu-vs', action='store_true')
ap.add_argument('--rules', choices=('classic', 'revised'))
ap.add_argument('--cycles', type=int, default=1); ap.add_argument('--retry', action='store_true')
ap.add_argument('--skip', action='store_true', help='campaign: L2+Start (completed card) once a match is under way')
ap.add_argument('--minutes', type=float, default=30)
ap.add_argument('--inject', choices=('guard', 'stack'))
ap.add_argument('--break', dest='brk', default='', help='comma list of execute breakpoints armed at the select; hits logged')
ap.add_argument('--match-seconds', type=float, default=40)
a = ap.parse_args()
BUILD = Path(a.build).resolve(); OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
CUE = BUILD / 'BAG2CE_USA.cue'
EXE = (BUILD / 'files/SLUS_011.59').read_bytes()
REC = json.loads((BUILD / 'MODULES_INSTALL.json').read_text()) if (BUILD / 'MODULES_INSTALL.json').exists() else {'modules': []}
SLOT, MAGIC = 0x801FA000, 0x31444F4D
MODS = {}
for m in REC['modules']:
    blob = (BUILD / f'MODULES_{m["id"]}.bin').read_bytes()
    e = m['entry']; boot = struct.unpack_from('<I', blob, e['package_offset'] + 28)[0] * 4
    MODS[m['id']] = dict(image=blob[e['package_offset'] + 32 + boot:], code_end=int(m['code_end'], 16),
                         diag=int(m['diag'], 16))
GFX = MODS.get('GFX1')
_SYMS = json.loads((WT / 'decomp/timing_display/imported.json').read_text())['symbols']
FXMOD = _SYMS['CE_FxMod']; FXTAG = _SYMS.get('CE_FxModTag')                                       # pool (overlay) addresses
FIELDS = ('magic frames band_high guard_hits guard_high stack_hits stack_low image_bad checksum arena_max '
          'arena_over last_buffer checks').split()
GUARD = {'guard': 0x801F9800, 'stack': 0x801FE400}      # inside 801F9000..801FA000 / 801FE000..801FEC00


class KeepAliveMCP(NativeMCP):
    """One persistent HTTP connection (MULTI_LLM_WORKFLOW: reuse connections for high-frequency capture)."""
    def request(self, method, params=None, notification=False):
        payload = {'jsonrpc': '2.0', 'method': method}
        if not notification:
            self.sequence += 1; payload['id'] = self.sequence
        if params is not None:
            payload['params'] = params
        headers = {'Content-Type': 'application/json', 'Accept': 'application/json, text/event-stream'}
        if self.session:
            headers['MCP-Session-Id'] = self.session; headers['MCP-Protocol-Version'] = self.version
        for attempt in (0, 1):
            try:
                if getattr(self, 'conn', None) is None:
                    self.conn = http.client.HTTPConnection(self.url.split('//')[1].split('/')[0], timeout=self.timeout)
                self.conn.request('POST', '/' + self.url.split('//')[1].split('/', 1)[1], json.dumps(payload), headers)
                resp = self.conn.getresponse(); body = resp.read()
                break
            except (http.client.HTTPException, OSError):
                self.conn = None
                if attempt:
                    raise
        if resp.getheader('MCP-Session-Id'):
            self.session = resp.getheader('MCP-Session-Id')
        if resp.status in (202, 204):
            return None
        if resp.status >= 400:
            raise RuntimeError(f'MCP HTTP {resp.status}: {body[:300]!r}')
        if 'text/event-stream' in (resp.getheader('Content-Type') or ''):
            msgs = [json.loads(ln[5:].lstrip()) for ln in body.decode().splitlines() if ln.startswith('data:') and ln[5:].strip()]
            message = next(m for m in msgs if m.get('id') == payload.get('id'))
        else:
            message = json.loads(body)
        if 'error' in message:
            raise RuntimeError(f'MCP JSON-RPC error: {message["error"]}')
        return message['result']


print('emulator', require_own(a.port, a.emu_dir), flush=True)
URL = f'http://127.0.0.1:{a.port}/mcp'
c = KeepAliveMCP(URL, timeout=120).__enter__()


def call(n, **k):
    global c
    try:
        r = c.call(n, k)
    except RuntimeError as e:
        if 'MCP-Session-Id' not in str(e):
            raise
        c = KeepAliveMCP(URL, timeout=120).__enter__(); r = c.call(n, k)
    if r.get('isError'):
        raise RuntimeError((n, k, r))
    return json.loads(r['content'][0]['text'])


def raw(addr, n, linked=True):
    addr = R.linked(addr, EXE) if linked else addr
    return bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data'])
def val(addr, n=4, linked=True): return int.from_bytes(raw(addr, n, linked), 'little')
def state(): return val(0x8005E7B4)
def tap(b, slot=0, wait=.35):
    call('press_button', button=b, slot=slot, duration_frames=3); time.sleep(.1)
    call('release_button', button=b, slot=slot); time.sleep(wait)


log = dict(scenario=a.scenario, args=vars(a), build=str(BUILD), samples=[], problems=[])
T0 = time.monotonic(); last = {}


def save():
    (OUT / 'check.json').write_text(json.dumps(log, indent=1) + '\n', newline='\n')


def crashed():
    call('pause'); r = call('read_registers', group='gpr'); call('continue')
    if int(r['pc'], 16) < 0xBFC00000:
        return None
    time.sleep(.5)
    call('pause'); r2 = call('read_registers', group='gpr'); cop0 = call('get_cop0_state'); call('continue')
    return dict(pc=r2['pc'], epc=cop0['EPC'], bad=cop0['BadVaddr'], cause=cop0['cause']['Excode_name']) \
        if int(r2['pc'], 16) >= 0xBFC00000 else None


def sample(label, shot=True):
    hdr = struct.unpack('<8I', raw(SLOT, 32, False))
    owner = struct.pack('<I', hdr[1]).decode('latin1') if hdr[0] == MAGIC else None
    rec = dict(label=label, t=round(time.monotonic() - T0, 1), state=state(), owner=owner,
               mode_word=f'{val(0x8008F6C0, 4, False):08X}')
    if GFX is None and state() in (15, 19, 23):                         # no module receipt (combat-line build)
        fx = struct.unpack('<2I', raw(FXMOD, 8, False))
        rec['ce_fxmod'] = [f'{x:08X}' for x in fx]
        rec['fx_tags'] = [f'{struct.unpack("<I", raw(x, 4, False))[0]:08X}' if 0x801CC510 <= x < 0x801DB1B8 else None for x in fx]
        if FXTAG: rec['ce_fxmodtag'] = f'{val(FXTAG, 4, False):08X}'
    if owner == 'GFX1':
        rec['stage'] = val(0x8008A308, 1)                                  # Game Flow: the loaded stage number
    st = call('get_status')
    fr, vf = st.get('internal_frame_number'), st.get('frame_number')
    if last.get('fr') is not None and vf != last['vf']:
        rec['display_per_video'] = round((fr - last['fr']) / (vf - last['vf']), 3)
    last.update(fr=fr, vf=vf)
    if owner in MODS:
        m = MODS[owner]; n = m['code_end'] - SLOT
        live = raw(SLOT, n, False)
        bad = [SLOT + o for o in range(32, n, 4) if live[o:o + 4] != m['image'][o:o + 4]]  # header sum/size filled
        rec['image_words_differing'] = len(bad); rec['first_bad'] = [f'{x:08X}' for x in bad[:4]]
        if bad:
            log['problems'].append(f'{label}: {owner} image differs at {rec["first_bad"]}')
    if owner == 'GFX1':
        d = dict(zip(FIELDS, struct.unpack('<13I', raw(GFX['diag'], 52, False))))
        rec['diag'] = {k: (f'{v:08X}' if k in ('magic', 'band_high', 'guard_high', 'stack_low', 'checksum', 'arena_max')
                           else v) for k, v in d.items() if k != 'last_buffer'}
        fx = struct.unpack('<2I', raw(FXMOD, 8, False))
        rec['ce_fxmod'] = [f'{x:08X}' for x in fx]
        rec['fx_tags'] = [f'{struct.unpack("<I", raw(x, 4, False))[0]:08X}' if 0x801CC510 <= x < 0x801DB1B8 else None for x in fx]
        for k in ('guard_hits', 'stack_hits', 'image_bad'):
            if d[k] and not a.inject:
                log['problems'].append(f'{label}: GFX1 {k} = {d[k]}')
    cr = crashed()
    if cr:
        rec['crash'] = cr; log['problems'].append(f'{label}: exception {cr}')
    print('SAMPLE', json.dumps(rec), flush=True); log['samples'].append(rec); save()
    if shot:
        try:
            call('take_screenshot', path=str(OUT / f'{len(log["samples"]):03d}.png'))
        except RuntimeError:
            pass
    if cr:
        raise SystemExit(f'exception: {cr}')
    return rec


def boot():
    if call('get_status')['state'] != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE), fast_boot=True); call('breakpoint', action='clear')
    call('set_speed', speed=a.speed)
    for _ in range(80):
        if state() == 7: break
        tap('Start', wait=.4)
    else:
        raise SystemExit('title timeout')
    time.sleep(1.5)


def set_rules():
    if a.rules:
        call('write_memory', address=hex(0x800527FF), data='01' if a.rules == 'classic' else '00')


def service():
    """Log and resume a pause at one of --break's breakpoints."""
    if not a.brk or call('get_status')['state'] != 'paused':
        return
    r = call('read_registers', group='gpr')
    h = dict(pc=r['pc'], ra=r['ra'], v0=r['v0'], v1=r['v1'], sp=r['sp'], mode_word=f'{val(0x8008F6C0, 4, False):08X}',
             fxmod=[f'{x:08X}' for x in struct.unpack('<2I', raw(FXMOD, 8, False))], state=state())
    log.setdefault('breaks', []).append(h); print('BREAK', json.dumps(h), flush=True)
    call('continue')


def nap(seconds):
    t = time.monotonic() + seconds
    while time.monotonic() < t:
        service(); time.sleep(.1)


def wait_state(want, limit):
    t = time.monotonic() + limit
    while state() not in want:
        service()
        if time.monotonic() > t:
            raise SystemExit(f'state {state()} not in {want}')
        time.sleep(.2)


grid = [[0, 2, 5, 1], [3, 10, 9, 8], [7, 4, 11, 6], [12, 13, 16, 14], [15, 17, 18, 19], [20, 21, 22, 23]]
pos = {v: (r, k) for r, row in enumerate(grid) for k, v in enumerate(row)}
def choose(want, side):
    for _ in range(24):
        cur = val(0x80096F16 + side * 32, 1, False)
        if cur == want: return
        r, k = pos[cur]; tr, tk = pos[want]
        tap('Down' if r < tr else 'Up' if r > tr else 'Right' if k < tk else 'Left', slot=side)
    raise SystemExit(('select failed', want))


def debug_page():
    tap('Up'); tap('Cross', wait=1.5); wait_state({21}, 20)
    for _ in range(12):
        if val(0x80191AD5, 1) == 4: break
        tap('Down')
    tap('Cross', wait=1.5)


def set_cpu(levels):
    """Options > DEBUG > CPU LEVEL rows 2/3 (0x800527FC + side); then back to the title."""
    debug_page()
    for side, level in enumerate(levels):
        if level is None: continue
        for _ in range(12):
            if val(0x80191AD5, 1) == 2 + side: break
            tap('Down')
        for _ in range(40):
            if val(0x800527FC + side, 1) == level: break
            tap('Right')
        if val(0x800527FC + side, 1) != level:
            raise SystemExit(('CPU level', side, val(0x800527FC + side, 1)))
    for _ in range(8):
        if state() == 7: break
        tap('Triangle', wait=1)
    wait_state({7}, 20)


def vs_from_select(stage, p1, p2):
    for x in a.brk.split(','):
        if x:
            call('breakpoint', action='add', type='execute', address=x)
    time.sleep(.6); choose(p1, 0); choose(p2, 1)
    for side in (0, 1):
        tap('Cross', slot=side, wait=.5); tap('Cross', slot=side, wait=.6)
    for _ in range(40):
        if val(0x80096F56, 1, False) == stage: break
        tap('Right')
    set_rules()
    tap('Cross', wait=1); wait_state({19}, 60)


def inject():
    if GFX is None:
        return
    """Write one non-pattern word into a guard band; count displayed frames until the diagnostics report it."""
    if not a.inject or log.get('inject'):
        return
    d0 = struct.unpack('<13I', raw(GFX['diag'], 52, False))
    at = GUARD[a.inject]
    call('pause'); call('write_memory', address=hex(at), data='EFBEADDE'); f0 = struct.unpack('<13I', raw(GFX['diag'], 52, False))[1]
    call('continue')
    key = 3 if a.inject == 'guard' else 5
    res = dict(band=a.inject, address=f'{at:08X}', frames_at_write=f0, hits_before=d0[key])
    for _ in range(400):
        d = struct.unpack('<13I', raw(GFX['diag'], 52, False))
        if d[key] > d0[key]:
            res.update(detected_after_frames=d[1] - f0, hits=d[key],
                       where=f'{d[4] if key == 3 else d[6]:08X}'); break
        time.sleep(.05)
    else:
        res['detected_after_frames'] = None
    log['inject'] = res; print('INJECT', json.dumps(res), flush=True); save()


def leave_match():
    tap('Start', wait=1); tap('Down', wait=.4); tap('Cross', wait=2)
    t = time.monotonic() + 60
    while time.monotonic() < t and state() not in (13, 7):
        tap('Cross', wait=1.0)


try:
    if a.scenario == 'vs':
        stage, p1, p2 = (int(x) for x in a.rest[:3])
        boot(); sample('title')
        if a.cpu_vs:
            set_cpu((a.cpu, a.cpu))
        tap('Down'); tap('Cross', wait=1); wait_state({13}, 25); sample('select (SEL0 expected)')
        for cyc in range(a.cycles):
            vs_from_select(stage, p1, p2)
            nap(a.match_seconds / 2); sample(f'cycle {cyc} VS'); inject()
            nap(a.match_seconds / 2); sample(f'cycle {cyc} VS later')
            if a.retry:
                tap('Start', wait=1); sample(f'cycle {cyc} paused'); tap('Cross', wait=2)
                time.sleep(15); sample(f'cycle {cyc} after RETRY')
            leave_match(); sample(f'cycle {cyc} left the match')
            if state() == 7:
                tap('Down'); tap('Cross', wait=1)
            wait_state({13}, 30); sample(f'cycle {cyc} back at select')
        for _ in range(10):
            if state() == 7: break
            tap('Triangle', wait=1)
        wait_state({7}, 40); time.sleep(1); sample('title at the end')
    elif a.scenario == 'demo':
        boot(); sample('title')
        t = time.monotonic() + 150
        while state() == 7 and time.monotonic() < t: time.sleep(1)
        for k in range(4):
            time.sleep(10); sample(f'demo {k}')
            if k == 0: inject()
        for _ in range(6):
            if state() == 7: break
            tap('Start', wait=1)
        time.sleep(2); sample('after the demo')
    elif a.scenario == 'practice':
        boot(); tap('Down'); tap('Down'); tap('Cross', wait=1.5)
        for _ in range(6): tap('Cross', wait=1.2)
        for k in range(4):
            time.sleep(15); sample(f'practice {k}')
            if k == 0: inject()
        leave_match()
        for _ in range(10):
            if state() == 7: break
            tap('Triangle', wait=1)
        time.sleep(2); sample('after practice')
    elif a.scenario == 'campaign':
        boot(); set_cpu((a.cpu, None)); set_rules()
        tap('Cross', wait=1.5)                                             # 1P game
        for _ in range(6): tap('Cross', wait=1.2)
        seen = []; matches = log.setdefault('matches', []); last_skip = 0; last_stage = None; ending = None
        while time.monotonic() - T0 < a.minutes * 60:
            time.sleep(8 if ending else 15)
            s = state(); seen.append(s)
            if s in (26, 27) or ending:                                    # the ending: watch it through, no input
                if ending is None:
                    ending = round(time.monotonic() - T0, 1); log['ending_started'] = ending
                r = sample(f'ending state {s}', shot=True)
                if s in (7, 31):                                           # title, or the Score Ranking name entry
                    log['ending_end_state'] = s
                    log['ending_completed'] = r['t']; print('ENDING DONE', r['t'], flush=True)
                    break
                continue
            if s == 15 and val(0x8005E7B8) == 1:
                stage = val(0x8008A308, 1)
                if stage != last_stage:
                    matches.append(dict(t=round(time.monotonic() - T0, 1), stage=stage, opponent=val(0x8005FB56, 2)))
                    print('MATCH', json.dumps(matches[-1]), flush=True); last_stage = stage
                    inject()
                if a.skip and time.monotonic() - last_skip > 25:
                    sample(f'campaign match stage {stage}')
                    call('press_button', button='L2', slot=0, duration_frames=40); time.sleep(.15)
                    call('press_button', button='Start', slot=0, duration_frames=4); time.sleep(.8)
                    call('release_button', button='Start', slot=0); call('release_button', button='L2', slot=0)
                    last_skip = time.monotonic(); continue
            r = sample(f'campaign state {s}', shot=s in (13, 26, 27))
            if s == 7 and r['t'] > 300:
                break
            if s in (13, 7) and r['t'] > 120:
                tap('Cross', wait=1.2)
        log['states_seen'] = sorted(set(seen))
finally:
    log['elapsed'] = round(time.monotonic() - T0, 1)
    log['verdict'] = 'problems' if log['problems'] else 'clean'
    save()
    print('VERDICT', log['verdict'], json.dumps(log['problems'])[:600], flush=True)
