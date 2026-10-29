"""Native DuckStation checks of the CHARACTER POOL candidate, one step per call.

Usage: python notes/character_pool/pool_runtime.py <step> [args]
Steps keep no state between calls; evidence is appended to pool_runtime.json.
"""
import hashlib, json, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools')); sys.path.insert(0, str(ROOT / 'notes/c_source'))
from native_retry import RetryingNativeMCP

HERE = Path(__file__).parent
LOG = HERE / 'pool_runtime.json'
CARD = ROOT / 'BAG2_build/memorycards/BAG2CE.mcd'
WATCH = {'state': (0x8005E7B4, 4), 'marker': (0x8002ED48, 1), 'pool_lo': (0x8004F685, 1), 'pool_hi': (0x8004F686, 1),
         'tweak': (0x8004F687, 1), 'options_row': (0x80191AD5, 1), 'page_state': (0x8009E58C, 4),
         'select_state': (0x80096CBC, 4), 'cursor_index': (0x80096F16, 1), 'unlocked': (0x80096CCC, 4),
         'selectable': (0x80096CD0, 4)}


def main():
    step, args = sys.argv[1], sys.argv[2:]
    with RetryingNativeMCP() as client:
        def call(name, **kw):
            r = client.call(name, kw)
            if r.get('isError'): raise RuntimeError(r)
            t = r['content'][0]['text']
            try: return json.loads(t)
            except ValueError: return t
        def read(a, n): return bytes.fromhex(call('read_memory', address=hex(a), size=n)['data'])
        def num(a, n=4): return int.from_bytes(read(a, n), 'little')
        def tap(b, wait=.35): call('press_button', button=b, slot=0, duration_frames=6); time.sleep(wait)
        def wait_state(v, tries=120):
            for _ in range(tries):
                if num(0x8005E7B4) == v: return True
                time.sleep(.1)
            return False
        def snap():
            return {k: hex(num(a, n)) for k, (a, n) in WATCH.items()}
        out = {'step': step, 'args': args, 'time': time.strftime('%H:%M:%S')}
        if step == 'boot':
            if call('get_status')['state'] != 'shutdown':
                call('shutdown_system', save_resume_state=False)
            out['card_before'] = hashlib.sha256(CARD.read_bytes()).hexdigest()
            call('boot_game', path=str(ROOT / 'BAG2_build/candidate/BAG2CE_USA.cue'), fast_boot=True)
            for _ in range(40):
                if num(0x8005E7B4) == 7: break
                tap('Start', .7)
            out['title'] = wait_state(7)
            time.sleep(1); tap('Up'); tap('Cross', 1.5)
            out['options'] = wait_state(21); time.sleep(.8)
        elif step == 'tap':                       # tap <button> [count] [wait]
            n = int(args[1]) if len(args) > 1 else 1
            for _ in range(n): tap(args[0], float(args[2]) if len(args) > 2 else .35)
        elif step == 'shot':
            out['shot'] = call('take_screenshot', path=str(HERE / (args[0] + '.png')))
        elif step == 'write':                     # write <addr> <hex>  (test-only RAM write, recorded)
            out['write'] = call('write_memory', address=args[0], data=args[1])
        elif step == 'route':
            route = num(0x8005FB50, 1); node = num(0x8005FC7C, 1)
            out['route'] = route; out['node'] = node
            out['row'] = list(read(0x800526AC + 17 * route, 17)); out['pristine'] = list(read(0x8002EF8A + 17 * route, 17))
        elif step == 'shutdown':
            call('shutdown_system', save_resume_state=False)
        out['ram'] = snap() if step != 'shutdown' else None
        out['card_sha256'] = hashlib.sha256(CARD.read_bytes()).hexdigest()
        log = json.loads(LOG.read_text()) if LOG.exists() else {'save_states_loaded': False, 'steps': []}
        log['steps'].append(out); LOG.write_text(json.dumps(log, indent=1))
        print(json.dumps(out))


if __name__ == '__main__':
    main()
