"""Shot-change log of a trace_camera.py run, checked against STATIC_MAP / RUNTIME_CHECKS pools.

    python analyze_camera.py <tag>   -> out/<tag>/SUMMARY.md
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
tag = sys.argv[1]
ev = [json.loads(l) for l in (HERE / 'out' / tag / 'events.jsonl').read_text(encoding='utf-8').splitlines() if l.strip()]
which = next(e for e in ev if e['kind'] == 'setup')['which']
RA = {'80014318': 'intro', '8001769C': 'solo', '800156B0': 'result', '80015B98': 'Fever', '80015A70': 'Fever finale',
      '80015A54': 'Fever finale', '80018194': 'stage event', '80016C94': 'hand-over', '80016EC4': 'section rail',
      '80016EEC': 'section rail', '80018244': 'stage event', '8001827C': 'stage event', '80014D00': 'pre-solo orbit',
      '80017734': 'Fever strobe', '800177EC': 'Fever strobe', '80014574': 'blend wrapper'}
SOLO = {'shorty': set(range(4, 11)), 'heat': set(range(4, 21)) - {9}}
RESULT = {'shorty': {11, 12, 13, 14}, 'heat': set(range(21, 27))}
lines = [f'# Camera run {tag} ({which})', '', '| frame | event | beat | turn/left | step | shot / args | mode | note |',
         '|---|---|---|---|---|---|---|---|']
fails, last_blend = [], None
for e in ev:
    if e['kind'] != 'hit':
        if e['kind'] in ('armed', 'fixture_score_poke', 'song_done', 'end'):
            lines.append(f"| {e.get('frame')} | -- {e['kind']} | {e.get('beat')} | | {e.get('step')} | "
                         f"{ {k: e.get(k) for k in ('p1_score', 'p2_score', 'fever_mode', 'winner', 'state') if k in e} } | {e.get('mode')} | |")
        continue
    n, p = e['name'], e.get('probe', {})
    if n == 'C6_blend':
        if last_blend and e['frame'] - last_blend < 3:
            last_blend = e['frame']; continue
        last_blend = e['frame']
    if n == 'S10_stage_init':
        continue
    shot = p.get('shot'); note = ''
    ra = p.get('ra')
    if n == 'C3_play_slot':
        kind = RA.get(ra, ra)
        note = kind
        if kind == 'solo' and shot not in SOLO[which]:
            fails.append((e['frame'], 'solo id outside pool', shot))
        if kind == 'result' and shot not in RESULT[which]:
            fails.append((e['frame'], 'result id outside pool', shot))
        args = f"id {shot} ({kind}), a1 {p.get('a1')}"
    elif n in ('C8_start_track', 'C6_blend', 'C12_orbit_cut'):
        args = f"a0 {p.get('a0')}, ra {ra} ({RA.get(ra, '?')})"
    elif n == 'C1_intro':
        args = f"a0 slot {p.get('a0_slot')}, a1 {p.get('a1')}, a2 {p.get('a2')}"
    elif n == 'C15_stage_event':
        args = f"cue {p.get('cue')} type {p.get('type')} slot {p.get('slot_req')} len {p.get('len')}"
    elif n == 'C14_section_shot':
        args = f"prev turn {p.get('prev_turn')}"
    else:
        args = ''
    if which == 'shorty' and n in ('C11_presolo_arm', 'C12_orbit_cut', 'C13_flash'):
        fails.append((e['frame'], 'pre-solo/flash on Shorty', n))
    if p.get('dist') not in (0, None):
        fails.append((e['frame'], '8005E548 nonzero', p.get('dist')))
    lines.append(f"| {e.get('frame')} | {n} | {p.get('beat')} | {p.get('turn')}/{p.get('left')} | {p.get('step')} | {args} | "
                 f"{p.get('mode')} | slot now {p.get('slot')}{', tunnel ' + str(p.get('tunnel')) if which == 'shorty' else ''} {note} |")
watch = [e for e in ev if e['kind'] == 'hit_unknown']
lines += ['', f"8005E548 write-watch hits: {[(w.get('pc'), w.get('frame')) for w in watch]} (DuckStation reports the jump "
          "target 80014584 for the store in the delay slot at 80013EA4)", '',
          f"Checks: {'all pools respected' if not fails else fails}"]
text = '\n'.join(lines) + '\n'
(HERE / 'out' / tag / 'SUMMARY.md').write_text(text, encoding='utf-8', newline='\n')
print(text)
