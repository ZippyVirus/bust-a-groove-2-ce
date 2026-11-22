"""P4 group B at runtime (NEW CE 2026-11-22): from a harness run's score_trace.jsonl, every bar of side `victim`
with a transformation status (CombatSide.status 7): the offered command, whether it was transformed (purify bit 0,
status_budget = the command it replaced) and what the bar judged (SideAnim.entered_cmd at the bar's last frame,
the miss flag). With a scripted perfect player, a transformed command judged as itself shows the pad judge accepts
the new command.

    python notes/combat_rebalance_20261117/runtime/xform_trace.py RUN_ID [--victim 0]
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ENV = json.loads((HERE.parent / 'harness/environment.json').read_text())
run = sys.argv[1]
victim = int(sys.argv[sys.argv.index('--victim') + 1]) if '--victim' in sys.argv else 0
trace = Path(ENV['data']) / run / 'score_trace.jsonl'
bars, order = {}, []
for line in trace.open(encoding='utf-8'):
    r = json.loads(line)
    c, s = r.get('combat'), r['sides'][victim]
    if not c:
        continue
    b = 16 * victim
    st, lvl, count, purify, budget = c[b + 10], c[b + 11], c[b + 12], c[b + 13], c[b + 4] | c[b + 5] << 8
    key = r['bar']
    if key not in bars:
        bars[key] = dict(bar=key, beat=r['beat'], offered=s['command'], status=st, level=lvl, count=count,
                         transformed=False, replaced=None)
        order.append(key)
    e = bars[key]
    if st == 7 and purify & 1 and s['command']:
        e.update(transformed=True, replaced=budget, offered=s['command'], level=lvl)
    e.update(judged_raw=s['judged_command'], miss_raw=s['miss'], score=r['scores'][victim])
# entered_cmd is set at beat 4 + the Good window and read back here at the next bar's frames: the judgement of the
# command offered at bar k appears with bar k + 4 (observed 2026-11-22)
for i, k in enumerate(order):
    nxt = bars[order[i + 1]] if i + 1 < len(order) else {}
    bars[k]['judged'], bars[k]['miss'] = nxt.get('judged_raw'), nxt.get('miss_raw')
rows = [bars[k] for k in order if bars[k]['transformed'] or bars[k]['status'] == 7]
for e in rows:
    print(json.dumps({k: v for k, v in e.items() if not k.endswith('_raw')}))
t = [e for e in rows if e['transformed']]
ok = [e for e in t if e['judged'] == e['offered'] and not e['miss']]
print(f'transformed commands: {len(t)}, judged as the new command without a miss: {len(ok)}')
(HERE / f'xform_trace_{run}.json').write_text(json.dumps(rows, indent=1))
