"""Instruction profile of Heat's clipper on real frames (2026-11-18).

    clip_profile.py dump <tag> [frames=8] [gap=1.5]   RAM at CE_NearClip_Stage's entry (built image) -> shots/<tag>_<n>.ram
    clip_profile.py run <tag>                         replay each dump in unicorn (tools/gte_model.py for the GTE) and
                                                      count instructions per function, packets scanned, candidates
                                                      (stale / fresh) and redraws

The dump is taken with the CPU stopped at the call, so the replay runs the very code and data of that frame (relinked
addresses). OFX/OFY/H: the game's (256, 120, g_GeomScreenH).
"""
import collections, json, struct, sys, time
from pathlib import Path
MY = Path(__file__).resolve().parent
sys.path.insert(0, str(MY.parents[2] / 'tools'))
sym = {k: int(v, 16) for k, v in json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json')
                                            .read_text())['symbols'].items()}
size = json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json').read_text())['size']
CODE = min(sym.values())
mode, tag = sys.argv[1], sys.argv[2]
INSTALL = 'install' in sys.argv[3:]

if mode == 'dump':
    from sboot import *
    sys.path.insert(0, str(MY.parents[1] / 'widescreen_perf_20261115/runtime'))
    from ab import wait_paused
    frames = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    gap = float(sys.argv[4]) if len(sys.argv) > 4 else 1.5
    start(0, ws=True); call('set_speed', speed=1); time.sleep(3)
    for n in range(frames):
        time.sleep(gap)
        call('pause'); wait_paused()
        call('breakpoint', action='add', type='execute', address=hex(sym['CE_NearClip_Stage']))
        call('continue'); wait_paused()
        call('breakpoint', action='remove', type='execute', address=hex(sym['CE_NearClip_Stage']))
        call('dump_ram', path=str(MY / 'shots' / f'{tag}_{n}.ram'))
        regs = call('read_registers')
        (MY / 'shots' / f'{tag}_{n}.regs.json').write_text(json.dumps(regs))
        print(n, flush=True)
        call('continue')
    sys.exit(0)

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN, UC_HOOK_CODE
import unicorn.mips_const as R
from gte_model import GTE

names = sorted(sym.items(), key=lambda x: x[1])


def fn_of(pc):
    best = None
    for n, a in names:
        if a <= pc:
            best = n
    return best


class M:
    def __init__(self, ram):
        self.u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_LITTLE_ENDIAN)
        self.u.mem_map(0, 0x200000)
        self.u.mem_map(0x1F800000, 0x1000)
        self.u.mem_write(0, ram)

    def w(self, a, d):
        self.u.mem_write(a if 0x1F800000 <= a < 0x1F801000 else a & 0x1FFFFFFF, d)

    def r(self, a, n):
        return bytes(self.u.mem_read(a if 0x1F800000 <= a < 0x1F801000 else a & 0x1FFFFFFF, n))

    def reg(self, name, v=None):
        k = getattr(R, 'UC_MIPS_REG_' + name)
        if v is None:
            return self.u.reg_read(k)
        self.u.reg_write(k, v & 0xFFFFFFFF)


tot = collections.Counter()
for path in sorted((MY / 'shots').glob(f'{tag}_*.ram')):
    ram = bytearray(path.read_bytes())
    regs = json.loads(path.with_suffix('.regs.json').read_text())
    if INSTALL:                     # the receipt's code, relinked as the build would (live_clip.fixups)
        from live_clip import fixups, built_code
        rec = json.loads((MY.parents[2] / 'decomp/stage_overlays/heat_near_clip.json').read_text())
        code = fixups(bytes.fromhex(rec['code']), CODE, built_code()[1])
        ram[CODE & 0x1FFFFF:(CODE & 0x1FFFFF) + len(code)] = code
    m = M(bytes(ram))
    g = GTE()
    h = struct.unpack_from('<i', ram, 0x70324)[0]          # g_GeomScreenH, relinked 8006EE84 + 14A0
    g.ctc2(24, 256 << 16); g.ctc2(25, 120 << 16); g.ctc2(26, h)
    g.attach(m, CODE, CODE + size)
    counts = collections.Counter()
    calls = collections.Counter()

    def hook(u, pc, sz, _):
        f = fn_of(pc)
        counts[f] += 1
        if pc in sym.values():
            calls[f] += 1
    m.u.hook_add(UC_HOOK_CODE, hook, begin=CODE, end=CODE + size - 1)
    RET = 0x80001000
    m.reg('SP', int(regs['sp'], 16))
    m.reg('RA', RET)
    m.u.emu_start(sym['CE_NearClip_Stage'], RET, count=50_000_000)
    total = sum(counts.values())
    print(path.name, 'instructions', total, dict(counts.most_common(8)), 'calls', dict(calls))
    tot.update(counts)
    tot['_frames'] += 1
    tot['_calls_' + 'rtps'] += calls['rtps']
    tot['_calls_redraw'] += calls['redraw']
    tot['_calls_box'] += calls['box_quiet']
print({k: round(v / tot['_frames']) for k, v in tot.items() if k != '_frames'})
