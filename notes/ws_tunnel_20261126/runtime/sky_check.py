"""Live check of Shorty's sky with WIDESCREEN on a CE image (2026-11-26).

    set VANILLA_CE=1 & set VANILLA_CUE=<image .cue>
    python sky_check.py <tag> <window jr address>     (fixed image 801E1954, candidate before the fix 801E194C)

Cold boot -> 1P -> Shorty's stage (the trace_tunnel.py fixture: route node 0 = Shorty; Heat, NORMAL), WIDESCREEN set in
g_Save + 0x91 (8005495D) at Character Select. In the match it records, for WIDESCREEN on and then off (the byte written
mid-match; the resident WIDESCREEN code reads it every frame):
  CE_ShortySky_Window's return (jr): v0 = D (256 retail, 342 wide), a0, s1, s3
  CE_ShortySky_AddSprite (fixed image only): t6 = the byte it read at 801E1880, x / x + w there and the corners it
  stores at 801E18B0; checks x' = 256 + (x - 342) * 3 / 4 with WIDESCREEN on, x' = x off
and a screenshot per setting. Output: out/<tag>.json + screenshots next to it.
"""
import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'vanilla_stage_render_20261125/runtime'))
from vdrv import *

tag, JR = sys.argv[1], int(sys.argv[2], 16)
FIXED = JR == 0x801E1954
OUT = HERE / 'out'
OUT.mkdir(exist_ok=True)
ROUTE, WS_BYTE = 0x800526AC, 0x8005495D


def wait_paused(t=60):
    end = time.monotonic() + t
    while call('wait_for_pause').get('status') != 'paused':
        if time.monotonic() > end:
            raise RuntimeError('not paused')
        time.sleep(.003)


def regs():
    return {k: int(v, 16) for k, v in call('read_registers', group='gpr').items()}


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


def hit(addr):
    call('breakpoint', action='add', type='execute', address=hex(addr))
    call('continue'); wait_paused()
    call('breakpoint', action='remove', type='execute', address=hex(addr))
    return regs()


def sample(label, n=6):
    rows = dict(ws_byte=rd(WS_BYTE, 1), window=[], sprites=[])
    for _ in range(n):
        r = hit(JR)
        rows['window'].append(dict(D=r['v0'], a0=r['a0'], s1=s32(r['s1']), s3=s32(r['s3'])))
    if FIXED:
        for _ in range(n):
            r = hit(0x801E1880)
            x, right, byte = s32(r['a3']), s32(r['t4']), r['t6']
            r2 = hit(0x801E18B0)
            got = (s16(r2['a3']), s16(r2['t4']))
            sq = lambda v: s16(256 + (((v - 342) * 3) >> 2))
            want = (sq(x), sq(right)) if byte & 0x80 else (s16(x), s16(right))
            rows['sprites'].append(dict(byte=byte, x=x, right=right, stored=got, expected=want, ok=got == want))
    call('continue'); time.sleep(1.5); call('pause'); wait_paused()
    shot = OUT / f'{tag}_{label}.png'
    call('take_screenshot', path=str(shot))
    rows['shot'] = str(shot)
    call('continue')
    return rows


pid = ensure_emulator()
log = dict(tag=tag, disc=str(CUE), ce=CE, jr=f'{JR:08X}', pid=pid)
boot(speed=3)
to_select(0)
for r in range(4):
    wr(ROUTE + 17 * r, bytes([5]))
v = rd(WS_BYTE, 1)
wr(WS_BYTE, bytes([v | 0x80]))
log['ws_byte_select'] = [v, rd(WS_BYTE, 1)]
log['alias_8004F6E1_select'] = rd(0x8004F6E1, 1)
tap('Cross', 1.5); tap('Cross', .5)
for _ in range(300):
    st = rd(A(0x8008A2C8))
    if state() == 15 and st and rd(st, 1) == 5 and rd(A(0x8005E7B8)) == 1:
        break
    time.sleep(.2)
else:
    raise RuntimeError('stage 5 not loaded')
call('set_speed', speed=1)
time.sleep(5)                        # into the match, before the tunnel
call('pause'); wait_paused()
log['alias_8004F6E1_match'] = rd(0x8004F6E1, 1)
log['view_aspect_800527D4_on'] = f'{rd(0x800527D4, 2):04X}'
log['on'] = sample('ws_on')
call('pause'); wait_paused()
wr(WS_BYTE, bytes([rd(WS_BYTE, 1) & 0x7F]))
call('continue'); time.sleep(1); call('pause'); wait_paused()
log['view_aspect_800527D4_off'] = f'{rd(0x800527D4, 2):04X}'
log['off'] = sample('ws_off')
call('breakpoint', action='clear')
(OUT / f'{tag}.json').write_text(json.dumps(log, indent=1) + '\n')
print(json.dumps({k: (v if k not in ('on', 'off') else dict(ws_byte=v['ws_byte'], D=sorted({w['D'] for w in v['window']}),
                                                           sprites_ok=[s['ok'] for s in v['sprites']]))
                  for k, v in log.items()}, indent=1))
