"""Fever probe: in a running match, set both scores high and close just before the last beat
(a RAM write, stated as such: natural play rarely ends within 1000 points), then sample the
Fever mode byte and the Fever dancer and take screenshots. Run after select_load.py ... 20."""
import json, struct, sys, time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT/'tools'))
from duckstation_http import NativeMCP
import relayout as R
OUT = Path(__file__).resolve().parent
exe = (ROOT/'BAG2_build/candidate/files/SLUS_011.59').read_bytes()
L = lambda x: R.linked(x, exe)
with NativeMCP(timeout=60) as c:
    def call(n, **k):
        r = c.call(n, k); t = r['content'][0].get('text', '')
        try: return json.loads(t)
        except Exception: return t
    def val(x, n=4): return int.from_bytes(bytes.fromhex(call('read_memory', address=hex(x), size=n)['data']), 'little')
    total = val(L(0x8005FCA2), 2)
    while val(L(0x8005F7C0), 2) < total - 6: time.sleep(0.5)
    call('write_memory', address=hex(L(0x8005FBE8)), data=struct.pack('<2I', 15000, 14600).hex())
    log = []
    for i in range(70):
        fever = val(L(0x8005FBB0), 1); dancer = val(L(0x8008A31C)); state = val(L(0x8005E7B4))
        actor = val(L(0x80060E30)); clip = val(actor + 0x154C)
        log.append(dict(t=i, fever=fever, dancer=hex(dancer), state=state, p1_clip=clip,
                        scores=struct.unpack('<2I', bytes.fromhex(call('read_memory', address=hex(L(0x8005FBE8)), size=8)['data']))))
        if i % 6 == 0: call('take_screenshot', path=str(OUT/f'fever_{i:02d}.png'))
        time.sleep(1)
    (OUT/'fever_probe.json').write_text(json.dumps(log, indent=1) + '\n')
    for r in log[::5]: print(r)
