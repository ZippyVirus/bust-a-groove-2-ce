"""Smoke test only (not evidence for a build): copy the WIDESCREEN install regions of a
relinked executable (install_diff.py writes BAG2_build/generated/widescreen/relinked_SLUS_011.59)
into a running candidate's RAM, with emulation paused, then set or clear the setting bit.
Usage: python live_poke.py on|off|patch [mcp-url]
"""
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP  # noqa: E402
import widescreen  # noqa: E402

cmd = sys.argv[1]
url = sys.argv[2] if len(sys.argv) > 2 else 'http://127.0.0.1:2346/mcp'
exe = (ROOT / 'BAG2_build/generated/widescreen/relinked_SLUS_011.59').read_bytes()
off = lambda a: a - 0x80010000 + 0x800
symbols = {k: int(v, 16) for k, v in widescreen.receipt()['symbols'].items()}
regions = [(lo, hi) for lo, hi, _ in widescreen.SLOTS.values()]
regions += [(a, a + len(n)) for a, _, n, _ in widescreen.exe_edits(symbols)]
regions.sort(key=lambda r: r[0] == 0x8001EAC8)      # the call site last

with NativeMCP(url, timeout=30) as m:
    m.call('pause', {})
    time.sleep(0.2)
    if cmd == 'patch':
        for lo, hi in regions:
            m.call('write_memory', {'address': hex(lo), 'data': exe[off(lo):off(hi)].hex()})
    if cmd in ('on', 'off'):
        cur = m.call('read_memory', {'address': '0x8005495D', 'size': 1})
        text = next(c['text'] for c in cur['content'] if c['type'] == 'text')
        import json
        b = int(json.loads(text)['data'], 16)
        b = b | 0x80 if cmd == 'on' else b & 0x7F
        m.call('write_memory', {'address': '0x8005495D', 'data': f'{b:02x}'})
    m.call('continue', {})
print('done', cmd)
