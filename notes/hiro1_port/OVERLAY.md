# Hiro (1G): BAG1 Hiro's overlay and its C port (2026-11-13)

C: `decomp/hiro1/overlay/hiro1_overlay.c`, `hiro1_attack.c/.h` (NEW CE code). Tool: `tools/hiro1_overlay.py`
(`install(dbi, base)`, Shorty (1G)'s dead-range placement on BAG2 Hiro's overlay; JP source as Strike (1G)).
Tests: `tools/test_hiro1_overlay.py` (28, pass). Listings (research helpers, `overlay/lst.py`, `overlay/fdiff.py`):
`overlay/jpn_hiro_p1.lst` (BAG1 JP, base 801D5888), `overlay/usa_hiro_p1.lst` (BAG1 USA, 801DA778),
`overlay/bag2_hiro_p1.lst` (BAG2 Hiro row 95, 801CC510). Nothing here has run in the emulator.

## 1. Files and layout (Confirmed)

| | BAG1 JP `PLAYER1/P_HIROA1.DFS` child 3 | BAG1 USA `PLAYER1E/P_HIROA1.DFS` | BAG2 Hiro rows 95 / 96 (167 / 168 identical) |
|---|---|---|---|
| body / bss | 7926 / 494 | 7502 / 484 | 20664 / 385 |
| P1 / P2 base | 801D5888 / 801D9340 | 801DA778 / 801DDF94 | 801CC510 / 801D3B64 |
| start | word 0x12 (P2 0x20), 5-entry state table | the same | word 0x11 (P2 0x24), state table to +0x58 |

BAG1 per-id tables (JP / USA, [side * 14 + 8]): node map 80053BDC / 80057EC4 -> 801D6458; hand 8005509C / 800593B4
-> 801D6544; attack 8005510C / 80059424 -> 801D6B58; frame 80051700 / 80055924 -> 801D6D68; init 80053C4C / 80057F34
-> 801D6E88. BAG1 actor scale 800558FC[8] = **144**; victim 80054E78[8] = **(201, 2)**; winner voice 0x1705.

## 2. JP against USA (Confirmed)

The 424 extra JP bytes are a different compile, not extra behaviour: function-by-function the two overlays have the
same routines (fdiff.py pairs all 14), the same exe calls (15 functions; JP MoveImage 9 calls against USA 7 because
USA shares two call tails), the same immediates (0x1703, hand codes, 0x708/0x709, face offsets) and a byte-identical
data block (JP 801D773C.. = USA 801DC484..). What differs between the regions is the art the code samples: the JP
second model TIM holds the cigarette smoke strip and the portrait card with the cigarette; the model has the
cigarette (asset side).

## 3. Routine map (Confirmed: disassembly)

| BAG1 JP (USA) | reached from | what | C |
|---|---|---|---|
| 801D6458 (801DB2EC) | table, node map | roots 1/2 tracks 0..18 = nodes 0..18; root 3 = 0,1,2,3,4,6,8,16,13,11,14,15,17,18; +0x36F2 = 12, +0x36F3 = 8 (BAG2 Hiro's own map 801CFA54 is identical and adds 7, 5) | `hiro1_node_map` |
| 801D6544 (801DB3E4) | table, hand | 0, 1..6, 101..106, 1800, 1801 | `hiro1_hand` |
| 801D6B58 (801DB958) | table, attack | calls 801D58CC(chr, value) | `hiro1_attack` -> `hiro1_effect_attack` |
| 801D58A0 / 58CC / 5970 / 59F0 | jal | cards reset / spawn-or-throw / update all / one card (5 states via static table 801D588C) | `cards_reset`, `hiro1_effect_attack`, `cards_update`, `card` |
| 801D6B78 (801DB978) | frame hook | blink (sends hand codes 101+f, 104+f) | `hiro1_blink` |
| 801D6CC4 (801DBA9C) | frame hook | ember: CLUT row 10/11 of TIM 0 -> row 2 | `ember` |
| 801D6D68 (801DBB44) | table, frame | blink per step, smoke start 1/256, smoke + ember, cards | `hiro1_effect_frame` |
| 801D6E88 (801DBC28) | table, init | node copies 15 -> 19/21/23, 18 -> 20/22/24, hand 0, blink reset, smoke off, cards off | `hiro1_init` + `hiro1_effect_reset` |
| 801D70D0 / 801D71A4 | frame hook | smoke start point (head node, local (-120, 80, 4800)) / smoke frame | `smoke_place` / `smoke` |

No direct exe call into his overlay in either game: BAG1 USA's ten direct calls are gated on ids 4, 2, 5, 7 (pose
dispatch 8003108C) and 12 (Columbo, 800392A4); BAG2's on ids 2..7, 12, 14 (test_pinky_overlay.EXE_DIRECT_CALLS).
**Hiro (1G) needs no `template_branches`.**

## 4. What his code does

- **Hands** (clip events): right arm 14's child is hand 15 / 19 / 21 / 23 (codes 1, 2, 3, 1800), left arm 17's is
  18 / 20 / 22 / 24 (4, 5, 6, 1801); the matching root-3 track (11 / 13) follows. Init copies the base hands'
  transforms onto the alternates (BAG2 Hiro's Setup 801D05D0 does the same). The model (39 nodes): 0..18 body,
  19..24 the alternate hands, 25..38 a second set.
- **Attack** (clip 63: event 0 at frame 1, 2 at frame 60): 0 puts a card in his left hand: a white quad (4800 x 6000
  model units) 5000 down the hand's y axis, following the hand. 2 throws every held card: into camera space, 30
  frames' flight to the camera on an arc (sin of elapsed*2048/28, up to 256 units up-left), sound 0x1703, then a 2D
  picture (his portrait with red roses: second model TIM u 0..0x70, v 0x80..0xFE, CLUT row 1; x stretched twice)
  at screen (384, 140), popping for 5 frames, holding to 40, then falling (gravity 0x40/256) and swaying until
  y >= 341. Three card slots.
- **Cigarette smoke**: 1/256 per frame: a puff at the cigarette tip (head node local (-120, 80, 4800)), additive
  POLY_GT4, 10 frames of a 24 x 128 wisp strip (second model TIM u (f-1)*24), counts 1..20 every 4 frames, twice;
  sized from his base scale / depth; while it runs CLUT row 11 replaces row 2 of TIM 0 (the ember), else row 10.
  BAG1 also ORs 0x20 into record 1's tpage (kept).
- **Blink**: 1/256 per frame step: face frames 1, 2, 1 (6 counts each), 0: 18 x 32 VRAM units from his face-frame
  TIM (record 2) to TIM 0 at (+0x18, +0xD8) and (+0x02, +0x38). Costume 0 only.

## 5. BAG2 placement (tools/hiro1_overlay.py)

| block | offset | bytes / room | reached from |
|---|---|---|---|
| effect (hiro1_attack.c, helpers, data and state) | +0x58 | 5512 / 13548 | the routines |
| hiro1_node_map | +0x3544 | 190 / 272 | CharOverlay_Init |
| hiro1_hand | +0x3654 | 400 / 1748 | CharOverlay_Event |
| hiro1_attack (`j`) | +0x3D28 | 8 / 684 | CharOverlay_HandlerC |
| hiro1_handler_a (`jr ra`) | +0x3FD4 | 8 / 32 | CharOverlay_HandlerA (BAG2 Hiro's cigarette routine 801CC9DC; BAG1 has none) |
| hiro1_frame (`j`) | +0x3FF4 | 8 / 204 | CharOverlay_HandlerB |
| hiro1_init | +0x40C0 | 128 / 696 | CharOverlay_Setup |

DEAD = +0x4..+0x4378 (BAG2 Hiro's state table and code) and +0x5070..+0x50B8 (data only his code reads, incl. a
function-pointer table), sha256 P1 0c7969aa0bea2781, P2 35e42b238cfa4653; no reference into it from outside;
`compile_side` returns both ranges whole. Kept: word +0, the command lists +0x4378..+0x5070 (CommandTableShort/Long
rows of id 8 point at +0x4CF8..; `bag1_commands.repack` works on them, tested). The DBI_ header is unchanged.

## 6. BAG1 -> BAG2 mapping and deviations

Mapping table: header of `hiro1_attack.c`. New twins found here (checked by the test): RotTrans 8004B50C ->
8004613C, SetPolyF4 8004FAEC -> 8004AE4C, SetPolyGT4 8004FB4C -> 8004AEAC (all byte-identical, JP too). World ->
screen is g_screen_mat composed with his drawing frame +0x14C4 (Likely, as Shorty/Kelly/Pinky). No length is
converted: model-space constants go through node matrices (which carry his BAG2 scale), the smoke reads his base
scale as BAG1 does, the flight is in camera space, the picture in screen space. Deviations: divisions by 0 give 0;
no texture records -> no picture/smoke/ember/face; u/v add record 1's u/v (0 in both games).

Victim reaction: BAG1 reads 80054E78[id] for every attacker except Gas-O (id 9 -> 0x7B, 80022564): Hiro's is
(201, 2) in both regions, and BAG2 Hiro's own HitReactionClip row (800527D0[8]) is the same (201, 2). The registry
value (201, 2) is right by the code; it was not compared on screen.

## 7. Not verified

- Nothing has run: card hold/flight/picture/fall, smoke, ember, blink, hand swaps, all unseen in either game here.
- The card's 3D quad and flight use the composed view matrix; the 2D picture's place (384, 140) and the OT slot
  (g_ot + 2) assume BAG2's 512-wide frame and OT layout match BAG1's (Likely).
- Costume byte +6: the face blink runs only when it is 0 (BAG1 +4); a roster slot's +6 for variants 03/04 is
  assumed to be 0/1.
- Clip timing: the throw is clip 63 frame 60; if BAG2 cuts the attack clip before 60, the card stays in his hand
  until the next attack (as BAG1 would).
- Parry reflect (`claude/port-parry-reflect-b27782`, unmerged): his card has no reflect path; add a PortPair when
  that branch lands.
