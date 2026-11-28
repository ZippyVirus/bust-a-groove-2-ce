"""Second stage of the cold-boot check (NEW CE test, 2026-11-28): disc info, CREDITS.TXT via the emulated CD,
screenshots over time while the game boots, and button presses to reach the title/main menu."""
import base64, json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP

url, out = sys.argv[1], Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
log = {}


def text(r):
    return ''.join(c.get('text', '') for c in r.get('content', []) if c.get('type') == 'text')


def shot(mcp, name):
    r = mcp.call('take_screenshot', {})
    for c in r.get('content', []):
        if c.get('type') == 'image':
            (out / f'{name}.png').write_bytes(base64.b64decode(c['data']))
            return f'{name}.png'
    return text(r)[:300]


with NativeMCP(url, timeout=60) as mcp:
    schemas = {t['name']: t.get('inputSchema') for t in mcp.list_tools()}
    for n in ('take_screenshot', 'read_disc_file', 'press_button', 'list_disc_files', 'get_disc_info'):
        log[f'schema_{n}'] = schemas.get(n)
    log['disc_info'] = text(mcp.call('get_disc_info', {}))
    log['status'] = text(mcp.call('get_status', {}))
    lf = mcp.call('list_disc_files', {})
    log['disc_files'] = text(lf)[:3000]
    rf = mcp.call('read_disc_file', {'path': 'CREDITS.TXT'})
    log['read_credits'] = text(rf)[:3000]
    log['shots'] = []
    for i, wait in enumerate((0, 15, 30)):
        time.sleep(wait)
        log['shots'].append((text(mcp.call('get_status', {}))[:200], shot(mcp, f'boot_{i}')))
(out / 'boot_check2.json').write_text(json.dumps(log, indent=2), encoding='utf-8')
print(json.dumps({k: v for k, v in log.items() if not k.startswith('schema')}, indent=1)[:6000])
for k, v in log.items():
    if k.startswith('schema'):
        print(k, json.dumps(v)[:400])
