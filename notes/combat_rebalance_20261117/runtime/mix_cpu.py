"""CPU in Mix mode (NEW CE 2026-11-19, plan 14 Phase 3 row 4: "the CPU can complete it"): cold boot, Options >
DEBUG > STAGE SELECT with both sides CPU at level 80, switch both sides' command mode to Mix (exe bytes 8005FBBC/BD,
a debug RAM write like the COMBAT RULES byte) as the match starts, then log every judged bar: completed command,
miss, or other. Pass: both sides complete most bars and every completed id was offered from a Mix list (the
side's command row in RAM equals tools/combat/mix_lists.json for that id).

    python notes/combat_rebalance_20261117/runtime/mix_cpu.py OBJ [STAGE] [TAG]
"""
import json
import os
import struct
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
from css import *            # noqa: F401,F403
import drv                   # noqa: E402
import native_tables as N    # noqa: E402

N.layout()
OUT = Path(__file__).resolve().parent     # (css's star import also defines HERE)
SHORT = next(t.new for t in N.TABLES if t.name == 'CommandTableShort')
LONG = next(t.new for t in N.TABLES if t.name == 'CommandTableLong')
LETTER = {0x1000: 'U', 0x2000: 'R', 0x4000: 'D', 0x8000: 'L', 0x10: 'T', 0x20: 'O', 0x40: 'X', 0x80: 'S'}
MODE, FLOW, DANCE = 0x8005FBBC, 0x8005E7BC, 0x8005FB98     # FLOW 3 = dancing; DANCE judged bars (phase0.py)


def rd(a, n):
    return bytes.fromhex(drv.call('read_memory', address=hex(a), size=n)['hex'] if isinstance(drv.call('read_memory', address=hex(a), size=n), dict) else '')


def mem(a, n):
    """A game global (Studio address, translated through the relink like phase0.py)."""
    return drv.raw(a, n)


def lst(side, cid):
    char = mem(0x8008A318 + side, 1)[0] & 31
    mode = mem(MODE + side, 1)[0]
    t = SHORT if cid < 50 else LONG
    row = struct.unpack('<I', drv.rt(t + char * 32 + mode * 8 + side * 4, 4))[0]      # relinked table: runtime address
    ptr = struct.unpack('<I', drv.rt(row + (cid if cid < 50 else cid - 50) * 4, 4))[0]
    words = struct.unpack('<16H', drv.rt(ptr, 32))
    out = []
    for w in words:
        if not w:
            break
        out.append(LETTER[w])
    return ' '.join(out[::-1])


def main():
    obj = int(sys.argv[1]) if len(sys.argv) > 1 else None
    stage = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    tag = sys.argv[3] if len(sys.argv) > 3 else 'cpu'
    lists = json.loads((ROOT / 'tools/combat/mix_lists.json').read_text(encoding='utf-8'))['characters']
    drv.boot(speed=1)
    drv.call('write_memory', address=hex(0x800527FE), data='00')          # COMBAT RULES = REBALANCE
    drv.debug_stage(stage, obj=obj, p1_cpu=80, p2_cpu=80)
    want_mode = int(os.environ.get('MIX_CPU_MODE', '1'))   # 1 Mix; 0 Normal for the baseline
    drv.write(MODE, bytes([want_mode, want_mode]))          # while the scene loads, before any command is chosen
    for _ in range(900):
        if drv.read(FLOW, 4) == 3:
            break
        time.sleep(.1)
    result = dict(stage=stage, obj=obj, bars=[], sides=[dict(done=0, miss=0, other=0, mix_ok=0, mix_bad=[]) for _ in (0, 1)])
    t0, seen = time.monotonic(), list(struct.unpack('<2i', mem(DANCE, 8)))
    while time.monotonic() - t0 < 150 and drv.read(FLOW, 4) == 3:
        counts = list(struct.unpack('<2i', mem(DANCE, 8)))         # judged bars per side (phase0.py DANCE)
        for s in (0, 1):
            if counts[s] == seen[s]:
                continue
            seen[s] = counts[s]
            S = result['sides'][s]
            cmd = struct.unpack('<h', mem(0x8005E2E8 + s * 0x24 + 0x16, 2))[0]
            if 1 <= cmd <= 42 or 50 <= cmd <= 80:
                S['done'] += 1
                seq = lst(s, cmd)
                if seq in {d['lists'][str(cmd)] for d in lists.values()}:   # a rebalanced Mix list
                    S['mix_ok'] += 1
                else:
                    S['mix_bad'].append((cmd, seq))
            elif 0x7C <= cmd <= 0x81:
                S['miss'] += 1
            else:
                S['other'] += 1
            result['bars'].append(dict(side=s, count=counts[s], cmd=cmd))
        time.sleep(.05)
    result['modes'] = list(mem(MODE, 2))
    for S in result['sides']:
        n = S['done'] + S['miss']
        S['completed_share'] = round(S['done'] / n, 3) if n else None
    result['mode'] = want_mode
    result['ok'] = (all(S['done'] >= 10 and (want_mode != 1 or not S['mix_bad']) for S in result['sides'])
                    and result['modes'] == [want_mode] * 2)
    (OUT / f'mixcpu_{tag}_results.json').write_text(json.dumps(result, indent=1) + '\n')
    print(json.dumps({k: v for k, v in result.items() if k != 'bars'}))


if __name__ == '__main__':
    main()
