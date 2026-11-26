"""Write ../annotations_proposed.json (names verified on retail bytes in this pass). usage: python make_annotations.py"""
import json, os
HERE = os.path.dirname(os.path.abspath(__file__))
E = 'Main Executable'; G = 'Game Flow'
H1 = 'Heat - Costume 1 - P1'; H2 = 'Heat - Costume 1 - P2'
K1 = 'Kitty-N - Costume 1 - P1'; K2 = 'Kitty-N - Costume 1 - P2'
SRC = ' Retail USA bytes 2026-11-25, notes/vanilla_jammer_20261125 (static only).'
L = []


def a(c, addr, name, conf, ev, kind='function'):
    L.append({'component': c, 'address': addr, 'kind': kind, 'name': name, 'confidence': conf, 'evidence': ev + SRC})


# ---- main executable: functions
a(E, '8002ABA8', 'Anim_StepClip', 'Likely',
  'Per-frame clip step for one anim controller (a0 = ctrl, *ctrl = actor): frame += (ctrl+0x10 += ctrl+0x14)>>28 per tick '
  '(8002AC20..8002AC78), ctrl+0x20 -= g_FrameStep (8002AC80..8002AC90); clip event loop 8002ACB8..8002AF80 (types 1 '
  'Actor_SendEvent, 2 Sfx_Play, 3 Sfx_PlayInSlot side+0x11, 0x10 Actor_SendAttackEvent with ctrl+0x20); loop/hold at clip end '
  'by record byte +5 (8002AF88..8002AFF0); new clip: actor+0x154C = phys (8002B004), ctrl+0x1C = ctrl+0x20 = clip_param '
  '(8002B008/8002B00C); ends in 8002BEB4 (8002B3D4). Called by Actor_RequestClip (800288C4 and paired calls).')
a(E, '800306B4', 'Actor_SendAttackEvent', 'Confirmed',
  'Calls 80056674[actor[5]*18 + actor[4]](actor, a1, a2) (800306B8..800306EC). Only caller Anim_StepClip 8002AF60 for clip '
  'event type 0x10, a2 = anim ctrl +0x20 (clip ticks left); skipped in game types 3/4 (8002AF40..8002AF50).')
a(E, '8002BEB4', 'Actor_PoseAndCallbacks', 'Likely',
  'Unless paused (8005E7C4): pre-pose table 80052CE0[side*19+char] (8002C07C..8002C0A8), pose/draw, post-pose table '
  '80052D78[side*19+char] (8002C738..8002C768), then Actor_UpdateEffect 80019BA4 (8002C7B8). Called at the end of '
  'Anim_StepClip (8002B3D4). Draw part not decompiled.')
a(E, '80019BA4', 'Actor_UpdateEffect', 'Confirmed',
  'If actor+0x1724 != 0, jump table 800101F0[id-1] (80019BBC..80019C2C): id 1 -> 8001A8AC, 0x15 -> 80018DD8; called from '
  'Actor_PoseAndCallbacks 8002C7B8 unless paused.')
a(E, '8001A8AC', 'Effect_UpdateHitA', 'Likely',
  'Steps/draws the 8 particles at actor+0x15A0 (stride 0x30); plays sfx 0x0E once (8001B164..8001B180, handle +0x1720, flag '
  '+0x1723); clears actor+0x1724 when byte actor+0x171F is 0 (8001B2DC..8001B2EC). Effect id 1 = hit reaction of most '
  'attackers (800527D1).')
a(E, '80019D18', 'Actor_ClearEffect', 'Confirmed', 'sh zero, 0x1724(a0) (80019D18..80019D1C); called by Match_ReplayReset on Retry.')
a(E, '80018DD8', 'Effect_UpdateCounterRing', 'Likely',
  'Actor_UpdateEffect target for id 0x15 (800101F0[20]); updates actor+0x1726 (80018DF0..80018E18); 80019470 (called at '
  '80018FAC) clears +0x1724 at 80019660.')
# ---- main executable: data
a(E, '80056674', 'g_CharAttackEventTable', 'Confirmed',
  '[side 2][char 18] words (stride 0x48), read only by Actor_SendAttackEvent 800306BC. Heat P1 801CFDE4 / P2 801D7438, '
  'Kitty-N P1 801CFAF0 / P2 801D690C (static/char_tables.log).', 'data')
a(E, '80052CE0', 'g_CharPrePoseTable', 'Confirmed',
  '[side][19] per-character pre-pose callbacks, called from 8002C07C..8002C0A8. Heat P1 801D0090 (jr ra), Kitty-N P1 801CFD9C.', 'data')
a(E, '80052D78', 'g_CharPostPoseTable', 'Confirmed',
  '[side][19] per-character per-frame callbacks after the pose, called from 8002C738..8002C768. Heat 801D0098 / 801D76EC '
  '(-> Heat_UpdateAttacks), Kitty-N 801CFDA4 / 801D6BC0 (-> Kitty_ClawTick).', 'data')
a(E, '80052B94', 'g_ClipMap100', 'Confirmed',
  'Byte table indexed by logical clip 100..199 (80028090..80028098): 0x6E -> 74, 0xAA -> 75, 0xAB -> 76, 0xAC -> 77, '
  '0x7B -> 78, 0x6A -> 71.', 'data')
a(E, '80052C5C', 'g_ReactHeadClip', 'Confirmed',
  '[logical-200] physical head of a hit reaction (80028168/80028190): 0xC8 85, 0xC9 87, 0xCA 89, 0xCB 91, 0xCC 71.', 'data')
a(E, '80052C64', 'g_ReactTailClip', 'Confirmed',
  '[logical-200] physical tail clip started when ctrl+0x44 runs out (80028174, 80028820..80028834): 0xCA -> 90, 0xCB -> 93.', 'data')
a(E, '800527D0', 'g_HitReaction', 'Confirmed',
  '[char] {clip, effect} for the victim of that attacker, read by Game Flow D6c 8009B878..8009B8B0: Heat {0xCA, 1}, '
  'Kitty-N {0xCB, 0}.', 'data')
a(E, '8004F26C', 'g_PadSpecialCommandIds', 'Confirmed',
  'Bytes {0x6E, 0xAA} used by PadJudge_RecognizeCommand (80011A70); button masks via 8004F24C (modes 0/1: 8004EDBC R1, '
  '8004EDC0 R2) and 8004F25C (Easy: 8004EDC4 Circle, 8004EDC8 Cross), selected at 80011A4C..80011A68.', 'data')
a(E, '80060CC8', 'g_SideAnimCtrl', 'Confirmed',
  'Anim controllers 80060CC8 + side*0x98 (Match_UpdateFrame 8009D3AC, +0x98 at 8009D4F8), companion at +0x4C '
  '(Actor_RequestClip 80027B84: 80060D14 + side*0x98). +0 actor, +0x10 fraction, +0x14 step, +0x18 frames left, '
  '+0x1C/+0x20 clip_param and ticks left, +0x40/+0x44 reaction follow-up.', 'data')
# ---- Game Flow
a(G, '800976D4', 'Dancer_VibrationStub386', 'Confirmed',
  'Empty jr ra in retail; reached from character event 0x386 (clip 76, imperfect dodge) via e.g. Heat handler 801CFD10.')
a(G, '800976DC', 'Dancer_VibrationStub387', 'Confirmed',
  'Empty jr ra in retail; reached from character event 0x387 (clip 77, counter) via e.g. Heat handler 801CFD48.')
a(G, '800976AC', 'Dancer_StartVibration', 'Likely',
  'Evidence correction: callers are D6c 8009B968 AND the character event handlers on clip event 0x385 (hit-reaction clips '
  '85/87/89/93): Heat P1 801CFCD8 / P2 801D732C, Kitty-N P1 801CF9F4 / P2 801D6810.')
# ---- Heat (P2 = P1 + 0x7654)
for c, off in ((H1, 0), (H2, 0x7654)):
    f = lambda x: '%08X' % (x + off)
    p2 = '' if off == 0 else ' P2 copy = P1 + 0x7654 (verified 801D7438 -> 801D3CF0, slots 801D89D4, 801D76EC -> 801D4188).'
    a(c, f(0x801CFDE4), 'Heat_AttackEvent', 'Confirmed',
      '80056674 entry; (actor, value, ticks) -> Heat_LaunchAttack(actor, ticks, value) (801CFDE8..801CFDF8).' + p2)
    a(c, f(0x801CC69C), 'Heat_LaunchAttack', 'Confirmed',
      'First free of 3 slots 801D1380 (0x14): active 1, result 0, stage 1, elapsed 0, duration ticks, wait 0; '
      'ProjectileSetup(i, ticks/3*2) (801CC6C4..801CC754); 801D2938 = 800548CC[side*19].' + p2)
    a(c, f(0x801CCE3C), 'Heat_ProjectileSetup', 'Confirmed',
      'Projectile 801D13C0 + i*0x55: x/z from pair.src +0x810/+0x818 (midpoint with active src2), +0x4E = 0x800/frames, '
      '+0x52 = 1500, +0x54 = 0, 8 ring points (801CCE3C..801CD004).' + p2)
    a(c, f(0x801CD008), 'Heat_FlyProjectile', 'Confirmed',
      '+0x4C += +0x4E * g_FrameStep; at 0x800: +0x54 = 0, 801CD4AC, slot stage++ -> 3 (801CD044..801CD0A8).' + p2)
    a(c, f(0x801CE0B4), 'Heat_UpdateSpark', 'Likely',
      'Spark 801D26D0 + n*0x7A; when phase +0x76 reaches 0x400: busy +0x78 = 0, slot[i].active = 0 (801CE110), 801D2936 = 0. '
      'This frees the slot after a hit.' + p2)
    a(c, f(0x801CC860), 'Heat_CheckArrival', 'Confirmed',
      'On g_JudgeTick: target hit_flag_a -> stage 4 + spark/ring + sfx 0x1009; own attack_state 2 -> swap + Heat_Relaunch; '
      'else slot freed (801CCB0C..801CCB18).' + p2)
    a(c, f(0x801CCB34), 'Heat_UpdateAttacks', 'Confirmed',
      'Called by the post-pose handler (801D0160); per active slot CheckArrival, StepAttack unless paused, draw 801CEB74.' + p2)
    a(c, f(0x801D0098), 'Heat_PostPoseHandler', 'Confirmed',
      '80052D78 entry; event handler with 0xC9/0xCA, 801CFE0C per tick, Heat_UpdateAttacks (801D0160), 801CECFC.' + p2)
    a(c, f(0x801D1380), 'g_HeatAttackSlot', 'Confirmed',
      '3 x 0x14 {active, stage, result, elapsed, duration, wait, .., sfx_fly +0x10, sfx_hit +0x11}.' + p2, 'data')
    a(c, f(0x801D26D0), 'g_HeatSpark', 'Confirmed', '3 x 0x7A, busy +0x78, phase +0x76 (801CC904..801CC940, 801CE0B4).' + p2, 'data')
    a(c, f(0x801D2840), 'g_HeatRing', 'Confirmed', '3 x 0x52, busy +0x50 (801CC948..801CC978, 801CCDF0..801CCE1C).' + p2, 'data')
# ---- Kitty-N (P1 / P2 layouts differ)
K = [('801CFAF0', '801D690C', 'Kitty_AttackEvent', 'Confirmed',
      '80056674 entry; -> Kitty_ClawStart(actor, ticks) (801CFAF4..801CFB04 / 801D6910..801D6920).'),
     ('801CDAD8', '801D48F4', 'Kitty_ClawStart', 'Confirmed',
      'Inhibit check, owner record, claw 1500 above the target, wait 3/4 ticks, active = 1 (801CDD08 / 801D4B24), sfx 0x170A.'),
     ('801CD988', '801D47A4', 'Kitty_ClawInitOwner', 'Confirmed', 'owner/companion/target/target companion from 80060E30 by attacker side.'),
     ('801CDA04', '801D4820', 'Kitty_ClawSwapOwner', 'Confirmed',
      'Swaps words +0/+4 with +8/+C of the owner record; called by ClawSyncAttack on a counter (801CE938 / 801D5754).'),
     ('801CDA28', '801D4844', 'Kitty_ClawReset', 'Confirmed',
      'Zeroes claw, phase, generation, counter, active, inhibit, last beat; target Y offset 0x235 (0x4EA stage 11, 0x15A '
      'stage 5). From g_CharInit 801CFE94 (801D0014) / 801D6CB0 (801D6E30).'),
     ('801CE014', '801D4E30', 'Kitty_ClawTick', 'Confirmed',
      'If active: on g_JudgeTick ClawSyncAttack, then ClawAdvance(owner). From the post-pose handler 801CFE6C / 801D6C88.'),
     ('801CE848', '801D5664', 'Kitty_ClawSyncAttack', 'Confirmed',
      'Target hit_flag_a == 1 -> rebound 0, inhibit 1, else rebound 1, inhibit 0; power > generation and attack_state 2 -> swap '
      'owner, rebound 2, phase -1, duration = timer_0x24, wait = (t>>2)*3; generation = power only when it rose.'),
     ('801CE068', '801D4E84', 'Kitty_ClawAdvance', 'Likely',
      'Switch on phase+1 < 9 via 801CC6C8 / 801D3CF8; active cleared at 801CE5D0 / 801D53EC (phase 5), 801CE750 / 801D556C '
      '(phase 6), 801CE824 / 801D5640 (stage 11).'),
     ('801CFDA4', '801D6BC0', 'Kitty_PostPoseHandler', 'Confirmed',
      '80052D78 entry; event handler 801CF3E4 / 801D6200, then Kitty_ClawTick (801CFE6C / 801D6C88).')]
for p1, p2, n, cf, ev in K:
    a(K1, p1, n, cf, ev)
    a(K2, p2, n, cf, ev + ' P2 overlay layout differs from P1 (body 0x3FD4 vs 0x63D4).')
for p1, p2, n, ev in (('801D2974', '801D7BC8', 'g_KittyClaw', '0x48 claw state; phase +0x40, active +0x44, rebound +0x45.'),
                      ('801D29C4', '801D7C18', 'g_KittyClawOwner', '0x14 owner record; generation +0x10, duration +0x12.'),
                      ('801D2CA8', '801D7EFC', 'g_KittyClawInhibit',
                       'No new claw while set (ClawStart 801CDB2C); set on a hit by ClawSyncAttack, cleared after 5 (start) / '
                       '7 (counter) beats.')):
    a(K1, p1, n, 'Confirmed', ev, 'data')
    a(K2, p2, n, 'Confirmed', ev, 'data')
json.dump(L, open(os.path.join(HERE, '..', 'annotations_proposed.json'), 'w'), indent=1)
print(len(L), 'entries')
