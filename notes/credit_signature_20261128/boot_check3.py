"""Third stage (NEW CE test, 2026-11-28): skip the movie, reach title and main menu, record CD-ROM state
(XA streaming on the title screen) and the signed header bytes read from the disc by the emulator."""
import json, shutil, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from duckstation_http import NativeMCP

url, out = sys.argv[1], Path(sys.argv[2])
log = {}


def text(r):
    return ''.join(c.get('text', '') for c in r.get('content', []) if c.get('type') == 'text')


def shot(mcp, name):
    info = json.loads(text(mcp.call('take_screenshot', {})))
    shutil.copyfile(info['path'], out / f'{name}.png')
    return name


with NativeMCP(url, timeout=60) as mcp:
    steps = []
    for name, button, wait in (('title', 'Start', 6), ('menu', 'Start', 4)):
        mcp.call('press_button', {'button': button, 'duration_frames': 4})
        time.sleep(wait)
        steps.append(dict(step=name, status=text(mcp.call('get_status', {})),
                          cdrom=text(mcp.call('get_cdrom_state', {}))[:1500], shot=shot(mcp, name)))
    log['steps'] = steps
    r = json.loads(text(mcp.call('read_disc_file', {'path': '/SLUS_011.59'})))
    head = Path(r['output_path']).read_bytes()[:0x800]
    log['exe_header_0x100'] = head[0x100:0x100 + 204].decode('ascii', 'replace')
    log['exe_entry_ram'] = text(mcp.call('read_memory', {'address': 0x80038270, 'length': 16}))[:300]
(out / 'boot_check3.json').write_text(json.dumps(log, indent=2), encoding='utf-8')
print(json.dumps(log, indent=1)[:5000])
