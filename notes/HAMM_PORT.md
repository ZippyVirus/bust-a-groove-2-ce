# Hamm port handoff

## 2026-10-24 endings, Ending Viewer, Practice and Dance View (Claude)

Candidate only (published snapshot unchanged). Studio edits:
`ending_secret_fix.py`, `ending_viewer_skip_mode.py`, `dance_view_fix.py` in
`notes/hamm_port/`, plus the Dance View mask in `select_grid.c`. Checks added
to `tools/test_hamm_port.py` (run by the build gate).

- Frida and Hamm get the hidden-character ending (credits only): scripts,
  effects and subtitle bank use id 12; host rows clamp the costume; Frida's
  ending model no longer reads past its table. Cold boot, DEBUG > ENDING
  VIEWER: Frida (`40`) and Hamm costume 5 (`A0`) each danced on the TV stage
  through the credits and returned to the title; music script `801D915C`.
  Before the host fix the ending hung during load.
- Ending Viewer confirms a character with one press (no EASY/NORMAL/MIX).
- Practice: Frida on her stage, bar-timed real input, 3780 points, no faults.
  (Heat control behaved the same; the first zero-point run was harness timing.)
- Dance View: Frida/Hamm selectable, own stage, own song (XA request 29/27),
  and they dance a pad-programmed route (Frida clips 3/5/8 observed).
- Not tested: Dance View routes beyond a few slots, Practice on native stages,
  full campaign endings reached by play (Ending Viewer was used), two-player.

## 2026-10-24 movement and mandatory compatibility follow-up

Latest: `notes/hamm_movement_20261024/HANDOFF.md`. The second native anchor
path (distance clamp) now shares the BAG1 import policy; measured finisher
drift is fixed for both Hamm costumes. ce_build.py now enforces port
compatibility checks and a shared stage registry for both Codex and Claude.
That handoff contains exact candidate receipt and runtime coverage/limits.

## 2026-10-24 presentation and full-match regression follow-up

See `notes/port_regressions_20261024/HANDOFF.md` for the latest candidate,
retail Options title palette/geometry, supplied Hamm name scaling, shared BAG1
framing/Ready-Go helpers, native announcer banks, corrected XA duration,
native result-camera slots and conditional Japanese-style VS loading layout.
That handoff records 74 passing tests and complete Hamm/Frida win/loss runs.
It supersedes older presentation/completion claims where they differ.

## 2026-10-24 fixes (candidate; supersedes statements below where they differ)

Porting checklist for future BAG1 work: `docs/PORTING_BAG1.md`. Evidence and
captures: `notes/hamm_port/fix_20261024/`.

- **Stage animation.** BAG1 stage+0x10 is the per-node matrix array, which is
  BAG2 stage+0x24 (native stage 233 passes +0x24 to the same applier). The port
  passed +0x28 (per-object matrices), so Burger Dog's animation spun and moved
  whole background objects. Hamm Stage `801E21EC` now loads +0x24.
- **Hype-level-2 crash.** Routines `801E30B0..801E3B38` are reached only through
  a function table built on the stack, so the original relocation (DRAW/INIT
  reachability) left 19 BAG1 references: frame step `800774E8` and stage pointer
  `800979D4`. At a leading score >= 15000 the game jumped through garbage
  (cold boot, beat 152). `stage_hype_reloc_fix.py` relocates them with the same
  machinery plus those entries; a whole-body re-run finds nothing else.
- **Debug Stage Select.** Stage 14 now routes to Hamm: route value 20
  (`select_flow.c`), remap helpers `800187B0/CC` accept 19 and 20, CPU mirror
  helper `8004819C` gives CPU Hamm costume 4, or 5 when the human is Hamm 4.
  Also fixed the CPU-Frida helper `80044A2C`, which flipped her costume for any
  human costume >= 2 (a human Hamm made CPU Frida load costume 5).
- **Burger attack.** `decomp/hamm/hamm_burger.c`, built by
  `tools/hamm_burger.py` into all four Hamm overlays (Heat's dead projectile
  block +0x18C and hand-handler tail +0x307C; jumps at +0x38D4, +0x3B88,
  +0x3C80). Both BAG1 attack events are kept (1 take, 2 throw). The burger is
  BAG1's prop model (P_HAM_A2 child 2), loaded by BAG2's own prop path
  (`FUN_80030A4C`, hook `80031104` -> `800240AC`) into `80060E20/28`.
  Flattening: opponent Y squash `+0x1544` = 0 for the bar after a landed hit
  (MatchSide `hit_flag_a`, `recover_bars`), then 0x1000 and thin depth. First
  hits regrow; repeated hits retain the thin depth as in BAG1/Shorty. The old
  normal-depth interpretation was corrected 2026-10-26;
  see `notes/port_cleanup_20261026/HANDOFF.md` and the shared port guide.
- **Alternate costume.** BAG1 costume 2 = `PLAYER3E` first TIM + `PLAYER4`
  model (geometry differs; clips/burger shared). Rows 134/136 (textures+code,
  Studio programs `Hamm - Alt - P1/P2`, same edits as P1/P2) and 138 (model);
  retail P2 model copies 134/136/138 aliased to 133/135/137. Select fixup
  `8003FA1C` keeps Cross/Circle (costume 4/5); loader hooks `80047DDC`.
- **Profile.** `{0, 30, 158, 880, 82, 94, 88}` in `select_extension_tables.c`.
- **Song.** Japanese version (Bust A Move `DANCEXA1` ch 3, 2185 sectors,
  `extracted/BAG1_JPN`), its chart (first beat 520, 6266 frames, 192 beats) in
  Hamm Stage `801DB1B8`, duration entry 113. Edits: `fixes_20261024.py`.

Runtime evidence (cold boots of the candidate, native DuckStation MCP, real
controller input through Options > DEBUG > STAGE SELECT; no save states; the
persistent card was not replaced):

- Select: profile shows AGE 30, HGT 158, WGT 88, B 82, W 94, H 88
  (`select_hamm.png`); Circle gives packed `A0`, Cross `80`.
- Stage 14 routes to CPU Hamm (route 20) in both directions: `80` vs `A0`
  (`dload.png`, `dmatch1.png`) and `A0` vs `80`; both props load.
- `hamm_stage*.json/png` (pre-depth-fix build): full 192 beats, burger held,
  thrown, dropped, wobbling, opponent squashed (`burger_sheet1.png`); exposed
  the depth bug, fixed after.
- `g_final*.json`: full 192 beats on the final build; one non-landed burger
  (no squash) and one landed (squash, then height and depth restored).
- `final*.json`: the crash at beat 152 / score 15000 (before the hype fix).
- `hype2*.json/png`: P1 score forced to 16000 in RAM at the start (test
  condition), hype byte 2 for the rest of the song, walls drop to the night city,
  two landed burgers, 192 beats, no crash.
- Burger Dog stays behind the counter and background objects hold still in
  every capture. JP chart bytes verified in RAM (`08027a18…`).

Not tested: listening to the JP song by ear (bytes and duration verified),
two-human play, Fever with Hamm leading (not reached in Debug fights), story
progression after the debug fight, costume-5 Fever/ending paths, real hardware.

Earlier text below describes the 2026-10-22/23 port.

Published as `2026-10-24-hamm` at `BAG2_build/BAG2CE_USA.cue`. Two complete
cold-boot candidate matches passed, including a CPU Hamm mirror test. The wrapper
published the exact tested bytes and archived the previous release under
`BAG2_build/archive/2026-10-22_1311_BAG2CE_USA`.

Disc SHA-256: `8d76f706eff0337858ea90e7ae3a9e7e65b20ceef2678ffd361f53d16c289eb3`.
The final published-image cold boot is recorded in `notes/hamm_port/published.log`
and `published_runtime.json`. DuckStation identifies it as **Bust A Groove 2 CE
(Latest)** at the main CE path; the persistent BASLUS-01159 card is valid.
`published_confirmation.json` and `published_playing.png` record the additional
gameplay check after this boot. Emulation is left running on the published image.

## Implemented layout

- Character object 19, immediately after Frida's object 18. Engine identity is
  Heat id 0, costume 4 (packed byte 80); costume 5 uses the same assets.
- Stage-select slot 14 immediately follows Frida's slot 13. Both use bounded
  host-stage-0 tables, with separate loaders, charts, camera hooks and music.
- Frida and Hamm use retail Heat select and versus portraits by default.
  Character names remain distinct. Hamm's select label uses a connected H.
- Hamm has his BAG1 model, skeleton mapping, converted move clips, voice and
  sound bank, Fever clips, restaurant geometry, textures, stage animations,
  intro camera and song. The restaurant preview comes from ST_SEL child 26.

## Editing and build

Use the existing Studio project and `python tools/ce_build.py build --experiment
frida`. This is the existing combined feature profile. Do not rerun the one-time
`tools/hamm_studio.py --apply` allocator on an edited workspace.

Main Executable, Select Extension and Character Select contain the resident
hooks and roster/stage bounds. Three added programs are under
`/CE Workspace/CE Additions/Hamm/`: Hamm - P1, Hamm - P2 and Hamm - Stage.
Preserved baselines and exported edits remain authoritative. Generators create
assets and the initial mapped code; later mapped-code fixes live in Ghidra.

`tools/hamm_assets.py`, `hamm_stage.py`, `hamm_select.py` and `build_hamm.py`
construct the assets. Reused TOC rows 46..50 were exact aliases of row 33;
130/132 were exact aliases of models 129/131, whose references are consolidated
before reuse. Original discs and `extracted/` remain inputs.

## Ghidra research and memory constraints

BAG1 was inspected using Ghidra in a disposable linked executable/overlay image,
without replacing the original BAG1 project. Research scripts are
`BAG1_HammResearch.java` and `HammOverlayResearch.java`; the resulting decompiler
report is `notes/hamm_port/bag1_overlays.c`. Studio's existing BAG2 programs
provided the loader, object ABI, HUD and rendering comparisons.

Important Studio corrections are recorded in guarded research scripts/JSON in
`notes/hamm_port/`: stage_fix, stage_animation_fix, stage_stack_fix,
stage_animation_layout_fix and stage_choice_fix. These record successive
investigation steps, not scripts to replay blindly against final bytes.

The native renderer used SP=801EA278 and overwrote the initial camera location.
The active camera now begins at 801DC1B8, with per-frame entry 801DF528. Native
BAG2's interleaved sin/cos table at 80059820 is byte-identical to BAG1's 16 KB
table. The SDK rotation uses that resident copy. Hamm's unchanged three stage
animation streams occupy 801DF700, 801E4B54 and 801E5C0C, ending at 801E7D88.
The discarded upper camera/table bytes remain part of the preserved component
baseline but are no longer referenced. Do not move active code into that stack
area. Appending these streams to the native stage asset buffer caused overlap
with character data, so the native 28-path asset layout is retained.

2026-11-23: the disc copy of this package is cut at 801E95F0 after the Studio
edits (`tools/stage_overlay_limit.py`, run by `tools/build.py` before the
relink). The per-frame draw work area reaches about 801EA290 during matches and
overwrote the floor clipper's `.far` piece at 801EBD58 (VS stage 21 crash with
Heat vs Kitty-N); that piece now sits at 801E9560, after the event handlers.
The Studio component keeps its full 69,348 bytes.

The TIM-table terminator points to the resident empty string at 80010D50.
The draw wrapper separates its load of ra from jr ra to respect MIPS load delay.

## Validation evidence so far

- Candidate builds through the required wrapper, preserving all nine exported
  edited components and existing Studio analysis.
- Five asset/layout checks and 23 Ghidra bridge checks pass.
- Cold-boot menu captures verify Hamm directly after Frida, Heat's default
  portrait, repaired H, stage slot 14 and restaurant thumbnail.
- `attempt15_runtime.json`, `attempt15_watch.json` and `attempt15_result.json`
  record a cold boot, Hamm selection, stage 14, the full 192-beat chart and return
  to Options after the match. The CPU finished with 14,430 points. No fatal-error
  breakpoint fired. This used the existing CE single-fight route flag to expose
  the stage picker through Practice. Menu navigation ran at 2x; gameplay at 1x.
- Earlier attempts exposed initialization and memory faults and are not passes.
  The one-time hot-patch investigation in attempt9 was debugging only. Final
  validation used rebuilt disc bytes and cold boots.
- `mirror2_runtime.json`, `mirror2_watch_0.png` and `mirror2_current.png` cover
  the second-player resource identity 80 and actor costume 4. The CPU performs
  Hamm's moves and finishes the chart with 10,470 points, reaching Game Over
  without hitting the fatal-error breakpoint. This used an explicitly recorded
  RAM override of the packed CPU identity before the character loaders; it is
  an asset/engine check, not a two-controller selection test. A monitoring MCP
  session expired during this run; fresh status and the Game Over screenshot
  confirm the emulator continued. No disc-code hot patch was used.
- No old save state was loaded. Native MCP reports the persistent
  `BAG2_build/memorycards/BAG2CE.mcd` valid, with BASLUS-01159 present.

## Fidelity and coverage limits

Heat supplies BAG2-only reaction clips, command inputs and the projectile attack.
Hamm's burger attack has not been ported. Character biography values remain
unknown. The alternate select costume currently repeats the same Hamm assets.
Two-controller play, a full story campaign, Hamm winning Fever, ending behavior
and every special camera/attack combination require additional coverage. Audio
replacement and clock progression are checked; listening/sync by ear is not.

The song occupies XA track 27, file 4 channel 3, with 2250 audio sectors (120 s).
That channel previously held a Fever filler copy. Normal Fever uses track 28;
the old stage+16 special-mode path to 27 has not been exhaustively exercised.
# 2026-10-24 art follow-up

The latest candidate restores Frida's custom art and own VS portrait, imports
the user's Hamm TIM without redrawing its H, and darkens the four new Options
headings. Candidate is now the user's permanent latest-build path. See
`art_corrections/HANDOFF.md` for the corrected texture allocation, actual tests
and final candidate receipt. Earlier portrait/publication statements below
describe the previous build.

# Select UI and campaign follow-up, 2026-10-25

2026-10-28 follow-up: the campaign loading map now uses Hamm's hamburger
instead of the question mark for revealed route value 20. C helper, atlas
packing, addresses and cold-boot checks are documented in
`hamm_vs_icon_20261028/HANDOFF.md`.

Hamm's supplied name is drawn at 17/24 scale, matching its 48 visible source
rows to Hiro's 34. Burger Dog's explicitly enabled select object 22 shares
Hamm's gameplay/costume identity by user request; it is not an independent model
port. Its select art, background and name remain distinct. Details and runtime
evidence are in notes/select_updates_20261025/HANDOFF.md.

Campaign map follow-up: Main 80034868/6C now reads icon height from native
800569FF. The earlier map fix restored the main rectangle pointer but left this
separate height pointer at retired 8002DA37. Test both pointers when editing
loading presentation; a native table-content check alone did not detect it.

# 2026-10-25 Burger Dog native lettering follow-up

The Burger Dog alias still uses Hamm gameplay. Its select label now has native
177x48 content (180x48 padded TIM), rather than a144x27 source stretched at draw
time. Guarded helpers moved to800A8A00/800A8B00 and label to800B9DC0 inside the
existing select-assets mapping. Studio gained general one-/two-line presets
and retail select/Options palettes. Build/runtime evidence and limitations:
`notes/lettering_native_20261025/HANDOFF.md`.


2026-10-25 identity correction: native Game Flow also needed to distinguish
Heat-host costumes2+ from native Heat before its mirror-color comparison.
The guarded helper at Main8002DB10 and Game Flow800963E4 fixes that independent
path. Selection uses bounded visual groups, including Burger Dog's Hamm alias.
Cold-boot evidence and the shared Options/debug revision are recorded in
notes/options_vs_debug_20261025/HANDOFF.md. Follow docs/PORTING_BAG1.md for future
ports; do not change the engine IDs or duplicate an old mirror helper.

2026-10-26: shared stage framing now handles every native character scale and
companion, rather than accepting only scale 85. Hamm's helper at 801DB2F8 was
updated through a guarded transaction in the existing Studio program; frozen
generator baseline and other workspace edits were preserved. See
`notes/stage_scale_20261026/HANDOFF.md` for runtime evidence and limitations.
The follow-up also scales native vertical origins once, fixing McLoad/H-Kong
floor gaps; the per-actor helper occupies checked padding at 801DB4F0.
Stage select now places Frida/Hamm before RANDOM, with all slot-dependent
native instructions and inverse mappings updated through Studio/C imports.

2026-10-26 music verification: Hamm's JP source is about8.4 dB below the native
song median in RMS energy. Its XA payload is imported unchanged; cold-boot
playback uses the same master/applied gain and SPU volumes as Heat and Frida.
No audio or volume bytes changed. See `notes/song_volume_20261026/HANDOFF.md`.

2026-10-26 attack camera: guarded Studio edit at 801DB7B8 now checks the shared
native attack-owner predicate after framing/countdown. During attacks it
tail-calls native Camera_BuildMatrix, preserving the attacker pose already
calculated by BAG2; otherwise it tail-calls the existing Hamm director at
801DF528. Frozen stage generator baseline remains unchanged. Evidence and
regression scope: `notes/attack_camera_20261026/HANDOFF.md`.

2026-10-26 solo-camera floor correction also applies here. The same path15
went below floor0 on Hamm's stage (minimum -2020). The existing angle entry
801DF4BC now jumps to shared compiled pose output at801DB804..801DB88F,
imported with guarded Studio edits. The live hype byte at801DB8B8 is excluded
by linker bounds and a mandatory gate check. Only rendered eyeY has a
minimum128; private spline, target, X/Z and roll stay intact, and native
attack/result cameras bypass the helper. See
`notes/solo_camera_20261026/HANDOFF.md` for evidence and regression scope.

2026-10-26 hybrid camera: the ordinary score camera at801DC6E4 now limits
camera-only score influence to +/-6144 BAG1 units, avoiding the >8192
leader close-up tier. Six guarded immediate edits match the Frida policy;
no allocation or live hype state changed. BAG1 solos/easing and native BAG2
event cameras remain. See `notes/hybrid_camera_20261026/HANDOFF.md`.

2026-10-28 shared campaign fix: the autosave hook's instruction at 8002EF88
overlapped two bytes of the backup route table, making Route A select invalid
opponents. The final linker now relocates the verified backup to 8004EF88,
preserving the autosave instructions and Studio edits. The remapping candidate
passed ordinary Heat/Frida loading and Hamm's conditional VS loader (scene
phase 1, game type 2; not a played two-controller match). Details and actual
test evidence: `notes/controller_remapping_20261028/HANDOFF.md`.
