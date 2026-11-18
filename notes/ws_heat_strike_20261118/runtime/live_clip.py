"""Install the current near_clip.c build into a running Heat-stage match, for quick frame-cost iterations (2026-11-18).

    live_clip.py check                      relink fixups of the receipt's code == the bytes build 6 installed
    live_clip.py perf <tag> [seconds=100]   compile, start a stage-0 match (WIDESCREEN on, accurate CPU), write the code at
                                            801E71A8 and the hook, then perf.py's frame-cost summary

The build relinks the clipper's executable globals (tools/relayout.py, save-block relink); this script applies the same
address changes to lui + addiu/load pairs: Studio -> final address via drv's relayout.linked, and the WIDESCREEN byte
8004F6D1 -> 8005495D. `check` proves the fixups against a built image.
"""
import json, statistics, struct, sys, time
from pathlib import Path
MY = Path(__file__).resolve().parent
ROOT = MY.parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import heat_near_clip as N
import relayout as R

SPECIAL = {0x8004F6D1: 0x8005495D}


def fixups(code, base, exe):
    words = list(struct.unpack(f'<{len(code) // 4}I', code))
    hi = {}
    for i, w in enumerate(words):
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if op == 15:
            hi[rt] = (i, (w & 0xFFFF) << 16)
            continue
        if op in (9, 32, 33, 35, 36, 37, 40, 41, 43) and rs in hi:
            j, h = hi[rs]
            lo = w & 0xFFFF
            a = (h + (lo - 0x10000 if lo & 0x8000 else lo)) & 0xFFFFFFFF
            new = SPECIAL.get(a) or (R.linked(a, exe) if 0x80010000 <= a < 0x800A0000 else a)
            if new != a:
                nlo = new & 0xFFFF
                nhi = (new - (nlo - 0x10000 if nlo & 0x8000 else nlo)) >> 16 & 0xFFFF
                words[j] = (words[j] & 0xFFFF0000) | nhi
                words[i] = (w & 0xFFFF0000) | nlo
        if op == 15 or (op in (9, 32, 33, 35, 36, 37) and rt in hi and rt != rs):
            hi.pop(rt, None)
        elif op in (9, 32, 33, 35, 36, 37) and rt == rs:
            hi.pop(rt, None)
    return struct.pack(f'<{len(words)}I', *words)


def built_code():
    import hiro_jp as H
    d = (ROOT / 'BAG2_build/tests/ws-heat-strike/files/BUST2.BIN').read_bytes()
    toc = H.table(d)
    k = H.children(H.entry(d, toc, 234))[0]
    return k[12:], (ROOT / 'BAG2_build/tests/ws-heat-strike/files/SLUS_011.59').read_bytes()


if __name__ == '__main__':
    mode = sys.argv[1]
    if mode == 'check':
        body, exe = built_code()
        code = bytes.fromhex(json.loads(N.RECEIPT.read_text())['code'])     # the receipt build 6 installed
        mine = fixups(code, N.CODE, exe)
        inst = body[N.CODE - N.BASE:N.CODE - N.BASE + len(code)]
        print('fixups equal the build:', mine == inst)
        sys.exit(0 if mine == inst else 1)
    tag = sys.argv[2]
    secs = float(sys.argv[3]) if len(sys.argv) > 3 else 100
    code, syms = N.compile_code()
    _, exe = built_code()
    code = fixups(code, N.CODE, exe)
    from sboot import *
    start(0, ws=True)
    call('pause')
    call('write_memory', address=hex(N.CODE), data=code.hex())
    call('write_memory', address=hex(N.HOOK), data=N.jal(N.CODE).to_bytes(4, 'little').hex())
    assert rt(N.CODE, len(code)) == code
    print('installed', len(code), 'bytes', flush=True)
    call('breakpoint', action='add', type='execute', address='0x80010000')     # accurate CPU (debug interpreter)
    LO, SH = 0x8005E68C + 0x14A0, 0x14A0
    call('continue')
    seen = {}
    t0 = time.monotonic()
    while time.monotonic() - t0 < secs:
        b = rt(LO, 0x44)
        f = lambda a: struct.unpack_from('<i', b, a - 0x8005E68C)[0]
        fr = f(0x8005E6C4)
        if fr not in seen:
            seen[fr] = (f(0x8005E6A8), f(0x8005E6AC), f(0x8005E6BC))
    call('breakpoint', action='remove', type='execute', address='0x80010000')
    rows = [v for k, v in sorted(seen.items())][2:]
    cpu = [r[0] for r in rows]
    q = lambda x, p: sorted(x)[int(len(x) * p)]
    print(dict(tag=tag, frames=len(rows), cpu_mean=round(statistics.mean(cpu)), cpu_p95=q(cpu, .95), cpu_max=max(cpu),
               slow=sum(1 for r in rows if r[2] > 2), slow_pct=round(100 * sum(1 for r in rows if r[2] > 2) / len(rows), 1)))
