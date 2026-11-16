# Template branches for roster slots (Shorty (1G): pigtails and Columbo), 2026-11-09

Tool `tools/roster_template_branches.py` (NEW CE code, link time), wired in `tools/roster.py`; test
`tools/test_roster_template_branches.py` (13 OK); readable C `decomp/main_executable/readable/template_branches.c`;
annotations appended to `decomp/main_executable/annotations.json`. Nothing built or run in an emulator yet.

## 1. Findings (retail SLUS_011.59, bytes + Studio pseudocode)

A roster slot (id 25/26) copies its template's table rows, but four Main Executable places compare the actor id
with the literal 5 (a scan of every `lbu x,4(y)` near a constant 5 in all non-character modules finds only these,
plus the ending-game-type test 800310E4, which is not an id):

| Site | Retail | Effect for Shorty |
|---|---|---|
| S1 8002C0EC (pose loop) | id 5 -> 8002C1AC: pose 80012AE0, then overlay +0x396C (801CFE7C / 801D74D0); id 4 -> 8002C128 (+0x3AEC); id 7 -> 8002C20C; else generic 80012F84 | her pigtail spring (`shorty1_hair_spring` at +0x396C) |
| S2 80030EB8 (Actor_LoadModelPackage) | id 6/10/14 companions of themselves, **id 5 -> companion id 12 (Columbo)** via Actor_LoadCompanion 80030704; else none | Columbo exists at all |
| S3 80027E2C (Actor_RequestClip, clips 0xA0..0xA4) | id 5 places the companion at her root offset + spawn difference | Columbo starts the dance on her |
| S4 800289D4 (Actor_RequestClip end) | ids 5 and 6 repeat each clip request on an active companion (8002ABA8, 80060D14 / 80060DAC) | Columbo dances her clips once released |

Actor_LoadCompanion (80030704): reads the **next model-package child** (child 2 after model and clips), shares the
main actor's clip data (+0x10), id = 12, side + 2, node maps 0xFF, then calls Columbo's node map **directly** at
801CED3C / 801D6390 = overlay **+0x282C** (not through CharOverlay_Init[side][12] = 801CD64C, which is Columbo's own
overlay layout). The companion is inactive (+0 = 0) until the overlay turns it on (BAG1 hand code 0x10001,
`shorty1_columbo_release`). Companions with id 12 also call overlay **+0x4410** before posing (8002C0B8). Event
dispatch for word +4 & 0x2FF == 0x20C uses CharOverlay_Event entry 5, which for her slot is the same address.

BAG2 Shorty's model package (row 141): child 2 (26 nodes) = Columbo, child 3 (7 nodes) = her prop (one-prop class,
read after the companion consumed child 2). The port's package is `dfs([model, clips, BAG1 Columbo])`:
**child 2 is exactly where Actor_LoadCompanion reads, and bag1conv's output is the BAG2 model format, so the BAG1
Columbo serves as is (no change to shorty1_assets).** Her record must keep **no `prop`** (class 0): with a prop
class the loader would read a child 3 her package does not have. Footprint: main 41 + Columbo 24 nodes, no prop,
against BAG2 Shorty's 38 + 26 + 7, so the actor memory need is smaller (Likely; not measured at runtime).

Columbo models: BAG1 (24 nodes) and BAG2 (26) share nodes 0..13; BAG2 inserts a node after 13. Her clips keep BAG1
track indices (as Kelly's map), so BAG1's Columbo map (BAG1 801DA9F0) applies verbatim at BAG2's offsets.

## 2. Mechanism (native re-layout, no cave, no data-area growth)

`BRANCH` = 32 bytes at **80028A00**, identity, inside S4: retail S4 had two identical "mirror to companion" bodies
(id 5 and id 6), so both ids now enter the id-6 body and the id-5 body's 32 words hold the table. Each site reads
`BRANCH[id]` instead of `id` (`lui; addu; lbu`), keeping its instruction count (S1 15, S2 17, S3 16, S4 82 words):
S3 reuses its redundant recomputation of the camera-row pointer, S4 uses `$at` and the `lui 0x8006` the block
already loads, and 8002C0C0 (the companion entry that jumped to 8002C0F4) now enters at 8002C0EC. Applied by
`roster.install` after the global-data relink, every site guarded against its retail words (relinked immediates
masked), like `prop_hook`. Studio keeps the retail bytes. Ids 0..24 take exactly the retail paths: the test runs
the candidate's retail selectors and the rewritten ones under an R3000 interpreter for ids 0..26, both sides and
game types 0/4, and checks exits, stores, `a2` and the companion requests.

Each roster record writes `BRANCH[slot]` (one block per side): its `template` when the registry record has
**`"template_branches": true`**, else the slot id; every record writes it, so a slot keeps no stale branch.

**Kelly (1G) sets it since 2026-11-10**: BAG2 Kelly's id-4 branch calls +0x3AEC, where her own pose with the hair
spring now stands (`kelly1_pose`, `notes/kelly1_port/OVERLAY.md` s9). Before that the offset was inside
kelly1_attack.c's code and the flag had to stay off. Burger Dog: none.

## 3. What the main session must do

1. Registry: add `"template_branches": true` to the Shorty (BAG1) roster record (`tools/bag1_ports.json`).
   Without it nothing changes for her (BRANCH[slot] = slot).
2. Overlay (`decomp/shorty1/overlay/shorty1_overlay.c`, owner: overlay fork): replace the empty
   `shorty1_columbo_map` stub at +0x282C (room 0xB4) with BAG1 801DA9F0 at BAG2 offsets:

   ```c
   /* BAG1 801DA9F0 (Columbo's node map, called by the exe for id 12; BAG2 calls +0x282C directly from 80030704).
    * BAG1 +0x36B4 -> +0x7CC, +0x36D2 -> +0x7EA, +0x36F2/3 -> +0x80A/B; +0x80C/D (BAG2-only feet) = 7, 5: his legs
    * 2->6->7 and 3->4->5, the same nodes BAG2's own Columbo map writes (801CED3C). */
   void shorty1_columbo_map(u8 *chr)
   {
       static const u8 root1[15] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 16};
       static const u8 root3[8] = {0, 2, 3, 12, 13, 14, 5, 7};
       int i;
       for (i = 0; i < 15; i++) chr[0x7CC + i] = root1[i];
       for (i = 0; i < 8; i++) chr[0x7EA + i] = root3[i];
       chr[0x80A] = 12; chr[0x80B] = 8; chr[0x80C] = 7; chr[0x80D] = 5;
   }
   ```
   (BAG2's own differs only by its extra node: root1[15] = 16 and root3[5] = 15.) Keep `shorty1_columbo_pose`
   (+0x4410) as the overlay fork decided, or port its BAG1 counterpart if one exists.
3. Build (`ce_build.py ... --out BAG2_build/tests/shorty1`); the gate should include
   `test_roster_template_branches` (add it to `check_port_compatibility.py`'s list).
4. Runtime (P1 CPU 80 per project rule): her pigtails swing (compare with BAG2 Shorty and BAG1); Columbo
   absent until her clip 44 (BAG2 clip 46, hand code 1500) releases him, then he dances her clips beside her;
   VS mirror (both slots 5); native Shorty, Pander, Capoeira, Chichi & Sally and Kitty-N unchanged; Kelly (1G) and
   Burger Dog unchanged.

## 4. Risks

- Any native id behaving differently: covered by the side-by-side test for ids 0..26; it does not cover code reached
  only at runtime from the rewritten exits with a different register state. The deliberate differences: S1 v0 at
  exit (overwritten on every exit path), S2 a2 on the Pander/Capoeira entries (both set a2 first), S4 a0/v0 on the
  game-type-4 exit (80028B08 reloads both), S4's id-6 and other-id paths now pass 80028B08 (which only reloads v1/v0
  before the retail 80028B10). All checked by reading the targets.
- Code writing BRANCH must stay the roster records; nothing else may write 80028A00..1F.
- Columbo's companion code paths beyond these sites (Fever_LoadStep clip-table copy, Match_ReplayReset, Actor_GetWorldCenter
  for 10/14 only, the event dispatch) are id-free or keyed on id 12; not exercised at runtime yet.

## 5. Runtime (2026-11-09, test image BAG2_build/tests/shorty1, port 2373)

- Her slot gets BAG2 Shorty's companion: g_actor[0][1] = Columbo (word +4 & 0x2FF = 0x20C) in every sample of three
  matches; natives Shorty (0x20C), Pander (0x206), Capoeira (0x20A), Chichi & Sally (0x20E) keep their companions and
  Kitty-N has none, all dancing past beat 8 (`shorty_rt.py natives`).
- The CPU never chose clip 46 (BAG1 44, hand code 1500) in four matches (CPU 80 and 100). Forced once
  (`runtime/force46.py`: Actor_RequestClip 80027B10, logical 42 -> physical 46): Columbo's actor came on (+0 / +3 = 1),
  her body switched to the plain nodes, and he then repeated her clip requests (21, 53, 6, 11). **But he stayed at
  shoulder height beside her**: the jump moves the frame translation +0x14D8..+0x14E0 (landed at y -137, drifted to
  x -1424), while BAG2 draws the companion from its anchor +0x14B8..+0x14C0 (shots/columbo_step_sheet.png).
- Therefore the release is gated off in `shorty1_attack.c` (`COLUMBO_RELEASE 0`): Columbo stays on her body, as before
  the release in BAG1. Open: map BAG2's companion placement (Actor_RequestClip's id-5 anchor copies at 80027E2C and the
  companion pose path 8002C0B8) and move the jump onto it, then set COLUMBO_RELEASE 1 and rerun force46.py.
- Her pigtail spring is entered through the template branch (breakpoint check in HANDOFF.md).

## 6. Columbo's jump-off (2026-11-10, build 8, port 2373)

**Cause (Confirmed).** The jump was written to +0x14D8..+0x14E0, the translation of +0x14C4. The frame both games pass
to the pose is another one: BAG1 80031040 passes `dancer + 0x4388` (translation +0x439C.., what BAG1 801DAED0 and the
jump write), BAG2 8002BEB4 passes `dancer + 0x14A4` (translation **+0x14B8..+0x14C0**). BAG2 Shorty's own Columbo code
confirms it: her release 801CE8D4 copies a node position of hers into his +0x14B8/BC/C0 and her per-frame jump 801CE6D0
(called from the id-12 pose hook +0x4410) moves the same three words, landing on his +0x1528.

**Fix.** `shorty1_attack.c`: CHAR_POSE_X/Y/Z = +0x14B8/BC/C0 for the release and the jump; `COLUMBO_RELEASE 1`;
BAG1's game-type test kept (80061560 == 4 -> BAG2 8005E6A4 == 4, the same test at the top of BAG2 Shorty's release).
BAG1's other condition (side record 80068758[side] +4 >= 7) has no known twin and BAG2's own release has none.

**Runtime.** `runtime/force46_step.py` (forced logical clip 42 = physical 46, frame-stepped): his actor comes on at her
shoulder (y 857 with the floor at -137), rises to 1020 at frame 20, lands at frame 68 (y -137) about 500 units to her
left, drifting 10 a frame while in the air; her body switches to the plain nodes at the release
(`shots/columbo_jump_sheet.png`). `runtime/force46.py`: after landing he repeats her clip requests (6, 11, 21, 53)
beside her for the rest of the match (`shots/columbo_after_sheet.png`). After he lands his x moves back towards her by
about 5 a frame for a while: BAG2's own placement of an active companion, not this code (not traced).
Not checked: the jump on side 1 (P2), the release reached by actual play (the CPU never chose clip 46 in four matches),
a match restart after the release (BAG1 keeps him off until the overlay reloads; init resets the counter here).

**Freeze found with the release on (Confirmed, build 8).** In a CPU 100 match the CPU released him by itself, and at
beat 144 the game stopped in the BIOS exception loop: Excode BP, EPC 8002AB14, the `break` after `divu` by a clip's frame
count in 8002AA5C (called from 8002ABA8, the clip player). His clip table had null entries for the 14 aliased slots
(1, 4, 8, 12, 16, 50, 60, 61, 62, 66, 70, 71, 73, 97): Actor_LoadCompanion builds his own tables with the same routines
as the main actor's loader (800123E8 / 80012418 / 80012490: an empty slot of the clip block gives a null clip and 0
frames), and only her node map applied the shared BAG1 clip aliases. Once he is active Actor_RequestClip repeats her
requests on him; her clip 12 was the first aliased one. Fix: `shorty1_columbo_map` (his node map, called by the loader
right after his tables are built) applies the same aliases (`clip_aliases`, shared with `shorty1_node_map`);
`test_columbo_gets_the_clip_aliases`. Fever_LoadStep rebuilds her tables from the clip block plus the Fever block (the
aliased slots are empty again, for her as for every BAG1 port: Fever requests its own clips) and then points his
tables at hers (80031644..80031670), so in Fever he is in the same position as she is. The forced-clip checks above
never requested an aliased clip, which is why they passed.
