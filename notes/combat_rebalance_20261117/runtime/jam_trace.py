"""P4 group C at runtime (NEW CE 2026-11-22): from a harness run's score_trace.jsonl, every bar of side `victim` with
the interference status (CombatSide.status 8): its level and count, the offered command and what the bar judged
(SideAnim.entered_cmd, read with bar k + 4 as in xform_trace.py) and the miss flag. With a scripted perfect player,
commands shown with interference and judged as offered show that only the drawing changed.

    python notes/combat_rebalance_20261117/runtime/jam_trace.py RUN_ID [--victim 0]
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
run = sys.argv[1]
victim = int(sys.argv[sys.argv.index('--victim') + 1]) if '--victim' in sys.argv else 0
trace = Path(ENV['data']) / run / 'score_trace.jsonl'
bars, order, hits = {}, [], 0
prev = 0
for line in trace.open(encoding='utf-8'):
    r = json.loads(line)
    c, s = r.get('combat'), r['sides'][victim]
    if not c:
        continue
    b = 16 * victim
    st, lvl, count, purify = c[b + 10], c[b + 11], c[b + 12], c[b + 13]
    if st == 8 and prev != 8:
        hits += 1
    prev = st
    key = r['bar']
    if key not in bars:
        bars[key] = dict(bar=key, beat=r['beat'], offered=s['command'], shown=False)
        order.append(key)
    e = bars[key]
    if st == 8 and purify & 2 and s['command']:
        e.update(shown=True, level=lvl, count=count, offered=s['command'])
    e.update(judged_raw=s['judged_command'], miss_raw=s['miss'])
for i, k in enumerate(order):
    nxt = bars[order[i + 1]] if i + 1 < len(order) else {}
    bars[k]['judged'], bars[k]['miss'] = nxt.get('judged_raw'), nxt.get('miss_raw')
rows = [bars[k] for k in order if bars[k]['shown']]
for e in rows:
    print(json.dumps({k: v for k, v in e.items() if not k.endswith('_raw')}))
ok = [e for e in rows if e['judged'] == e['offered'] and not e['miss']]
print(f'statuses applied: {hits}; bars shown with interference: {len(rows)}, judged as offered without a miss: {len(ok)}')
(HERE / f'jam_trace_{run}.json').write_text(json.dumps(dict(hits=hits, rows=rows), indent=1))
