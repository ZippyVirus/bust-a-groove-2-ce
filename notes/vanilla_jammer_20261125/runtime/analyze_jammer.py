"""Order and check the events of a trace_jammer.py run against RUNTIME_CHECKS.md.

    python analyze_jammer.py <tag> [<tag> ...]   -> out/<tag>/SUMMARY.md per tag
"""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
HANDLER = {(0, 0): '801CFDE4', (1, 0): '801D7438', (0, 7): '801CFAF0', (1, 7): '801D690C'}
NAME = {0: 'Heat', 7: 'Kitty-N'}


def analyse(tag):
    ev = [json.loads(l) for l in (HERE / 'out' / tag / 'events.jsonl').read_text(encoding='utf-8').splitlines() if l.strip()]
    setup = next(e for e in ev if e['kind'] == 'setup')
    chars = {0: setup['p1'], 1: setup['p2']}
    out = [f"# Jammer run {tag}: P1 {NAME[chars[0]]}, P2 {NAME[chars[1]]}", '']
    loaded = next((e for e in ev if e['kind'] == 'match_loaded'), {})
    out.append(f"match loaded: chars {loaded.get('chars')}, stage {loaded.get('stage')}, dispatch table P1 "
               f"{loaded.get('table_P1')} P2 {loaded.get('table_P2')}, slot words {loaded.get('slot_words')}")
    # split at each successful poke
    pokes = [i for i, e in enumerate(ev) if e['kind'] == 'hit' and e['name'] == 'F_force' and e.get('probe', {}).get('poked')]
    for n, start in enumerate(pokes):
        end = pokes[n + 1] if n + 1 < len(pokes) else len(ev)
        side = ev[start]['probe']['side']
        att, vic = chars[side], chars[1 - side]
        seg = [e for e in ev[start:end] if e['kind'] == 'hit' and e['name'] != 'F_force']
        out += ['', f"## Jammer {n + 1}: side {side + 1} ({NAME[att]}) attacks side {2 - side} ({NAME[vic]})",
                f"poke at frame {ev[start].get('frame')}: window {json.dumps(ev[start]['probe']['window'])[:300]}", '',
                '| frame | event | values |', '|---|---|---|']
        checks = {}
        for e in seg:
            nm = e['name']
            if nm in ('J1_judge_tick',) or (nm == 'J6_request_clip' and e['probe'].get('a2') not in ('0000006E', '000000CA', '000000CB')):
                continue
            if nm.startswith('J5') or nm == 'K3_kitty_p1' or nm == 'K3_kitty_p2' or nm.startswith('K3'):
                continue
            p = e.get('probe', {})
            out.append(f"| {e.get('frame')} | {nm} | {json.dumps(p)[:230]} |")
            checks.setdefault(nm, []).append(p)
        # pass/fail of the key expectations
        def first(k):
            for key in checks:
                if key.startswith(k):
                    return checks[key][0]
            return None
        j2 = first('J2'); j4 = first('J4'); j9 = first('J9'); j10 = first('J10'); v1 = first('V1'); v2 = first('V2')
        exp_v1 = '000000CA' if att == 0 else '000000CB'
        res = [
            ('J2 result 0x6E for the attacker', j2 and j2.get('a0') == '0000006E' and int(j2.get('s5'), 16) == side),
            ('J4 attack_state set, stock decremented', j4 and j4.get('t0') == '00000001'),
            ('J9 attack event fires once', len(checks.get('J9_attack_event', [])) == 1),
            (f"J10 handler {HANDLER[(side, att)]}", j10 and j10.get('v0') == HANDLER[(side, att)]),
            (f"V1 victim clip {exp_v1}", v1 and v1.get('v1') == exp_v1),
            ('V2 victim effect only for a Heat attacker', bool(v2) == (att == 0)),
        ]
        if att == 0:
            res += [(f'H1 Heat slot active (p{side + 1})', any(k.startswith('H1_') for k in checks)),
                    (f'H4a hit (p{side + 1})', any(k.startswith('H4a') for k in checks)),
                    (f'H5 or H4c slot freed (p{side + 1})', any(k.startswith('H5') or k.startswith('H4c') for k in checks))]
        else:
            res += [(f'K1 claw active (p{side + 1})', any(k.startswith('K1_') for k in checks)),
                    (f'K4a/b/c resolution (p{side + 1})', any(k.startswith('K4') for k in checks)),
                    (f'K5 claw ended (p{side + 1})', any(k.startswith('K5') for k in checks))]
        out += ['', '| Check | Result |', '|---|---|'] + [f"| {a} | {'PASS' if b else 'FAIL'} |" for a, b in res]
    text = '\n'.join(out) + '\n'
    (HERE / 'out' / tag / 'SUMMARY.md').write_text(text, encoding='utf-8', newline='\n')
    print(text)


for t in sys.argv[1:]:
    analyse(t)
