"""Record two-reference proof results in the component annotations (NEW CE 2026-11-26).

Reads notes/ce_census_20261126/proof_*.json (tools/prove_game_flow.py) and, for every function entry of the component
whose result is known, writes `proof` = what was compared and the outcome; an entry that passed both references
(vanilla USA and the shipped CE image) becomes confidence Confirmed. Other keys are untouched.

    python tools/record_proofs.py
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FILES = {'dbi_4': ROOT / 'decomp/game_flow/annotations.json'}


def main():
    for p in sorted((ROOT / 'notes/ce_census_20261126').glob('proof_*.json')):
        d = json.loads(p.read_text(encoding='utf-8'))
        target = FILES.get(d.get('module_id'))
        if not target:
            continue
        ann = json.loads(target.read_bytes().decode('utf-8'))
        image = Path(d.get('image', '')).name
        changed = 0
        for sec in ann['sections']:
            for f in sec['functions']:
                e = f['entry'].upper()
                r, c = d.get('retail', {}).get(e), d.get('ce', {}).get(e)
                if not (r or c):
                    continue
                part = lambda row, what: (f"{what}: {row['result']} ({row['states']} states)" if row else f'{what}: not run')
                f['proof'] = (f"2026-11-26 tools/prove_game_flow.py {p.name}, unit {(r or c)['unit']}; shared C with BAG2CE 0 "
                              f"against the USA bytes and BAG2CE 1 against disc {image}. " +
                              part(r, 'vanilla') + '; ' + part(c, 'CE') + '.')
                if r and c and r['result'] == c['result'] == 'pass':
                    f['confidence'] = 'Confirmed'
                changed += 1
        target.write_bytes((json.dumps(ann, indent=1, ensure_ascii=False) + '\n').encode('utf-8'))
        print(target.relative_to(ROOT), changed, 'entries recorded from', p.name)


if __name__ == '__main__':
    main()
