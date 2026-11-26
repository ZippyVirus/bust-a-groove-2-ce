"""Summarise a trace_beatclock.py run against RUNTIME_CHECKS.md (static predictions for Shorty's song).

    python analyze_beat.py <tag>   -> out/<tag>/SUMMARY.md
"""
import json, struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
tag = sys.argv[1]
ev = [json.loads(l) for l in (HERE / 'out' / tag / 'events.jsonl').read_text(encoding='utf-8').splitlines() if l.strip()]
lines = []
P = lambda *a: lines.append(' '.join(str(x) for x in a))

# split into matches at each X1 (Xa_Play from Match_StartMusic)
match, cur = [], None
for e in ev:
    if e['kind'] == 'hit' and e['name'] == 'X1_Xa_Play':
        cur = []; match.append(cur)
    if cur is not None:
        cur.append(e)
    elif e['kind'] == 'hit':
        match.append([e]) if False else None


def hits(m, name):
    return [e for e in m if e['kind'] == 'hit' and e['name'] == name]


def pr(e):
    return e.get('probe', {}) if e else {}


P('| Match | X1 Xa_Play (a0, stage) | tick 0 (X3): clock | X5 step1->2 clock | X8 step2->3 clock / ahead | first FinishBar P1 clock / bar | bars started | FinishBar P1 | X11 step3->4 clock / beat | X12 length stop clock | X13 |')
P('|---|---|---|---|---|---|---|---|---|---|---|')
for i, m in enumerate(match):
    x1 = hits(m, 'X1_Xa_Play'); x3 = hits(m, 'X3_step0to1_tick0'); x5 = hits(m, 'X5_step1to2'); x8 = hits(m, 'X8_step2to3')
    fb = hits(m, 'X9_FinishBar_P1'); x7 = hits(m, 'X7_bar_start'); x11 = hits(m, 'X11_step3to4'); x12 = hits(m, 'X12_Xa_StopNow_length')
    x13 = hits(m, 'X13_match_finished')
    f = lambda L, k: pr(L[0]).get(k) if L else None
    P(f'| {i + 1} | {f(x1, "a0")}, {f(x1, "stage")} | {f(x3, "clock")} | {f(x5, "clock")} | {f(x8, "clock")} / {f(x8, "ahead")} | '
      f'{f(fb, "clock")} / {f(fb, "bar")} | {len(x7)} | {len(fb)} | {f(x11, "clock")} / {f(x11, "beat")} | {f(x12, "clock")} | {bool(x13)} |')
P('')
# bar timing: FinishBar clock - (BeatTimes[bar+3] + 5) needs the chart; report clock deltas between consecutive bars instead
for i, m in enumerate(match):
    fb = hits(m, 'X9_FinishBar_P1')
    if len(fb) > 2:
        d = [pr(b)['clock'] - pr(a)['clock'] for a, b in zip(fb, fb[1:])]
        P(f'match {i + 1}: FinishBar P1 spacing (ticks) min {min(d)} max {max(d)} n {len(d)}; bars judged {sorted(set(pr(b)["bar"] for b in fb))[:3]}..{sorted(set(pr(b)["bar"] for b in fb))[-2:]}')
    p2 = hits(m, 'X9_FinishBar_P2')
    P(f'match {i + 1}: FinishBar P2 hits {len(p2)} (P2 is the CPU in 1P: expected 0)')
P('')
other = [e for e in ev if e['kind'] != 'hit']
for e in other:
    if e['kind'] in ('match1_finished', 'continue_countdown', 'match2_dancing', 'paused', 'after_other_buttons',
                     'match3_dancing', 'early_retry_paused', 'match4_dancing', 'end'):
        P('--', e['kind'], {k: e.get(k) for k in ('clock', 'step', 'phase', 'beat', 'bar', 'judged', 'track', 'fade', 'pause', 'retry', 'finished', 'ok', 'state') if k in e})
    if e['kind'] == 'pause_samples':
        s = e['samples']
        P('-- pause samples', len(s), 'beat', sorted(set(x['beat'] for x in s)), 'bar', sorted(set(x['bar'] for x in s)),
          'step', sorted(set(x['step'] for x in s)), 'fade', [x['fade'] for x in s][:6], '...', [x['fade'] for x in s][-3:],
          'track', sorted(set(x['track'] for x in s)), 'clock first/last', s[0]['clock'], s[-1]['clock'])
P('')
for name in ('P1_pause_fade', 'P3_fade_end_stop', 'R1_retry', 'R2_xa_stop', 'R4_chart_load', 'R6_prepare_done',
             'C1_continue', 'C2_continue_reset', 'NO_scene_request', 'X14_CdlGetlocL'):
    hs = [e for e in ev if e['kind'] == 'hit' and e['name'] == name]
    P(f'{name}: {len(hs)} hits', [(h.get('frame'), {k: pr(h).get(k) for k in ("a0", "clock", "step", "phase", "beat", "track", "fade", "wait", "pause", "retry")}) for h in hs][:6])
text = '\n'.join(lines) + '\n'
(HERE / 'out' / tag / 'SUMMARY.md').write_text(text, encoding='utf-8', newline='\n')
print(text)
