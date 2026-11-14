# Capoeira (1G): BAG1 Capoeira's overlay and its C port (2026-11-13)

C: `decomp/capoeira1/overlay/capoeira1_overlay.c` (entries), `capoeira1_beam.c/.h` (the attack's light column,
parry reflect), `capoeira1_pair.c` (the second alien, s5); readable BAG2 Capoeira routines `bag2_capoeira_readable.c` (not built). All port code NEW CE.
Tool: `tools/capoeira1_overlay.py` (`install(dbi, base)`, `compile_side(base)`). Tests:
`tools/test_capoeira1_overlay.py` (30 OK; 8 run BAG1's code and the compiled C or BAG2's own code side by side in
unicorn), `test_port_reflect` (capoeira1_overlay in the scan list, OK). Listings (research, read-only):
`overlay/usa_kapo_p1.lst` / `usa_kapo_p2.lst` (BAG1 USA P_KAPOA1 / B1), `overlay/bag2_capo_p1.lst` / `p2.lst` (BAG2
rows 89 / 90), `overlay/lst.py`. Nothing here has run in the emulator.

## 1. Files and layout (Confirmed)

| | BAG1 USA `PLAYER1E/P_KAPOA1.DFS` child 3 | BAG2 Capoeira row 89 (P1) / 90 (P2) |
|---|---|---|
| body / bss | 2660 / 0 (records in the body at 801DB1DC) | 14756 / 1285, both sides |
| base | 801DA778 (P_KAPOB1: 801DDF94) | 801CC510 / 801D3B64 (P2 = P1 relinked by 0x7654) |
| code / command data | - | +0x4..+0x2D94 / +0x2D94..end (both sides) |

- BAG1: P_KAPOB1 is the same code at its own base and reads side 0's record (8006875E) where P1 reads side 1's
  (80068772). P_KAPOA3 / B3 (costume 2) hold byte-identical DBI_ children. JP is another compile.
- BAG2: one layout for both sides (masked diff: only relocations and word +0 = 0x13 / 0x26); rows 161 / 162 equal
  89 / 90. Entries (both sides): Init +0x283C, Event +0x294C, HandlerC +0x2B54, HandlerA +0x2B7C, HandlerB
  +0x2B9C, Setup +0x2BBC. No direct exe call (no id 10 in tp.EXE_DIRECT_CALLS).
- **The exe reads two bss bytes of his window**: +0x3EA7 / +0x3EA8 (Main 80028E64..80028F28, P1 801D03B7/8, P2
  801D7A0B/C), raw id 10 only: his arms' hand nodes, copied onto the companion. BAG1's exe does the same from its
  overlay's 801DB230/1 (800306F0..80030744). The C keeps writing them (`capoeira1_pair_hands`, a linker symbol).

## 2. Routine map (Confirmed: disassembly)

| BAG1 USA | reached from | what | C | BAG2 Capoeira twin |
|---|---|---|---|---|
| 801DA798 | init | 3 beam records off | `capoeira1_effect_reset` | (801D3C68 resets his UFO) |
| 801DA7C0 | attack 801DB030 (a1 = frames) | first free record: on, state 0, width 0x1000 | `capoeira1_effect_attack` | 801D3CB8 UFO abduction (BAG2 only) |
| 801DA818 | frame 801DB050 | every live record: follow, time, result, draw | `capoeira1_effect_frame`, `beam_draw` | 801D3E48 |
| 801DAE68 | table, node map 80057EC4 | below | `capoeira1_node_map` | 801D63A0 (same + feet) |
| 801DAF60 | table, hand 800593B4 (7-entry jump table 801DA77C) | hand codes 0..6 | `capoeira1_hand` | 801D64B0 (same + 0x385..0x387, 2000/2001) |
| 801DB070 | table, init 80057F34 | node copies 15->19, 18->20, 15->21, 18->22; hand 0; reset | `capoeira1_init` | 801D6720 (same + actor on + UFO/palette reset) |
| - | - | - | `capoeira1_handler_a` (pair turn, s5) | 801D626C palette cycle (BAG2 only) |

BAG2 Capoeira descends from BAG1's: node map, hand codes and node copies are the same values (unicorn: BAG2's own
Init and Event give the same bytes as the C).

## 3. What his code does

- **Node map**: roots 1/2 tracks 0..18 = nodes 0..18; root 3 = 0,1,2,3,4,6,8,16,13,11,14,15,17,18; +0x80A = 12
  (head), +0x80B = 8 (chest); BAG2-only feet +0x80C/D = 7, 5 (BAG2 Capoeira's values). Plus the shared clip aliases.
- **Hand codes** (his clips send 4 and 5, clip 62 frames 194 / 162): 1/2/3 = arm 14's child 15/19/21 (root-3 entry
  11), 4/5/6 = arm 17's child 18/20/22 (entry 13), 0 = both bases; each also stores the pair byte.
- **Attack** (clip 63, type-0x10 event value 0 on frame 1; a2 = frames left): a light column on the victim. Every
  frame a live record copies the victim's position, counts frame steps (not paused), turns its phase by 128 a step;
  drawn while count > frames*11/12, dead when count > frames*3/2. First drawn frame: sound 0x1A05 (-> 0x2C05).
  Draw: 112 rows y = 0..222: DR_MOVE of a 2-row frame-buffer strip of width w (centre = victim's screen x) shifted
  by sin(phase + 0xA0*row)/256 (a ripple), then a semi-transparent gray LINE (255 - y, code 0x42) of length
  w + sin(2*phase + 0x190*row)*48/4096; w = (min(y, 240 - y) * width >> 12) * 2 + 16; a DR_TPAGE (abr 3) first;
  ordering-table slot otz - 0xA0; strip rows + 0x100 on the second buffer (BAG1 800674A8 = BAG2 g_FrameParity
  8005E7C8). Result: state 0 waits for BAG1's attack-resolution frame (80068704 bit 1, the gate of the hit code at
  80022504), state 1 one frame later reads the victim's record +6 bit 0x80 (knocked down): open (2) or close (3:
  width -= 136 a step, to 1). BAG1 never reads anything else.
- **No second-alien code** in either game's overlay: the second alien is an executable companion in both; the port
  moves BAG1's executable part into his overlay (s5).

## 4. BAG2 placement (both sides; used / room)

| block | offset | bytes / room |
|---|---|---|
| effect: capoeira1_beam.c, capoeira1_pair.c + helpers + state (zero-initialised data) | +0x4 | 3530 / 10296 |
| `capoeira1_node_map` | +0x283C | 190 / 272 |
| `capoeira1_hand` | +0x294C | 236 / 520 |
| `capoeira1_attack` (`j`) | +0x2B54 | 8 / 40 |
| `capoeira1_handler_a` (`j capoeira1_pair_pre_pose`) | +0x2B7C | 8 / 32 |
| `capoeira1_frame` (`j capoeira1_frame_hook`) | +0x2B9C | 8 / 32 |
| `capoeira1_init` | +0x2BBC | 156 / 472 |

DEAD = +0x4..+0x2D94 (sha256 P1 842f4a786b94ab07, P2 90c451114ad93bcf); audit counts 112 inside / 97 bss, nothing
from live bytes. Command lists kept (repack's lowest range is +0x2D94). DBI_ header unchanged.

## 5. The second alien: driven by his overlay, BAG1's way (port owner's decision 2026-11-13)

Decision: both aliens, driven by the overlay (`capoeira1_pair.c`, NEW CE port of BAG1 executable code); the
raw-id-10 executable sites are not extended. `template_branches` true: BRANCH 10 makes S2 build the companion
(80030EE0 -> Actor_LoadCompanion 80030704 with model-package child 2, then CharOverlay_Setup[side][10] = his init,
which turns it on as BAG2's Setup does; S2 then unlinks the spare-hand chain 19 -> 20 -> 21 -> 22 hanging from node
0's next_root (his model: body 0..18, spare hands 19..22, a type-4 set 23..36), which the hand codes need).

**BAG1 (Confirmed, SCUS 80030090, its per-frame clip update, id 10 parts):** s7 = side ? +0x200 : -0x200 world x
(800303B0), >> 3 on stage kind 11 (800303D8). Ordinary clips (8003055C..80030778, companion on and main +6 set):
companion x = main x + s7, y, z; the main's 23 node matrices (+0x2C and +0x4C) copied, world x + s7; arms 14 / 17
take the overlay's pair bytes (801DB230/1, P2 801DEA4C/D) as child and root-3 entries 11 / 13; node screen matrices
(80030030), colour (+0x4420), back colour (+0x4440), node draw (8002DC18). Clip 0x4D (77, a result pose; his BAG2
slot 95): fp = side ? -0x400 : +0x400; the main is posed with its pose frame (+0x4388) turned by RotMatrixY(-fp)
and restored (80030460..800304B4); the companion takes the unturned frame turned by +fp with x + s7, scales,
squash, and is posed with the same clip and frame (800305A4..80030670). BAG1's camera centre for id 10 is the
pair's midpoint (80016B80).

**BAG2 hooks (Confirmed, bytes):** inside the main actor's update 8002BEB4 (reached from the clip tick 8002ABA8):
CharOverlay_HandlerA at 8002C0A8, before the pose; CharOverlay_HandlerB at 8002C768, after the pose, draw and
shadow. Both only for main sides (+5 < 2: 8002C06C / 8002C72C) and both skipped while paused (g_paused 8005E7C4 at
8002C04C / 8002C714). HandlerA = `capoeira1_pair_pre_pose`: during his clip 95 the pose frame +0x14A4 is turned by
RotMatrixY(-fp) (BAG1 +0x4388 = BAG2 +0x14A4). HandlerB = `capoeira1_frame_hook`: `capoeira1_pair_follow` (restores
the frame, then the companion), then BAG1's beam frame.

**The follow (CE adaptation of BAG1; the same steps as BAG2's own raw-id-10 pair code 80028D0C..80029054):**
- gate: companion g_actor[side][1] present, on (+0), main +8 (BAG1 +6) set;
- offset: BAG1's 0x200 converted by base scale +0x1514 / 124 (512 at BAG1 size, 338 on a native stage; BAG2's own
  pair offset is 0x154 = 340), >> 3 on stage kind 11 (stage object *(8008A2C8) byte 0, BAG1 *(800979D4));
- copied from the main every frame (the executable never computes them for a slot's companion): drawing frame
  +0x14C4, scales +0x14E4..+0x1513, light / colour / back colour +0x155C..+0x159F; x + d, y, z;
- 23 nodes: +0x2C and +0x4C copied, translation x + d; on clip 95 the companion is derived from the main's turned
  pose: RotY(2 fp) = RotY(0x800) negates rows 0 and 2 of both matrices and mirrors x / z about the pose frame's
  translation (+0x14B8 / +0x14C0), then x + d (equal to BAG1 apart from the pose's floor, at most 1);
- hands from the pair bytes (+0x3EA7 / +0x3EA8, written by capoeira1_hand);
- draw as BAG2's pair code: g_screen_mat composed with the companion's +0x14C4 for NodeScreenMatrices 80027AB0
  (twin of BAG1 80030030), SetColorMat / SetBackColor (twins of 8004B05C / 8004B1FC), DrawNodes 80029D4C (twin of
  8002DC18), and BAG2's shadow 8002BBB8 when 8005E53C > 0 (BAG1 drew no companion shadow; the BAG2 main has one).
- Tests (unicorn): BAG1's 80030090 against HandlerA + HandlerB on the same main pose, both sides, stage kinds 3 and
  11 (node matrices byte for byte, hands, positions, draw calls); clip 77/95 within 1; gate; hook sites.

**The companion's own clip playback cannot fault:** its controller (80060D14 / 80060DAC, bound by Game Flow step 3
with Actor_BindData) is only ticked by S4's mirror (BRANCH 5 and id 6) and the raw-id-10 pair code (main id 10);
every executable reference to it lies in Actor_RequestClip (test), and Game Flow ticks only the main controllers.
So nothing requests a clip on it, 101..117 included; Fever_LoadStep only points its clip tables at the main's
(80031644..80031670).

**S3 with BRANCH 10 (registry side, recommended change):** the rewritten S3 keeps BRANCH[id] in v1, and 80027EC0
compares that v1 with 10: on the dance-start clips 0xA0..0xA4 (Fever, outside game types 3/4) the slot takes
Capoeira's split: main +0x14B8 = -(companion +0x1524 - main +0x1524) / 2, companion +half, camera rows +0x28 /
+0x74, 80060CB0[side] = 1, 80060CAA[side] = 0, companion +3 = 0. BAG1 has no split (the companion is always main +
s7 and the main stays). Change in tools/roster_template_branches.py S3: load BRANCH into $at (`lbu at, lo(at)`) and
test 5 with `bne at, v0` (80027E34), leaving the raw id in v1 for 80027EC0; ids 0..24 unchanged (BRANCH is the
identity there), Shorty's BRANCH 5 unchanged. The companion's spawn +0x1524 for a slot comes from Actor_BindData
(80060D14 / 80060DAC) and was not traced, so the size of the shift without the change is unknown.

**Camera:** Actor_GetWorldCenter 80013FC4 returns the pair's midpoint (+0x810) for raw id 10 / 14 only (BAG1's
80016B80 does the same for id 10). For the slot it returns the main's centre, d / 2 (256 at BAG1 size) off BAG1's.
Optional: a BRANCH site at 80013FC8 (`lbu v1, 4(a2)`) gives BAG1's midpoint, since the follow keeps the companion's
+0x810 at main + d. Not done (registry tool).

**Paused frames:** HandlerA/B are not called while paused, so the second alien (and the beam) is not drawn on
paused frames (BAG1 drew both). A hook that runs while paused would need an executable site.

## 6. Clips 101..117 (answer to the asset side)

Retail BAG2 Capoeira row 125 holds 118 clips. 101..113 / 114..116 are the companion's own versions of physical
54..66 / results 94..96, chosen only by raw id 10's pair code (800281F4 / 8002820C -> 800284FC); 117 is empty.
Fever_LoadStep appends the Fever block after the clip count and Actor_RequestClip shifts Fever requests by 0x11 only
for raw id 10/14 (80028120..8002814C). **His block stays exactly 101 clips** (asset side done); the companion plays
nothing of its own (s5), so nothing can reach 101..117.

## 7. Victim, parry

- Victim: BAG1 80054E78[10] = (200, 0xFF); BAG1 80022590: effect 0xFF skips the effect call (state 200 only).
  BAG2 Match_UpdateFrame calls Actor_StartEffect whenever the effect byte is nonzero, so 0xFF must not ship:
  BAG2 row = **(200, 0)**, which is also BAG2 Capoeira's own row 800527D0[10]. Static reading only; the s4 "look at
  it in BAG1" step was not done at runtime (no BAG1 emulator run in this task).
- Parry reflect (NEW CE, port_reflect.h): `port_pair_arm` at the attack, `port_result` once a frame; HIT / DODGED are
  BAG1's knocked-down bit; REFLECT retargets every waiting column to the pair's new target (the attacker), timed on
  port_reflect_arrive(); the next judgement decides it again.
- Companion calls (side + 2) to attack/frame/init leave the beams alone (tested).

## 8. Ghidra names (for the Studio session; nothing edited)

BAG1 USA P_KAPOA1: 801DA798 Capoeira1_BeamReset, 801DA7C0 Capoeira1_BeamStart, 801DA818 Capoeira1_BeamFrame,
801DAE68 Capoeira1_NodeMap, 801DAF60 Capoeira1_Hand, 801DB030 Capoeira1_Attack, 801DB050 Capoeira1_Frame,
801DB070 Capoeira1_Init. BAG2 Capoeira P2 (P1 = -0x7654): 801D3C68 Capoeira_UfoReset, 801D3CB8 Capoeira_UfoAttack,
801D3E48 Capoeira_UfoFrame, 801D626C Capoeira_PaletteCycle, 801D63A0 Capoeira_NodeMap, 801D64B0 Capoeira_Event,
801D6720 Capoeira_Setup; data 801D7A0B/C g_CapoHandA/B.

## 9. Not verified (runtime)

Nothing has run. To look at: the second alien beside him (offset side and size on both sides, a native and a
ported stage, the turned clip-95 pose, hands, lighting, shadow, gone on paused frames, the Fever start with and
without the S3 change); also the column on the victim at clip 63 (its width, ripple, gray lines, slot otz - 0xA0)
against BAG1; the second-buffer row offset (BAG2's frame-buffer layout assumed as BAG1's: second buffer at y 256);
the close on a dodge; the reflect onto him; the sound 0x2C05 (needs the bank renumbering).
