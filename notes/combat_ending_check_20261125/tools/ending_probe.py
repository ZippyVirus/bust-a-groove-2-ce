"""DEBUG > ENDING VIEWER crash probe (NEW CE tool, 2026-11-25). PRIVATE DuckStation only (emu_guard).

python ending_probe.py BUILD OUTDIR [--port 2472] [--watch-tcb] [--speed 3] [--minutes 6]

Cold-boots BUILD, drives Title > OPTIONS > DEBUG > ENDING VIEWER > the select cursor's dancer, and logs:
  - every mode change (state 33 entry 8002A798, after ModeOverlay_Load 8002A7B8): frame, mode, sp, slot magic;
  - every Archive_LoadEntry (8001F6C0) call: frame, entry, destination, caller (the ending's CD loads);
  - with --watch-tcb, from the ending's install on: every write to the BIOS's saved-sp word of the current thread
    (TCB + 8 + 29*4, all three mirrors), with the writer's pc/ra and the word's value before the write. The first
    hit that sees a non-RAM value names the writer as the previous hit's pc;
  - the end state: back at the title (pass), or an exception (cop0 EPC/Cause/BadVaddr, GPRs, TCB, RAM dump).
"""
import argparse, json, struct, sys, time
from collections import deque
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(WT / 'tools'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
from duckstation_http import NativeMCP
import http.client


class KeepAliveMCP(NativeMCP):
    """One persistent HTTP connection (MULTI_LLM_WORKFLOW: reuse connections for high-frequency capture); the stock
    client opens one TCP connection per request and exhausted the ephemeral ports under a write watch."""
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
                    host = self.url.split('//')[1].split('/')[0]
                    self.conn = http.client.HTTPConnection(host, timeout=self.timeout)
                self.conn.request('POST', '/' + self.url.split('//')[1].split('/', 1)[1], json.dumps(payload), headers)
                resp = self.conn.getresponse(); body = resp.read()
                break
            except (http.client.HTTPException, OSError):
                self.conn = None
                if attempt: raise
        if resp.getheader('MCP-Session-Id'):
            self.session = resp.getheader('MCP-Session-Id')
        if resp.status in (202, 204):
            return None
        if resp.status >= 400:
            raise RuntimeError(f'MCP HTTP {resp.status}: {body[:300]!r}')
        if 'text/event-stream' in (resp.getheader('Content-Type') or ''):
            data = [ln[5:].lstrip() for ln in body.decode().splitlines() if ln.startswith('data:')]
            msgs = [json.loads(d) for d in data if d]
            message = next(m for m in msgs if m.get('id') == payload.get('id'))
        else:
            message = json.loads(body)
        if 'error' in message:
            raise RuntimeError(f'MCP JSON-RPC error: {message["error"]}')
        return message['result']
from emu_guard import require_own
import relayout as R

ap = argparse.ArgumentParser()
ap.add_argument('build'); ap.add_argument('out')
ap.add_argument('--port', type=int, default=2472)
ap.add_argument('--emu-dir', default=r'C:\workspace\ds_module_slot_b_20261125')
ap.add_argument('--speed', type=float, default=3)
ap.add_argument('--minutes', type=float, default=8)
ap.add_argument('--watch-tcb', action='store_true')
ap.add_argument('--watch', default='', help='comma list of extra write-watch addresses, armed at the ending install')
ap.add_argument('--watch-boot', action='store_true', help='arm --watch addresses right after boot')
ap.add_argument('--dump-mode3', action='store_true', help='dump RAM + scratchpad when the ending is installed')
ap.add_argument('--zero-after', default='', help='ENTRY:LO:HI (hex) - experiment: zero LO..HI when that load returns in mode 3')
ap.add_argument('--exec-sp', action='store_true', help='break on the kernel sp loads (0xE6C, 0xFEC) in the ending')
ap.add_argument('--exec-check', default='', help='comma list of pcs: in the ending, break there and log when sp is bad')
ap.add_argument('--legit', default='', help='comma list of writer pcs to count but not log')
ap.add_argument('--no-loads', action='store_true', help='skip the Archive_LoadEntry breakpoint')
a = ap.parse_args()
BUILD = Path(a.build).resolve(); OUT = Path(a.out).resolve(); OUT.mkdir(parents=True, exist_ok=True)
CUE = BUILD / 'BAG2CE_USA.cue'
EXE = (BUILD / 'files/SLUS_011.59').read_bytes()
STATE33, AFTER_LOAD, LOAD_ENTRY = 0x8002A798, 0x8002A7B8, 0x8001F6C0
SLOT = 0x801FA000
OPT_ROW = 0x80191AD5                                   # Title/Options overlay: current menu row
log = dict(build=str(BUILD), cue=str(CUE), events=[], loads=[], tcb_hits=[])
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
        print('RECONNECT', n, flush=True)
        c = KeepAliveMCP(URL, timeout=120).__enter__()
        r = c.call(n, k)
    if r.get('isError'):
        raise RuntimeError((n, k, r))
    return json.loads(r['content'][0]['text'])


def raw(addr, n): return bytes.fromhex(call('read_memory', address=hex(addr), size=n)['data'])
def u32(addr): return int.from_bytes(raw(addr, 4), 'little')
def g(addr, n=4): return int.from_bytes(raw(R.linked(addr, EXE), n), 'little')
def state(): return g(0x8005E7B4)
def frame(): return call('get_status')['internal_frame_number']
def save(): (OUT / 'probe.json').write_text(json.dumps(log, indent=1) + '\n', newline='\n')
T0 = time.monotonic()
def ev(kind, **k):
    k = dict(kind=kind, t=round(time.monotonic() - T0, 1), **k); log['events'].append(k)
    print('EVENT', json.dumps(k), flush=True); save()


EXTRA = [int(x, 16) for x in a.watch.split(',') if x]; LEGIT = {int(x, 16) for x in a.legit.split(',') if x}
extra_on = []
CHECK = [int(x, 16) for x in a.exec_check.split(',') if x]; chk_on = []; chk_n = {}
SPLOAD = {0xE6C: 4, 0xFEC: 0x74}; spw = []; spw_count = [0]
ZERO = [int(x, 16) for x in a.zero_after.split(':')] if a.zero_after else None; zero_ret = []
mode_now = None; tcb_slot = None; ring = deque(maxlen=400); watching = False; verdict = None
KERNEL = lambda pc: pc < 0x80010000 or pc >= 0xA0000000


def watch(on):
    global watching
    for m in (0x00000000, 0x80000000, 0xA0000000):         # DuckStation may fold mirrors into one breakpoint
        try:
            call('breakpoint', action='add' if on else 'remove', type='write', address=hex(m | (tcb_slot & 0x1FFFFF)))
        except RuntimeError as e:
            print('WATCH', 'add' if on else 'remove', hex(m), str(e)[:120], flush=True)
    watching = on


def on_break():
    """Service one pause. Returns 'done' when the run has a verdict."""
    global mode_now, tcb_slot, verdict
    r = call('read_registers', group='gpr'); pc = int(r['pc'], 16)
    if pc == STATE33:
        ev('state33', frame=frame(), next_mode=g(0x80060CC4, 1), next_state=g(0x80060CC0),
           slot_magic=f'{u32(SLOT):08X}', sp=r['sp'])
        return
    if pc == AFTER_LOAD:
        mode_now = g(0x80060CC4, 1)
        ev('installed', frame=frame(), mode=mode_now, slot_magic=f'{u32(SLOT):08X}', sp=r['sp'])
        if mode_now == 3 and a.exec_sp and not spw:
            for x in SPLOAD:
                call('breakpoint', action='add', type='execute', address=hex(x))
            spw.append(1); ev('exec_sp armed')
        if mode_now == 3 and CHECK and not chk_on:
            for x in CHECK:
                call('breakpoint', action='add', type='execute', address=hex(x))
            chk_on.append(1); ev('exec_check armed', pcs=[f'{x:08X}' for x in CHECK])
        if mode_now == 3 and a.dump_mode3:
            call('read_memory', address='0x80000000', size=0x200000, path=str(OUT / 'ram_mode3.bin'))
            call('read_memory', address='0x1F800000', size=0x400, path=str(OUT / 'spad_mode3.bin'))
            ev('dumped', at='mode 3 installed')
        if mode_now == 3 and a.watch_tcb and not watching:
            pcb = u32(0x80000108); tcb = u32(0x80000000 | (pcb & 0x1FFFFF))
            tcb_slot = tcb + 8 + 29 * 4
            ev('tcb', pcb=f'{pcb:08X}', tcb=f'{tcb:08X}', sp_slot=f'{tcb_slot:08X}')
            watch(True)
        if mode_now == 3 and EXTRA and not extra_on:
            for x in EXTRA:
                call('breakpoint', action='add', type='write', address=hex(x))
            extra_on.append(1); ev('extra_watch', addrs=[f'{x:08X}' for x in EXTRA])
        if mode_now == 4 and log['events'] and any(e.get('mode') == 3 for e in log['events'] if e['kind'] == 'installed'):
            verdict = 'returned to title'
            return 'done'
        return
    if chk_on and pc in CHECK:
        sp = int(r['sp'], 16); chk_n[pc] = chk_n.get(pc, 0) + 1
        ring.append((r['pc'], r['sp'], r['ra'], chk_n[pc]))
        if not (0x801E0000 <= sp < 0x80200000):
            h = dict(pc=r['pc'], n=chk_n[pc], frame=frame(), regs=r)
            log.setdefault('bad_sp', []).append(h); log['ring'] = [list(x) for x in ring]; save()
            print('BADSP', json.dumps({k: v for k, v in h.items() if k != 'regs'}), json.dumps(r)[:600], flush=True)
            for x in CHECK:
                call('breakpoint', action='remove', type='execute', address=hex(x))
            chk_on.clear(); CHECK.clear()
        elif sum(chk_n.values()) % 500 == 0:
            print('CHK', json.dumps({f'{k:08X}': v for k, v in chk_n.items()}), frame(), flush=True)
        return
    if spw and pc in SPLOAD:
        base = int(r['a0'], 16); off = SPLOAD[pc]
        v = u32(0x80000000 | ((base + off) & 0x1FFFFF))
        spw_count[0] += 1
        ring.append((r['pc'], r['a0'], f'{v:08X}', r['sp'], r['ra']))
        ok = 0x801E0000 <= v < 0x80200000 or 0x1F800000 <= v < 0x1F800400 or 0x80057700 < v <= 0x800586E0
        if not ok or spw_count[0] <= 4:
            h = dict(pc=r['pc'], a0=r['a0'], loads=f'{v:08X}', frame=frame(), n=spw_count[0], regs=r,
                     buf=raw(0x80000000 | (base & 0x1FFFFF), 0x80).hex())
            log.setdefault('sp_loads', []).append(h); print('SPLOAD', json.dumps({k: x for k, x in h.items() if k not in ('regs', 'buf')}), flush=True)
            if not ok:
                log['ring'] = [list(x) for x in ring]; save()
        if spw_count[0] % 300 == 0:
            print('SPCOUNT', spw_count[0], frame(), flush=True)
        return
    if zero_ret and pc == zero_ret[0]:
        n = ZERO[2] - ZERO[1]
        tmp = OUT / 'zeros.bin'; tmp.write_bytes(bytes(n)); call('write_memory', address=hex(ZERO[1]), path=str(tmp))
        call('breakpoint', action='remove', type='execute', address=hex(pc)); zero_ret.append('done')
        ev('zeroed', lo=f'{ZERO[1]:08X}', hi=f'{ZERO[2]:08X}', frame=frame())
        return
    if pc == LOAD_ENTRY:
        k = dict(frame=frame(), entry=int(r['a0'], 16), dest=r['a1'], ra=r['ra'], mode=mode_now,
                 t=round(time.monotonic() - T0, 1))
        log['loads'].append(k); print('LOAD', json.dumps(k), flush=True)
        if ZERO and mode_now == 3 and k['entry'] == ZERO[0] and not zero_ret:
            zero_ret.append(int(r['ra'], 16)); call('breakpoint', action='add', type='execute', address=r['ra'])
        if a.watch_boot and EXTRA and not extra_on:              # the game's first archive read: BIOS boot is over
            for x in EXTRA:
                call('breakpoint', action='add', type='write', address=hex(x))
            extra_on.append(1); ev('extra_watch', addrs=[f'{x:08X}' for x in EXTRA], at='first load')
        return
    if extra_on:
        before = [u32(x) for x in EXTRA]
        log['extra_count'] = log.get('extra_count', 0) + 1
        ring.append((r['pc'], r['ra'], r['sp'], [f'{b:08X}' for b in before]))
        if pc not in LEGIT or len(log.setdefault('extra_hits', [])) < 3:
            h = dict(pc=r['pc'], ra=r['ra'], sp=r['sp'], before=[f'{b:08X}' for b in before], frame=frame(), regs=r)
            sp = int(r['sp'], 16)
            if 0x80000000 <= sp < 0x80200000 or 0x1F800000 <= sp < 0x1F800400:
                h['stack'] = raw(sp, 0x60).hex()
            log.setdefault('extra_hits', []).append(h)
            print('XHIT', json.dumps({k: v for k, v in h.items() if k != 'regs'})[:300], flush=True)
            if len([e for e in log['extra_hits'] if int(e['pc'], 16) not in LEGIT]) > 60:
                log['ring'] = [list(x) for x in ring]; save()
                raise SystemExit('too many foreign writers')
        if log['extra_count'] % 500 == 0:
            print('XCOUNT', log['extra_count'], frame(), flush=True); log['ring'] = [list(x) for x in ring]; save()
        return
    if watching:
        before = u32(0x80000000 | (tcb_slot & 0x1FFFFF))
        h = dict(pc=r['pc'], ra=r['ra'], sp=r['sp'], k0=r['k0'], before=f'{before:08X}', frame=None)
        bad = not (0x80000000 <= before < 0x80200000) and before != 0
        if not KERNEL(pc) or bad:
            h['frame'] = frame(); h['regs'] = r
            log['tcb_hits'].append(h); print('TCB', json.dumps(h)[:400], flush=True)
        ring.append((r['pc'], r['ra'], r['sp'], f'{before:08X}'))
        log['tcb_hit_count'] = log.get('tcb_hit_count', 0) + 1
        if log['tcb_hit_count'] % 200 == 0:
            print('TCBCOUNT', log['tcb_hit_count'], frame(), flush=True)
        if bad:
            log['ring'] = list(ring)
            watch(False)
            ev('tcb_bad', value=f'{before:08X}', writer_prev=list(ring)[-2] if len(ring) > 1 else None)
        return
    log.setdefault('other_pauses', []).append(r['pc']); print('OTHER', r['pc'], flush=True)


def run_for(seconds, until=None):
    t = time.monotonic() + seconds
    while time.monotonic() < t:
        st = call('get_status')['state']
        if st == 'paused':
            if on_break() == 'done':
                call('continue'); return True
            call('continue'); continue
        if until and until():
            return True
        time.sleep(.2)
    return False


def tap(b, wait=.5):
    call('press_button', button=b, slot=0, duration_frames=3); time.sleep(.12)
    call('release_button', button=b, slot=0); run_for(wait)


def wait_state(want, limit):
    if not run_for(limit, lambda: state() in want):
        raise SystemExit(f'state {state()} not in {want}')


def crashed():
    """The BIOS sits in its unresolved-exception loop: pc in the BIOS ROM for two samples 0.5 s apart."""
    def pcs():
        call('pause'); r = call('read_registers', group='gpr'); call('continue'); return int(r['pc'], 16)
    p1 = pcs(); time.sleep(.5); p2 = pcs()
    return p1 >= 0xBFC00000 and p2 >= 0xBFC00000


try:
    if call('get_status')['state'] != 'shutdown':
        call('shutdown_system', save_resume_state=False)
    call('boot_game', path=str(CUE), fast_boot=True)
    call('breakpoint', action='clear')
    for bp in (STATE33, AFTER_LOAD) + (() if a.no_loads else (LOAD_ENTRY,)):
        call('breakpoint', action='add', type='execute', address=hex(bp))
    if call('get_status')['state'] == 'paused':
        call('continue')
    call('set_speed', speed=a.speed)
    for _ in range(80):
        if state() == 7: break
        tap('Start', .5)
    run_for(1.5)
    ev('title', frame=frame())
    tap('Up'); tap('Cross', 1.5); wait_state({21}, 20)              # OPTIONS
    for _ in range(12):
        row = raw(OPT_ROW, 1)[0]
        if row == 4: break
        tap('Down', .6)
    ev('options_row', row=raw(OPT_ROW, 1)[0]); call('take_screenshot', path=str(OUT / 'a_options.png'))
    tap('Cross', 1.5)                                                # DEBUG
    call('take_screenshot', path=str(OUT / 'b_debug.png'))
    tap('Down', .6); call('take_screenshot', path=str(OUT / 'c_debug_row.png'))
    tap('Cross', 2); wait_state({13}, 30)                            # ENDING VIEWER: the 1P select
    run_for(2); call('take_screenshot', path=str(OUT / 'd_select.png'))
    ev('select', frame=frame())
    tap('Cross', 1.2); tap('Cross', 1.2)
    end = time.monotonic() + a.minutes * 60; last_shot = 0
    while time.monotonic() < end and verdict is None:
        run_for(4)
        if verdict: break
        if mode_now == 3 and time.monotonic() - last_shot > 20:
            last_shot = time.monotonic(); call('take_screenshot', path=str(OUT / f'e_{int(last_shot - T0)}.png'))
        if mode_now == 3 and not watching and not spw and not chk_on and crashed():
            log['ring'] = [list(x) for x in ring]
            verdict = 'exception'
    if verdict == 'exception' or (verdict is None and mode_now == 3):
        call('pause')
        log['cop0'] = call('get_cop0_state'); log['regs'] = call('read_registers', group='gpr')
        pcb = u32(0x80000108); tcb = u32(0x80000000 | (pcb & 0x1FFFFF)) & 0x1FFFFF
        tb = raw(0x80000000 | tcb, 0xC0); words = struct.unpack('<48I', tb)
        names = 'r0 at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
        log['tcb_regs'] = {n: f'{words[2 + i]:08X}' for i, n in enumerate(names)}
        log['tcb_regs'].update(epc=f'{words[0x22]:08X}', sr=f'{words[0x25]:08X}', cause=f'{words[0x26]:08X}')
        call('read_memory', address='0x80000000', size=0x200000, path=str(OUT / 'ram_end.bin'))
        call('take_screenshot', path=str(OUT / 'z_end.png'))
        verdict = verdict or 'no return to title'
    log['verdict'] = verdict; ev('verdict', verdict=verdict, frame=frame())
finally:
    try:
        call('breakpoint', action='clear')
        if call('get_status')['state'] == 'paused':
            call('continue')
    except Exception:
        pass
    log['elapsed'] = round(time.monotonic() - T0, 1); save()
