"""Effect modules at runtime (NEW CE 2026-11-21, combat rebalance Phase D hosting, FX_MODULES.md).

For each select object given, a cold boot and a CPU-vs-CPU VERSUS match (P1 = the object, P2 picked by VERSUS):
both sides' character ids, CE_FxMod[side] and the tag it points at, whether the module's bytes in RAM (stub to end)
equal the built disc's (files/BUST2.BIN, relinked), and every status the match sets (CombatSide status / level /
count / owner module) with the time, for `seconds` of play. Optionally a RETRY from the pause menu, then the same
checks again (Setup runs again on a retry).

    python notes/combat_rebalance_20261117/runtime/fx_probe.py OBJ [OBJ ...] [--seconds 90] [--retry]
Writes runtime/fx_probe_<obj>.json.
"""
import json, os, struct, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
os.environ['DUCKSTATION_MCP_URL'] = os.environ.get('COMBAT_MCP_URL', 'http://127.0.0.1:2433/mcp')
os.environ.setdefault('BAG2CE_CANDIDATE', str(ROOT / 'BAG2_build/tests/combat-rebalance'))
sys.path.insert(0, str(ROOT / 'notes/gaso_port/runtime'))
sys.path.insert(0, str(ROOT / 'tools/combat'))
import drv  # noqa: E402
import fx_modules as FX  # noqa: E402
import hiro_jp as H  # noqa: E402

CAND = Path(os.environ['BAG2CE_CANDIDATE'])
SYM = json.loads((ROOT / 'decomp/timing_display/imported.json').read_text())['symbols']
FXMOD, COMBAT = SYM['CE_FxMod'], SYM['CE_Combat']
ACTORS = 0x80060E30                         # prelink; drv.read translates
FILES = (CAND / 'files/BUST2.BIN').read_bytes()
PRE_EXE = (CAND / 'prelink/SLUS_011.59').read_bytes()
MODULES = {cid: name for name, cid, _ in FX.modules()}


def module_bytes(cid, side):
    """The built (relinked) DBI body of character cid's side-`side` overlay, from the first copy."""
    rows, _ = FX.copies(FX.Exe(PRE_EXE), cid)
    row, child = next((r, c) for s, r, c in rows if s == side)
    dbi = H.children(H.entry(FILES, H.table(FILES), row))[child]
    return dbi[12:12 + struct.unpack_from('<I', dbi, 4)[0]]


def snapshot():
    out = []
    for side in (0, 1):
        actor = drv.read(ACTORS + 8 * side)
        ch = drv.rt(actor + 4, 1)[0]
        ptr = int.from_bytes(drv.rt(FXMOD + 4 * side, 4), 'little')
        rec = dict(side=side, character=ch, module=MODULES.get(ch), fxmod=f'{ptr:08X}')
        if ptr:
            rec['tag'] = f'{int.from_bytes(drv.rt(ptr, 4), "little"):08X}'
        if ch in MODULES:
            body = module_bytes(ch, side)
            start = ptr - FX.BASE[side] - 4 * FX.STUB_WORDS
            if ptr and 0 < start < len(body):
                ram = drv.rt(FX.BASE[side] + start, len(body) - start)
                rec['module_bytes_equal_disc'] = ram == body[start:]
                rec['module_span'] = f'+{start:#x}..+{len(body):#x}'
            else:
                rec['module_bytes_equal_disc'] = None
        out.append(rec)
    return out


def statuses(seconds, every=10):
    """Every status change, plus a sample every `every` seconds (score and meter show the match is running)."""
    seen, end, last, tick = [], time.monotonic() + seconds, None, time.monotonic()
    while time.monotonic() < end:
        raw = drv.rt(COMBAT, 32)
        now = [(raw[16 * s + 10], raw[16 * s + 11], raw[16 * s + 12], raw[16 * s + 8], raw[16 * s + 14], raw[16 * s + 9],
                raw[16 * s + 4] | raw[16 * s + 5] << 8) for s in (0, 1)]
        if now != last or time.monotonic() - tick >= every:
            tick = time.monotonic()
            score = [drv.read(0x8005FBE8 + 4 * s, 4, True) for s in (0, 1)]
            meter = [raw[16 * s] | raw[16 * s + 1] << 8 for s in (0, 1)]
            seen.append(dict(t=round(seconds - (end - time.monotonic()), 1), score=score, meter=meter,
                             sides=[dict(status=a, level=b, count=c, fx=d, owner=e, kd=f, budget=g)
                                    for a, b, c, d, e, f, g in now]))
            last = now
        time.sleep(.25)
    return seen


def wait_dancing(seconds=150):
    end = time.monotonic() + seconds
    while time.monotonic() < end and drv.read(0x8005E7BC) != 3:
        time.sleep(.3)
    time.sleep(3)


def run(obj, seconds, retry, p2_cpu=80):
    """VERSUS CPU vs CPU; with --retry a 1P match instead (the pause menu needs a human side), then RETRY."""
    drv.boot(speed=2)
    if retry:
        sys.path.insert(0, str(ROOT / 'notes/css_variants_20261101/runtime'))
        import css
        css.one_player(); time.sleep(1)
        drv.choose(obj); drv.tap('Cross', 1.0); drv.tap('Cross', 1.5)
    else:
        drv.debug_stage(0, obj=obj, p1_cpu=80, p2_cpu=p2_cpu)
    drv.call('set_speed', speed=1)
    wait_dancing()
    rec = dict(obj=obj, mode='1P + RETRY' if retry else f'VERSUS CPU 80 vs CPU {p2_cpu}', at_start=snapshot())
    print(json.dumps(rec['at_start']))
    rec['statuses'] = statuses(seconds)
    rec['after_play'] = snapshot()
    if retry:
        drv.tap('Start', 1.0)                   # pause menu (phase0.pause): Up selects RETRY (choice 0), X confirms
        drv.tap('Up', .6)
        rec['pause_choice'] = drv.read(0x8005FC08, 1)
        drv.tap('Cross', 2.0)
        time.sleep(4)
        wait_dancing(120)
        rec['after_retry'] = snapshot()
        rec['statuses_after_retry'] = statuses(min(seconds, 40))
    out = HERE / f'fx_probe_{obj}{"_retry" if retry else ""}{"" if p2_cpu == 80 else f"_p2cpu{p2_cpu}"}.json'
    out.write_text(json.dumps(rec, indent=1))
    print('wrote', out.name, json.dumps(rec['after_play']), json.dumps(rec.get('after_retry')))
    return rec


if __name__ == '__main__':
    args = sys.argv[1:]
    seconds = int(args[args.index('--seconds') + 1]) if '--seconds' in args else 90
    objs = [int(a) for i, a in enumerate(args) if a.isdigit() and (i == 0 or args[i - 1] not in ('--seconds', '--p2cpu'))]
    p2 = int(args[args.index('--p2cpu') + 1]) if '--p2cpu' in args else 80
    for o in objs:
        run(o, seconds, '--retry' in args, p2)
