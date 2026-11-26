"""Anti-clone gate: a ported BAG1 character must not silently keep its template's identity.

Every port is built on a native template (Frida and Hamm on Heat's id 0 with spare costumes,
Pinky on Kelly's layout at native id 21). The template fills whatever the port does not replace,
which is how Hamm ended up dancing Heat's command lists and Pinky Kelly's lists and fourth Fever
routine (found 2026-10-28). This test reads the built candidate and fails when:

1. a port's NORMAL command lists are not its BAG1 commands (tools/bag1_commands.normal);
1b. a 1st Groove variant's (bag1_commands.counterpart_ports) MIX lists are not its BAG2 counterpart's as
   built, varied slightly, on both sides: per id the same length and final button with at most one
   preliminary step changed (two when two neighbouring steps traded places). User requests: 2026-11-11
   inherit the counterpart's MIX lists; 2026-11-19 the counterparts' lists are rebalanced
   (tools/combat/mix_lists.json) and a 1st Groove version's may vary slightly from them;
2. any clip of a port's model/alt/Fever packages is byte-identical to a clip of its template;
3. a port's Fever load does not resolve to its own Fever row;
4. (native-id ports) a per-character table row equals the template's without a reviewed reason
   in INHERITED below, or a reviewed entry no longer applies (keep the list honest). A roster port
   (id >= 32, docs/PORTING_BAG1.md s7a) has no rows of its own: its rows are what its record writes
   into slot 25 when it binds as P1 (tools/roster.py bound_bytes), compared with the template's.

Adding a port: add it to PORTS (and to bag1_ports.json when finished); test_registered_ports_covered
fails until it is here. Reviewed inheritance is allowed only with a reason; 'pending' reasons are
known gaps reported by the gate, not fixes.
"""
import itertools
import struct
import unittest

import ce_paths
import bag1_commands as b
import build_frida_model as f
import native_tables as nt
from ce_ghidra import span
from hamm_studio import Plan

HEAT_ROWS = dict(models=(129, 130), fever=20)
KELLY_ROWS = dict(models=(133,), fever=22)
BIO_ROWS = dict(models=(123,), fever=15)
STRIKE_ROWS = dict(models=(143, 144), fever=30)
SHORTY_ROWS = dict(models=(141, 142), fever=29)
HIRO_ROWS = dict(models=(131, 132), fever=21)
KITTY_ROWS = dict(models=(135, 136), fever=23)
CAPO_ROWS = dict(models=(125, 126), fever=16)
ROBO_ROWS = dict(models=(139, 211), fever=28)
COLUMBO_ROWS = dict(models=(149, 150), fever=18)
PORTS = {
    'Frida': dict(bag1_id=2, template=HEAT_ROWS, models=(37,), fever=42, char_id=0,
                  programs=('Frida - Green - P1', 'Frida - Green - P2', 'Frida - Blue - P1', 'Frida - Blue - P2')),
    'Hamm': dict(bag1_id=3, template=HEAT_ROWS, models=(48, 138), fever=50, char_id=0,
                 programs=('Hamm - P1', 'Hamm - P2', 'Hamm - Alt - P1', 'Hamm - Alt - P2')),
    'Pinky': dict(bag1_id=6, template=KELLY_ROWS, models=('model', 'alt_model'), fever='fever', char_id=21,
                  template_id=4, overlay_rows=('tex1', 'tex2', 'alt_tex1', 'alt_tex2')),
    # Gas-O's rows are native_tables.GASO_ROWS (ints: _row passes them through)
    'Gas-O': dict(bag1_id=9, template=BIO_ROWS, models=(nt.GASO_ROWS['model'], nt.GASO_ROWS['alt_model']),
                  fever=nt.GASO_ROWS['fever'], char_id=22, template_id=9,
                  overlay_rows=tuple((nt.GASO_ROWS[k], k[-1] == '1') for k in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'))),
    # Heat (BAG1) (2026-11-02): native id 23 on BAG2 Heat's packages (native_tables.HEAT1_ROWS)
    'Heat (BAG1)': dict(bag1_id=0, template=HEAT_ROWS, models=(nt.HEAT1_ROWS['model'], nt.HEAT1_ROWS['alt_model']),
                        fever=nt.HEAT1_ROWS['fever'], char_id=23, template_id=0,
                        overlay_rows=tuple((nt.HEAT1_ROWS[k], k[-1] == '1') for k in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'))),
    # Strike (BAG1) (2026-11-02): native id 24 on BAG2 Strike's packages (native_tables.STRIKE1_ROWS),
    # assets from the Japanese BAG1 disc
    'Strike (BAG1)': dict(bag1_id=1, template=STRIKE_ROWS,
                          models=(nt.STRIKE1_ROWS['model'], nt.STRIKE1_ROWS['alt_model']),
                          fever=nt.STRIKE1_ROWS['fever'], char_id=24, template_id=1,
                          overlay_rows=tuple((nt.STRIKE1_ROWS[k], k[-1] == '1')
                                             for k in ('tex1', 'tex2', 'alt_tex1', 'alt_tex2'))),
    # Burger Dog (2026-11-05): roster id 32 on BAG2 Heat's packages, rows from the registry's roster record
    'Burger Dog': dict(bag1_id=13, template=HEAT_ROWS, models=(570, 573), fever=574, char_id=32, template_id=0,
                       overlay_rows=((568, True), (569, False), (571, True), (572, False))),
    # Kelly (BAG1) (2026-11-07): roster id 33 on BAG2 Kelly's packages, rows from the registry's roster record
    'Kelly (BAG1)': dict(bag1_id=4, template=KELLY_ROWS, models=(586, 589), fever=590, char_id=33, template_id=4,
                         overlay_rows=((584, True), (585, False), (587, True), (588, False))),
    # Shorty (BAG1) (2026-11-09): roster id 34 on BAG2 Shorty's packages, rows from the registry's roster record
    'Shorty (BAG1)': dict(bag1_id=5, template=SHORTY_ROWS, models=(594, 597), fever=598, char_id=34, template_id=5,
                          overlay_rows=((592, True), (593, False), (595, True), (596, False))),
    # Hiro (BAG1) (2026-11-13): roster id 35 on BAG2 Hiro's packages, rows from the registry's roster record
    'Hiro (BAG1)': dict(bag1_id=8, template=HIRO_ROWS, models=(602, 605), fever=606, char_id=35, template_id=8,
                        overlay_rows=((600, True), (601, False), (603, True), (604, False))),
    # Kitty-N (BAG1) (2026-11-13): roster id 36 on BAG2 Kitty-N's packages, rows from the registry's roster record
    'Kitty-N (BAG1)': dict(bag1_id=7, template=KITTY_ROWS, models=(610, 613), fever=614, char_id=36, template_id=7,
                           overlay_rows=((608, True), (609, False), (611, True), (612, False))),
    # Capoeira (BAG1) (2026-11-13): roster id 37 on BAG2 Capoeira's packages, rows from the registry's roster record
    'Capoeira (BAG1)': dict(bag1_id=10, template=CAPO_ROWS, models=(618, 621), fever=622, char_id=37, template_id=10,
                            overlay_rows=((616, True), (617, False), (619, True), (620, False))),
    'Robo-Z (BAG1)': dict(bag1_id=11, template=ROBO_ROWS, models=(626, 629), fever=630, char_id=38, template_id=11,
                          overlay_rows=((624, True), (625, False), (627, True), (628, False))),
    # Columbo (BAG1) (2026-11-25): roster id 40 on BAG2 Columbo's packages, rows from the registry's roster record
    'Columbo (BAG1)': dict(bag1_id=12, template=COLUMBO_ROWS, models=(642, 645), fever=646, char_id=40,
                           template_id=12, overlay_rows=((640, True), (641, False), (643, True), (644, False))),
}
# Native-id ports: per-character table rows still equal to the template's, with the reason.
INHERITED = {
    'Pinky': {
        'CharOverlay_HandlerA': 'entry addresses: her overlay keeps Kelly\'s layout, the code there is hers',
        'CharOverlay_HandlerB': 'entry addresses (her per-frame hook / tarot effect)',
        'CharOverlay_Init': 'entry addresses (her node map)',
        'CharOverlay_Setup': 'entry addresses (her init)',
        'CharOverlay_Event': 'entry addresses (her hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (her attack wrapper)',
        'CharTexSlots': 'texture record addresses of her own overlay copy',
        'CommandTableShort': 'table addresses in her overlay; the lists are hers (check 1)',
        'CommandTableLong': 'table addresses in her overlay; the lists are hers (check 1)',
        'LoadNameVoice': 'same sfx ids, her own name calls are in her bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'clip byte only: 202, the generic hit reaction most natives use',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte, meaning not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'CharDrawParam': 'pending: Kelly\'s actor scale 85 (BAG1 sized her 131); framing tuned on it',
        'LoadPortraits': 'pending: no BAG1 2D art may be used; waits for supplied portrait art',
        'FeverClipCount': 'count matches her Fever package: it keeps the template\'s routine count (4)',
        'WinPoseCount': 'pending: number of result win poses (Kelly\'s 3); her own count not decoded',
    },
    'Gas-O': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps Bi-O\'s layout, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook / gas effect)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3090/0x3091), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (9), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'Bi-O\'s portrait by user request (2026-10-29); the name-only VS screen does not draw it',
        'FeverClipCount': 'count matches his Fever package: three routines (BAG1 82, 83, 82) like Bi-O\'s',
        'WinPoseCount': 'three win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Heat (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Heat, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3000/0x3001), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 0 the same reaction (202, effect 1; table 80054E78[0])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (0), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'VsNames': 'his name is HEAT too (the name-only VS screen string)',
        'CharDrawParam': 'BAG1 sizes Heat 128 (800558FC[0]) like his BAG2 85: 85*128/128 = 85',
        'LoadPortraits': 'the portrait of BAG2 Heat (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: three routines (BAG1 82, 83, 82) like BAG2 Heat',
        'WinPoseCount': 'three win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Strike (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Strike, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3010/0x3011), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 1 the same reaction (202, effect 1; table 80054E78[1])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (1), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'VsNames': 'his name is STRIKE too (the name-only VS screen string)',
        'LoadPortraits': 'the portrait of BAG2 Strike (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: five routines (BAG1 82, 83, 82, 83, 82) like BAG2 Strike',
        'WinPoseCount': 'three win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Burger Dog': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Heat, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook / burger)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3000/0x3001), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 13 the same reaction (202, effect 1; table 80054E78[13])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (0), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Heat (his template); the name-only VS screen does not draw it',
        'FeverClipCount': 'count matches his Fever package: three routines (BAG1 82, 83, 82) like BAG2 Heat',
        'WinPoseCount': 'three win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Kelly (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: her overlay keeps the layout of BAG2 Kelly, the code there is hers',
        'CharOverlay_HandlerB': 'entry addresses (her per-frame hook / sparkles)',
        'CharOverlay_Init': 'entry addresses (her node map)',
        'CharOverlay_Setup': 'entry addresses (her init)',
        'CharOverlay_Event': 'entry addresses (her hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (her attack wrapper)',
        'CharTexSlots': 'texture record addresses of her own overlay copy',
        'CommandTableShort': 'table addresses in her overlay; the lists are hers (check 1)',
        'CommandTableLong': 'table addresses in her overlay; the lists are hers (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3040/0x3041), her own BAG1 name calls are in her bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (4), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Kelly (her select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches her Fever package: four routines (BAG1 82, 83, 82, 83) like BAG2 Kelly',
        'WinPoseCount': 'win poses: her own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Robo-Z (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Robo-Z Gold, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook / volley)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x30B0/0x30B1), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (11), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Robo-Z Gold (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: five routines (BAG1 82, 83, 82, 83, 82) like BAG2 Robo-Z Gold',
        'CharDrawParam': 'BAG1 sizes him 128 like Heat: 85 * 128 // 128 = 85, the value BAG2 Robo-Z Gold has too',
        'WinPoseCount': 'win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Shorty (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: her overlay keeps the layout of BAG2 Shorty, the code there is hers',
        'CharOverlay_HandlerB': 'entry addresses (her per-frame hook)',
        'CharOverlay_Init': 'entry addresses (her node map)',
        'CharOverlay_Setup': 'entry addresses (her init)',
        'CharOverlay_Event': 'entry addresses (her hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (her attack wrapper)',
        'CharTexSlots': 'texture record addresses of her own overlay copy',
        'CommandTableShort': 'table addresses in her overlay; the lists are hers (check 1)',
        'CommandTableLong': 'table addresses in her overlay; the lists are hers (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3050/0x3051), her own BAG1 name calls are in her bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 5 the same reaction as BAG2 Shorty (202, effect 1; table 80054E78[5])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (5), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Shorty (her select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches her Fever package: three routines (BAG1 82, 83, 82) like BAG2 Shorty',
        'WinPoseCount': 'win poses: her own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Columbo (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Columbo, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x30C0/0x30C1), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 12 the same reaction as BAG2 Columbo (202, effect 1; table 80054E78[12])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': "BAG2 Columbo is Shorty's clone (BaseCharacter[12] = 5), as BAG1 Columbo is: kept",
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Columbo (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: three routines (BAG1 82, 83, 82) like BAG2 Columbo',
        'WinPoseCount': 'win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
    },
    'Hiro (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Hiro, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3080/0x3081), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'HitReactionClip': 'BAG1 gives attacker 8 the same reaction as BAG2 Hiro (201, effect 2; table 80054E78[8])',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (8), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Hiro (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: four routines (BAG1 82, 83, 82, 83) like BAG2 Hiro',
    },
    'Kitty-N (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: her overlay keeps the layout of BAG2 Kitty-N, the code there is hers',
        'CharOverlay_HandlerB': 'entry addresses (her per-frame hook)',
        'CharOverlay_Init': 'entry addresses (her node map)',
        'CharOverlay_Setup': 'entry addresses (her init)',
        'CharOverlay_Event': 'entry addresses (her hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (her attack wrapper)',
        'CharTexSlots': 'texture record addresses of her own overlay copy',
        'CommandTableShort': 'table addresses in her overlay; the lists are hers (check 1)',
        'CommandTableLong': 'table addresses in her overlay; the lists are hers (check 1)',
        'LoadNameVoice': 'same sfx ids (0x3070/0x3071), her own BAG1 name calls are in her bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'BaseCharacter': 'pending: base-character byte (7), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Kitty-N (her select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches her Fever package: five routines (BAG1 82, 83, 82, 83, 82) like BAG2 Kitty-N',
        'WinPoseCount': 'win poses: her own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
    'Capoeira (BAG1)': {
        'CharOverlay_HandlerA': 'entry addresses: his overlay keeps the layout of BAG2 Capoeira, the code there is his',
        'CharOverlay_HandlerB': 'entry addresses (his per-frame hook)',
        'CharOverlay_Init': 'entry addresses (his node map)',
        'CharOverlay_Setup': 'entry addresses (his init)',
        'CharOverlay_Event': 'entry addresses (his hand handler)',
        'CharOverlay_HandlerC': 'entry addresses (his attack wrapper)',
        'CharTexSlots': 'texture record addresses of his own overlay copy',
        'CommandTableShort': 'table addresses in his overlay; the lists are his (check 1)',
        'CommandTableLong': 'table addresses in his overlay; the lists are his (check 1)',
        'LoadNameVoice': 'same sfx ids (0x30A0/0x30A1), his own BAG1 name calls are in his bank at those ids',
        'CharAnimBlock': 'second entry only: the shared animation row every dancer uses',
        'CharDanceBytes': 'pending: per-character dance flags, meaning not decoded yet',
        'HitReactionClip': 'BAG1 gives attacker 10 (200, 0xFF = no effect); BAG2 needs 0 for no effect: the row of BAG2 Capoeira (200, 0)',
        'BaseCharacter': 'pending: base-character byte (10), meaning for added ids not decoded yet',
        'EndPoseCount': 'end-of-section pose count (clip 0x65 + rand % n): the template count 2 (clips 0x65, 0x66); table moved to capacity 2026-11-24',
        'VoiceGroup': 'pending: voice group, meaning not decoded yet',
        'LoadPortraits': 'the portrait of BAG2 Capoeira (his select family); the US VS screen shows it (vs_screen portrait, 2026-11-17)',
        'FeverClipCount': 'count matches his Fever package: eight routines (BAG1 82, 83 alternating) like BAG2 Capoeira',
        'WinPoseCount': 'win poses: his own BAG1 result clips fill 94..96 (bag1_animation_policy)',
    },
}
NOT_CHARACTER_TABLES = {'CampaignRoutePristine'}     # indexed by route, not character


def _prelink():
    return f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())


def _clips(rows, row, child):
    return [c for c in f.anim.clip_list(f.kids(rows[row])[child])[0] if len(c) > 8]


def _row(spec_value):
    return nt.row_of(spec_value)


# Retail TOC rows of the BAG2 characters' P1/P2 overlay packages, by template id (the *_assets TEX_ROWS).
TEMPLATE_TEX_ROWS = {0: (93, 94), 1: (107, 108), 4: (97, 98), 5: (105, 106), 7: (99, 100), 8: (95, 96), 10: (89, 90), 11: (103, 104),
                     12: (113, 114)}


class PortIdentity(unittest.TestCase):
    def test_registered_ports_covered(self):
        import json
        registered = json.loads((ce_paths.ROOT/'tools/bag1_ports.json').read_text())['ports']
        for port in registered:
            self.assertIn(port['name'], PORTS, 'add the port to test_port_identity.PORTS')

    def test_normal_commands_are_bag1(self):
        game = (ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes()
        rows = f.kids(game)
        plan = Plan()
        for name, spec in PORTS.items():
            want = b.normal(spec['bag1_id'])
            bodies = []
            for program in spec.get('programs', ()):
                c = next(c for c in plan.m['components'] if c['name'] == program)
                o, s = span(game, c['locator'])
                bodies.append((program, game[o:o + s], int(c['base'], 16)))
            for key in spec.get('overlay_rows', ()):
                row, p1 = (key if isinstance(key, tuple) else (nt._R[key], key.endswith('1')))
                dbi = next(k for k in f.kids(rows[row]) if k[:4] == b'DBI_')
                bodies.append((row, dbi[12:], 0x801CC510 if p1 else 0x801D3B64))
            for label, body, base in bodies:
                side = 0 if base == 0x801CC510 else 1
                got = b.read_lists(body, base, spec['char_id'] if spec['char_id'] < 18 else spec['template_id'], side)[0]
                bad = [cid for cid in want if got.get(cid) != want[cid]]
                self.assertEqual(bad, [], f'{name} {label}: NORMAL ids not from BAG1')

    def test_variant_mix_is_counterparts(self):
        """1st Groove variants dance their BAG1 NORMAL lists and their BAG2 counterpart's MIX lists (as built, the
        rebalanced ones), varied slightly since 2026-11-19: same length and final button, at most one step changed."""
        variants = [n for n in b.counterpart_ports() if n in PORTS]
        self.assertTrue(variants)
        rows = f.kids((ce_paths.CANDIDATE/'prelink/BUST2.BIN').read_bytes())
        for name in variants:
            spec = PORTS[name]
            tpl = spec['template_id']
            self.assertIn(tpl, TEMPLATE_TEX_ROWS, f'{name}: add its template rows')
            want = {}
            for side, row in enumerate(TEMPLATE_TEX_ROWS[tpl]):
                dbi = next(k for k in f.kids(rows[row]) if k[:4] == b'DBI_')
                want[side] = b.read_lists(dbi[12:], (0x801CC510, 0x801D3B64)[side], tpl, side)[1]
            for row, p1 in spec['overlay_rows']:
                side = 0 if p1 else 1
                dbi = next(k for k in f.kids(rows[row]) if k[:4] == b'DBI_')
                got = b.read_lists(dbi[12:], (0x801CC510, 0x801D3B64)[side], tpl, side)[1]
                def slight(a, b):
                    if a == b:
                        return True
                    if a is None or b is None or len(a) != len(b) or a[-1] != b[-1]:
                        return False
                    d = [i for i in range(len(a)) if a[i] != b[i]]
                    return len(d) <= 1 or (len(d) == 2 and d[1] == d[0] + 1 and (a[d[0]], a[d[1]]) == (b[d[1]], b[d[0]]))
                bad = sorted(cid for cid in set(got) | set(want[side]) if not slight(got.get(cid), want[side].get(cid)))
                self.assertEqual(bad, [], f'{name} row {row}: MIX ids are not the BAG2 counterpart lists, varied slightly')

    def test_no_template_clips(self):
        game, retail = _prelink(), f.kids(f.BAG2_BIN.read_bytes())
        for name, spec in PORTS.items():
            tpl = set(_clips(retail, spec['template']['fever'], 0))
            for row in spec['template']['models']:
                tpl |= set(_clips(retail, row, 1))
            for row in spec['models']:
                same = [i for i, c in enumerate(_clips(game, _row(row), 1)) if c in tpl]
                self.assertEqual(same, [], f'{name} model row {_row(row)}: template clips')
            same = [i for i, c in enumerate(_clips(game, _row(spec['fever']), 0)) if c in tpl]
            self.assertEqual(same, [], f'{name} Fever row {_row(spec["fever"])}: template clips')

    def test_fever_routes_to_own_row(self):
        exe = (ce_paths.CANDIDATE/'prelink/SLUS_011.59').read_bytes()
        word = lambda a: struct.unpack_from('<I', exe, a - 0x80010000 + 0x800)[0]
        site = word(0x8003147C)
        self.assertEqual(site >> 26, 3, 'Fever load site is no longer a jal to the port hook')
        hook = (site & 0x3FFFFFF) << 2 | 0x80000000
        code = [word(hook + 4 * i) for i in range(10)]
        li = lambda v: 0x24040000 | v                    # addiu a0, zero, v
        self.assertIn(li(PORTS['Hamm']['fever']), code, 'costumes >= 4 must load Hamm\'s Fever row')
        nxt = next(((w & 0x3FFFFFF) << 2 | 0x80000000) for w in code if w >> 26 == 2 and w != code[-1]
                   and ((w & 0x3FFFFFF) << 2 | 0x80000000) != 0x8001F5E8)
        frida = [word(nxt + 4 * i) for i in range(8)]
        self.assertIn(li(PORTS['Frida']['fever']), frida, 'costumes 2/3 must load Frida\'s Fever row')
        files = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        nt.layout()
        t = next(t for t in nt.TABLES if t.name == 'CharAnimBlock')
        o = t.new - 0x80010000 + 0x800 + PORTS['Pinky']['char_id'] * 4
        self.assertEqual(struct.unpack_from('<H', files, o)[0], nt._R['fever'], 'Pinky\'s Fever row')
        o = t.new - 0x80010000 + 0x800 + PORTS['Gas-O']['char_id'] * 4
        self.assertEqual(struct.unpack_from('<H', files, o)[0], nt.GASO_ROWS['fever'], 'Gas-O\'s Fever row')

    def test_native_id_inheritance_is_reviewed(self):
        import roster
        exe = (ce_paths.CANDIDATE/'files/SLUS_011.59').read_bytes()
        archive = (ce_paths.CANDIDATE/'files/BUST2.BIN').read_bytes()
        nt.layout()
        for name, spec in PORTS.items():
            if spec['char_id'] < 18:
                continue                                  # costume ports: id 0 by construction
            same = set()
            for t in nt.TABLES:
                if t.module != 'Main Executable' or t.name in NOT_CHARACTER_TABLES:
                    continue
                st, ax = t.strides(t.new_dims), t.char_axis
                for rest in itertools.product(*[range(d) for i, d in enumerate(t.new_dims) if i != ax]):
                    def row(ch):
                        c = list(rest); c.insert(ax, ch)
                        o = t.new - 0x80010000 + 0x800 + sum(a * s for a, s in zip(c, st))
                        return exe[o:o + t.elem]

                    def own():
                        if spec['char_id'] < roster.ROSTER_FIRST:
                            return row(spec['char_id'])
                        c = list(rest); c.insert(ax, roster.SLOT_FIRST)
                        return roster.bound_bytes(archive, spec['char_id'], 0,
                                                  t.new + sum(a * s for a, s in zip(c, st)), t.elem)
                    if own() == row(spec['template_id']):
                        same.add(t.name)
            reviewed = set(INHERITED.get(name, {}))
            self.assertEqual(sorted(same - reviewed), [], f'{name}: unreviewed template rows')
            self.assertEqual(sorted(reviewed - same), [], f'{name}: reviewed entries no longer inherited')


if __name__ == '__main__':
    unittest.main()
