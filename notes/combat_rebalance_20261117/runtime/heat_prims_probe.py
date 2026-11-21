"""What Heat's attack draws (NEW CE 2026-11-20, "Heat's 2nd groove attack not rendering").

Same match as heat_attack_probe.py (Heat P1 vs a CPU, VERSUS with CPU overrides). Once P1's attack slot 0 is flying
(stage 2), each of Heat_DrawAttack's four helpers (801CD150, 801CDB1C, 801CE22C, 801CE7F0) is caught on entry: the
primitive pointer (g_PrimNextPtr, exe 80052E10, initialised data: not relinked) before and after the helper runs
(step_out), and the packets it wrote, decoded (GP0 command, colour, vertices, texture page, CLUT). Writes
runtime/heat_prims_<tag>.json.

    python notes/combat_rebalance_20261117/runtime/heat_prims_probe.py [tag]
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
import drv  # noqa: E402

TAG = sys.argv[1] if len(sys.argv) > 1 else 'merge'
SLOTS, PRIM_NEXT = 0x801D1380, 0x80052E10
HELPERS = (0x801CD150, 0x801CDB1C, 0x801CE22C, 0x801CE7F0)


def decode(words):
    out, i = [], 0
    while i < len(words):
        tag = words[i]; n = tag >> 24
        body = words[i + 1:i + 1 + n]
        if not body:
            break
        cmd = body[0] >> 24
        rec = dict(cmd=hex(cmd), n=n, rgb=hex(body[0] & 0xFFFFFF))
        if 0x20 <= cmd < 0x40:                      # polygons
            textured, gouraud, quad = cmd & 4, cmd & 0x10, cmd & 8
            step = 1 + (1 if textured else 0) + (1 if gouraud else 0)
            verts = []
            for k in range(4 if quad else 3):
                base = 1 + k * step - (1 if gouraud and k == 0 else 0)
                if gouraud and k > 0:
                    base = k * step
                xy = body[base] if base < len(body) else 0
                verts.append((struct.unpack('<h', struct.pack('<H', xy & 0xFFFF))[0],
                              struct.unpack('<h', struct.pack('<H', xy >> 16))[0]))
            rec['verts'] = verts
            if textured and len(body) > 2:
                rec['clut'] = hex(body[2] >> 16)
                rec['tpage'] = hex(body[2 + step] >> 16) if 2 + step < len(body) else None
        elif 0x60 <= cmd < 0x80:                    # sprites
            rec['xy'] = (struct.unpack('<h', struct.pack('<H', body[1] & 0xFFFF))[0],
                         struct.unpack('<h', struct.pack('<H', body[1] >> 16))[0]) if len(body) > 1 else None
            if cmd & 4 and len(body) > 2:
                rec['clut'] = hex(body[2] >> 16)
        out.append(rec)
        i += 1 + n
    return out


def main():
    drv.boot(speed=2)
    if os.environ.get('OPTIONS_RAM_FIX'):
        for a, w in ((0x800A7810, 0x0C0288D8), (0x800A798C, 0x08028B1B), (0x800A79A8, 0x0C028B1B)):
            drv.call('write_memory', address=hex(a), data=w.to_bytes(4, 'little').hex())
    drv.call('write_memory', address='0x800527ff', data='00')
    drv.debug_stage(0, obj=0, p1_cpu=80, p2_cpu=80)
    drv.call('set_speed', speed=1)
    end = time.monotonic() + 900                 # a song; CPU launches are random
    while time.monotonic() < end:
        s = struct.unpack('<2h', drv.rt(SLOTS, 4))
        if s == (1, 2):
            break
        time.sleep(.05)
    else:
        raise RuntimeError('no flying attack')
    drv.call('pause')
    out = dict(tag=TAG, image=str(drv.CUE), helpers=[])
    for h in HELPERS:
        drv.call('breakpoint', action='add', address=hex(h), type='execute')
    seen = set()
    for _ in range(12):
        drv.call('continue')
        for _ in range(60):
            if drv.call('get_status').get('state') == 'paused':
                break
            time.sleep(.05)
        r = drv.call('read_registers'); pc = int(r['pc'], 16)
        if pc not in HELPERS or pc in seen:
            continue
        seen.add(pc)
        before = struct.unpack('<I', drv.rt(PRIM_NEXT, 4))[0]
        drv.call('breakpoint', action='remove', address=hex(pc), type='execute')
        drv.call('step_out')
        after = struct.unpack('<I', drv.rt(PRIM_NEXT, 4))[0]
        n = max(0, min(after - before, 0x2000))
        words = list(struct.unpack(f'<{n // 4}I', drv.rt(before, n))) if n else []
        prims = decode(words)
        out['helpers'].append(dict(helper=hex(pc), before=hex(before), after=hex(after), bytes=n, prims=prims[:40],
                                   count=len(prims)))
        print(hex(pc), 'wrote', n, 'bytes,', len(prims), 'packets', prims[:3], flush=True)
        if len(seen) == len(HELPERS):
            break
    drv.call('breakpoint', action='clear')
    drv.call('continue')
    (HERE / f'heat_prims_{TAG}.json').write_text(json.dumps(out, indent=1) + '\n')


if __name__ == '__main__':
    main()
