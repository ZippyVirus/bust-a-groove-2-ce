"""Runtime check of the XA track map on a cold-booted test image (own DuckStation instance, explicit endpoint).

    python runtime_xa.py PORT IMAGE.cue

For each probe track: at an Xa_Update breakpoint (every frame, a safe boundary) the registers are saved, the CPU is
pointed at Xa_StopNow / Xa_Play with ra = Xa_Update, the game runs on, and the drive's LBA is compared with the extent
of the file the *physical* track lives in (from the disc's own directory, tools/xa_audio_hashes.Image). The track the
game records (g_XaTrack) must be the logical one. Output is JSON lines on stdout.
"""
import json
import sys
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parents[2] / 'tools'
sys.path.insert(0, str(TOOLS))
from duckstation_http import NativeMCP          # noqa: E402
import xa_audio_hashes as H                     # noqa: E402
import xa_track_map as M                        # noqa: E402

UPDATE, PLAY, STOP = 0x80035AA8, 0x80035760, 0x800358C8
G_TRACK = 0x8008B7F0
PROBES = (22, 28, 30, 200, 203, 3, 12, 40)      # moved clips, Shorty (1G) US/JP, native songs, an ending clip


def val(x):
    return int(x, 16) if isinstance(x, str) else int(x)


class Dev:
    def __init__(self, port):
        self.m = NativeMCP(f'http://127.0.0.1:{port}/mcp', timeout=60)
        self.m.__enter__()

    def call(self, tool, **args):
        r = self.m.request('tools/call', {'name': tool, 'arguments': args})
        text = r['content'][0]['text'] if r.get('content') else '{}'
        try:
            return json.loads(text)
        except ValueError:
            return text

    def wait_pause(self, seconds=30):
        end = time.time() + seconds
        while time.time() < end:
            s = self.call('wait_for_pause')
            if isinstance(s, dict) and s.get('status') == 'paused':
                return s
            time.sleep(0.2)
        raise RuntimeError('no breakpoint hit')

    def u16(self, addr):
        d = self.call('read_memory', address=addr, size=2)['data']
        return int.from_bytes(bytes.fromhex(d), 'little', signed=True)


def run_call(dev, entry, a0, a1=0):
    dev.call('breakpoint', action='add', type='execute', address=UPDATE)
    dev.wait_pause()
    regs = dev.call('read_registers', group='gpr')
    dev.call('breakpoint', action='remove', type='execute', address=UPDATE)
    dev.call('write_register', name='a0', value=a0)
    dev.call('write_register', name='a1', value=a1)
    dev.call('write_register', name='ra', value=UPDATE)
    dev.call('write_register', name='pc', value=entry)
    dev.call('continue')
    time.sleep(0.5)
    return regs


def main():
    port, cue = int(sys.argv[1]), sys.argv[2]
    img = H.Image(str(Path(cue).with_suffix('.bin')))
    pairs = dict(H.pair_list(img.exe()))
    dev = Dev(port)
    try:
        dev.call('breakpoint', action='clear')
        dev.call('shutdown_system', save_resume_state=False)   # cold boot: no resume state
    except Exception:
        pass
    print(json.dumps(dict(boot=dev.call('boot_game', path=cue, fast_boot=True))), flush=True)
    time.sleep(25)                                   # BIOS, logos, title
    print(json.dumps(dict(status=dev.call('get_status', detail='full'))), flush=True)
    for track in PROBES:
        phys = pairs.get(track, track)
        name = H.FILES[phys >> 3]
        ext, size, _ = img.find('XA/' + name)
        run_call(dev, STOP, 0)
        time.sleep(0.3)
        run_call(dev, PLAY, track, 0)
        time.sleep(3)
        cd = dev.call('get_cdrom_state', detail='extended')
        lba = cd.get('current_lba') if isinstance(cd, dict) else None
        playing = dev.u16(G_TRACK)
        ok = lba is not None and ext <= lba < ext + size // 2048 and playing == track
        print(json.dumps(dict(track=track, physical=phys, file=name, file_lba=[ext, ext + size // 2048], lba=lba,
                              g_XaTrack=playing, ok=ok, cd=cd if not ok else None)), flush=True)
    dev.call('take_screenshot', path=str(Path(cue).parent / 'xa_remap_runtime.png'))


if __name__ == '__main__':
    main()
