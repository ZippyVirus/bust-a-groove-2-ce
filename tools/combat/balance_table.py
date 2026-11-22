"""Character balance table (NEW CE 2026-11-20, user spec Part XX output 3).

Every playable character and version: category, recharge, light/heavy cost, knockdown, direct transfer, secondary
effects with duration, cap, counterplay and solo interaction. Values come from tools/combat/combat_tuning.json (what is
built); characters without a row use the generic row and are marked with their designed (not built) effect from the
spec, and the state of that design. Writes notes/combat_rebalance_20261117/BALANCE_TABLE.md.

    python tools/combat/balance_table.py
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
T = json.loads((ROOT / 'tools/combat/combat_tuning.json').read_text(encoding='utf-8'))
OUT = ROOT / 'notes/combat_rebalance_20261117/BALANCE_TABLE.md'
ROSTER = [(0, 'Heat'), (1, 'Strike'), (2, 'Comet'), (3, 'Tsutomu'), (4, 'Kelly'), (5, 'Shorty'), (6, 'Pander'),
          (7, 'Kitty-N'), (8, 'Hiro'), (9, 'Bi-O'), (10, 'Capoeira'), (11, 'Robo-Z Gold'), (12, 'Columbo'),
          (13, 'Sushi Boy'), (14, 'Chichi & Sally'), (15, 'Michael Doi'), (16, 'McLoad'), (17, 'Hustle Kong'),
          (19, 'Frida'), (20, 'Hamm'), (21, 'Pinky'), (22, 'Gas-O'), (23, 'Heat (1G)'), (24, 'Strike (1G)'),
          (32, 'Burger Dog'), (33, 'Kelly (1G)'), (34, 'Shorty (1G)'), (35, 'Hiro (1G)'), (36, 'Kitty-N (1G)'),
          (37, 'Capoeira (1G)'), (38, 'Robo-Z (1G)')]
# Spec Part X designs for characters still on the generic row: (category, light, heavy, rate hypothesis, state)
PATCH = 'built for the BAG2 version (effect module, 2026-11-21); this version keeps the generic row'
TRAP = 'built for the BAG2 version (trap module, 2026-11-22); this version keeps the generic row'
XFORM = 'built for the BAG2 version (transformation module, 2026-11-22); this version keeps the generic row'
JAM = 'built for the BAG2 version (interference module, 2026-11-22); this version keeps the generic row'
DESIGN = 'designed (spec Part X); not built: its effect family needs its own pool hooks (command row, pad judge or HUD)'
DESIGNS = {
    'Heat': ('power / control', 'Heat Haze: burn 10 meter, -25% meter gain 6 bars', 'Overheat: burn 30, -35% 8 bars', 0.95, PATCH),
    'Gas-O': ('control / balanced', 'Toxic Gas: -40% meter on Good awards (Just exempt) 6 bars', 'Containment: -60% 8 bars after recovery', 0.95, PATCH),
    'Columbo': ('trickster / rushdown', 'Copycat: copy 20% of the next 4 awards, cap 500', 'Imitation: copy 30% of 6, cap 1,200', 1.20, PATCH),
    'Shorty': ('rushdown / trickster', 'Candy Trap: a marked forbidden input', 'Cake Crush: 1-turn knockdown, short trap', 1.20, TRAP),
    'Strike': ('power / trap', 'Foot Trap: a marked forbidden arrow', 'Suppressing Fire: strong knockdown', 0.90, TRAP),
    'Burger Dog': ('rushdown / trickster', 'Grease Trap: a marked forbidden input', 'Burger Slam: 1-turn knockdown, short trap', 1.25, TRAP),
    'Tsutomu': ('rushdown / trap', 'Pop Quiz: false 4th-beat cue or forbidden input', 'Bucket Prank: 1-turn knockdown, stronger trick', 1.20, TRAP),
    'Frida': ('trickster / hybrid', 'Wet Paint: one upcoming input changed (shown first)', 'Wolf Hunt: 1-turn knockdown, larger change', 1.00, XFORM),
    'Comet': ('trickster / transformation', 'Transmutation: next command replaced by a valid one', 'Transformation: longer change', 1.00, XFORM),
    'Sushi Boy': ('trickster / transformation', 'as Comet', 'as Comet', 1.00, XFORM),
    'Capoeira': ('disruptor / hybrid', 'Alien Transmission: wobbling icons', 'Shrink Ray: 1-turn knockdown, resized icons', 1.05, XFORM),
    'Chichi & Sally': ('disruptor / hybrid', 'as Capoeira (shrink ray)', 'as Capoeira', 1.05, XFORM),
    'Kitty-N': ('disruptor / precision', 'Dazzle: afterimages over the row', 'Claw Drop: strong knockdown', 1.10, JAM),
    'Michael Doi': ('disruptor / precision', 'as Kitty-N (claw)', 'as Kitty-N', 1.10, JAM),
    'Kelly': ('disruptor / trickster', 'False Alarm: misleading 4th-beat cue', 'Sonic Shock: 1-turn knockdown, brief cue interference', 1.15, JAM),
    'McLoad': ('disruptor / trickster', 'as Kelly (megaphone words)', 'as Kelly', 1.15, JAM),
    'Bi-O': ('disruptor / infection', 'Blood Veil: partial row cover', 'Infection: 1-turn knockdown, Justs cleanse', 1.00, JAM),
}
FAMILY = {'Heat (1G)': 'Heat', 'Strike (1G)': 'Strike', 'Kelly (1G)': 'Kelly', 'Shorty (1G)': 'Shorty', 'Hiro (1G)': 'Hiro',
          'Kitty-N (1G)': 'Kitty-N', 'Capoeira (1G)': 'Capoeira', 'Hustle Kong': None}
st = T['status']


def effect_text(row, heavy):
    e = row['effect']
    if e == 'siphon':
        return f"Siphon {st['siphon']['share_pct'][heavy]}% of the next {st['siphon']['awards'][heavy]} awards, cap {st['siphon']['cap'][heavy]}"
    if e == 'curse':
        c = st['curse']
        return f"Curse {c['share_pct'][heavy]}% for {c['bars'][heavy]} judged bars, cap {c['cap'][heavy]}, {c['purify'][heavy]} Justs cleanse"
    if e == 'gravity':
        return f"Gravity: next {st['gravity']['commands'][heavy]} commands {'rotated, feedback hidden' if heavy else 'mirrored'}"
    if e == 'drain':
        burn = row.get('burn', [0, 0])[heavy] * T['meter']['burn_step']
        just = ' (a Just keeps full value)' if row.get('just_exempt', [0, 0])[heavy] else ''
        return (f"{'burn ' + str(burn) + ' meter, then ' if burn else ''}-{row['effect_arg'][heavy]}% meter gain{just} "
                f"for {st['drain']['bars'][heavy]} bars once up")
    if e == 'copy':
        return f"Copy {row['effect_arg'][heavy]}% of the next {st['copy']['awards'][heavy]} awards, cap {st['copy']['cap'][heavy]}"
    if e == 'trap':
        n = row['commands'][heavy]
        if not n:
            return 'no status'
        what = {'arrow': 'an arrow', 'face': 'a face button', 'mirror': 'the mirror of a used arrow',
                'any': 'any button the mode reads'}[row['trap_kind']]
        meter = row.get('meter_penalty', 0) * T['meter']['burn_step']
        return (f"Trap: {what} marked as forbidden for the next {n} command{'s' if n > 1 else ''} once up; a press costs "
                f"{st['trap']['penalty'][heavy]} points{f' and {meter} meter' if meter else ''}, once per command")
    if e == 'transform':
        n, k = row['commands'][heavy], row['transform'][heavy]
        cmds = f"the next {n} command{'s' if n > 1 else ''} once up"
        return {'swap': f'Transmutation: {cmds}, each replaced by another command of the same length (shown first)',
                'paint': f"Paint: {cmds}, each changed into the nearest other command of the same length (fewest changed "
                         f"steps, the final button kept when it can{'; up to one step more' if heavy else ''}; shown first)",
                'wobble': f'Alien Transmission: the icons of {cmds} wobble (input unchanged)',
                'shrink': f'Shrink Ray: the icons of {cmds} at 3/4 size (input unchanged)'}[k]
    if e == 'interfere':
        n, k = row['commands'][heavy], row['interfere'][heavy]
        if not n:
            return 'no status'
        cmds = f"the next {n} command{'s' if n > 1 else ''} once up"
        return {'dazzle': f'Dazzle: pink afterimages beside the icons of {cmds} (input unchanged)',
                'false_cue': f"False Alarm: a hollow ring pulses on the 4th-beat box between beats "
                             f"{'2-3 and 3-4, the row shaking' if heavy else '3 and 4'} for {cmds} (timing unchanged)",
                'blood': f"Blood: translucent splats over {'two earlier icons' if heavy else 'one earlier icon'} of {cmds}, "
                         f"never the final button; each Just takes a command off"}[k]
    return 'none'


def counterplay(row):
    e = row['effect']
    base = 'Block (R2 Good), Dodge (R2 Just); Counter (R1 Good) beats a light; Reflect (R1 Just) beats both'
    extra = {'siphon': '; score well while siphoned: the cap limits theft', 'curse': '; Just commands cleanse',
             'gravity': '; read the real inputs (accepted input unchanged)', 'drain': '; Justs keep meter flowing (light)' if any(row.get('just_exempt', [])) else '; the drain counts bars only once you are up',
             'copy': '; the victim keeps its points; the cap limits the swing',
             'trap': '; never press the marked button (it is never one of the command\'s); one stray press does not '
                     'break the command',
             'transform': '; read the row: the changed command is shown before its input starts',
             'interfere': '; the real icons and the real 4th-beat cue stay readable: ignore the hollow ring and '
                          'afterimages'}.get(e, '')
    return base + extra


def solo(row):
    e = row['effect']
    return {'siphon': 'continues into the victim\'s solo awards (capped)', 'curse': 'continues into solos; Justs keep cleansing',
            'gravity': 'counts commands shown, solo rows included', 'drain': 'continues into solos (meter gain only)',
            'copy': "continues into the victim's solo awards (capped)",
            'trap': 'counts commands shown, solo rows included; heavy hands the next solo to the attacker',
            'transform': 'counts commands offered, solo rows included (specials and two-bar moves are not changed)',
            'interfere': 'counts commands shown, solo rows included'}.get(
        e, 'heavy hands the next solo to the attacker')


def main():
    prof = {p['name']: p for p in T['profiles']}
    by_id = {}
    for p in T['profiles']:
        for i in p.get('ids', []):
            by_id[i] = p
    lines = ['# BAG2CE character balance table (generated by tools/combat/balance_table.py)', '',
             'Shared rules for everyone: a match starts with 1 circle (2 max); a light costs 1 circle, a heavy 2; '
             'heavy = the offered command\'s inputs, then R1 instead of the final button; no attacks or defences in solos; '
             'no attack at a downed opponent. Rows marked "generic" use the generic profile; their own effect is designed '
             '(spec Part X) but not built. Numbers: meter rate (x), knockdown turns light/heavy, points moved light/heavy.', '',
             '| ID | Character | Category | Rate | Cost L/H | Knockdown L/H | Points L/H | Light effect | Heavy effect | Counterplay | Solo | State |',
             '|---|---|---|---|---|---|---|---|---|---|---|---|']
    for cid, name in ROSTER:
        row = by_id.get(cid, prof['generic'])
        built = row['name'] != 'generic'
        fam = FAMILY.get(name)
        if built:
            cat = ' / '.join(row.get('category', []))
            le, he = effect_text(row, 0), effect_text(row, 1)
            state = 'built' + (' (effect module in the character overlay)' if row['effect'] != 'none' else '')
            rate = row['rate']
        else:
            d = DESIGNS.get(name) or (DESIGNS.get(fam) if fam else None)
            cat = (d[0] + ' (designed)') if d else 'balanced'
            le = ('generic; designed: ' + d[1]) if d else 'none'
            he = ('generic; designed: ' + d[2]) if d else 'none'
            state = d[4] if d else 'generic by design'
            rate = row['rate']
            if fam and d:
                state += f'; 1st Groove version: own design pending (spec: alternate versions not identical)'
        lines.append(f"| {cid} | {name} | {cat} | {rate:.2f} | 1 / 2 | {row['kd'][0]} / {row['kd'][1]} | "
                     f"{row['transfer'][0]} / {row['transfer'][1]} | {le} | {he} | {counterplay(row)} | {solo(row)} | {state} |")
    lines += ['', 'Defence values (all characters): Block refunds the attacker 25 meter (a heavy still moves 200 points); '
              'Dodge gives the defender 10 meter (up to 1.5x while leading); Counter costs the defender 250 and the '
              'attacker 150 points and gives the defender 20 meter; Reflect sends the attack back (+100 points per '
              'reflect). Comeback: meter gains up to 1.40x at a 10,000 x N / 256 deficit.', '']
    OUT.write_text('\n'.join(lines), encoding='utf-8', newline='\n')
    print('wrote', OUT.relative_to(ROOT), len(ROSTER), 'characters')


if __name__ == '__main__':
    main()
