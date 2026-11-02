# BAG1 Heat overlay routines and attack effect in C (native id 23, BAG2 Heat template)

Status 2026-11-02: **static only** (compiled, linked, audited, unit-tested). Not built into a
candidate, not seen in the running game.

Files (all new):
- `decomp/heat1/overlay/heat1_overlay.c` - node map, hand handler, init, per-frame hook, attack
  wrapper, empty HandlerA (new CE code, a port of BAG1 Heat's routines).
- `decomp/heat1/overlay/heat1_attack.c` / `.h` - BAG1 Heat's fire attack (column, burst ring,
  sparks) and his eye blink.
- `tools/heat1_overlay.py` - compile/link per side, dead-range audit, hazard rejection,
  `compile_side(base)`, `install(dbi, base)` (same API as gaso_overlay.py).
- `tools/test_heat1_overlay.py` - 28 tests (`python -m unittest test_heat1_overlay` from tools/).

Labels: **Confirmed** = read in the code of both games / byte comparison; **Likely** = strong
evidence, not runtime-tested; **Unknown** = open. Source: BAG1 USA `PLAYER1E/P_HEATA1.DFS` DBI_
child (8896-byte body at 801DA778, bss 3576; `P_HEATB1` = the same code at 801DDF94; `P_HEATA3`
carries the identical DBI_). Disassembled with the scratch script from this session (ovl_dis-style
listing, function starts by prologue/jal); every address below is BAG1 P1 unless marked BAG2.

## 1. BAG2 Heat's overlay and the six entries (Confirmed, disassembly + retail tables)

- Rows 93 (P1) / 94 (P2); costume-2 rows 165/166 carry byte-identical DBI_ children (test).
- Both sides: body 20032 B, bss 5630, every routine at the same offset (P1 and P2 differ only by
  relocation and their header word +0x0: 9 / 0x1C). Code +0x4..+0x40EC (last `jr ra` +0x40E4),
  data from +0x40EC.
- Exe tables at id 0 (P1 / P2 = base + offset), roles, BAG1 counterpart:

| exe table | offset | P1 / P2 | BAG2 Heat role | BAG1 Heat (table[0]) | id 23 now |
|---|---|---|---|---|---|
| Init 80054964 | +0x2DE0 | 801CF2F0 / 801D6944 | track map +0x7CC/+0x7EA, +0x80A.. | node map 801DC1A8 (80057EC4) | `heat1_node_map` |
| Event 800565DC | +0x2FDC | 801CF4EC / 801D6B40 | hand handler: 0-6, 0x65-0x6A blink, 0xC9/0xCA, 0x12D-0x130, 0x385-0x387, 0x3E8/0x3E9 | hand 801DC29C (800593B4) | `heat1_hand` |
| HandlerC 80056674 | +0x38D4 | 801CFDE4 / 801D7438 | swaps a1/a2 into his fire attack +0x18C | attack wrapper 801DC6A8 (80059424) | `heat1_attack` = `j fire_launch; move a1,a2` |
| HandlerA 80052CE0 | +0x3B80 | 801D0090 / 801D76E4 | `jr ra` (already empty) | none: BAG1 has five per-id overlay tables | `heat1_handler_a` = `jr ra; nop` |
| HandlerB 80052D78 | +0x3B88 | 801D0098 / 801D76EC | Event(0xC9/0xCA) alternating on the frame counter 8006EE78 (Likely a hair/flame flicker), blink +0x38FC, effects +0x624 / +0x27EC | per-frame 801DC7EC (80055924) | `heat1_frame` = `j fire_frame; nop` |
| Setup 800549FC | +0x3C80 | 801D0190 / 801D77E4 | per-costume node copies, Event(0), blink reset, effect resets +0xA4/+0x2778 | init 801DC894 (80057F34) | `heat1_init` |

- Exe caller of HandlerC: only 800306B4 (dispatch by [side][id]), called from the clip-event
  loop at 8002AF60 for type-0x10 events with a1 = event value, a2 = [s3+0x20] (frames of the
  request), skipped in game types 3/4 (Confirmed).
- Exe direct j/jal into the windows: the same 24 id-gated sites as Pinky's census (ids 2,3,4,5,
  6,7,12,14); none for 0 or 23. Exe absolute data reads into the windows: only 80028E68..80028F20
  (Capoeira, +0x3EA7/8 of either side), gated by `id == 10` at 80028C84 (test).
- CommandTableShort/Long rows for id 0 point at +0x4AC8..+0x4DC4 (pointer tables, lists from
  +0x40FC): data, outside the replaced range (test).

BAG2 Heat's code, decompiled as far as the replacement needs (Confirmed by disassembly; names
are descriptive, not Ghidra renames):

| offset | role |
|---|---|
| +0x4 | copies [own, own obj1, opp, opp obj1] actor pointers (80060E30) to +0x4E60 |
| +0xA4 | effect reset (fire slots +0x4E70 3x0x14, trails +0x4FC0 3x32x0x30, +0x61C0, +0x6330) |
| +0x18C | fire attack: first free slot, frames/3, stage-11 hook 801E3C1C(4) when *(*8008A2C8) == 11 |
| +0x294 / +0x350 | slot restart from MatchSide +0x24 / result handler: MatchSide hit_flag +0x2D == 1 -> hit branch, sound 0x1009; attack_state +0x2C == 2 -> counter branch |
| +0x624 | projectile driver: per slot the result handler +0x350, the update +0x700 (not while paused), the draw +0x2664, the stage hook 801E3C78 |
| +0x2664 | draw set-up: screen x own +0x14C4 for his effects, x opponent +0x14C4 for those at the opponent |
| +0x38FC | blink (states +0x4E43..+0x4E45), hand codes 0x65..0x6A via MoveImage 800482F4 on record 1 |

## 2. Is BAG1 Heat's attack BAG2 Heat's fire? No (Confirmed)

Both are fire, but BAG2 rewrote it: BAG2's attack keeps 3 x 0x14-byte projectile slots with 32
trail records each, waits for the BAG2 attack result (MatchSide 8005FC18 hit_flag +0x2D,
attack_state +0x2C), branches on hit/counter, plays 0x1009 and calls BAG2 stage-11 hooks. BAG1's
is a fixed, time-driven sequence of one 0x44-byte column per attack (3 slots), never reads a
result record (no lui pair into BAG1 80068700..800687FF in his overlay), plays 0x1005, and adds a
burst ring and 24 sparks. `test_bag2_heats_attack_is_not_bag1s` checks these facts. So BAG1's
code is ported; nothing of BAG2 Heat runs (`test_no_bag2_heat_code_in_the_blocks`: no 32-byte run
of BAG2 Heat's code in the installed blocks; `test_install`: every other byte of the replaced
range is zero).

## 3. Dead-range proof (Confirmed, `audit_dead_range`, run by every install)

DEAD = +0x4..+0x40FC on both sides: all of BAG2 Heat's code plus the eight data bytes only it
reads (+0x40EC/+0x40F4, read by lui pairs at +0x163C and +0x29D0). sha256 guard (first 16 hex):
P1 8c8a6450dd6e672f, P2 262b96735328d6ae. Every live entry lies in DEAD (each is replaced).
Every j/jal, pointer word and lui pair into DEAD or into the bss window comes from inside DEAD
(119 into DEAD, 153 into the bss); there is no header table and no switch table (no `jr` other
than `jr ra` in his code), no data word points into DEAD, and the exe reaches his code only
through the six tables. install() clears DEAD to zero before writing the blocks: no BAG2 Heat
instruction remains, and the relink cannot follow dead code. Heat's data from +0x40FC (command
lists) and the header word +0x0 are untouched.

## 4. Placement and budgets (both sides identical)

| block | offset | used / room |
|---|---|---|
| heat1_node_map | +0x2DE0 | 192 / 508 |
| heat1_hand (+ its switch table) | +0x2FDC | 368 / 2296 |
| heat1_attack (`j fire_launch; move a1, a2`) | +0x38D4 | 8 / 40 |
| heat1_handler_a (`jr ra; nop`) | +0x3B80 | 8 / 8 |
| heat1_frame (`j fire_frame; nop`) | +0x3B88 | 8 / 248 |
| heat1_init (+ node-copy table) | +0x3C80 | 162 / 1132 |
| effect (heat1_attack.c + node-map tables) | +0x4 | 6214 / 11740 |
| state (NOLOAD bss) | +0x4E40..+0x59AC | 2924 B |

The state fits BAG2 Heat's own bss (5630 B): the DBI_ header (size 20032, bss 5630) is unchanged;
body + bss = 25662 <= the 30292-byte window. The DBI loader 8001F7E0 zeroes header.bss bytes
after the body on every load (Confirmed, Gas-O). link_side() rejects any block over its room,
overlapping another or outside DEAD, a misplaced state, and any R3000 load-delay or HI/LO hazard
(`hazards()` = test_pinky_overlay's checks; test_hazard_check_rejects_a_load_delay).

## 5. Function and global map

Resident addresses are linker symbols at runtime (relinked) addresses: `relayout.linked()` for
globals, CharTexSlots' native_tables home; reused from pinky/gaso where identical.

| BAG1 | BAG2 | evidence |
|---|---|---|
| 8004B47C RotTransPers | 800460AC | Confirmed: 44 bytes byte-identical (test) |
| 8004B56C RotTransPers4, 8004AFFC/8004B08C Set{Rot,Trans}Matrix, 8004FB0C SetPolyFT4, 800500FC rand | 8004619C, 80045F4C/80045FDC, 8004AE6C, 8004B5DC | Confirmed (pinky test; spot-checked here) |
| 8004FA0C SetSemiTrans | 8004AD9C | Confirmed: identical |
| 8004FA3C SetShadeTex | none (BAG2 8004ADCC is SetPolyF3) | Confirmed; written inline (`code &= 0xFE`, a no-op after SetPolyFT4) |
| 80049E1C rsin / 80049EEC rcos | 80044FCC / 8004509C | Confirmed (gaso test) |
| 8004D044 MoveImage | 800482F4 | Confirmed: identical but internal j/jal and three lui-pair low halves (test); BAG2 Heat's blink calls it the same way |
| 800350E4 Sfx_Play | 8002D230 | Confirmed (Frida/Hamm runtime) |
| (none) CompMatrix for the stage frame | 8004572C | as Frida's wolf / BAG2 Heat's own draw |
| 80069390 actors | g_actor 80060E30 | Confirmed |
| 800774E8 / 800674A4 / 800613B8 / 800774E4 / 80056D48 | g_frame_step / g_paused / g_screen_mat / g_ot / g_prim_next | Confirmed |
| 80057E54[side][0] texture records | g_tex_slots[side][id] (CharTexSlots [2][32]) | Confirmed layout (0x30-byte TimSprite records: +0x0E u, +0x0F v, +0x14 clut, +0x16 tpage, +0x28/+0x2A VRAM pixel x/y; decomp/game_flow) |
| 800979D4 stage pointer (== 11) | not used | BAG1 stage 11 (Robo-Z's) has no BAG2 counterpart |

Character struct: +2/+3 -> +4/+5; +0x36F4/+0x36FC -> +0x810/+0x818; +0x43BC base scale Y ->
+0x1518; spawn Y +0x1528 (BAG1 +0x43CC); nodes inline +0x14/0x100 -> *(+0x28)/0xB0, child +0xE8
-> +0x98; root-3 list +0x36D2 -> +0x7EA (+0x36DD/+0x36DF -> +0x7F5/+0x7F7); +0x36F2/+0x36F3 ->
+0x80A/+0x80B. BAG1 actor scale 800558FC[0] = 128 (Confirmed); every BAG1 constant length is
converted by base/128 (`len()`), as Pinky/Gas-O.

## 6. What the attack is (Confirmed from the BAG1 code; port in heat1_attack.c)

Attack event (BAG1 clip 63, type 0x10, frame 1, value 1; the wrapper 801DC6A8 drops the value and
passes a2 = F, the request's frames) -> `fire_launch` (801DAA10): first free of 3 columns, from
Heat's feet aimed at the opponent's, sound 0x1005 (-> 0x2505). Per frame (`fire_frame`,
801DC7EC): eye blink, then (801DAC24) every live column, ring and spark; drawing runs while
paused, movement does not. Column states (801DAD98, jump table 801DA77C):

| state | BAG1 | what happens | length |
|---|---|---|---|
| 0 | 801DB1D4 | flame grows at his feet (size 1x1 -> 500x600, 1/15 per frame), grey 128 | F/4 |
| 1 | 801DB270 | keeps burning | F/4 + F/8 |
| 2 | 801DB2B0 | dies down (grey 128 -> 0) | F/16 |
| 3 | 801DB374 | reappears 1000 higher as a hanging flame (1500x100 -> 300x700, 1/3), brightening to 255, rising 300/frame | F/8 |
| 4 | 801DB450 | appears 400*(F/8) above the opponent (300x900, standing) and falls 200/frame | ~F/4 |
| land | 801DB43C..801DB5C8 | burst ring (801DB64C) + up to 24 sparks (801DBC34); column -> 1000 wide, eases to 400x100, short texture | |
| 5 | 801DB5CC | fades | ~F/6 |

Every flame is POLY_FT4 written by hand (code 0x2E, additive ABR 1), 32 wide, frame of a 14-frame
animation (table 801DCA18: u 0..0xE0 at v 0, u 0..0xA0 at v 0x78), rows 0x72 (0x3F once
landed), from his second model TIM (texture record 1, CLUT row 0); projected size half-width
(w<<10)/5/otz, height h*460/otz (BAG2 Heat's own sprites use the same formula); OT slot otz-0x60.
Burst ring (801DB6B8): 8 quads between a floor ring (radius victim base*4 + 200) and a top ring
(start base*4 + 100, +100 + base per frame) whose height rises with vy = 2*base slowing by base/8;
from its 6th frame it fades by 16/frame and its texture lengthens to 0x3F rows; u +0xC0..+0xD7,
v +0x78.., CLUT row 1, OT 500 slots nearer. Sparks (801DBD30): thrown from around the victim
(+-0x200), up to 48 up and 24 sideways per frame, gravity 1/frame; landed they squash (rows
-4/frame to 0x3F) then fade (-16/frame); 3/4 as wide as tall, randomly mirrored. Eye blink
(801DC6C8): a 1-in-256 chance per frame (not while paused) starts 18 counts of half-shut / shut /
half-shut through hand codes 101..106, which copy 18x52 VRAM words from record 2 (eye frames at
+0, +0x12, +0x24) over record 0 at (+8, 0) and (+0x22, +0x25) (MoveImage). Hand codes 1-6 swap
hands (node 15's child 16/20/21, node 18's 19/22/23, root-3 entries 11/13 follow); code 0 resets
both hands and opens both eyes; init copies node transforms 16->20, 19->22, 16->21, 19->23.

Deviations (all documented in heat1_attack.c):
- BAG1 stage 11 (Robo-Z's stage) branches dropped (target heights, quartered column before the
  fall): BAG2 has no such stage. BAG2 Heat's own stage-11 hooks are BAG2-only and are gone too.
- The floor is each dancer's spawn height +0x1528 where BAG1 used a literal 0 (same value when 0).
  BAG1's quirk of starting the sparks at the raw height + 100 (no x4096) is kept, above the floor.
- Flames add record 1's u/v as the ring does (identical while the TIM starts at its page
  origin, as a 256-wide 4bpp TIM must).
- Ring OT index (BAG1 otz - 0x60 - 500, unclamped) clamped at 0.
- F/4, F/6, F/16 divisors use 1 when 0 (GCC's R3000 code traps on division by 0; BAG1's did not).
- No opponent object: the fire targets Heat himself (never seen in a match).
- Drawing frame: screen x the attacker's +0x14C4 while the column is at Heat (states 0-3), x
  the victim's for the falling column, ring and sparks (BAG2 Heat's own split, 801CEB74). Likely.
- Kept as BAG1 has it: state 5 may end with the brightness below zero, and the draw clamps only
  above 255, so the last drawn frame can flash (Likely visible for one frame, as in BAG1).

## 7. Integration needs (for the integrating session)

1. **Template and rows**: `native_tables.TEMPLATES[23] = 0` (done in the checkout), rows
   `HEAT1_ROWS` tex 214/216, alt 222/224 with `CODE_ROWS` entries and `linked_ranges` importing
   heat1_overlay (done in the checkout). Each of the four DBI_ children =
   `heat1_overlay.install(retail BAG2 Heat DBI_ of that side, base)`, base 801CC510 for P1 rows
   (214, 222), 801D3B64 for P2 rows (216, 224); install **before** the command repack (it refuses
   a DBI_ whose +0x4..+0x40FC is not retail), commands only in Heat's list region from +0x40FC
   (heat1_assets.character_entries already does both in this order).
2. **Victim reaction (attacker BAG1 id 0)**: `bag1_victim` = BAG1 80054E78[0] = **[202, 1]**
   (Confirmed; only attacker 9 has its own branch, 8002256C). BAG2 `HitReactionClip[23]` =
   **victim [202, 1]**, the same row id 23 inherits from Heat (retail 800527D0[0] = (202, 1)), so
   no override; `test_port_identity` needs an INHERITED reason for HitReactionClip (BAG1 Heat's own
   reaction equals BAG2 Heat's). No clip is lent (state 202 is not a 100..199 state: no
   `bag1_victim_clip` / `victim_clip`). Suggested bag1_ports.json `attack`:
   `{"effect": "fire column from his feet into the sky and down onto the victim, burst ring and 24
   sparks (decomp/heat1/overlay/heat1_attack.c)", "bag1_victim": [202, 1], "victim": [202, 1]}`.
   User rule: look at BAG1's 202/1 next to BAG2's before shipping (Frida/Hamm use the same pair;
   appearance Likely the same, not checked here).
3. **Clips** (his clip block): the shared ROLE/SLOT ABI (`build_frida_model.ALIAS`, applied by
   heat1_node_map); his attack clip (BAG1 63) at BAG2's attack slot with its **one type-0x10
   event (frame 1)**; any value works (BAG1 drops it), keep 1. **Hand codes (type 1) 0..6** only;
   the blink codes 101..106 come from the overlay, not clips. Fever/others: no overlay events.
4. **Textures** (texture record order = TIM order in his tex rows): record 0 = BAG1 child 4 (face:
   eyes at VRAM words (+8, 0) and (+0x22, +0x25), 18x52 each), record 1 = child 5 (fire sheet,
   4bpp 256x256, CLUT rows 0 and 1), record 2 = child 6 (eye frames at +0, +0x12, +0x24, 18x52
   words). Costume 2 (A3) changes child 4 only. Record 1 should start at its texture page's u 0.
   Fire texels used on record 1 (u, v): [0,0x100)x[0,0x73), [0,0xC0)x[0x78,0xEB),
   [0xC0,0xD8)x[0x78,0xB8): **the HUD label strip in his second TIM must avoid these** (v
   0xEB..0xFF or u 0xD8..0xFF at v 0x78..0xEA are free of fire frames).
5. **Sound**: 0x2505 (BAG1 0x1005) must be in his bank (heat1_assets.SFX maps 0x1000+i ->
   0x2500+i). It is the only id the overlay plays.
6. **Exe tables beyond the six overlay tables**: none. No prop (g_prop unused), no MatchSide read.
   CommandTableShort/Long: commands only (yours). CharTexSlots[side][23] must point at his own
   records (the C reads g_tex_slots[side][id & 31]). CharDrawParam: `len()` scales by his base
   +0x1518 / 128, whatever value you give id 23.
7. **Not run any more for id 23** (BAG2-only Heat behaviour): hand codes 0xC9/0xCA,
   0x12D-0x130, 0x385-0x387, 0x3E8/0x3E9 (ignored, as BAG1's handler does), BAG2 stage-11 hooks
   801E3C1C/801E3C78. If an ending or another mode calls id 23's overlay entries, it gets BAG1
   Heat's routines (untested; ports normally take the id-12 credits-only ending).

## 8. Must still be runtime-tested (cold boot; P1 CPU 80; both sides; both costumes)

- The column's whole sequence on a native stage and a BAG1 stage (sizes after base/128, heights,
  timing against the BAG2 request length F and the victim's 202 reaction), on a scrolling stage
  (frame split), vs Capoeira / Shorty+companion (no pair logic in BAG1 Heat: one target).
- Fire sheet texels/CLUT rows 0/1 on record 1; eye blink (MoveImage source/target) in both
  costumes and both sides (VRAM placement of records 0 and 2 for id 23).
- Pause during the effect (draw only), replay (init resets), three attacks in flight.
- Movement/anchor log through the attack (AGENTS.md), and no BAG2 Heat behaviour anywhere.

## 9. Open items

- Unknown: whether BAG2's a2 ([s3+0x20]) equals BAG1's a2 for the same event (both are the
  request's frame count by name; Gas-O's runtime timing matched). The sequence lasts ~1.2 F.
- Likely: one-frame bright flash at the end of state 5 (BAG1 behaviour kept, see section 6).
- Not done here (constraints): Ghidra renames, candidate build, runtime.
