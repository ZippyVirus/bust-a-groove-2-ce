# BAG1 porting log (persistent)

Purpose: stop rediscovering the same problems. Each entry is
**Symptom -> Root cause -> Solution -> Prevention**. "Confirmed history" entries are
recorded in the cited project notes; "Potential risk" entries were found by
analysis and have not been observed in a running game. Pinky-specific findings
are dated. Shared rules belong in docs/PORTING_BAG1.md as well.

## Confirmed history (Frida 2026-10-16..20, Hamm 2026-10-22..26)

| # | Symptom | Root cause | Solution | Prevention | Source |
|---|---|---|---|---|---|
| 1 | Game crash at a leading score of 15000 (Hamm, beat 152) | Hype-2 routines reached only through a stack-built `jalr` table were not relocated; kept BAG1 frame-step/stage pointers | Relocate with those targets as entries (`stage_hype_reloc_fix.py`) | Give every indirect-jump target to the relocation; assert full code coverage | notes/HAMM_PORT.md |
| 2 | Burger Dog's animation spun whole background objects | BAG1 stage+0x10 (per-node matrices) mapped to BAG2 +0x28 instead of +0x24 | Hamm Stage 801E21EC loads +0x24 | Check each struct offset against a native BAG2 stage doing the same thing | docs/PORTING_BAG1.md s6 |
| 3 | Both players' HUD labels broken | Hook helper clobbered caller-live `t1` | Helper touches only v0/v1 | Never clobber caller temporaries in hooks | notes/FRIDA_PORT_RESEARCH.md |
| 4 | Hype effects wrong / never triggered | BAG1 load-delay bug in generated MIPS; thresholds in BAG1 score units | Fix delay slots; thresholds /3 | Scan generated code for lw->use hazards | memory bag1-frida-port |
| 5 | Human Hamm made CPU Frida load costume 5 | CPU-Frida mirror helper tested costume >= 2 | Exact costume ranges | Test exact ranges for every resident check | docs/PORTING_BAG1.md s1 |
| 6 | Stage 14 fought Chichi & Sally | Debug Stage Select route value missing | Route 20 in select_flow.c | Register the route value in all remap helpers | notes/HAMM_PORT.md |
| 7 | Ending hung at load | Ending tables `[costume][id]` have 2 costume rows; reading past them | Clamp costume; credits-only ending | Audit every costume-indexed table | docs/PORTING_BAG1.md s1 |
| 8 | Result screen waited 16 s | BAG1's 240-frame path placed in native result slots 24..26 | Native 60-frame result paths at 22..27 | Keep the two camera ABIs separate (`ported_camera_paths`) | docs/PORTING_BAG1.md s6 |
| 9 | Result entry froze at song end (Hamm JP) | XA duration entry shorter than the chart's last beat | `ceil(sectors/18.75)` | Assert cutoff*60 > first beat + chart frames | docs/PORTING_BAG1.md s5 |
| 10 | Long corrupt streaks on the 1P route map | Map table relocated as icon-only copy; connector records read code | Use the full 19-record native table | Never copy a partial ABI table | docs/PORTING_BAG1.md s7 |
| 11 | Vertically stretched map icons | Second independent pointer (80034868/6C) left at old copy | Both pointer pairs as guarded edits | Search for every pointer to a moved table | docs/PORTING_BAG1.md s7 |
| 12 | Hamm drifted across the stage | Second native anchor path (distance clamp 8002A858) not guarded | Shared movement policy for both paths | Sample anchors on both sides in tests | docs/PORTING_BAG1.md s4 |
| 13 | BAG2 announcer shadowed by a BAG1 one | Hamm's bank 0 was an announcer, loader treats bank 0 as effects | `stage_sound_bank` selects by id | Build stage SEDT with the shared helper | docs/PORTING_BAG1.md s6 |
| 14 | Thin recovery pose removed by mistake | BAG1 constant read in the wrong branch (0x18 depth) | Proportional 24/128 | Read BAG1 values in their actual runtime branch | memory hamm-port-fixes |
| 15 | Build fails "Cannot open output image" | DuckStation had the candidate mounted | Shut down emulation first | Check before mkpsxiso | memory hamm-port-fixes |
| 16 | Relink: wrong stage / missing dancers | References missed by the BSS relink (hooks reading caller temps, switch tables, shared lui) | Fix at source, LINKED_GLOBALS | Verify with relayout_diff | memory global-data-relink |
| 17 | Inputs dropped right after boot / select load | Title/select ignore pad input for a while | Re-read cursor, press 8-10 frames | Verify cursor via RAM/screenshot | memory hamm-port-fixes |

## Pinky (2026-10-27)

| # | Finding | Status | Action |
|---|---|---|---|
| P1 | The project function map pairs BAG1 8004FBAC with BAG2 8004E360 (fuzzy 0.80); the byte-identical twin is 8004AF0C | Confirmed (bytes) | `pinky_stage.CALLS`; prefer a byte search over fuzzy matches |
| P2 | BAG1 8004C11C (unmatched in the map) = BAG2 80046C8C apart from its table address; BAG2 has the identical 16 KB rcossin table at 80059820 | Confirmed (bytes) | Call BAG2's routine; no 16 KB private copy needed |
| P3 | Her stage writes the dancers' colour matrix (BAG1 char+0x4420) and node fields (mesh +0xDC, type +0xF0) that Frida/Hamm stages never touched | Confirmed (code); BAG2 offsets Likely/Confirmed | 28 asserted field rewrites in `pinky_stage.FIELDS` |
| P4 | A lui/ori multiplier (80010003) looks like an address pair to the relocation | Confirmed | Explicit `NOT_ADDRESSES` list instead of silently skipping |
| P5 | Her chart has 10 sections (30 B) and does not fit Hamm's 28-byte chart slot | Confirmed | Chart moved to BASE+0x40 |
| P6 | Frida's sound ids 0x1Cxx also occur in two native banks | Potential risk | Use an unused range (0x23xx) for Pinky; test Frida vs that character later |
| P7 | Isolated worktree sessions cannot edit the main checkout (hook) | Confirmed | Port tools on the branch, `pinky_env.py` points at main's data; outputs stay in the worktree |
| P8 | Git Bash converts `/1/0` arguments to Windows paths | Confirmed | `MSYS_NO_PATHCONV=1` for bag2gltf entry paths |
| P9 | id 21 HUD name label garbled | Confirmed fixed (NameLabelRecords [2][32], runtime probe 2026-10-27) | Label shows the template row until Pinky's real record is added |
| P10 | Save block cannot grow in place: 5 struct instances (exe data/BSS, Title BSS) each followed by globals; +0x00..+0x0F is a signature, not free | Confirmed | Instances relinked into vacated table slots at 0x94 (tools/save_block.py); notes/native_ids/SAVE_BLOCK.md |
| P11 | CE hooks that borrow a caller's lui block a relink when one target moves (8002EF70 used caller `t0`, which 80025738 still needs) | Confirmed | Give the hook its own lui in a register it already clobbers; never redefine the borrowed one |
| P12 | Old-layout detection must use bytes guaranteed zero on old cards (record +0x84..+0xFB), not an in-struct byte | Confirmed | Version byte +0x91 |
| P13 | A new-layout card is misread by older builds | Potential risk | Test saves on a card copy; restore and hash-check the live card |

| P14 | Relink missed a store through a lui returned from a helper (CE Options 8009E190) | Confirmed fixed 2026-10-28 | relayout follows luis to return sites; see SAVE_BLOCK.md |
| P15 | BUST2.BIN directory cannot grow: its RAM copy is exactly 0xFB0 bytes (501 entries) at 8005E7F8 with globals after it | Confirmed (8001F454) | Reuse byte-identical P2 model rows 124/126/128/140/142/144 (+148/150), aliased in CharModelRows (native_tables.ROW_ALIASES); 152/154 also appear in a voice table, avoid |
| P16 | User rules 2026-10-28: Kelly (id 4) is Pinky's base, not Heat; no BAG1 2D art; VS = Japanese name-only screen; overlay code must be decompiled C, not Python-assembled | Decided | docs/PORTING_BAG1.md s0; Kelly layout values in tools/pinky_assets.py KELLY_LAYOUT |

## 2026-10-28 evening: moves, attack, Fever, CPU levels (candidate)

Runtime (cold boots, live card untouched d80b0536..., harness notes/pinky_port/runtime/moves/pinky_moves.py):
- Movement: shared BAG1 anchor policy (tools/bag1_movement.py, Studio 8002DA08/8002DA34) now covers
  native ids >= 19 as well as Heat costumes 2+. In every Pinky match (human input, CPU 40, CPU 80, 80 vs
  20) her permanent anchor +14B8/+14C0 equals her spawn anchor +1524/+152C on every judged beat (only
  exception: -4/-61 after a native knockback, clip 93, vs Kitty-N). 20-26 distinct clips per match incl.
  long finishers 50-66, attack 74, win 79, lose 98-100; opponent (native) anchors move as retail.
- Short command table 8004EDCC [id][4][2] was missed by the native-id scope scan; id 21 read the long
  table's old slot. Now relocated (native_tables CommandTableShort); id-major tables hold ids 0..21.
- Tarot-card attack (C, decomp/pinky/overlay/pinky_tarot.c, by the tarot agent): card seen at her hand
  during clip 74 (moves/pinky_80v20b_attack_104.png). Not yet checked: throw/landing, both sides, sounds.
- Fever row 148 (her clips 82/83 as C, decomp/pinky/assets/pinky_fever.c + Kelly's Fever set): Fever
  Time ran with Pinky as dancer, but only with a stated RAM score write (moves/fever40_strip.png). Fever
  needs the 1P winner >= scoring beats*24000/256 (~22500); CPU 80 gives her 15-19k.
- Per-side CPU level: g_MatchSide[side]+0x30 cpu_level (Game Flow 80099804/800998E0 + five readers);
  verified holding 80/20 for a whole match. Same RNG every cold boot: identical setups repeat exactly.
- Profile: female, age ???, 176 cm, 54 kg, 88/58/90 (user-supplied).

Stage + song plan (not started in code): stage package builds (tools/pinky_stage.py, 331256 B, 14 host
slots, BAG1 body relocated, not C). Exe has no retail caves left (hamm_studio.Plan().caves == []); only
unverified zero runs 800296E0 (96 B) and 80038984 (116 B). Proposal: replace Hamm_Stage_Load (hook
800341C0) and Hamm_XA_Route (80035768) with one C added-stage dispatcher driven by a per-stage record
(marker, row, track, slot table carried in the stage package), ring 15 -> 16 slots (docs s7 sites),
song = JP DANCEXA1 ch 6 into BUST2_04.XA channel 2 (track 26; duration ceil(2718/18.75) = 145), route 21
in select_flow.c / remap helpers, and the shared stage fixes (framing, Ready/Go, attack-camera yield,
score cap, solo floor, actor scale, jalr hype entries, sound banks).

## 2026-10-28 later: Pinky selectable (candidate)

Built and runtime-tested on candidate (cold boots, live card untouched, sha256 d80b0536...):
- ONE PLAYER: cell 20 (diamond icon) is unlocked; Cross stores packed 0x15, Circle 0x35 (native id 21,
  costume 0/1). The first match (vs Strike, Strike's stage) loads with her model and the HUD label PINKY,
  and runs the whole song to beat 241, result and return to title (no input given, so she only idled).
- DEBUG > STAGE SELECT: Pinky vs Heat loads (packed 1500), both models and HUD labels correct.
- VS presentation (game type set to 2 at the debug loader 8002D8D8, one pad only): the Japanese name-only
  screen reads PINKY / VS / HEAT / NOW LOADING, then the match loads.
- Gate: 39 tests pass. Candidate built from the C overlay and the C assets (byte-identical to the
  Python converters' output, which the runtime tests above also used).

Changes: Studio edits (Select Extension clamp 800A2128/2144 -> 0x16; object 20 -> id 21 at
CE Select Assets 800A8B30; VS helper 800483AC also takes ids >= 19), select C (LoadUnlocks mask
0x5C07FF; object 20 table entries), native_tables TEMPLATES {21: Kelly} + OVERRIDES + STRINGS,
pinky_overlay.c, decomp/pinky/assets/*.c, build_pinky.py in the community profile, ce_build CPATH fix.

Not done / not tested: her dance moves, attack and Fever under real input (no move-by-move anchor
log yet, required by AGENTS.md); tarot-card attack effect (hook and wrapper return); her stage, song and
Fever routine (Kelly's/template's used); select name label (no free space in rows 40/43 for a lettered
TIM: needs a package re-baseline) and select portrait (needs supplied art; Heat's default shows);
Dance View and Character Pool exclude her; CPU route never picks her; two-player VS input; endings.

State 2026-10-28 earlier (superseded above):
- Studio edits saved in BAG2CE_Studio, not yet exported: Select Extension 800A2128/800A2144
  `sltiu t2,t1,0x13 -> 0x16` (ids up to 21 pass the clamp; 23 still -> Heat) and CE Select Assets and
  Hooks 800A8B30..800A8B64 (object 20 -> character 21 for both sides, then `j 8003FA1C`). Inert while
  cell 20 stays locked; unlocking = CharacterSelect_LoadUnlocks masks 0x5C07FF / ~0xA00040 (C).
- tools/native_tables.py gives id 21 rows 124/126 (tex), 128 (model), 140/142/144 (costume 2) and aliases
  the P2 copies; the template is still Heat (id 0) for every other table and must become Kelly (4).
- tools/build_pinky.py appends the packages; NOT in the community profile until the C overlay exists.
- tools/build_frida_model.code() takes a `layout` (Heat default, Frida output unchanged by design);
  pinky_assets clip donor and overlay layout are Kelly's; character_entries() still reads Heat's rows
  93/94 and the BAG1 name TIM for VS (must go: rule P16).
- Kelly's overlay (base 801CC510 / 801D3B64): node map +0x3DBC, hand handler +0x3FE4, init +0x4E1C,
  per-frame hook +0x4D24 (calls the hand handler with 0xC9/0xCA, hair update 801D0FA8, attack
  801CCEA0/801CEE3C), attack wrapper +0x4A70, empty HandlerA +0x4D1C. Model row 133 has a third child
  (6628 B). Name call 0x3040/0x3041. HUD label rectangle (104,248,72x7), empty in Pinky's second TIM.

Next steps (2026-10-27): save-block save/load tests (SAVE_BLOCK.md "Still to test"), then select
cell 20 -> id 21 (unlocked from the start), Pinky assets, stage, JP song (BAG1_JPN DANCEXA1 ch 6).

## 2026-10-28: Tarot-card attack effect in C (static only, not runtime-tested)

Files: `decomp/pinky/overlay/pinky_tarot.c` (+ `pinky_tarot.h`), `pinky_overlay.c` (wiring),
`tools/pinky_overlay.py` (link + dead-range audit), `tools/test_pinky_overlay.py` (13 tests, pass).
Not built into a candidate and not seen in the running game.

Port. BAG1 P_PINKA1 overlay (body 801DA778) decompiled by hand into C: attack 801DAEA0 (event 0 =
deal one face-down card into the hand at clip frame 18, event 2 = throw sound + launch at frame 71),
driver 801DB350 with its 5-entry state table 801DC574 as a `switch` (0 hold at hand, 1 rise then after
4 frames aim at the opponent and split into three cards from a 4-face shuffle, 2 fall with gravity
after per-card delays 0/12/22 so the cards land when the request ends, landing sound per card on one
voice, 3 rest 0x20 frames, 4 fade, drawn twice), draw 801DBDA4 (POLY_FT4 billboard, RotTransPers4,
NormalClip picks face or back UVs from 801DC5A8, CLUT row per face 1/4/2/3, row 5 for the fade pass),
draw-only 801DB2A0 while paused, init 801DC394 (state part). Card record kept at BAG1's 0x4C layout
(`_Static_assert`), two alternating sets of three per overlay copy (per side). Sounds 0x2303 throw,
0x2309 landing (BAG1 0x1603/0x1609). Deviations from BAG1, both defensive: a voice index >= 14 (a
failed play) counts as not playing (BAG1 indexes its table unchecked); no opponent = cards fall where
they are (BAG1 assumes one). Blinking (hand codes 101-106) is still not ported.

Placement. Wrappers stay at Kelly's entries: per-frame hook +0x4D24 and attack wrapper +0x4A70 are
`j tarot_frame` / `j tarot_attack` (8 bytes each); init +0x4E1C also calls `tarot_reset`. All of
pinky_tarot.c (4996 B: code, rodata, 480 B of state as zero data inside the image) is linked at
**+0x1E4..+0x3DBC (P1 801CC6F4..801D02CC, P2 801D3D48..801D7920, 15320 B)**, Kelly's attack/effect
code. Proof it is dead for id 21 (Confirmed, static):
1. Inside the overlay (`audit_dead_range`, run on every install with a sha256 guard on those bytes):
   every j/jal, pointer word and lui pair into the range comes from inside it (68), from the old
   bodies of the replaced routines (7: hook -> 801CCEA0/801CEE3C, wrapper -> 801CC810, hand handler
   -> 801CED08/801CED24, init -> 801CC794/801CED08), or from Kelly's jump-table words +0x14..+0x28 (6),
   which only code inside the range reads.
2. Exe tables, id 21 = template Kelly: HandlerA +0x4D1C (`jr ra`), HandlerB +0x4D24, Init +0x3DBC,
   Setup +0x4E1C, Event +0x3FE4, HandlerC +0x4A70; CommandTableShort/Long rows -> data +0x5E74..+0x6170.
   Other exe words into the windows: the overlay base words 80010E54/58 (+0) and the Studio exe's
   mode-dispatch table 8002ECA8.
3. Exe direct j/jal into the overlay windows: 24 sites, each behind an exact `char+4 == id` test
   (ids 2, 3, 4, 5, 6, 7, 12, 14). Kelly's own: 8002C164/8002C19C -> +0x3AEC when id == 4, never for 21.
   Absolute data reads: exe 80028E68.. (Capoeira only, +0x3EA7/8) and Stage Play 800910AC (+0x4A6A),
   both outside the range.
4. A scan of all Studio components found, besides those: mode tables (exe 8002ECA8, Stage Play
   80099900) and per-stage tables (Stage Play 80099D44..8009A1E0) whose targets are not Kelly function
   entries (middle of her functions or data): modules of other game modes / stage overlays sharing the
   window. Hits inside other characters' overlays (e.g. Columbo P2 801D4260, Hamm P2 801D6D00) were
   lui-tracker false positives (checked by hand).
Also dead, unused: attack wrapper tail +0x4A78..+0x4A98 and hair update +0x4A98..+0x4D1C (0x2A4 B).

Resident addresses (`pinky_overlay.FUNCTIONS/GLOBALS/TABLES`, allowlist in the test). The relink
(tools/relayout.py) only rewrites Studio manifest components. Hamm's burger is installed as Studio
edits into Hamm's overlay programs, so it links at Studio addresses and is relinked with them.
Pinky's overlay is in archive rows appended by build_pinky.py, outside the manifest, so it is never
relinked: it links at **runtime (relinked) addresses** computed at build time (relayout.linked();
native_tables.layout() for CharTexSlots). Values with the current layout:
g_frame_step 8006EE8C -> 8007032C, g_paused 8005E7C4 -> 8005FC64, g_actor 80060E30 -> 800622D0,
g_screen_mat 8005E4D0 -> 8005F970, g_ot 8006EE88 -> 80070328, g_voices 8006EEE8 -> 80070388 (14 slots
x 8 B, +0 0xFFFF free, +6 id: Likely), g_prim_next 80052E10 (does not move), g_tex_slots
CharTexSlots[2][32] at 8005E4E0. Functions (code does not move), each checked against its BAG1 twin
by the test: ApplyMatrixLV 8004588C, RotMatrix 8004633C (differs only in its rcossin table address),
TransMatrix 80045DDC, ScaleMatrix 80045E0C, CompMatrix 8004572C, SetRotMatrix 80045F4C,
SetTransMatrix 80045FDC, RotTransPers4 8004619C, NormalClip 8004616C, SetPolyFT4 8004AE6C,
SetSemiTrans 8004AD9C, rand 8004B5DC; Sfx_Play 8002D230 (Frida/Hamm runtime), Sfx_PlayOnVoice
8002D050 = BAG1 80034F40 (Likely: same structure, the routine Sfx_Play starts ids through).
The overlay therefore assumes a relinked build (every USA community build relinks); a change of
SHIFT or table order is picked up by rebuilding, since both are read from the same modules.

Resolved unknown: BAG1 opponent +0x54/+0x5C = node[opp+0x36F2] translation x/z (+0x14 + idx*0x100 +
0x40/+0x48). BAG1's node map writes 12 to +0x36F2 as BAG2's writes 12 to +0x80A, so the BAG2 target is
node[opp+0x80A] +0x40/+0x48 (Confirmed offsets; Likely that the opponent's node frame equals hers).
Hand node 801DC5C9 = node 17's child (+0x98), as Hamm's burger (Confirmed by the hand codes).

Must be runtime-tested (cold boot, Pinky vs a native character, both sides, plus a 30 fps stage):
- cards appear in her hand at the deal (frame 18), turn face up and split over the opponent, fall
  and land at the end of the attack, rest, fade; positions on a scrolling stage (Shorty) and vs
  Capoeira (pair); size of the hand offset/scale (BAG1 values through BAG2 node matrices, as Hamm);
- sounds 0x2303 at the throw and 0x2309 per landing card (same voice restarted);
- textures: faces 0-3 and the back come from her second TIM (u 128-255) with CLUT rows 1-5; her TIM
  has 8 CLUT rows at Kelly's 3-row CLUT position (256,480): check VRAM rows 483-487 are not shared;
- draw order (OT index otz-0x60 as BAG1 and native Kelly; Frida's wolf needed an extra 0x64 bias);
- pause during the attack (draw only), a replay (init resets), two attacks in a row (second set),
  P2 side, hits/knockdown/score unchanged (exe-side), and the AGENTS.md anchor log for the attack.

## 2026-10-28: tarot cards at BAG2 size, skull hit effect (candidate, runtime-tested)

User report: thrown cards as big as Pinky; the opponent showed the wrong effect (should be skulls).

Cards. The port's lengths were BAG1's exactly (draw scale 0x800 held, `<<3` = 0x4000 thrown;
re-read from 801DB6B4/801DBE7C). The difference is the actor scale: BAG1 sizes her at
800558FC[6] = **131** (BAG1 80030A10 -> actor setup 800320C0, Confirmed), BAG2 at her base scale
+0x1514 (Kelly's 85 on native stages, 132 after the BAG1-stage framing). BAG2 node matrices carry
that scale (runtime: diagonal ~85-90/4096) and +0x14C4 is rotation/translation only, so lengths
from her nodes (hand offset) follow her size, while BAG1 world constants do not. `bag1_len()` now
converts every BAG1 length (card size, rest height, rise speed/accel, gravity, the 0x200 offsets
around the opponent) by base/131. Gravity and start height scale together, so landing timing is
unchanged.

Skulls. The victim effect is exe-side: Match_UpdateFrame calls FUN_80019AE0(victim,
HitReaction[attacker]) (table 800527D0 [id][2] byte 1, relocated to 8005F120 at runtime; not
moved again by relayout). Kelly's 1 = dizzy chicks/stars (FUN_8001A8AC). 2 = rising pink hearts
(Hiro, Hustle Kong). **3 = green animated skulls** (FUN_80019E0C with variant 7: sprite frames
8004F6F8[8], CLUT row 7 of HUD record 1), used by no native id. native_tables OVERRIDES now set
HitReactionClip[21][1] = 3; the clip byte stays Kelly's 202. The dark skull after-image is the native
second pass (CLUT row 13, all white, subtractive), as for the hearts.

Evidence (cold boots of the rebuilt candidate, live card untouched, P1 Pinky by input with R1
attacks vs Capoeira): table entry read 0x03CA; landed attack shows cards below her height and green
skulls rising from the downed opponent. Probe scripts and frames in the session scratchpad (not
kept); before/after: cards as tall as Pinky + chicks (reaction 1) -> smaller cards + skulls.
Not tested: BAG1-stage size (factor ~1.0), P2 side.

## 2026-10-28: her stage black / frozen -> code rows relinked (candidate, runtime-tested)

Symptom (Debug Stage Select, Pinky vs Heat, ring slot 15, marker 0x8F): preview image and the
PINKY stage name correct, loader installed track 26, but the match screen stayed black, the flow
step stayed at 1 (wait first beat) and DuckStation counted no game frames.

Cause. COP0: data bus error at 801E2A08 in her stage draw (`lh v1,0(v0)` on the node-2 vertex
list). The stage read the stage object through 8008A2C8, its pre-relink address. The BSS relink
(tools/relayout.py) walks only the Studio manifest components; her rows are appended by
tools/build_pinky.py, so stage row 150 (0 of 94 references relinked) and her overlay rows
124/126/140/142 (the Kelly code they keep: 84 references per row) kept pre-relink BSS. Those old
addresses now hold the moved character tables, so her overlays were also reading/writing them.

Fix. `native_tables.CODE_ROWS` lists the five code rows; `relayout.load()` adds them as modules
(skipped when the profile has retail rows there) and `apply()` keeps the ranges compiled by
tools/pinky_overlay.py as built (`native_tables.linked_ranges`: that C already links at runtime
addresses). Gate: `test_pinky_stage.test_code_rows_are_relinked`, now in
check_port_compatibility.py (49 tests). Shared pitfall recorded in docs/PORTING_BAG1.md s6.

Evidence (cold boots of the rebuilt candidate, live card unchanged, sha256 e3bf0aa2...):
- Pinky stage (Debug, P1 idle vs Heat): renders, beats advance from clock ~600, track 26 plays
  all 256 beats, result and return to Option Mode; COP0 cause INT only.
- Hamm stage (marker 0x8E, track 27) and Frida stage (0x8D, track 29) unchanged.
- 1P campaign, DEBUG CPU LEVEL P1 80 / P2 20: Pinky won 29990-25420, Fever Time ran (clips
  96->101), next match started; her anchor (0,0) at every logged beat
  (runtime/moves/pinky_relink_cpu80_*).

Still open for her stage: shared BAG1-stage presentation (framing 132/85, Ready/Go, attack-camera
yield, score cap, solo floor, actor scale; dancers render small), CPU route 21 / Practice, Dance
View, RANDOM at ring slot 16 not exercised this round.

## 2026-10-28: shared BAG1-stage presentation on her stage (candidate, runtime-tested)

Her stage camera was the old assembly wrapper of tools/frida_camera.py (no framing, no Ready/Go).
Now (tools/pinky_stage.py `camera_c`):
- the shared C wrapper decomp/frida_stage/readable/camera.c (Frida's) is compiled after her
  camera block with her block's addresses (-D BAG1_CAMERA_STATE/EXTRA/SOLO_TICKS; Frida's values
  stay the defaults, her bytes are unchanged) and installed in host slot 80013E18: framing 132/85,
  Ready/Go during the XA pre-roll, attack-camera yield, the director gating;
- the director's pose helper (`angle`) jumps to the C FridaCamera_Angle (solo floor, eye Y >= 128);
- score-lead cap: bag1_camera_policy.score_limit_patches(stage, camera_base) patches her director
  at the same offsets as Frida's/Hamm's.
Shared fixes found on the way (apply to every BAG1 stage):
- bag1_presentation.h skipped ids >= 18, so a native id (Pinky 21) was never scaled; now ids < 32
  (the relink retargets the 80052C7C read to the moved CharDrawParam). Hamm - Stage 801DB4FC
  `slti v1,v0,0x12` -> `0x20` (guarded Studio edit, saved); Frida's copy via the C import.
- camera.c held the intro at a fixed frame 149. Her intro path has 135 frames, so it decoded past
  the path's end: after the fly-in the camera sat at floor level looking away from the dancers
  until the first beat (user report "camera seems messed up at the beginning"). The hold is now the
  path header's frame count - 1 (150-frame Frida/Hamm paths: identical).
Tests (port gate, 51): test_pinky_stage.test_camera_uses_shared_presentation (slot, score cap,
angle jump, floor clamp executed, no fixed 150 hold); test_stage_camera_policy runs the score cap
on her row too.

Evidence (cold boots, Debug Stage Select Pinky vs Heat, live card unchanged ef9334a2...):
- actors: Pinky id 21 and Heat scale 132/132 (base and current), anchors -784/+784;
- intro: fly-in, hold at eye (0,779,6119) -> target (0,1042,0) with both dancers in view, Ready,
  dance cameras; before the fix the hold was eye (1064,128,306) -> target (269,4,3281);
- the match runs all 256 beats on track 26 to the result; Frida's intro hold unchanged.
Not runtime-exercised on her stage: an attack (the P2 CPU made none), Fever on her stage (needs the
CPU route to her stage, still open), P2 side.

## 2026-10-29: CPU route to her stage, user-reported ported-stage fixes, BAG1 cameras (candidate)

CPU route. The Rivals pool already maps select object 20 to campaign value 21. CE_RemapRouteMarker
sends 21 through the stage alias table (80052E08[21] = 0) to host stage 0, where AddedStage_Load
picks her stage from the CPU's packed byte 0x15. No route code change was needed. Evidence (1P,
Random Select on, pool = Pinky only, set in RAM at the title, not saved by the test): packed
0015, chars [0,21], stage 0, her draw callback, track 26 for all 256 beats; Heat (CPU 80)
won 28260-23250, Fever ran, campaign continued. Gate: test_campaign_route_value_reaches_her_stage.

User-reported fixes (gate: tools/test_ported_stage_guards.py, in check_port_compatibility):
- Ready/Go under "Fever Time!" and at the end: the shared banner helper now draws only while
  g_FlowStep < 3 (Fever restarts the XA clock). Runtime: no banner on Fever/result frames.
- Song level: Xa_ApplyTrackVolume (Main 80035BE0) rewritten in place in C
  (decomp/game_flow/c_build/xa_volume.c, exactly 0x68 bytes) so an added stage reads its own
  track's byte; tracks 26/27 165 -> 255. Measured RMS (decoded XA, full song): native median
  -11.98 dBFS effective; Pinky -16.35 -> -12.83 at 255 (1.56% clipped samples; natives clip
  0.15..2.1% at their own bytes); Hamm -20.58 -> -17.06 (still ~5 dB below: needs XA gain, not
  done); Frida unchanged (-15.08, within the native range; no room for her callback check).
  Runtime: applied CD-mix byte 255 during her song (was 170). relink EXCLUDE 80035BF4.
- Map: diamond icon (decomp/pinky/assets/campaign_icon.c from the user-supplied select atlas,
  same conversion as Hamm's burger, verified 735/735 on his cell) and record index 118
  (800485E8); runtime: HEAT VS PINKY map shows the diamond. Blink: the route-node read after
  the icon bridge kept its pre-relink address (lui in the call's delay slot), so every map blinked
  node 0; the lui now follows the call (80034768/6C) and the gate checks the linked read. Not
  runtime-checked on a later node (the one-rival test campaign ended after stage 2).
- DEBUG CPU LEVEL: a later Options import re-pointed 800A0000/10 again; re-chained and gated.
- Frida - Stage lost an unsaved C import when Ghidra closed (live bytes = previous compile);
  restored from the import receipt as a guarded edit before rebuilding.

BAG1 cameras (user request: loyal to BAG1, attacks: front of both players, smooth return):
camera.c now runs BAG1's intro (path 0 over 300 ticks, 30-tick blend to the home two-shot, hold
through Ready/Go) and keeps the BAG1 director during attacks (record bit 0x08 from 8005E525),
for Frida, Pinky and Hamm (Hamm now runs camera.c from 801DDFC8). Runtime (her stage, campaign):
intro fly-in then held two-shot with Ready; attack: front two-shot through hit and knockdown,
eased back. Frida's and Hamm's stages (Debug Stage Select): intro holds eye (0,752,4000) ->
target (0,752,0) from XA clock ~380 to the first beat, then their directors run. Not yet
runtime-checked: an attack on Frida's/Hamm's stage, P2 side, knock-down bit 0x80 (8005E525
stands in for both bits).

Memory card: a test run reached Heat's ending, which saved the test pool to the card (48ac4caa);
restored to the pre-test card ef9334a2 (test card kept in the session scratchpad).

## 2026-10-29 later: Hamm camera, BAG1 anchor policy, parry checks (candidate)

Hamm camera (user: "extremely broken during intro and solos"). His camera.c was placed at
801DDFC8, the delay slot of the director's exit `j 800196B0` (801DDFC4). Its first
instruction ran on every exit through that jump (solos), and the relink treated it as part of
the jump, so the entry's stage-object pointer kept the pre-relink 8008A2C8: garbage intro
poses (eye +-10000..20000) and a bus error at 801DE164. Moved to 801DDFD0 (slot = nop).
Guards: test_director_exit_delay_slots_stay_nop, test_relinked_intro_matches_the_studio_code
(runs the shipped relinked camera of Hamm's and Pinky's stages against the Studio code).
Runtime (Debug, Hamm stage): fly-in, home two-shot, solo orbits; no out-of-range pose, no
exception.

Hamm finisher drift/snap (user). BAG1 research (BAG1 USA exe): BAG1 80031574 folds end-of-clip
root motion into the anchor at a clip change (= BAG2 rebase 8002A7DC); BAG1 8003161C is a SOFT
limit: outside radius 480 of spawn, anchor -= offset >> 5 per update. CE had skipped both for
ported dancers (snap at every clip change after a travelling finisher; many BAG1 clips end
1000-2300 units away). Now: native rebase for every dancer; ported dancers take
Bag1Actor_SoftClamp (decomp/main_executable/readable/bag1_soft_clamp.c, 144 B at -O2,
installed at 800403E0 by the final link, tools/bag1_soft_clamp.py) from the clamp guard.
Guard: test_ported_dancers_use_bag1_soft_clamp (runs the shipped clamp entry for Frida/Hamm/
Pinky identities and a native). Runtime (1P, Hamm CPU 90 vs CPU 90): 57 clip changes, max
position change at a change 230 per 0.23 s sample vs 423 within clips (no snap), max 584 from
spawn -520 (BAG1 radius 480, soft). Not reproduced: BAG1's Z rescale during squash effects.

Parries (user request: Just-timed attack press reflects the attack as an electric ball; the
reflected attack keeps the attacker's effect). The engine path is generic (Match_UpdateFrame:
clip 0xAC on the parrying side, effect 0x15, attack_state 2 returns the attack; the attacker
is then hit with HitReactionClip/HitReaction of its own id). Runtime (1P, both CPU 90):
- Pinky parried Tsutomu: raised-hand parry pose with the electric ball; Tsutomu hit by his own
  falling-box effect and knocked down.
- Heat parried Frida, Frida parried the ball back (her parry pose), Heat took Frida's effect.
- Frida parried Sushi Boy: he took his own effect (turned into the pink creature).
Hamm: no parry occurred in 4 completed CPU-90 matches (parries need a random perfect counter);
his parry is not yet runtime-verified. Frida uses the same Heat-identity clip path.
