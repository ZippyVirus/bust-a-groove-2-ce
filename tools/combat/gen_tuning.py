"""Emit decomp/game_flow/match_judge/combat_tuning.h from tools/combat/combat_tuning.json (NEW CE, 2026-11-18).

combat_tuning.json is the only place combat values are typed (plan 4.3). The header holds them as
compile-time constants (no RAM unless a rule reads a table) plus the profile rows. Every value is
range-checked; an out-of-range value stops the generator.

    python tools/combat/gen_tuning.py          # write the header
    python tools/combat/gen_tuning.py --check  # fail if the header is out of date
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = Path(__file__).with_name('combat_tuning.json')
HEADER = ROOT / 'decomp/game_flow/match_judge/combat_tuning.h'
EFFECTS = {'none': 0, 'siphon': 1, 'curse': 2, 'gravity': 3, 'drain': 4, 'copy': 5, 'trap': 6,
           'transform': 7, 'interfere': 8}   # drain, copy: 2026-11-20; trap, transform, interfere: 2026-11-22
TRAP_KINDS = {'arrow': 0, 'face': 1, 'mirror': 2, 'any': 3}   # combat_fx_module.c trap_button (P4 group A)
TRANSFORM_KINDS = {'swap': 0, 'paint': 1, 'wobble': 2, 'shrink': 3}   # combat_fx_module.c KIND (P4 group B)
INTERFERE_KINDS = {'dazzle': 0, 'false_cue': 1, 'blood': 2}          # combat_fx_module.c KIND (P4 group C)
CATEGORIES = {'power': 1, 'trickster': 2, 'disruptor': 3, 'control': 4, 'rushdown': 5, 'balanced': 6, 'trap': 7,
              'hybrid': 8, 'transformation': 9}


def need(cond, what):
    if not cond:
        raise ValueError('combat_tuning.json: ' + what)


def rng(v, lo, hi, what):
    need(isinstance(v, int) and lo <= v <= hi, f'{what} = {v!r} outside {lo}..{hi}')
    return v


def build(t):
    m, g, c, d = t['meter'], t['gain'], t['comeback'], t['defence']
    cap = rng(m['capacity'], 100, 255, 'meter.capacity')
    circle = rng(m['circle'], 1, cap, 'meter.circle')
    need(cap % circle == 0 and cap // circle == 2, 'meter.capacity must be two circles (the HUD draws two)')
    out = {
        'CB_CIRCLE_Q8': circle * 256,
        'CB_CAPACITY_Q8': cap * 256,
        'CB_START_Q8': rng(m['start'], 0, cap, 'meter.start') * 256,
        'CB_CLASSIC_START_Q8': rng(m['classic_start'], 0, cap, 'meter.classic_start') * 256,
        'CB_LIGHT_COST_Q8': rng(m['light_cost'], 1, cap, 'meter.light_cost') * 256,
        'CB_HEAVY_COST_Q8': rng(m['heavy_cost'], 1, cap, 'meter.heavy_cost') * 256,
        'CB_METER_FULL_SFX': rng(m['full_sfx'], 0, 0x1F, 'meter.full_sfx'),
        'CB_METER_FULL_VOLUME': rng(m['full_volume'], 0, 127, 'meter.full_volume'),
        'CB_GAIN_GOOD': rng(g['good'], 0, 100, 'gain.good'),
        'CB_GAIN_JUST': rng(g['just'], 0, 100, 'gain.just'),
        'CB_TWO_BAR_FACTOR': rng(g['two_bar_factor'], 1, 4, 'gain.two_bar_factor'),
        'CB_SOLO_Q8': rng(g['solo_q8'], 0, 256, 'gain.solo_q8'),
        'CB_COMEBACK_DEFICIT': rng(c['deficit'], 1, 60000, 'comeback.deficit'),
        'CB_COMEBACK_SLOPE_Q8': rng(c['slope_q8'], 0, 256, 'comeback.slope_q8'),
        'CB_JUST_LAUNCH_REFUND': rng(t['launch']['just_refund'], 0, cap, 'launch.just_refund'),
        'CB_BLOCK_REFUND': rng(d['block_refund'], 0, cap, 'defence.block_refund'),
        'CB_BLOCK_HEAVY_TRANSFER': rng(d['block_heavy_transfer'], 0, 5000, 'defence.block_heavy_transfer'),
        'CB_BLOCK_LIGHT_TRANSFER': rng(d['block_light_transfer'], 0, 5000, 'defence.block_light_transfer'),
        'CB_BLOCK_HEAVY_METER': rng(d['block_heavy_meter_loss'], 0, cap, 'defence.block_heavy_meter_loss'),
        'CB_COUNTER_HEAVY_DEFENDER_LOSS': rng(d['counter_heavy_defender_loss'], 0, 5000, 'defence.counter_heavy_defender_loss'),
        'CB_COUNTER_HEAVY_REWARD': rng(d['counter_heavy_reward'], 0, cap, 'defence.counter_heavy_reward'),
        'CB_DODGE_REWARD': rng(d['dodge_reward'], 0, cap, 'defence.dodge_reward'),
        'CB_COUNTER_DEFENDER_LOSS': rng(d['counter_defender_loss'], 0, 5000, 'defence.counter_defender_loss'),
        'CB_COUNTER_ATTACKER_LOSS': rng(d['counter_attacker_loss'], 0, 5000, 'defence.counter_attacker_loss'),
        'CB_COUNTER_REWARD': rng(d['counter_reward'], 0, cap, 'defence.counter_reward'),
        'CB_REFLECT_TRANSFER_STEP': rng(d['reflect_transfer_step'], 0, 1000, 'defence.reflect_transfer_step'),
        'CB_LEADER_BONUS_Q8': rng(d['leader_bonus_q8'], 0, 256, 'defence.leader_bonus_q8'),
        'CB_POSE_GUARD_HEAVY': rng(t['pose_guard_heavy'], 0, 1, 'pose_guard_heavy'),
    }
    sb = g['streak_bonus']
    need(sorted(sb) == ['6', '7', '8'], 'gain.streak_bonus must name streaks 6, 7 and 8 (the pop-up words)')
    for k in '678':
        out[f'CB_STREAK_BONUS_{k}'] = rng(sb[k], 0, 100, f'gain.streak_bonus.{k}')
    need(g['two_bar_ids'] == [4, 10, 16, 22, 30, 36, 40, 42],
         'gain.two_bar_ids must equal the game\'s two-bar moves (match_judge.c is_two_bar)')
    cpu = t['cpu']
    out.update(CB_CPU_LAUNCH_BASE=rng(cpu['launch_base_in_32'], 0, 32, 'cpu.launch_base_in_32'),
               CB_CPU_LAUNCH_DOUBLE=rng(cpu['launch_double_when_trailing'], 0, 1, 'cpu.launch_double_when_trailing'),
               CB_CPU_HEAVY_DIV=rng(cpu['heavy_level_div'], 1, 1024, 'cpu.heavy_level_div'),
               CB_CPU_SWITCH_DIV=rng(cpu['defence_switch_level_div'], 1, 1024, 'cpu.defence_switch_level_div'),
               CB_CPU_ANSWER_ADD=rng(cpu['answer_add'], 0, 140, 'cpu.answer_add'))
    for i, v in enumerate(cpu['gravity_slip_pct']):
        out[f'CB_CPU_GRAVITY_SLIP_{i}'] = rng(v, 0, 100, 'cpu.gravity_slip_pct')
    pr = t['progress']
    out.update(CB_PROGRESS_GOOD=rng(pr['good'], 0, 20, 'progress.good'),
               CB_PROGRESS_JUST=rng(pr['just'], 0, 20, 'progress.just'),
               CB_PROGRESS_FINISHER=rng(pr['finisher_bonus'], 0, 20, 'progress.finisher_bonus'),
               CB_PROGRESS_MISS=rng(pr['miss'], -20, 0, 'progress.miss'))
    th = pr['thresholds']
    need(len(th) == 4 and th == sorted(th), 'progress.thresholds: four rising values')
    for i, v in enumerate(th):
        out[f'CB_LEVEL_{i + 1}'] = rng(v, 1, 255, 'progress.thresholds')
    gr = t['groove']
    need(len(gr['values']) == 3, "groove.values: COOL, CHILLIN', FREEZE")
    for i, v in enumerate(gr['values']):
        out[f'CB_GROOVE_VALUE_{i}'] = rng(v, 1, 9, 'groove.values')
    need(gr['lamps'] == 9, 'groove.lamps: the HUD bar has 9 lamps (3 columns of 3)')
    out.update(CB_GROOVE_LAMPS=gr['lamps'],
               CB_GROOVE_EARLIEST_Q8=rng(gr['earliest_q8'], 1, 255, 'groove.earliest_q8'),
               CB_GROOVE_DEADLINE_Q8=rng(gr['deadline_q8'], gr['earliest_q8'], 255, 'groove.deadline_q8'),
               CB_GROOVE_DEADLINE_LAMPS=rng(gr['deadline_lamps'], 0, 8, 'groove.deadline_lamps (0: no late shortcut)'),
               CB_GROOVE_OPEN_LAMPS=rng(gr['open_lamps'], 1, 10, 'groove.open_lamps (10: never, for measuring)'),
               # 2026-11-21: at least the 8 prize bars (32 beats) plus the roulette and the wait for a shared section
               CB_GROOVE_LEFT_BEATS=rng(gr['left_beats'], 40, 128, 'groove.left_beats (beats left for the draw to open)'),
               # 2026-11-25: even odds tilted to the trailing side, and the level prize (combat.c Groove_OddsP1)
               CB_GROOVE_LAMP_Q8=rng(gr['lamp_q8'], 0, 14, 'groove.lamp_q8 (per lamp of difference, 9 lamps)'),
               CB_GROOVE_CATCHUP_Q8=rng(gr['catchup_q8'], 0, 128, 'groove.catchup_q8 (at the full comeback deficit)'),
               CB_GROOVE_MIN_Q8=rng(gr['min_q8'], 26, 128, 'groove.min_q8 (each side keeps at least this chance)'),
               CB_GROOVE_PRIZE_BARS=rng(gr['prize_bars'], 1, 8, 'groove.prize_bars (double bars for the winner)'))
    for k, side in (('p1', 1), ('p2', 2)):
        rgb = [rng(v, 0, 255, f'groove.tint.{k}') for v in gr['tint'][k]]
        out[f'CB_GROOVE_TINT_{side}'] = f'0x{rgb[2]:02X}{rgb[1]:02X}{rgb[0]:02X}'
        out[f'CB_GROOVE_CLUT_{side}'] = rng(gr['clut'][k], 0, 2, f'groove.clut.{k}')
    out['CB_GROOVE_STEP_FRAMES'] = rng(gr['step_frames'], 1, 16, 'groove.step_frames')
    for k in ('step', 'stop'):                  # common-bank sound ids (menu cursor 0x18, decide 0x17) and volumes
        out[f'CB_GROOVE_SFX_{k.upper()}'] = rng(gr['sfx'][k], 0, 0x1F, f'groove.sfx.{k}')
        out[f'CB_GROOVE_SFX_{k.upper()}_VOLUME'] = rng(gr['sfx'][k + '_volume'], 0, 127, f'groove.sfx.{k}_volume')
    st = t['status']
    for i in (0, 1):                            # per strength since 2026-11-20 (Hiro's light Siphon)
        out[f'CB_SIPHON_AWARDS_{i}'] = rng(st['siphon']['awards'][i], 0, 50, 'status.siphon.awards')
        out[f'CB_SIPHON_CAP_{i}'] = rng(st['siphon']['cap'][i], 0, 30000, 'status.siphon.cap')
    for i in (0, 1):
        out[f'CB_SIPHON_PCT_{i}'] = rng(st['siphon']['share_pct'][i], 0, 100, 'status.siphon.share_pct')
        out[f'CB_CURSE_PCT_{i}'] = rng(st['curse']['share_pct'][i], 0, 100, 'status.curse.share_pct')
        out[f'CB_CURSE_PURIFY_{i}'] = rng(st['curse']['purify'][i], 2, 20, 'status.curse.purify (one Just never cleanses)')
        out[f'CB_CURSE_CAP_{i}'] = rng(st['curse']['cap'][i], 0, 30000, 'status.curse.cap')
        out[f'CB_CURSE_BARS_{i}'] = rng(st['curse']['bars'][i], 1, 64, 'status.curse.bars')
        out[f'CB_GRAVITY_COMMANDS_{i}'] = rng(st['gravity']['commands'][i], 0, 8, 'status.gravity.commands')
        out[f'CB_DRAIN_BARS_{i}'] = rng(st['drain']['bars'][i], 0, 32, 'status.drain.bars')
        out[f'CB_COPY_AWARDS_{i}'] = rng(st['copy']['awards'][i], 0, 32, 'status.copy.awards')
        out[f'CB_COPY_CAP_{i}'] = rng(st['copy']['cap'][i], 0, 30000, 'status.copy.cap')
    for i in (0, 1):                            # P4 group A (2026-11-22): points per sprung trap, per strength
        out[f'CB_TRAP_PENALTY_{i}'] = rng(st['trap']['penalty'][i], 0, 1000, 'status.trap.penalty')
    out['CB_TRAP_CPU_SLIP'] = rng(t['cpu']['trap_slip'], 8, 255, 'cpu.trap_slip (chance in 256 + level)')
    for i, v in enumerate(t['cpu']['transform_slip_pct']):     # P4 group B: per bar, as gravity_slip_pct
        out[f'CB_CPU_TRANSFORM_SLIP_{i}'] = rng(v, 0, 100, 'cpu.transform_slip_pct')
    for i, v in enumerate(t['cpu']['interfere_slip_pct']):     # P4 group C: per bar, as gravity_slip_pct
        out[f'CB_CPU_INTERFERE_SLIP_{i}'] = rng(v, 0, 100, 'cpu.interfere_slip_pct')
    out['CB_BURN_STEP'] = rng(t['meter']['burn_step'], 1, 50, 'meter.burn_step')
    rows = []
    for p in t['profiles']:
        rate = p['rate']
        need(isinstance(rate, (int, float)) and 0.5 <= rate <= 1.99, f'{p["name"]}: rate {rate} outside 0.5..1.99')
        kd = [rng(v, 0, 3, f'{p["name"]}.kd') for v in p['kd']]     # 3 since 2026-11-23 (trial knockdowns)
        tr = [rng(v, 0, 5000, f'{p["name"]}.transfer') for v in p['transfer']]
        need(p['effect'] in EFFECTS, f'{p["name"]}: unknown effect {p["effect"]}')
        steal = [rng(v, 0, 1, f'{p["name"]}.steal') for v in p['steal']]
        cat = [CATEGORIES[c] for c in p['category']]
        # 2026-11-20: effect_arg = drain / copy percent per strength (emitted as a cut in 1/256); flags bits 2-3
        # Just-exempt drain, 4-5 / 6-7 burn in burn_step meter points
        arg = [round(rng(v, 0, 90, f'{p["name"]}.effect_arg') * 256 / 100) for v in p.get('effect_arg', [0, 0])]
        just = [rng(v, 0, 1, f'{p["name"]}.just_exempt') for v in p.get('just_exempt', [0, 0])]
        burn = [rng(v, 0, 3, f'{p["name"]}.burn (x burn_step)') for v in p.get('burn', [0, 0])]
        flags = steal[0] | steal[1] << 1 | just[0] << 2 | just[1] << 3 | burn[0] << 4 | burn[1] << 6
        if p['effect'] == 'trap':
            # P4 group A (2026-11-22): effect_arg = trapped commands per strength (raw); flags bits 2-3 the kind,
            # bits 4-5 the meter taken per sprung trap in burn_step points
            need('effect_arg' not in p and 'just_exempt' not in p and 'burn' not in p,
                 f'{p["name"]}: a trap takes commands, trap_kind and meter_penalty')
            arg = [rng(v, 0, 4, f'{p["name"]}.commands') for v in p['commands']]
            need(p['trap_kind'] in TRAP_KINDS, f'{p["name"]}: unknown trap_kind {p["trap_kind"]}')
            flags = steal[0] | steal[1] << 1 | TRAP_KINDS[p['trap_kind']] << 2 | \
                rng(p.get('meter_penalty', 0), 0, 3, f'{p["name"]}.meter_penalty (x burn_step)') << 4 | \
                rng(p.get('false_cue', 0), 0, 1, f'{p["name"]}.false_cue') << 6   # P4 group C: Pop Quiz's cue
        if p['effect'] == 'transform':
            # P4 group B (2026-11-22): effect_arg = transformed commands per strength (raw); flags bits 2-3 the
            # light kind, 4-5 the heavy kind
            need('effect_arg' not in p and 'just_exempt' not in p and 'burn' not in p,
                 f'{p["name"]}: a transformation takes commands and transform [light, heavy]')
            arg = [rng(v, 0, 4, f'{p["name"]}.commands') for v in p['commands']]
            need(all(k in TRANSFORM_KINDS for k in p['transform']), f'{p["name"]}: unknown transform {p["transform"]}')
            flags = steal[0] | steal[1] << 1 | TRANSFORM_KINDS[p['transform'][0]] << 2 | \
                TRANSFORM_KINDS[p['transform'][1]] << 4
        if p['effect'] == 'interfere':
            # P4 group C (2026-11-22): effect_arg = commands shown with interference per strength (raw); flags bits
            # 2-3 the light kind, 4-5 the heavy kind
            need('effect_arg' not in p and 'just_exempt' not in p and 'burn' not in p,
                 f'{p["name"]}: interference takes commands and interfere [light, heavy]')
            arg = [rng(v, 0, 4, f'{p["name"]}.commands') for v in p['commands']]
            need(all(k in INTERFERE_KINDS for k in p['interfere']), f'{p["name"]}: unknown interfere {p["interfere"]}')
            flags = steal[0] | steal[1] << 1 | INTERFERE_KINDS[p['interfere'][0]] << 2 | \
                INTERFERE_KINDS[p['interfere'][1]] << 4
        rows.append((p['name'], round(rate * 128), cat[0] | cat[1] << 4, kd, tr, EFFECTS[p['effect']], flags, arg, p.get('ids', [])))
    need(rows and rows[0][0] == 'generic', 'profiles[0] must be the generic row')
    return out, rows


def render(t):
    out, rows = build(t)
    lines = ['/* combat_tuning.h -- GENERATED by tools/combat/gen_tuning.py from tools/combat/combat_tuning.json.',
             ' * Do not edit; change the JSON and regenerate. NEW CE (combat rebalance). Q8 = meter points x 256. */',
             '#ifndef COMBAT_TUNING_H', '#define COMBAT_TUNING_H']
    lines += [f'#define {k:<28} {v}' for k, v in out.items()]
    row = lambda r: f'{{{r[1]}, 0x{r[2]:02X}, {{{r[3][0]}, {r[3][1]}}}, {{{r[4][0]}, {r[4][1]}}}, {r[5]}, {{{r[7][0]}, {r[7][1]}}}, {r[6]}}}'
    seen = set()
    for r in rows:
        for cid in r[8]:
            need(0 <= cid < 64 and cid not in seen, f'{r[0]}: id {cid} out of range or listed twice')
            seen.add(cid)
    # 2026-11-21: a profile with an effect is hosted by its character's effect module in the character's overlay
    # (tools/combat/fx_modules.py, decomp/combat_fx); the pool keeps the effect-less rows only.
    pool = [r for r in rows if not r[5]]
    fx = [r for r in rows if r[5]]
    need(all(r[8] for r in fx), 'a profile with an effect needs its character ids (its module goes into their overlays)')
    lines += ['', '/* Pool profile rows: {rate_q7, category, {kd light, kd heavy}, {transfer light, heavy}, effect, '
              '{effect_arg}, flags} */', f'#define CB_PROFILE_COUNT {len(pool)}']
    for i, r in enumerate(pool):
        lines.append(f'#define CB_PROFILE_{r[0].upper()} {i}')
    lines.append('#define CB_PROFILE_ROWS \\')
    lines += [f'    {row(r)}, /* {r[0]} */ \\' for r in pool]
    chain = ''.join(f'(ch) == {cid} ? CB_PROFILE_{r[0].upper()} : ' for r in pool for cid in r[8])
    lines += ['', '/* character id -> pool row; a character with an effect module gets its row from the module */',
              f'#define CB_POOL_PROFILE(ch) ({chain}CB_PROFILE_GENERIC)', '',
              '/* Effect-module rows (decomp/combat_fx/combat_fx_module.c, compiled per character with -DFX=NAME) */']
    for r in fx:
        lines += [f'#define CB_FX_{r[0].upper()}_ROW {row(r)}',
                  f'#define CB_FX_{r[0].upper()}_IDS {", ".join(map(str, r[8]))}']
    lines += ['', '#endif', '']
    return '\n'.join(lines)


def main():
    text = render(json.loads(SOURCE.read_text()))
    if '--check' in sys.argv:
        if not HEADER.exists() or HEADER.read_text() != text:
            raise SystemExit('combat_tuning.h is out of date: run python tools/combat/gen_tuning.py')
        return
    HEADER.write_bytes(text.encode())
    print('wrote', HEADER.relative_to(ROOT))


if __name__ == '__main__':
    main()
