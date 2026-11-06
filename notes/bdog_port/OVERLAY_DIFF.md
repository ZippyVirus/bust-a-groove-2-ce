# BAG1 Burger Dog vs BAG1 Hamm: character overlay comparison

Status 2026-11-05: static analysis only (disassembly, data, disc files). Nothing here was run in
an emulator. Labels: **Confirmed** = read in the code or bytes; **Likely** = strong evidence, not
seen at runtime; **Unknown** = open.

Files in this folder:

| file | what |
|---|---|
| `bag1_bdog_overlay.c` | readable decompilation of all 14 routines, data and state, with BAG1 addresses |
| `extract.py` | writes `bin/` (DBI_ bodies of P_SHOPA1/B1 and P_HAM_A1/B1, USA and JP; regenerated on demand, not kept, as it is disc data) |
| `ovl_listing.py` | capstone listing with lui pairs resolved: `shop_usa_p1.lst`, `ham_usa_p1.lst`, `shop_jpn_p1.lst`, `ham_jpn_p1.lst` |
| `fdiff.py` -> `fdiff.txt` | routine-by-routine diff, B-Dog vs Hamm (overlay addresses normalised) |
| `jdiff.py`, `jconst.py` -> `jdiff_*.txt` | USA vs JP diff and constant comparison |
| `clip_events.py` | type-1/2/0x10 events of both clip sets, USA and JP |
| `effect_sprite.py` -> `effect_*.png` | renders of the hand-effect sprite regions of both model TIMs |

Run the helpers from the worktree root (`python notes/bdog_port/extract.py`, then e.g.
`cd notes/bdog_port && python fdiff.py`).

## 0. Key differences (summary)

1. **No hand swaps.** B-Dog's hand handler has no codes 1-6 and his init copies no nodes. The
   burger is always in node 10 and the other hand is node 9. Hamm switches hands with codes 1-6
   and init copies 4 nodes. (Confirmed)
2. **Hand offsets.** The burger starts and is held at (0, -8800, 0) in node 10's frame. Hamm's
   offset is (0, -7200, 0) in his current right hand. (Confirmed)
3. **Rise height.** The burger rises to 4096*25/64 = **1600** above the hand. Hamm's rises to
   4096*5/32 = 640. B-Dog has an extra **stage-11 branch** (4096*5/16 = 1280) that Hamm lacks.
   (Confirmed)
4. **Effect sprite (hand codes 0x514-0x517).** B-Dog's is a **hot dog**: u 0, v 0x6D, 64x47, CLUT
   +5, size = base*64/88, at (-2000, -10000, 3200) from node 9 or 10. Hamm's is a small
   **hamburger**: u 0xD8, v 0xE0, 40x32, CLUT +9, size = base/2, at (0, -4000, 0) from his current
   hand. B-Dog's clips only use 0x515/0x514 (left hand, clip 62). (Code Confirmed; sprite content
   Likely, from the render.)
5. **Eye blink.** The logic is identical (codes 0x65-0x67). B-Dog's eye is one 10x80 VRAM-unit
   rectangle of texture record 0, copied to (+0x14, 0). Hamm's is 16x112 from record 1, copied
   to (+0x18, +8). (Confirmed)
6. **Node map.** B-Dog has 11 roots-1/2 entries and 6 root-3 entries, and +0x36F2/F3 = 8/4. Hamm
   has 19 and 14 entries, and 12/8. (Confirmed)
7. **Landing sound.** B-Dog plays 0x1D04, Hamm 0x1306: **the same sample**, with the same volume,
   center note and shift. (Confirmed)
8. **Everything else is the same code**: attack event handling, the burger's motions (hold spin,
   fall, wobble, end), the draw, and the victim flattening/thin-depth state machine (Confirmed,
   normalised diff ratio 1.000 / 0.996). The burger prop model is also byte-identical (Confirmed).
   So is the attack clip's timing: clip 63, 60 frames, 4 beats, events 1 at frame 15 and 2 at
   frame 34 (Confirmed).
9. **Executable tables, id 13 vs id 3.**
   - Actor scale: **88** vs 128.
   - Winner voice: 0x1D05 vs 0x1307.
   - Victim reaction: (202, 1) for both.
   - Name calls: 0x20D0/0x20D1 vs 0x2030/0x2031.
   - SFX bank: 0x1Dxx vs 0x13xx.

   (Confirmed)

## 1. Layout, P2 copy, entry tables (Confirmed)

| | B-Dog P_SHOPA1 | Hamm P_HAM_A1 |
|---|---|---|
| DBI_ child 3 size | 5508 | 5976 |
| body / bss (header +4 / +8) | 0x1578 / 0x65 | 0x174C / 0x65 |
| body at P1 801DA778 | 801DA778..801DBCF0 | 801DA778..801DBEC4 |
| body word 0 (P1 / P2) | 0x17 / 0x25 | 0x0D / 0x1B |
| code | 801DA7C8..801DBCD4 | 801DA7C8..801DBEA8 |
| state block | 801DBCF4..801DBD55 | 801DBEC8..801DBF29 (same layout, +0x1D4) |

- Body word 0 is never read by the overlay. Its meaning is **Unknown**. The P2 value is the P1
  value + 14 for both characters.
- Body +4..+0x2C holds two switch tables, both read by the code. 801DA77C has 5 entries for the
  hit states and 801DA794 has 5 for the burger motions. An identity MATRIX follows at 801DA7A8.
  Hamm's body has the same layout.
- P2 (`P_SHOPB1` / `P_HAM_B1` child 3, base 801DDF94) is the same code. A word-by-word compare
  leaves only three words that are not relocations of the +0x381C base shift. They are body
  word 0 and the two prop-model loads in the burger draw: 80069380 for P1, 80069388 for P2. Every
  other differing word is a relocated pointer, lo half or j/jal target (B-Dog 152 differing words,
  Hamm 160).

Exe tables (SCUS_942.63), entries at [side*14 + id]:

| table | role | B-Dog [13] / [27] | Hamm [3] / [17] |
|---|---|---|---|
| 80057EC4 | node/track map | 801DA7C8 / 801DDFE4 | 801DA7C8 / 801DDFE4 |
| 800593B4 | hand handler | 801DA84C / 801DE068 | 801DA8C0 / 801DE0DC |
| 80059424 | attack | 801DAAE4 / 801DE300 | 801DAC14 / 801DE430 |
| 80055924 | per-frame hook | 801DAD48 / 801DE564 | **801DAE78** / 801DE694 |
| 80057F34 | init | 801DB064 / 801DE880 | 801DB164 / 801DE980 |

Note on the existing Hamm material: Hamm's frame hook starts at **801DAE78**.
`notes/hamm_port/bag1_overlays.c` and the header of `decomp/hamm/hamm_burger.c` give 801DAE80,
because Ghidra started that function 8 bytes late. Its `FUN_801db300` and `FUN_801db7e0` are the
same kind of misaligned duplicate. Its `FUN_801da778` is the data block, not a routine. This
does not affect the C port.

## 2. Executable per-id tables, id 13 vs id 3 (Confirmed: bytes of SCUS_942.63)

| table | B-Dog (13) | Hamm (3) | notes |
|---|---|---|---|
| 80054E3C winner voice (u16) | 0x1D05 | 0x1307 | B-Dog's bank sound 5 |
| 80054E78 victim reaction (2 B) | (202, 1) | (202, 1) | identical: state 202, effect 1 (stars) |
| 800558FC actor scale (u8) | **88** | 128 | |
| 80059B78 name calls (2 x u16) | 0x20D0 / 0x20D1 | 0x2030 / 0x2031 | P_SHOPA1 child 7 holds 0x20D0, 0x20D1 and 0x20F0 |
| SFX bank prefix (P_SHOPA1 child 6) | 0x1D00..0x1D09 (10 sounds) | 0x1300..0x130B (12) | the prefix is per character, not 0x10+id (Kitty-N 0x19, Hiro 0x17, Gas-O 0x18) |
| 80057E54 texture record [side][id] | read at +0x34 ([13]) | read at +0x0C ([3]) | static pointers to static 0x30-byte record arrays, filled at load by 800382DC (s12) |
| prop model | 80069380 / 88 | same | model file: P_SHOPA2 child 2 = P_HAM_A2 child 2, byte-identical (sha256 9962f4f667b6069f.., USA and JP) |

A scan for further u16 tables of 14 entries with the per-character bank prefixes finds only the
winner voice table 80054E3C. The overlay reads no other per-id exe table. Its only id tests are
on the **victim's** id: 5 (Shorty's companion), 10 (Capoeira's pair offset) and 12 (Columbo's
depth 8). All three are the same in both characters (Confirmed).

## 3. Routine by routine

Each B-Dog/Hamm pair was diffed after normalising overlay addresses (`fdiff.txt`):

| routine | B-Dog | Hamm | ratio | difference |
|---|---|---|---|---|
| node map | 801DA7C8 (33 ins) | 801DA7C8 (62) | - | values, s4 |
| hand handler | 801DA84C (166) | 801DA8C0 (213) | 0.57 | no codes 1-6; eye rectangles; s5 |
| attack | 801DAAE4 (88) | 801DAC14 (88) | **1.000** | data only: node 10 and offset -8800 |
| blink | 801DAC44 (65) | 801DAD74 (65) | **1.000** | none |
| frame hook | 801DAD48 (199) | 801DAE78 (187) | 0.81 | the two effect-sprite calls only, s5 |
| init | 801DB064 (19) | 801DB164 (101) | 0.30 | Hamm's 4 node copies (82 ins) absent |
| hit_update | 801DB0B0 (263) | 801DB2F8 (263) | 0.996 | sound id only |
| motion dispatch | 801DB4CC (47) | 801DB714 (47) | **1.000** | none |
| hold | 801DB588 (55) | 801DB7D0 (55) | **1.000** | data only: offset -8800 |
| rise | 801DB664 (130) | 801DB8AC (101) | 0.57 | height, stage-11 branch, s6 |
| fall | 801DB86C (87) | 801DBA40 (87) | **1.000** | none |
| wobble | 801DB9C8 (88) | 801DBB9C (88) | **1.000** | none |
| end | 801DBB28 (43) | 801DBCFC (43) | **1.000** | none |
| draw | 801DBBD4 (71) | 801DBDA8 (71) | **1.000** | none (P2 prop slot as Hamm's) |

The earlier difflib finding fits this. The "~34-instruction insert near Hamm 801DABD0" is the
hand handler's missing codes 1-6 plus the different eye code. The "~82 instructions missing near
801DB170" are Hamm's init node copies. **Neither is part of the flatten/hit state machine, which
both characters share.**

## 4. Node/track map (Confirmed: immediates in 801DA7C8)

| | B-Dog | Hamm |
|---|---|---|
| roots 1/2 (+0x36B4..) | 0,1,2,3,8,9,10,11,12,13,16 (11 entries) | 0..18 (19 entries) |
| root 3 (+0x36D2..) | 0,2,3,10,9,8 (6) | 0,1,2,3,4,6,8,16,13,11,14,15,17,18 (14) |
| +0x36F2 / +0x36F3 | 8 / 4 | 12 / 8 |

- These match `notes/frida_port_research/overlays/bag1_maps.json` "SHOP" and "HAM_". JP is
  identical (Confirmed).
- Entries the overlay does not write keep the loader's values.
- B-Dog's clips still carry 19 tracks (0..18, the same as Hamm's). His map routes only tracks
  0..10, plus root-3 tracks 0..5 (Confirmed).

B-Dog's model (PLAYER2/P_SHOPA2.DFS child 0) has 18 nodes (Confirmed, from its link table):

- Node 0 is a root with children 1, 2 and 3.
- 1 -> 4 -> {5, 6, 7}; 5 -> 10; 6 -> 9; 7 -> 8.
- Node 11 is a second root. Node 12 is a third root with children 13..17.

Node roles (Likely):

- Nodes 8, 9 and 10 are the leaves under 4. Node 10 holds the burger and node 9 the hot dog.
- Node 8 is +0x36F2, as Hamm's head is 12.
- BAG2's +0x80C/+0x80D (feet) have no BAG1 source. Nodes 2 and 3 (leaf children of the root)
  are the candidates (**Unknown**).

## 5. Hand handler, eye, hand-effect sprite

**Hand codes** (Confirmed):

| code | B-Dog 801DA84C | Hamm 801DA8C0 |
|---|---|---|
| 0 | eye frame 0, both sprites off, left/right node = **9 / 10** | eye frame 0, sprites off, hands reset (node 14 child = 15, node 17 child = 18, +0x36DD = 15, +0x36DF = 18), nodes 15 / 18 |
| 1, 2, 3 | **ignored** | left hand = node 15 / 19 / 21 (node 14's child, +0x36DD) |
| 4, 5, 6 | **ignored** | right hand = node 18 / 20 / 22 (node 17's child, +0x36DF) |
| 0x65 / 0x66 / 0x67 | eye frame 0 / 1 / 2 (skipped if already shown) | same |
| 0x514 / 0x515 | left sprite off / on | same |
| 0x516 / 0x517 | right sprite off / on | same |
| other | return | return |

**Eye** (MoveImage 8004D044, Confirmed):

- **B-Dog** uses record [side][13], whose VRAM origin is (X, Y). Each copy is a rectangle 0xA x
  0x50 (10x80 VRAM units = 40x80 4-bpp texels), copied to (X+0x14, Y).
  - Frame 0 comes from (X+0x1E, Y+0xA0), frame 1 from (X+0x14, Y+0x50) and frame 2 from
    (X+0x14, Y+0xA0).
  - In the model TIM (child 4) these are an open eye, a half-closed eye and a closed eye, and
    the live eye sits at texel (80, 0). Record 0 is child 4 (Confirmed since s12: loader order
    and the P1 override table place it at VRAM (704, 256)); render `effect_bdog_page.png`.
- **Hamm** uses record [side][3]. Each copy is a rectangle 0x10 x 0x70, taken from record 1's
  origin (+0x58/+0x5A): frame 0 at +0, frame 1 at +0x10, frame 2 at +0x20 in x. It is copied to
  (record 0 X+0x18, Y+8).

**Blink** (Confirmed, identical code):

- The frame hook calls the blink once per elapsed frame. Each call starts a blink with
  probability 1/256 (`(rand() & 0xFF) == 0`), never while paused.
- The blink shows frame 1 for frames 0-5, 2 for 6-11, 1 for 12-17 and 0 from 18 on, then stops.
- The timer adds the low byte of the frame step.

**Hand-effect billboard** (frame hook, exe 80035A30; arguments r,g,b,pos,u,v,clut,w,h,tpage,
size,semi,ot):

| | B-Dog 801DADCC / 801DAEE0 | Hamm 801DAEFC.. / 801DAFFC.. |
|---|---|---|
| node | left_node 9 / right_node 10 | current left / right hand (15/19/21, 18/20/22) |
| offset in node frame | (-2000, -10000, 3200) both | (0, -4000, 0) both |
| texture record | [side][13] (+0x34) | [side][3] (+0x0C) |
| u, v, w, h | 0, 0x6D, 0x40, 0x2F | 0xD8, 0xE0, 0x28, 0x20 |
| clut | (record clut + 0x140) & 0xFFFF (5 rows down) | record clut + 0x240 (9 rows down) |
| size | (base X scale +0x43B8 << 6) / 88 (= 64 at scale 88) | base X scale / 2 (= 64 at scale 128) |
| r,g,b / semi | 0x80 x3 / 0 | same |

- The code is Confirmed.
- The sprite contents: renders of each model TIM with the CLUT taken as the TIM's row 0 plus the
  offset (the record/CLUT mapping is Confirmed in s12; the pictures are Likely only in that the
  game's palette use was not seen at runtime) (`effect_bdog.png` = a hot dog, `effect_hamm.png` = a hamburger).
- Both size formulas give 64 at the character's own BAG1 scale.
- **Correction for `tools/bdog_assets.py`:** its docstring says hand codes 1300/1301 are "eyes".
  They are not. 1300 = 0x514 and 1301 = 0x515 switch the **hot-dog sprite** in node 9 off and
  on. The eyes are 0x65..0x67, and only the blink sends them.

## 6. Attack, burger motion and timings

**Attack** (801DAAE4, Confirmed): the same instructions as Hamm's 801DAC14. The type-0x10 event
value selects the action:

- **Any value:** active = 1. The pos and start are set to the node-10 world position plus
  attack_offset (0, -8800, 0), rotated by node 10's world matrix and truncated to s16.
- **Value 1 (take out):**
  - scale = (0x60, 0x40, 0x60) and spin_speed = 0xA0.
  - spin = 0, phase = 0, flip = 0.
  - motion = 1, hit = -2.
- **Value 2 (throw):**
  - phase_speed = 0x400 / (s16)(frames_left - 16). There is no zero check: frames_left = 16 is
    undefined on the R3000.
  - motion = 2, hit = -1, wobbles = 0.
- **Other values:** only pos, start and active.

**Clip 63** (attack, BAG2 slot 74) is 60 frames, 4 beats and step 2 for both characters. Its
events are value 1 at frame 15 and value 2 at frame 34 (Confirmed). The throw's rise duration
depends on the frames left in the request, which the executable supplies. It is the same for
both characters (Likely; not measured).

**Motions** (Confirmed; all identical to Hamm's apart from the rise height and the hand offset):

| motion | B-Dog | per frame (frame step `n`) | ends when |
|---|---|---|---|
| 1 hold | 801DB588 | pos = node 10 + R*(0,-8800,0); spin += spin_speed*n (wrap 0x1000) | value 2 arrives |
| 2 rise | 801DB664 | phase += phase_speed*n (max 0x400); pos.y = start.y + sin(phase)*25>>6, or **sin*5>>4 on stage 11**; spin as above; spin_speed -= 10 (min 0) | phase = 0x400: motion 3, spin 0, start.y = pos.y, aim at victim |
| 3 fall | 801DB86C | phase += 0x40*n (max 0x800); pos.y = sin(phase)*start.y>>12 (to 0); x/z = victim (Capoeira +-0x100); scale = 0x180 | phase = 0x800 (16 frames): motion 4 |
| 4 wobble | 801DB9C8 | spin += 0x40*n; at 0x800: spin 0, flip ^= 1, wobbles++; scale x,z / y = (0x182000 +- sin*0x60)>>12 (386 +- 96), swapped by flip | 5th half cycle (5 x 32 = 160 frames): motion 5 |
| 5 end | 801DBB28 | victim Y squash 0x1000, depth 0x18 (Shorty's companion 0x1000 / 6) | at once: motion 6 |

- In motions 1-4 the burger is drawn after its update (801DBBD4). It uses the identity matrix,
  t = pos, scale x4, and in motions 1 and 2 a RotMatrix of (0x100, spin, 0).
- Motions 1-4 do nothing while paused (800674A4). Motion 5 and the draw run even while paused.
- `decomp/hamm/hamm_burger.c` describes the wobble as "four half cycles", but its own code
  (`wobbles++ > 3`) gives five, which is BAG1's count.

**Physics constants:**

- Rise peak above start: 1600, or 1280 on stage 11. Hamm's is 640.
- Rise spin: start 0xA0, then -10 per call.
- Fall rate: 0x40 per frame.
- Final scale: 0x180, wobble amplitude 0x60.
- Take-out scale: 0x60/0x40/0x60.

Apart from the rise height, all of these are the same in both characters (Confirmed). None are
scaled by the thrower's actor scale: B-Dog (88) and Hamm (128) draw the same burger at the same
size (Confirmed: the burger code never reads +0x43B8).

**Stage-11 check** (801DB6B8):

- The test is `*(u8 *)*(u32 *)800979D4 == 11`. JP has the same test through its own stage
  pointer 8006EB54 (Confirmed).
- 800979D4 being the stage object is Likely (`notes/FRIDA_PORT_RESEARCH.md`, `heat1_attack.c`).
- Stage 11 being Robo-Z's is Likely, per `heat1_attack.c`. `tools/bdog_assets.py` notes that B-Dog
  dances on Hamm's stage (13 -> 3), so this branch matters only in a match on stage 11.

## 7. Hit / flatten behaviour on the victim (Confirmed, identical but the sound)

These states run every frame while active, paused or not (hit_update 801DB0B0 / Hamm 801DB2F8):

- **-1 -> 0:** the frame hook sets hit = 0 once `*(u32 *)80068704 & 2` is set (Likely "the attack
  is resolved"). -2 and -1 do nothing in the switch.
- **0 -> 1:** a one-frame delay.
- **1:**
  - `Sfx_Play(0x1D04, -1, -1, -1)` (Hamm 0x1306), played whether the attack landed or not.
  - If the victim's result record 80068758[victim]+6 has bit 0x80 set (landed): hit = 2, hits++,
    victim Y squash +0x43E8 = 0 (also Shorty's companion when the victim is id 5).
  - Otherwise: hit = 3.
- **2:**
  - Wait while the victim's result record +0xA (s16, knock-down timer) > 0. Then hit = 4.
  - If the squash is still 0: squash 0x1000 and depth +0x43B0 = 0x18 (companion: 0x1000 and 6).
- **3 (missed, or the first hit's regrowth):**
  - Depth += frame step until it reaches the base depth +0x43C0. It is then clamped there and
    active = 0.
  - The companion regrows the same way.
- **4:**
  - If hits < 2: as state 3.
  - Otherwise the depth is held thin: Columbo (id 12) at 8, others at 0x18 (companion 6). Then
    active = 0.
- **Effects of active = 0:** the burger motions stop being called. A missed throw therefore
  vanishes as soon as the result is known, because the regrowth ends at once at full depth
  (Likely, from the code; not observed).

**Sound** (Confirmed by comparing SEDT tone and sample data, P_SHOPA1 child 6 vs P_HAM_A1
child 6):

- B-Dog 0x1D04 has the same sample bytes (8160 B) and the same volume 115, center 82 and shift
  0 as Hamm's 0x1306. The landing sound is the same.
- 0x1D07 (in his attack clip) = Hamm's 0x1309 (in Hamm's attack clip). Same sample; volume 73,
  center 74.
- No other B-Dog sound shares a sample with Hamm's bank.
- The overlay plays no other sound.

## 8. Clip events (P_SHOPA2.DFS / P_HAM_A2.DFS child 1, 84 clips each; Confirmed)

Notation: S = type 2 (sound), A = type 0x10 (attack), H = type 1 (hand code); `frame:value`.
Clips not listed carry no events. No other event types occur in either set.

| BAG1 clip (BAG2 use) | B-Dog | Hamm |
|---|---|---|
| 7, 53 (dances) | - | S 0x1308 x4; H 5/4 x3, 2/1, 0x517/0x516 x3, 0x515/0x514 |
| 8, 11, 12, 17, 32, 35, 36, 50, 56, 57, 59 | - | S 0x130B steps (and some H 1..6) |
| 1, 22, 25, 26, 44, 46, 49, 55, 58 | - | common sounds (0x00..0x08) / H codes |
| 62 (intro dance, BAG2 72/73) | S20:0x1D09, S94:0x1D00, **H1:0x515, H21:0x514** | H1:2, H15:1, H1:0x515, H21:0x514, S17:0x1308, S60:0x1302, S92:0x130A |
| **63 (attack, BAG2 74)** | S1:0x1D02, **A15:1, A34:2**, S28:0x1D07 | S1:0x1301, **A15:1, A34:2**, S30:0x1309, H1:6 |
| 65 | S13:0x1F (common) | S13:0x1F |
| 68 | - | S1:0x1300 |
| 71, 73 (reactions, BAG2 85/87) | S1:0x1D01, S39:0x1D08 | S1:0x1300, S39:0x0A |
| 75 (reaction, BAG2 89) | S1:0x1D01, S16:0x1D08 | S1:0x1300, S16:0x0A |
| 77 (win) | S159:0x1D00, S169:0x1D03 | S125:0x1303 |
| 78 (win) | S140:0x1D00, S150:0x1D03 | S27:0x1303, S94:0x130A, H131:2, H131:5 |
| 79 (win, BAG2 94) | S154:0x1D08, S164:0x1D03 | S154:0x0A, S179:0x1304 |
| 82, 83 (Fever routines) | - | many S 0x130B / common, H 6, 2, 1 |

- B-Dog's only hand codes are 0x515/0x514 in clip 62.
- His only attack events are in clip 63.
- His sounds are all in his own bank except the common 0x1F.
- The USA and JP clip events are identical (Confirmed; all three P_SHOPA2 children are
  byte-identical USA vs JP).

## 9. JP (SLPS_012.32, PLAYER1/P_SHOPA1.DFS) vs USA (Confirmed unless marked)

- **Size and layout:**
  - JP DBI_ is 6004 B: body 5992, bss 0x7C. USA is 5508 B: body 5496, bss 0x65. Hamm grows the
    same way, 5976 -> 6476.
  - JP P1 base is **801D5888**. Its node map is at 801D58D8, the JP tables are at 80053BDC (node
    map), 80053C4C (init), 8005509C (hand), 8005510C (attack) and 80051700 (frame), and id 13
    points at 801D58D8 / 801D5954 / 801D5C48 / 801D5F0C / 801D623C.
- **Same source, other compile:** the same 14 routines in the same order and the same data
  vectors (0,-8800,0) and (-2000,-10000,3200).
  - These also match: the node map, the hand codes, the eye rectangles, the sprite arguments
    (0, 0x6D, 0x40, 0x2F, CLUT +0x140, /88), the sound 0x1D04, and the rise (25/64, with
    stage 11 at 5/16).
  - The differences are code generation (JP forms addresses as `lui at; addu at, idx`; the
    state block is laid out differently, bss 0x7C) and JP exe addresses: sin 8004E114, frame step 80075F00,
    pause 80086121, stage 8006EB54, texture records 80053B6C (read at +0x34 = [side][13]), ApplyMatrixSV 80046E8C, MoveImage
    80049ADC, Sfx_Play 8003224C, billboard 80032BDC, rand 8004C758.
- **One structural difference:** the JP frame hook calls the exe routine **80031FC4** first. JP
  Hamm's does the same, so it is not specific to B-Dog. USA has no such call in either overlay.
  Its purpose is **Unknown**: it starts by calling 8003AC10 on 8006E9E0 and scans a byte table.
- **Other JP-only differences** (not overlay code): JP P_SHOPA1 children 1 and 2 (UI TIMs:
  3036 / 880 vs 2256 / 2872 B) differ, as for Hamm.

## 10. What this means for the BAG2 C port (from Hamm's `hamm_burger.c`)

`hamm_burger.c` already carries every shared behaviour, with the BAG1->BAG2 mappings already
worked out: attack values 1/2, hold, rise, fall, wobble, end, draw and the hit state machine.
For Burger Dog, change only:

1. **Hand.**
   - Use node 10 directly; there is no hand swap.
   - `hand_position` reads node 10's world matrix, not "node 17's child".
   - Offset: (0, -8800, 0) for both the start and the hold.
2. **Rise.**
   - `B.start[1] + (SIN(phase) * 25 >> 6)`.
   - Stage-11 branch: `* 5 >> 4`. BAG2 has no BAG1 stage 11, so the ordinary branch applies, as
     in `heat1_attack.c`.
3. **Landing sound.**
   - BAG1 0x1D04, the same sample as Hamm's.
   - CE Hamm already uses 0x1D06 (renumbered from 0x1306), and B-Dog's BAG1 range 0x1D00..
     collides with CE Hamm's. `tools/bdog_assets.py` renumbers it to 0x27xx, so use 0x2704
     (Likely; check against that table). Reusing CE Hamm's 0x1D06 would also be the same
     sample, but only while Hamm's bank is loaded on that side, which it is not for B-Dog.
4. **Hot-dog sprite.**
   - Hamm's port drops the 0x514-0x517 sprite entirely: `hamm_assets.events()` keeps only type-1
     values 0..6.
   - Porting the hot dog faithfully needs:
     - the 0x514/0x515 state;
     - a billboard at node 9 with offset (-2000, -10000, 3200);
     - u 0, v 0x6D, 64x47, CLUT +5 rows of his model TIM;
     - size = base*64/88;
     - BAG2 Sprite_Billboard 8002DDE4, as in Gas-O/Strike.
   - Only clip 62 (BAG2 72/73, intro) uses it, for frames 1-21.
5. **Eye.**
   - Codes 0x65-0x67 with B-Dog's rectangles: 10x80 from (+0x1E,+0xA0) / (+0x14,+0x50) /
     (+0x14,+0xA0) to (+0x14,0) of his model TIM's record.
   - BAG2 MoveImage 800482F4.
6. **Node map** as in s4, with no node copies.
7. **Victim effect** is the same as Hamm's: thin depth 24/128, Columbo 8, Shorty's companion 6.
   B-Dog's own BAG1 scale (88) does not enter the hit code.
8. **Exe reaction row** (202, 1) as Hamm's. Winner voice 0x1D05.
9. **Scale conversions (Unknown).** The rise peak and the hot-dog offset/size are BAG1
   world/sprite constants written for an 88-scale thrower.
   - The burger path is a world length independent of the thrower, and Hamm's port keeps it
     unconverted.
   - Decide by comparing in BAG1 against a match, per the `docs/PORTING_BAG1.md` rule on BAG1
     world lengths.

## 11. Open items

- Body word 0 (0x17): meaning Unknown; it is not read by the overlay.
- What 80068704 bit 1 is exactly, and when it is set relative to the throw: Likely "attack
  resolved", as `hamm_burger.c` interprets it. Not measured.
- Feet nodes for BAG2 +0x80C/+0x80D: Unknown (candidates 2 and 3).
- JP 80031FC4: purpose Unknown; it is not specific to B-Dog.
- Rise duration in frames (phase_speed depends on the frames left at event 2): not measured.

## 12. The hot-dog billboard in detail (follow-up, 2026-11-05)

Sources: `bag1_billboard.c` (decompiled C of 80035A30 plus the texture-record layout and loader
facts), `exe_80035A30.lst` (kept) and a whole-exe listing (`python exe_listing.py 80010000 80050000 > exe_all.lst`, not kept: 3 MB), both from `exe_listing.py` on SCUS_942.63.
Static only.

### 12.1 Billboard 80035A30 (Confirmed: every instruction read)

**Arguments:** (r, g, b, pos, u, v, clut, w, h, tpage, size, semi, ot). Arguments 5-13 are on
the stack.

**Projection:**
- The routine loads the GTE itself, before doing anything else, with
  `SetRotMatrix(800613B8)` and `SetTransMatrix(800613B8)`.
  - 800613B8 is the camera (world -> view) matrix. The engine composes it with every node's
    +0x2C into node +0x6C at 80030030.
  - `pos` is therefore a **world** position.
- It then calls `RotTransPers(pos, &sxy, &p, &flag)` (8004B47C: RTPS). This returns
  otz = SZ3 >> 2, and sxy = SXY2, which includes the screen offset.
- It returns without drawing when:
  - `(u32)(otz - 0x60) >= 0x1000`, i.e. the point is too near (otz < 0x60) or too far
    (otz >= 0x1060);
  - `flag < 0`, i.e. the GTE FLAG summary bit (any overflow or saturation) is set.
- The primitive is allocated only after these checks, so a rejected sprite costs nothing.

**Size:**
- Half-width: `hw = ((((s16)w * size) << 5) / 5) / otz`. The /5 is the magic multiply
  0x66666667 (HI >> 1, minus the sign), i.e. a truncating signed division. The division by otz
  is signed.
- Half-height: `hh = (((s16)h * size) << 2) / otz`.
- So x is stretched by a fixed 32/5 : 4 = **1.6** relative to y. Why 1.6 is Unknown; it is
  Likely the display mode's pixel aspect.
- For the hot dog (w 64, h 47, size 64): hw = 26214 / otz and hh = 12032 / otz. The quad is
  2*hw x 2*hh pixels, centred on the projected point.
- For Hamm's burger sprite (w 40, h 32, size 64): hw = 16384 / otz, hh = 8192 / otz.

**Primitive:**
- POLY_FT4 of 0x28 bytes, taken from the bump pointer *(80056D48), which is advanced by 0x28
  without a bound check.
- `SetPolyFT4`: length 9, code **0x2C** (textured, flat, opaque). r0/g0/b0 = r, g, b
  (0x80 = texture as is).
- If semi != 0: `SetSemiTrans(1)` (code 0x2E) and tpage |= (semi-1) << 5, i.e. ABR = semi-1.
  The hot dog passes semi = 0, so it is opaque. Texels of colour 0x0000 are transparent by the
  GPU rule.
- UVs:
  - u0 = u, v0 = v; u1 = u+w-1, v1 = v; u2 = u, v2 = v+h-1; u3 = u+w-1, v3 = v+h-1
    (u8 arithmetic).
  - The hot dog's corners are (0, 0x6D), (63, 0x6D), (0, 0x9B), (63, 0x9B).
  - Nothing is added from the record: u/v are absolute in the tpage.
- Positions: x0/x2 = sx - hw, x1/x3 = sx + hw; y0/y1 = sy - hh, y2/y3 = sy + hh.
- OT: `addPrim(&ot[otz - 0x60], q)` with a 24-bit link. The index is 0..0xFFF after the check,
  with no further clamp. The overlay passes `ot = *(800774E4)`.

**Sibling:** 80035CA4 is the same routine but takes a record pointer (u/v/w/h/clut/tpage from
record +0x0E/+0x0F/+0x10/+0x12/+0x14/+0x16). Neither overlay uses it.

### 12.2 Texture record, VRAM placement, u/v and CLUT (Confirmed unless marked)

**The table:** 80057E54 is a static u32[2][14] of pointers to static 0x30-byte record arrays in
the executable. B-Dog P1 points to 80057D34 and P2 to 80057DC4. The overlay's
`lw 0x34(80057E54 + side*0x38)` is that pointer.

**Record layout** (from the loader 800382DC, reached through 8003863C):

| offset | field |
|---|---|
| +0x00 | name: a label only; the loop tests name[0] as the terminator |
| +0x04 | packed flag |
| +0x06 / +0x08 | CLUT x / y override (-1 = the TIM's) |
| +0x0A / +0x0C | image x / y override |
| +0x0E | u = image offset inside its page |
| +0x0F | v = image y & 0xFF |
| +0x10 / +0x12 | width in texels / height |
| +0x14 | clut = GetClut (8004F9AC) |
| +0x16 | tpage = LoadTPage (8004C6BC) return value |
| +0x20 | CLUT RECT |
| +0x28 / +0x2A / +0x2C / +0x2E | image RECT x / y / w / h, in VRAM units |

The eye code's MoveImage uses +0x28/+0x2A, the image VRAM x/y.

**Loading order:**
- The character loader (P1 8003A1E8.., P2 8003A37C..) loads children 0-2 through the UI list
  (800591A4 / 80059264).
- It loads child 3, the DBI_, to *(8001209C) = 801DA778 (P2 *(800120A0) = 801DDF94).
- It writes each record's VRAM overrides from a per-side table, then loads records from
  child 4 on.
- B-Dog rec0 is "shop.tim" = **child 4**. Rec1 is labelled "ham2.tim" but is his own child 5:
  the name is not used for the lookup, and his child 5 differs from Hamm's.

**Child 4 TIM header:**
- 4 bpp, flags 0x8.
- CLUT at (0, 480), 16x8, i.e. **8 CLUT rows**.
- Pixels at (0, 0), 64x256 VRAM units = 256x256 texels: one full 4-bit texture page.
- The header positions are overridden at load. The per-side tables are P1 80059324 and P2
  8005933C (clut_x, clut_y, img_x, img_y):

| | rec0 (child 4) | rec1 (child 5) |
|---|---|---|
| P1 | CLUT (960, 0), image **(704, 256)** | (976, 0), (768, 256) |
| P2 | CLUT (960, 16), image **(960, 256)** | (976, 16), (896, 256) |

**Rec0 at run time:**
- u = v = 0: the image is page-aligned (704 = 11*64, y 256).
- w = h = 256.
- clut = GetClut(960, 0) = **0x003C** for P1, or 0x043C for P2.
- tpage = LoadTPage's return for 4 bpp at (704, 256): 0x001B for P1, 0x001F for P2. These
  values are Likely, from the standard formula; the code stores whatever LoadTPage returns.

**Conclusions:**
- **u = 0, v = 0x6D are absolute in the texture page.** They equal TIM-relative texels only
  because the loader places this TIM at a page origin (rec +0x0E/+0x0F = 0, which the
  billboard call never adds).
- **CLUT + 0x140 = 5 rows down = row 5 of his own 8-row block** (P1 y 5 at x 960; P2 y 21).
  This is inside his block, and the P1 rows 0-7 and P2 rows 16-23 do not overlap.
- Hamm's +0x240 = row 9 of his 11 rows (child 4 CLUT block 16x11). Hamm's eye source, record
  1 (+0x58/+0x5A), is his child 5 at (768, 256) for P1.

### 12.3 +0x43B8 and the node translation (Confirmed unless marked)

**+0x43B8:**
- The loader passes `a3 = 800558FC[id] / s1` (80030A10..A24; s1 = 1, or 8 only on stage 11).
- Actor setup 800320C0 stores that value into all six words +0x43A8/AC/B0 (current x/y/z) and
  +0x43B8/BC/C0 (base x/y/z) at 800321A0..B4.
- +0x43B8 is therefore the **base X scale**: a plain integer **88** for B-Dog (128 for Hamm and
  Heat), 11 on stage 11. It is not 4096-based.
- How the dancer's matrix builder converts it is not traced (**Unknown**). That builder is
  reached from 800310D0 through mode-specific code (801DB5A0 / 801DEDBC).
- For comparison, PropMatrices 80016988 takes 4096 = 1.0, so the burger's `scale << 2` (0x600)
  is 0.375.
- In the hot dog, size = (88 << 6) / 88 = **64** at his ordinary scale. On stage 11 it is
  (11 << 6) / 88 = 8.

**Node translation:**
- Node +0x2C is the node's **world** matrix: a MATRIX of 0x12 bytes of rotation, a pad, then
  t[3] as s32 at +0x40/+0x44/+0x48.
- 80016988 builds it as parent × local, after writing the scaled local translation into
  +0x40..+0x48 and composing (8004AB6C).
- 80030030 then composes camera 800613B8 × node+0x2C into node+0x6C.
- The BAG1 structure has no separate stage/character draw matrix (`docs/PORTING_BAG1.md`: BAG2
  adds +0x14C4).
- The overlays read +0x40/+0x44/+0x48 with `lhu`, i.e. the low 16 bits, which is valid while
  the world coordinates fit in s16.

### 12.4 GTE state in bdog_frame (Confirmed)

- No routine in the hook loads the camera matrix before the billboards.
- `ApplyMatrixSV` (8004AE2C) loads the node's +0x2C rotation into GTE RT itself and runs MVMVA
  (sf = 1, RT × V0, no translation vector). The node translation is added by hand.
- The billboard then loads RT and TR from the camera matrix itself.
- So nothing depends on the rotation/translation left by the model draw. It also does not
  matter that ApplyMatrixSV leaves RT set to the node matrix: the billboard overwrites it.
- What the code does rely on:
  - the GTE projection plane H and the screen offset OFX/OFY, which are global and set by
    engine initialisation, not by this hook (Likely constant during a match);
  - node +0x2C matrices that are current for this frame. Where the frame hook runs relative to
    the dancer's matrix update was not traced (Unknown). A one-frame lag is the only possible
    effect.

**For the BAG2 port:**
- BAG2's Sprite_Billboard 8002DDE4 rescales by projection distance and needs the stage frame
  (char +0x14C4) composed. Gas-O and Strike handle the same 13 arguments this way.
- BAG1's look is the formula above, including the 1.6 x stretch and `otz - 0x60`.
- The hot dog's u/v must be made relative to the BAG2 page the TIM lands in. If that is not a
  page origin, add record u/v, as `heat1_attack.c` and `strike1_attack.c` do.
