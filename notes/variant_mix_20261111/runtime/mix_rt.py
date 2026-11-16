"""1st Groove variants in MIX dance their BAG2 counterpart's MIX command lists (2026-11-11).

Task-owned DuckStation (MCP port 2391, private card copy) on the test image BAG2_build/tests/variant-mix.
Cold boots, real pad input, no save states. In each match, both sides chose MIX; the script reads what the
game itself uses: g_PlayerCommandMode, the player's character slot, the live (relinked) CommandTableShort /
CommandTableLong rows for [slot][MIX][side], and every list those pointers reach in RAM. They must equal
the retail BAG2 counterpart's MIX lists (extracted/USA BUST2.BIN overlay, same side). NORMAL is read too and
must still be the variant's BAG1 lists (bag1_commands.normal).

    python mix_rt.py vs1      # VS: P1 Heat (BAG1) v P2 Strike (BAG1), both MIX
    python mix_rt.py vs2      # VS: P1 Kelly (1G) v P2 Shorty (1G), both MIX
    python mix_rt.py camp     # ONE PLAYER: P1 Shorty (1G), MIX, first campaign match
"""
import json, os, struct, sys, time
from pathlib import Path
TASK = Path(__file__).resolve().parent
ROOT = TASK.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('VARIANT_MIX_MCP_URL', 'http://127.0.0.1:2391/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/variant-mix'))
sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
sys.path.insert(0, str(ROOT / 'tools'))
from css import *            # noqa: F401,F403
import drv
import bag1_commands as b
import build_frida_model as f
import native_tables as nt

MODE = sys.argv[1]
SHOTS = TASK / 'shots'; SHOTS.mkdir(exist_ok=True)
RESULTS = {'mode': MODE, 'image': str(drv.CUE), 'endpoint': drv.URL, 'checks': []}
# select family object, retail template id, template P1/P2 overlay rows, BAG1 id
VARIANTS = {'Heat (BAG1)': (0, 0, (93, 94), 0), 'Strike (BAG1)': (1, 1, (107, 108), 1),
            'Kelly (BAG1)': (4, 4, (97, 98), 4), 'Shorty (BAG1)': (5, 5, (105, 106), 5)}
MIX = 1
nt.layout()
TABLES = {t.name: t for t in nt.TABLES if t.name.startswith('CommandTable')}
RETAIL = f.kids(f.BAG2_BIN.read_bytes())


def check(name, ok, **info):
    RESULTS['checks'].append(dict(name=name, ok=bool(ok), **info))
    print(('PASS ' if ok else 'FAIL ') + name, info if info else '', flush=True)


def finish():
    (TASK / f'{MODE}_results.json').write_text(json.dumps(RESULTS, indent=1) + '\n')
    bad = [c['name'] for c in RESULTS['checks'] if not c['ok']]
    print('FAILED:' if bad else 'ALL PASS', bad)


def retail_lists(tpl, rows, side):
    dbi = next(k for k in f.kids(RETAIL[rows[side]]) if k[:4] == b'DBI_')
    return b.read_lists(dbi[12:], (0x801CC510, 0x801D3B64)[side], tpl, side)


def live_lists(slot, cfg, side):
    """{id: masks in input order} through the game's own table rows for [slot][cfg][side]."""
    out = {}
    for name, first, n in (('CommandTableShort', 0, 43), ('CommandTableLong', 50, 31)):
        t = TABLES[name]
        row = struct.unpack('<I', rt(t.new + slot * 32 + cfg * 8 + side * 4, 4))[0]
        ptrs = struct.unpack(f'<{n}I', rt(row, 4 * n))
        for i, p in enumerate(ptrs):
            if not p:
                continue
            m = []
            for _ in range(8):
                v = struct.unpack('<H', rt(p + 2 * len(m), 2))[0]
                if not v:
                    break
                m.append(v)
            out[first + i] = m[::-1]
    return out


def pick(name, side):
    choose(VARIANTS[name][0], side=side)
    for _ in range(2):                       # 01 BAG2, 02 BAG2 alt, 03 BAG1, 04 BAG1 alt
        tap('R1', .5, side)


def commit_mix(side):
    """Character Cross, then the command-mode cursor: Down once = MIX, Cross."""
    tap('Cross', .6, side)
    for _ in range(10):
        if cursor_state(side)['state'] == 2:
            break
        time.sleep(.2)
    tap('Down', .4, side); tap('Cross', .8, side)


def to_match(seconds=60):
    end = time.monotonic() + seconds
    while time.monotonic() < end and read(STATE) != 19:
        time.sleep(.3)
    time.sleep(4)


def verify(name, side):
    _, tpl, rows, bag1 = VARIANTS[name]
    slot = read(0x8005FB90 + 4 * side, 4, signed=True)
    mode = read(0x8005FBBC + side, 1)
    check(f'{name} side {side + 1}: MIX selected', mode == MIX, mode=mode, slot=slot)
    want = retail_lists(tpl, rows, side)
    got_mix = live_lists(slot, MIX, side)
    bad = sorted(c for c in set(want[MIX]) | set(got_mix) if c and want[MIX].get(c) != got_mix.get(c))
    check(f'{name} side {side + 1}: live MIX lists = BAG2 counterpart', not bad and len(got_mix) >= 73,
          slot=slot, differing=bad, ids=len(got_mix), sample={c: got_mix.get(c) for c in (1, 9, 39, 54, 80)})
    normal = b.normal(bag1)
    got_n = live_lists(slot, 0, side)
    badn = sorted(c for c in normal if got_n.get(c) != normal[c])
    check(f'{name} side {side + 1}: live NORMAL lists still BAG1', not badn, differing=badn)


def vs(p1, p2):
    boot(speed=2); two_player(); time.sleep(1)
    pick(p1, 0); pick(p2, 1)
    shot(f'{MODE}_01_select', SHOTS)
    commit_mix(0); commit_mix(1)
    for _ in range(20):
        if read(SELECT) == 3:
            break
        time.sleep(.3)
    tap('Cross', .3)
    to_match()
    call('pause'); shot(f'{MODE}_02_match', SHOTS)
    verify(p1, 0); verify(p2, 1)
    for k in range(3):
        call('continue'); time.sleep(6); call('pause'); shot(f'{MODE}_03_match_bar_{k}', SHOTS)
    call('continue')
    finish()


def camp(name):
    boot(speed=2); one_player(); time.sleep(1)
    pick(name, 0)
    shot(f'{MODE}_01_select', SHOTS)
    commit_mix(0)
    for _ in range(12):
        if read(STATE) != 13:
            break
        tap('Cross', 1.0)
    # ONE PLAYER plays its match in state 15 (VS uses 19); the match is on screen ~20 s after the commit.
    time.sleep(25)
    call('pause'); shot(f'{MODE}_02_match', SHOTS)
    check('campaign match reached (state 15, ONE PLAYER)', read(STATE) == 15 and read(GAMETYPE, 2) == 1,
          state=read(STATE), gametype=read(GAMETYPE, 2), p2=read(0x8005FB94, 4, signed=True))
    verify(name, 0)
    for k in range(3):
        call('continue'); time.sleep(4); call('pause'); shot(f'{MODE}_03_match_bar_{k}', SHOTS)
    call('continue')
    finish()


if MODE == 'vs1':
    vs('Heat (BAG1)', 'Strike (BAG1)')
elif MODE == 'vs2':
    vs('Kelly (BAG1)', 'Shorty (BAG1)')
elif MODE == 'camp':
    camp('Shorty (BAG1)')
else:
    raise SystemExit(__doc__)
